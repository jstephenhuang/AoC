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
