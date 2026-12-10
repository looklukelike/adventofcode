#ifndef ADVENTOFCODE_DAY02_H
#define ADVENTOFCODE_DAY02_H

#ifndef UTILS_H
#include "utils2026.h"
#endif
#include <algorithm>

inline int Solver::Solve_Day02_part1() {
    std::string line;
    std::getline(file, line);

    char instruction;
    int distance = 0;
    std::string pattern = "roygbv";
    size_t currPos = 0;

    std::istringstream iss(line);
    while (iss >> instruction) {
        int step = 0;
        while ((char)pattern[currPos] != instruction || step == 0) {
            currPos = (currPos + 1) % pattern.size();
            step++;
        }
        distance += step;
    }

    return distance;
}

inline int Solver::Solve_Day02_part2() {
    std::string line;
    std::getline(file, line);

    char instruction;
    int distance = 0;
    std::string pattern = "roygbv";
    size_t currPos = 0;

    std::string reorderedPattern = "rvbgyo";
    std::string newLine;
    for (char c : reorderedPattern) {
        auto count = std::count(line.begin(), line.end(), c);
        newLine.append(count, c);
    }

    std::istringstream iss(newLine);
    while (iss >> instruction) {
        int step = 0;
        while ((char)pattern[currPos] != instruction || step == 0) {
            currPos = (currPos + 1) % pattern.size();
            step++;
        }
        distance += step;
    }

    return distance;
}

#endif  // ADVENTOFCODE_DAY02_H