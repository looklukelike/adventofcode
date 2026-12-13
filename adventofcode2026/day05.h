#ifndef ADVENTOFCODE_DAY05_H
#define ADVENTOFCODE_DAY05_H

#ifndef UTILS_H
#include "utils2026.h"
#endif
#include <queue>

enum Type { INSERT,
            MULTIPLY,
            DIVIDE,
            TRANSFORM,
            OCT,
            BACKSPACE };

struct Operation {
    std::string pattern;
    static inline const std::regex INSERT_RE{R"(\[[0-9]\])"};
    static inline const std::regex MULTIPLY_RE{R"(\[\*[0-9]\])"};
    static inline const std::regex DIVIDE_RE{R"(\[/[0-9]\])"};
    static inline const std::regex TRANSFORM_RE{R"(\[[0-9]->[0-9]\])"};
    static inline const std::regex OCT_RE{R"(\[oct\])"};
    static inline const std::regex BACKSPACE_RE{R"(\[bksp\])"};

    Type type;

    Operation(std::string &pattern) {
        this->pattern = pattern;

        if (std::regex_match(pattern, INSERT_RE)) type = INSERT;
        if (std::regex_match(pattern, MULTIPLY_RE)) type = MULTIPLY;
        if (std::regex_match(pattern, DIVIDE_RE)) type = DIVIDE;
        if (std::regex_match(pattern, TRANSFORM_RE)) type = TRANSFORM;
        if (std::regex_match(pattern, OCT_RE)) type = OCT;
        if (std::regex_match(pattern, BACKSPACE_RE)) type = BACKSPACE;
    };

    std::string Apply(std::string &targetStr) {
        char c;
        long n;
        std::string copyStr = targetStr;
        switch (type) {
            case INSERT:
                c = pattern[1];
                if (targetStr == "0") {
                    targetStr = c;
                } else {
                    targetStr += c;
                    if (targetStr.size() > 4) targetStr = copyStr;  // contain the monitor limit for part 2
                }
                return targetStr;
            case MULTIPLY:
                n = std::stol(targetStr) * (pattern[2] - '0');
                targetStr = std::to_string(n);
                if (targetStr.size() > 4) targetStr = copyStr;  // contain the monitor limit for part 2
                return targetStr;
            case DIVIDE:
                n = std::stol(targetStr) / (pattern[2] - '0');
                targetStr = std::to_string(n);
                return targetStr;
            case TRANSFORM: {
                c = pattern[1];
                char out = pattern[4];
                for (auto it = targetStr.begin(); it != targetStr.end(); it++) {
                    if (*it == c) {
                        *it = out;
                    }
                }
                return targetStr;
            }
            case OCT: {
                std::ostringstream o;
                o << std::oct << std::stol(targetStr);
                targetStr = o.str();
                if (targetStr.size() > 4) targetStr = copyStr;  // contain the monitor limit for part 2
                return targetStr;
            }
            case BACKSPACE:
                targetStr = targetStr.substr(0, targetStr.size() - 1);
                if (targetStr.size() > 0) {
                    return targetStr;
                } else {
                    return "0";
                };
            default:
                return targetStr;
        }
    }
};

bool bruteForce(int target, std::vector<Operation> &operations) {
    size_t n = operations.size();
    std::string pattern;

    for (int i = 0; i < n - 2; ++i) {
        for (int j = i + 1; j < n - 1; ++j) {
            for (int k = j + 1; k < n; ++k) {
                std::vector<int> tmp = {i, i, i, j, j, j, k, k, k};

                do {
                    size_t x = tmp[0];
                    size_t y = tmp[1];
                    size_t z = tmp[2];
                    pattern = "0";
                    pattern = operations[x].Apply(pattern);
                    pattern = operations[y].Apply(pattern);
                    pattern = operations[z].Apply(pattern);

                    if (pattern.size() > 0) {
                        if (std::stoi(pattern) == target) {
                            return true;
                        };
                    }

                } while (std::next_permutation(tmp.begin(), tmp.end()));
            }
        }
    }
    return false;
}

bool bruteForce2(int target, std::vector<Operation> &operations) {
    std::vector<char> seen(10000, 0);
    std::queue<int> q;
    seen[0] = 1;
    q.push(0);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (auto &op : operations) {
            std::string st = std::to_string(v);
            st = op.Apply(st);
            if (st.size() > 4) continue;  // oltre 4 cifre: il bottone non fa nulla
            int w = std::stoi(st);
            if (!seen[w]) {
                seen[w] = 1;
                q.push(w);
            }
        }
    }
    long sum = 0;
    for (int i = 0; i < 10000; ++i)
        if (seen[i]) sum += i;

    return false;
}

inline int Solver::Solve_Day05_part1() {
    std::string pattern;
    std::string target = "0";

    std::vector<Operation> inputOperations;

    // load all the operations from input
    while (std::getline(file, pattern, ' ')) {
        Operation op = Operation(pattern);
        inputOperations.push_back(op);
    }

    // brute force operations for n chooses 3
    int sum = 0;
    const int MIN_INT = 1;
    const int MAX_INT = 1000;
    for (int i = MIN_INT; i < MAX_INT; i++) {
        bool valid = bruteForce(i, inputOperations);
        if (valid) sum += i;
    }

    return sum;
}

inline int Solver::Solve_Day05_part2() {
    std::string pattern;
    std::string target = "0";

    std::vector<Operation> inputOperations;

    // load all the operations from input
    while (std::getline(file, pattern, ' ')) {
        Operation op = Operation(pattern);
        inputOperations.push_back(op);
    }

    // this time we will create a queue of numbers to try each button on. Much more effective algorithm than part2.
    int MAX_INT = 10000;
    std::vector<bool> seen(MAX_INT, false);
    std::queue<int> q;
    seen[0] = 1;
    q.push(0);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (auto &op : inputOperations) {
            std::string st = std::to_string(v);
            st = op.Apply(st);
            if (st.size() > 4) continue;
            int w = std::stoi(st);
            if (!seen[w]) {
                seen[w] = true;
                q.push(w);
            }
        }
    }

    int sum = 0;
    for (int i = 0; i < MAX_INT; ++i)
        if (seen[i]) sum += i;

    return sum;
}

#endif  // ADVENTOFCODE_DAY05_H
