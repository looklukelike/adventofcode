#ifndef ADVENTOFCODE_DAY04_H
#define ADVENTOFCODE_DAY04_H

#ifndef UTILS_H
#include "utils2026.h"
#endif

// Day 04
// Part 1: since the instructions are very short, we can brute force starting at the minimum amounts of
// letters available in the input, and then incrementing by one, with new combinations until we find the solution matching.
// cases:
// - only one letter or less and all ?: default to 1
// - for any two letters or more: default to a minimum of n letters and increment.

inline bool isValidInstruction(const std::vector<char>& instruction, const std::string& barcodeLine) {
    for (size_t i = 0; i < barcodeLine.size(); i++) {
        if (barcodeLine[i] == '?') {
            continue;
        }

        if (barcodeLine[i] != instruction[i % instruction.size()]) {
            return false;
        }
    }
    return true;
}

inline int Solver::Solve_Day04_part1() {
    std::string line;
    unsigned int instructions = 0;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        unsigned int lineInstruction = 0;

        std::set<char> uniqueLetters;
        char c;
        unsigned int countLetters = 0;
        while (iss >> c) {
            if (c != '?') {
                countLetters++;
                uniqueLetters.insert(c);
            }
        }

        // case 1: only one letter or less and all ? default to 1
        if (countLetters <= 1) {
            lineInstruction = 1;
            instructions += lineInstruction;
            continue;
        }

        // Case 2
        // Start at the number of unique letters and increase the instruction length.
        // For each length, known barcode positions fix their corresponding slots;
        // any remaining slots can use any unique letter.
        for (size_t instructionLength = uniqueLetters.size(); instructionLength <= line.size(); ++instructionLength) {
            std::vector<char> instruction(instructionLength, *uniqueLetters.begin());
            std::vector<bool> assigned(instructionLength, false);
            bool compatible = true;

            for (size_t i = 0; i < line.size(); ++i) {
                if (line[i] == '?') {
                    continue;
                }

                size_t slot = i % instructionLength;
                if (assigned[slot] && instruction[slot] != line[i]) {
                    compatible = false;
                    break;
                }
                instruction[slot] = line[i];
                assigned[slot] = true;
            }

            if (compatible && isValidInstruction(instruction, line)) {
                lineInstruction = instructionLength;
                instructions += lineInstruction;
                break;
            }
        }
    }

    return instructions;
}

inline int Solver::Solve_Day04_part2() {
    // this will only need us to append each new line toghether and run the same algorythm again
    std::string line;
    std::string fullInstruction;
    std::set<char> uniqueLetters;
    unsigned int lineInstruction = 0;

    while (std::getline(file, line)) {
        std::istringstream iss(line);

        char c;
        unsigned int countLetters = 0;
        while (iss >> c) {
            if (c != '?') {
                countLetters++;
                uniqueLetters.insert(c);
            }
        }

        fullInstruction += line;
    }

    line = fullInstruction;

    for (size_t instructionLength = uniqueLetters.size(); instructionLength <= line.size(); ++instructionLength) {
        std::vector<char> instruction(instructionLength, *uniqueLetters.begin());
        std::vector<bool> assigned(instructionLength, false);
        bool compatible = true;

        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '?') {
                continue;
            }

            size_t slot = i % instructionLength;
            if (assigned[slot] && instruction[slot] != line[i]) {
                compatible = false;
                break;
            }
            instruction[slot] = line[i];
            assigned[slot] = true;
        }

        if (compatible && isValidInstruction(instruction, line)) {
            lineInstruction = instructionLength;
            break;
        }
    }

    return lineInstruction;
}

#endif  // ADVENTOFCODE_DAY04_H
