#include <iostream>
#include <vector>

int part1(const std::vector<std::string>& forest) {
    int w = forest[0].size();
    int h = forest.size();

    int squares = 0;

    for(int row = 0; row < h-1; row ++) {
        for (int col = 0; col < w-1; col ++) {
            
            if (forest[row][col] == '.') continue;
            
            int x = col + 1;
            int y = row + 1;
            while(y < h && x < w) {
                if (forest[row][x] == '#' &&
                    forest[y][col] == '#' &&
                    forest[y][x] == '#') {
                    squares++;
                }

                y ++;
                x ++;
            }

        }
    }

    return squares;
}

int part2(const std::vector<std::string>& forest) {
    int w = forest[0].size();
    int h = forest.size();

    int squares = 0;

    for(int row = 0; row < h-1; row ++) {
        for (int col = 0; col < w-1; col ++) {
            
            int x = col + 1;
            int y = row + 1;
            while(y < h && x < w) {
                for (int i = 0; i < x - col; i ++) {
                    if (forest[row][col+i] == '#' &&
                        forest[row+i][x] == '#' &&
                        forest[y-i][col] == '#' &&
                        forest[y][x-i] == '#') {
                        squares++;
                    }
                }    

                y ++;
                x ++;
            }

        }
    }

    return squares;
    return 0;
}

int main() {
    std::vector<std::string> forest;
    std::string line;

    while(std::getline(std::cin, line)) {
        forest.push_back(line);
    }

    // got correct answer: 413  
    // stopwatch: 00:22:00
    std::cout << "part 1: " << part1(forest) << "\n";

    // got correct answer: 2467  
    // stopwatch: 00:51:20 
    std::cout << "part 2: " << part2(forest) << "\n";
    
    return 0;
}

/* Reflections
 *
 * Part 1
 * I brute forced the solution essentially.
 * For every tree, I treat it as the top left corner of a square.
 * Then I grow the square.
 * Then I check the corners of that square, if all corners are trees then I add to my total.
 *
 * Part 2
 * I also brute forced the solution.
 * For every grid cell, I treat it as the top left corner of a square.
 * Then I grow the square.
 * Then I have a for loop that will iterate through each possible rotations of the square.
 * If for a set of corners, each corner is a tree, then I add to my total.
 *
 * Takeaways
 * 
 * Brute force for the win?
 * I definitely need to ask chat if there is a more optimal way of doing this...
 *
 * */
