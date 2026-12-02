#include <iostream>
#include <string>
#include <vector>

int color_to_idx(const char& color) {
    switch(color) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            break;
    }

    return 0;
}
//  r o y g b v
// r
// o
// y
// g
// b
// v
int lut[6][6] = {
    { 6, 1, 2, 3, 4, 5 },
    { 5, 6, 1, 2, 3, 4 },
    { 4, 5, 6, 1, 2, 3 },
    { 3, 4, 5, 6, 1, 2 },
    { 2, 3, 4, 5, 6, 1 },
    { 1, 2, 3, 4, 5, 6 }
};

int part1(const std::string& program) {
    int curr = 0;
    int distance = 0;

    for (const char& c : program) {
        int next = color_to_idx(c);
        distance += lut[curr][next];
        curr = next;
    }

    return distance;
}

int part2(const std::string& program) {
    std::vector<int> ccount(6);

    for (const char& c : program) {
        ccount[color_to_idx(c)] ++;
    }
    
    int curr = 0;
    int distance = 6 * ccount[0];

    for (int i = 5; i > 0; i --) {
        if(ccount[i] == 0) continue;

        distance += lut[curr][i];
        distance += 6 * (ccount[i] - 1);
        curr = i;
    }

    return distance;
}

int main() {
    std::string program;

    if (!std::getline(std::cin, program)) return 1;

    // got correct answer: 3692 
    // stopwatch: 00:49:35
    std::cout << "part 1: " << part1(program) << "\n";

    // got correct answer: 6079 
    // stopwatch: 01:12:15 
    std::cout << "part 2: " << part2(program) << "\n";
    
    return 0;
}

/* Reflections
 *
 * Part 1
 *
 * This part took longer than expected because I was messing up the distances in my lookup table.
 * And I messed up one of the color to index conversion and so i was consfused when I was getting the wrong answer for one of the test inputs.
 * Not sure it using a look up table is the best here
 * 
 * I have a lookup table which is a 2x2 table.
 * Given the current color (row) and the next color (col), we are able to find the distance between them.
 * Then I just created a quick helper that will be able to convert the color to the index corresponding to my lut.
 * Then I just initialize my current waypoint as red (0).
 * Then for each characters (next waypooints), I add to a total distance, the distance between the current waypoint and the next waypoint, and update the current waypoint to the next waypoint.
 * The total distance is our answer.
 *
 * Part 2
 *
 * Each optimal rearrangement had a pattern.
 * It always started with total number of 'r', then 'v', then 'b', then 'g', then all the way to 'o'.
 * This makes sense since those colors are the furthest from red and so picking them in that order maxmizes our distance when we transition to a new color.
 * And if there was the option of going to the same color as the current color, we would prioritize that over new colors.
 *
 * I just count how many times a color shows up in the program.
 * Then starting the total distance by the amount of red waypoints as we start at red.
 * Then for each color starting from the color furthest from red (violet, i = 5), 
 * I first check if the color has any occurrences, if not we continue, if yes
 * I first add to the total distance, the distance of the current color to the new color
 * Then I add the same color distance for the number of occurences minus 1 accounting for the transition.
 * Then update the current color to the new color.
 *
 * Takeaways
 *
 * Editing and testing on nvim is lowkey a pain.
 *
 * */
