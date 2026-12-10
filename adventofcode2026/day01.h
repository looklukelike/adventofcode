#ifndef ADVENTOFCODE_DAY01_H
#define ADVENTOFCODE_DAY01_H

#ifndef UTILS_H
#include "utils2026.h"
#endif

inline int Solver::Solve_Day01_part1() {
    std::string line;

    std::map<unsigned int, unsigned int> _map;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        unsigned int token;
        iss >> token;
        _map[token]++;
    }

    std::vector<std::pair<unsigned int, unsigned int>> _vec;
    for (const auto& i : _map) {
        _vec.push_back(std::make_pair(i.second, i.first));
    }

    std::sort(_vec.begin(), _vec.end(), [](const auto& a, const auto& b) { return a.first > b.first; });

    int product = 1;
    for (unsigned int i = 0; i < 3; i++) {
        product *= _vec[i].second;
    }

    return product;
}

inline int Solver::Solve_Day01_part2() {
    std::string line;

    std::map<unsigned int, unsigned int> _map;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        unsigned int token;
        iss >> token;
        _map[token]++;
    }

    std::vector<std::pair<unsigned int, unsigned int>> _vec;
    for (const auto& i : _map) {
        _vec.push_back(std::make_pair(i.second, i.first));
    }

    std::sort(_vec.begin(), _vec.end(), [](const auto& a, const auto& b) { return a.first < b.first; });

    int product = 1;
    for (unsigned int i = 0; i < 3; i++) {
        product *= _vec[i].second;
    }

    return product;
}

#endif  // ADVENTOFCODE_DAY01_H