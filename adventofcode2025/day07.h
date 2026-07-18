#ifndef ADVENTOFCODE_DAY07_H
#define ADVENTOFCODE_DAY07_H

#ifndef UTILS_H
#include "utils2025.h"
#endif

struct Node {
    int x, y;

    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }

};

struct Matrix {
    unsigned int dimX, dimY;
    std::vector<char> m;

    Matrix (unsigned int l, unsigned int h) {
        dimX = l;
        dimY = h;
        m.resize(dimY * dimX);
    }

    char& operator()(unsigned int x, unsigned int y) {
        if (x >= dimX || y>= dimY)
            throw std::out_of_range("matrix indices out of range");
        return m[dimX * y + x];
    }

    bool checkInBounds(unsigned int x, unsigned int y) {
        if (x >= dimX || y >= dimY) {
            return false;
        }
        return true;
    }

    void print() {
        for (size_t y = 0; y < dimY; y++) {
            for (size_t x = 0; x < dimX; x++) {
                std::cout << m[dimX * y + x];
            }
            std::cout << std::endl;
        }
    }
    ~Matrix () {};

};

void Descend(Node node, Matrix& m, std::set<std::pair<int, int>>* splitters) {

    if (!m.checkInBounds(node.x, node.y)) {
        return;
    }

    if (splitters->contains({node.x, node.y})) {
        return;
    }

    if (m(node.x, node.y) == '^') {
        splitters->insert({node.x, node.y});
        Descend(Node(node.x + 1, node.y), m, splitters);
        Descend(Node(node.x - 1, node.y), m, splitters);
    } else {
        node = Node(node.x, node.y + 1);
        Descend(node, m, splitters);
    }
}

inline int Solver::Solve_Day07_part1() {
    std::string line;
    int width = 0, height = 0;

    while (std::getline(file, line)) {
        if (width == 0) {
            for (char c : line) {
                ++width;
            }
        }
        ++height;
    }

    file.clear();
    file.seekg(0);

    Matrix m = Matrix(width, height);
    Node nodeStart = {0, 0};

    int x = 0, y = 0;
    while (std::getline(file, line)) {
        for (x = 0; x < line.length(); ++x) {
            m(x, y) = line[x];
            if (line[x] == 'S') {
                nodeStart = Node(x, y);
            }
        }
        ++y;
    }

    m.print();

    std::set<std::pair<int, int>> splitters;

    Descend(nodeStart, m, &splitters);

    return splitters.size();
}

long Descend(Node node, Matrix& m, std::map<std::pair<int,int>, long>& memo) {

    if (!m.checkInBounds(node.x, node.y)) {
        return 1;
    }

    if (m(node.x, node.y) == '^') {
        auto key = std::make_pair(node.x, node.y);
        if (memo.contains(key)) {
            return memo[key];
        }
        long result = Descend({node.x + 1, node.y}, m, memo) + Descend({node.x - 1, node.y}, m, memo);
        memo[key] = result;
        return result;
    } else {
        return Descend({node.x, node.y + 1}, m, memo);
    }

}


inline long Solver::Solve_Day07_part2() {
    std::string line;
    int width = 0, height = 0;

    while (std::getline(file, line)) {
        if (width == 0) {
            for (char c : line) {
                ++width;
            }
        }
        ++height;
    }

    file.clear();
    file.seekg(0);

    Matrix m = Matrix(width, height);
    Node nodeStart = {0, 0};

    int x = 0, y = 0;
    while (std::getline(file, line)) {
        for (x = 0; x < line.length(); ++x) {
            m(x, y) = line[x];
            if (line[x] == 'S') {
                nodeStart = Node(x, y);
            }
        }
        ++y;
    }

    m.print();

    std::map<std::pair<int,int>, long> memo;
    return Descend(nodeStart, m, memo);
}

#endif //ADVENTOFCODE_DAY07_H