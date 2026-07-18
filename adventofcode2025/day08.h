#ifndef ADVENTOFCODE_DAY08_H
#define ADVENTOFCODE_DAY08_H

#ifndef UTILS_H
#include "utils2025.h"
#endif

#define MAXCIRCUITS 1000

struct Junction {
    int x, y, z;
    size_t uid;
    size_t parent;
    int rank = 1;

    bool operator==(const Junction& other) const {
        return uid == other.uid;
    }

    [[nodiscard]] std::string toString() const {
        return std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + "| uid: " + std::to_string(uid) + "| parent: " + std::to_string(parent) + "| rank: " + std::to_string(rank);
    }
};


inline float CalculateDistance(Junction a, Junction b) {
    return (float)std::sqrt(std::pow(a.x - b.x, 2.0) + std::pow(a.y - b.y, 2.0) + std::pow(a.z - b.z, 2.0));
}

inline size_t Find(size_t uid, std::vector<Junction>& list) {
    if (list[uid].parent != uid) {
        list[uid].parent = Find(list[uid].parent, list);
        return list[uid].parent;
    }
        return uid;
}

inline void Union(size_t x, size_t y, std::vector<Junction>& list) {
    Junction* a = &list[Find(x, list)];
    Junction* b = &list[Find(y, list)];

    if (b->rank > a->rank) {
        a->parent = b->uid;
        b->rank += a->rank;
    } else {
        b->parent = a->uid;
        a->rank += b->rank;
    }
}

inline long Solver::Solve_Day08_part1() {
    std::string line;
    std::vector<Junction> junctions;

    size_t pos = 0;
    while (std::getline(file, line)) {
        std::vector<int> coords;
        std::string segment;
        std::istringstream iss(line);

        while(std::getline(iss, segment, ','))
        {
            coords.push_back(std::stoi(segment));
        }
        Junction junction = { coords[0], coords[1], coords[2], pos };
        junction.parent = junction.uid;
        junctions.push_back(junction);

        pos++;
    }

    std::map<float, std::pair<size_t, size_t>> hsh;
    for (size_t i = 0; i < junctions.size(); i++)
    {
        for (size_t j = i + 1; j < junctions.size(); j++)
        {
            Junction* a = &junctions[i];
            Junction* b = &junctions[j];
            if (a == b) continue;

            float distance = CalculateDistance(*a, *b);
            hsh[distance] = std::make_pair(a->uid, b->uid);
        }
    }

    size_t count = 0;
    std::map<float, std::pair<size_t, size_t>>::iterator it;
    for (it = hsh.begin(); it != hsh.end() && count < MAXCIRCUITS; ++it, ++count) {
        Junction* a = &junctions[it->second.first];
        Junction* b = &junctions[it->second.second];

        if (Find(a->uid, junctions) != Find(b->uid, junctions)) {
            Union(b->uid, a->uid, junctions);
        }
    }

    count = 0;
    std::unordered_set<size_t> roots;
    std::vector<int> ranks;
    for (it = hsh.begin(); it != hsh.end() && count < MAXCIRCUITS; ++it, ++count) {
        Junction* a = &junctions[Find(it->second.first, junctions)];
        Junction* b = &junctions[Find(it->second.second, junctions)];
        if (!roots.contains(b->uid)) {
            int i = 0;
            if (!ranks.empty()) {
                while (b->rank < ranks[i]) {
                    i++;
                }
            }
            ranks.insert(ranks.begin() + i, b->rank);
        }
        roots.insert(b->uid);
        }

    int solution = 1;
    for (int i = 0; i < 3; i++) {
        solution *= ranks[i];
    }

    return solution;
}

inline long Solver::Solve_Day08_part2() {
    std::string line;
    std::vector<Junction> junctions;

    size_t pos = 0;
    while (std::getline(file, line)) {
        std::vector<int> coords;
        std::string segment;
        std::istringstream iss(line);

        while(std::getline(iss, segment, ','))
        {
            coords.push_back(std::stoi(segment));
        }
        Junction junction = { coords[0], coords[1], coords[2], pos };
        junction.parent = junction.uid;
        junctions.push_back(junction);

        pos++;
    }

    std::map<float, std::pair<size_t, size_t>> hsh;
    for (size_t i = 0; i < junctions.size(); i++)
    {
        for (size_t j = i + 1; j < junctions.size(); j++)
        {
            Junction* a = &junctions[i];
            Junction* b = &junctions[j];
            if (a == b) continue;

            float distance = CalculateDistance(*a, *b);
            hsh[distance] = std::make_pair(a->uid, b->uid);
        }
    }

    long solution = -1;
    std::map<float, std::pair<size_t, size_t>>::iterator it;
    for (it = hsh.begin(); it != hsh.end(); ++it) {
        Junction* a = &junctions[it->second.first];
        Junction* b = &junctions[it->second.second];

        if (Find(a->uid, junctions) != Find(b->uid, junctions)) {
            Union(b->uid, a->uid, junctions);
        }

        size_t root = Find(a->uid, junctions);
        if (junctions[root].rank == junctions.size()) {
            solution = 1LL * a->x * b->x;
            break;
        }
    }

    return solution;
}

#endif //ADVENTOFCODE_DAY08_H
