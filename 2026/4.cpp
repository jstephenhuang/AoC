#include <iostream>
#include <string>
#include <vector>

int part1(const std::vector<std::string>& barcodes) {
    int total = 0;
    for (const std::string& code : barcodes) {
        // std::cout << "\ncode: " << code << std::endl;
        for (int size = 1; size <= code.size(); size ++) {
            std::vector<char> instructions(size, '?');

            bool valid = true;

            for (int i = 0; i < code.size(); i ++) {
                char* instruction = &instructions[i % size];
                if (code[i] != '?') {
                    if (*instruction == '?') {
                        *instruction = code[i];
                    } else if (*instruction == code[i]) {
                        continue;
                    } else {
                        // not valid set of instructions
                        valid = false;
                        break;
                    }
                }
            }

            if (valid) {
                // std::cout << "size: " << size << "\n";
                total += size;
                break;
            }
        }
    }
    return total;
}

int part2(std::string& barcode) {
    for (int size = 1; size <= barcode.size(); size ++) {
        std::vector<char> instructions(size, '?');

        bool valid = true;

        for (int i = 0; i < barcode.size(); i ++) {
            char* instruction = &instructions[i % size];
            if (barcode[i] != '?') {
                if (*instruction == '?') {
                    *instruction = barcode[i];
                } else if (*instruction == barcode[i]) {
                    continue;
                } else {
                    // not valid set of instructions
                    valid = false;
                    break;
                }
            }
        }

        if (valid) {
            return size;
        }
    }

    return 0;
}

int main() {
    std::vector<std::string> barcodes;
    std::string barcode;
    std::string line;

    while(std::getline(std::cin, line)) {
        barcodes.push_back(line);
        barcode += line;
    }

    // got correct answer: 8076   
    // stopwatch: 00:47:10
    std::cout << "part 1: " << part1(barcodes) << "\n";

    // got correct answer: 1520   
    // stopwatch: 00:49:56
    std::cout << "part 2: " << part2(barcode) << "\n";
    
    return 0;
}

/* Reflections
 *
 * Part 1
 *
 * I had read the problem before actually coding it and so it gave me a lot of time to think of the solution and start the stopwatch.
 * I spent a lot of time on a piece of paper just visualizing a barcode and how I can find the minimum pattern the fill the barcode.
 * After a couple of sketches, I thought of a draft solution.
 * The idea was to essentially test a window of instruction starting from 1 to the size of the barcode.
 * The window will be initially all '?'.
 * Then as you go along the barcode, if the character of the code is defined (!= '?') then I check my window.
 * If at the aligned character in my window is also '?' (not defined) then I replace it with the defined character.
 * If at the aligned character in my window is defined and is the same as the character of the code, then I continue to check the rest of my code. 
 * Otherwise, the window / pattern is not valid (if at the aligned character in my window is not '?' but is defined). 
 *
 * Part 2
 *
 * Using the same algorithm, but just on the concatenated string.
 * Not sure if this solution is the fastest, but the cpp program was able to run it pretty fast.
 * I like how my solution was from writing on a piece of paper.
 *
 * Takeaways
 *
 * */
