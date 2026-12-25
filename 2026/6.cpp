#include <iostream>
#include <iomanip>
#include <map>
#include <unordered_set>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <cmath>

// 13 min
int part1(std::unordered_map<int, std::vector<int>>& manual) {
    std::unordered_map<int, int> lights;

    for (const auto& [id, connections] : manual) {
        lights[id] = connections.size();
    }

    // for (const auto&[light, num_connections] : lights) {
    //     std::cout << "light " << light << " -> " << num_connections << "\n";
    // }

    while (lights.size() > 1) {
        std::vector<int> border;

        for (const auto&[light, num_connections] : lights) {
            if (num_connections < 4) {
                border.push_back(light);
            }
        }

        if (border.empty()) {
            // shouldn't happen
            for (const auto&[light, num_connections] : lights) {
                std::cout << "light " << light << " -> " << num_connections << "\n";
            }
            break;
        }

        for (const int& s : border) {
            for (const int& c : manual[s]) {
                if (lights.find(c) != lights.end()) {
                    lights[c] --;
                }
            }

            lights.erase(s);
        }
        // std::cout << lights.size() << "\n";
    }

    return lights.begin()->first;
}

// void print_grid(std::vector<std::vector<int>> grid) {
//     for (int r = 0; r < grid.size(); r ++) {
//         for (int c = 0; c < grid.size(); c++) {
//             std::cout << std::setw(5) << grid[r][c];
//         }
//         std::cout << "\n";
//     }
// }
        
#ifndef L1X
#define L1X 47
#endif

#ifndef L1Y
#define L1Y 30
#endif

#ifndef L2X
#define L2X 29 
#endif

#ifndef L2Y
#define L2Y 59 
#endif

#ifndef L3X
#define L3X 56 
#endif

#ifndef L3Y
#define L3Y 35 
#endif

#ifndef LIGHT
#define LIGHT 2026
#endif

std::pair<int, int> rotate(int x, int y, int k) {
    switch (k) {
        case 0: return {x, y};
        case 1: return {-y, x};
        case 2: return {-x, -y};
        case 3: return {y, -x};
        case 4: return {-x, y};
        case 5: return {x, -y};
        case 6: return {y, x};
        case 7: return {-y, -x};
    }
    return {x, y};
}

std::pair<int, int> part2(std::unordered_map<int, std::vector<int>>& manual) {
    // determine the size of the grid
  
    int length = std::sqrt(manual.size());
    int corner_id = 0;

    for (const auto& [id, connections] : manual) {
        if (connections.size() == 2) {
            corner_id = id;
            break;
        }
    }

    // std::vector<std::vector<int>> grid(length, std::vector<int>(length, 0)); 

    std::map<int, std::pair<int, int>> coords;
    // add the first corner to 0,0
    coords.insert({corner_id, {0, 0}});

    // construct the first row
    std::vector<int> upper_row(length); 
    upper_row[0] = corner_id;

    for (int c = 1; c < length; ++c) {
        int prev = upper_row[c - 1];

        for (const int id : manual.at(prev)) {
            if (coords.find(id) == coords.end() && manual.at(id).size() < 4) {
                coords.insert({id, {c, 0}});
                upper_row[c] = id;
                break;
            }
        }
    }

    for (int r = 1; r < length; ++r) {
        for (int c = 0; c < length; ++c) {
            int above = upper_row[c];
            for (const int id : manual.at(above)) {
                if (coords.find(id) == coords.end()) {
                    coords.insert({id, {c, r}});
                    upper_row[c] = id;
                    break;
                }
            }
        }
    }


    for (int i = 0; i < 8; i ++) {
        const auto [l1x, l1y] = coords.at(1);
        const auto[l2x, l2y] = coords.at(2);
        const auto[l3x, l3y] = coords.at(3);

        const auto[x1, y1] = rotate(l1x, l1y, i);
        const auto[x2, y2] = rotate(l2x, l2y, i);
        const auto[x3, y3] = rotate(l3x, l3y, i);

        int dx = L1X - x1;
        int dy = L1Y - y1;

        if (x2 + dx == L2X && y2 + dy == L2Y &&
            x3 + dx == L3X && y3 + dy == L3Y) {
            const auto [lx, ly] = coords.at(LIGHT);
            const auto [x, y] = rotate(lx, ly, i);
            return {x + dx, y + dy};
        }
    }

    for (const auto&[id, coord] : coords) {
        std::cout << "id: " << id << " x: " << coord.first << " y: " << coord.second << "\n";
    }

    // no valid tf found
    return  {0, 0};
}

int main() {
    std::unordered_map<int, std::vector<int>> manual;
    std::string line;

    while(std::getline(std::cin, line)) {
        std::stringstream ss(line);
        std::string token;
        
        std::getline(ss, token, '-');
        int id = std::stoi(token);

        std::vector<int> connections;
        while(std::getline(ss, token, ',')) {
            int c = std::stoi(token);
            manual[id].push_back(c);
            manual[c].push_back(id);
        }

        // std::cout << "id: " << id << " connections: " << connections.size() << "\n";
    }

    // got correct answer: 1631   
    // stopwatch: 01:15:02
    std::cout << "part 1: " << part1(manual) << "\n";

    // got correct answer: 33,50   
    // stopwatch: 03:08:24
    const auto [x, y] = part2(manual);
    std::cout << "part 2: " << x << "," << y << "\n";
    
    return 0;
}

/* Reflections
 *
 * I hard time implementing the code of my solution i had sketched on a piece of paper.
 * However, if im being honest, finding the correct orientation was also a brain boggling.
 * I though I could build a transform between my assumed reference frame and the given points coordinates.
 * But na, I had to think harder.
 *
 * Part 1
 * I had to spend a little while thinking about this solution.
 * Essentially the idea was removing the border by border until we are left with one square.
 * Border cells only have a connection of 2 (corners) or 3 (side).
 * This assumes that the square side length is odd.
 *
 * Part 2
 * For this one, i first rebuilt the acutal grid of lights with an arbitrary corner as 0,0.
 * Then after the grid was built, I would just need to know how to flip or rotate the grid and return the coordinate of the specific light.
 * I hard a hard time however visualizing how to determine the right orientation for the grid.
 * First I thought I could just find the difference between the corrdinate of my assumed grid and the given coordinate to find a transform.
 * But in the end just ended up, rotating the coordinates of the interested points, computing the delta of one point and seeing if that delta matched the shift for the other points.
 * If no, try a different orientation of the grid.
 * If yes, we find the right rotation and the delta in which case we can find the correct coordinate for the light we want.
 * So intuitively we first make sure the orientation is right by checking the 4 different rotations: 0, 90, 180, 270 and the 4 different flips: left and right vertically mirrored, and top and bottom horizontally mirrored
 *
 * 
 * Takeaways
 * 
 * */
