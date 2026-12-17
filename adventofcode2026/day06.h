#ifndef ADVENTOFCODE_DAY06_H
#define ADVENTOFCODE_DAY06_H

#ifndef UTILS_H
#include "utils2026.h"
#endif

struct Light {
    int id;
    std::unordered_set<Light*> connections;

    Light(int _id) : id(_id) {}

    void Connect(Light* light) {
        connections.insert(light);
        light->connections.insert(this);
    }

    void Print() {
        std::cout << "Light " << id << " : ";

        for (auto light_ptr : connections) {
            std::cout << light_ptr->id << " ";
        }
        std::cout << std::endl;
    }
};

inline int Solver::Solve_Day06_part1() {
    std::string line;
    std::unordered_map<int, std::unique_ptr<Light>> lights;
    auto getLight = [&lights](int id) -> Light* {
        auto it = lights.find(id);
        if (it == lights.end()) {
            it = lights.emplace(id, std::make_unique<Light>(id)).first;
        }
        return it->second.get();
    };

    while (std::getline(file, line)) {
        // std::cout << line << std::endl;
        std::string segment;

        std::istringstream iss(line);
        std::getline(iss, segment, '-');
        int id = std::stoi(segment);
        Light* light = getLight(id);

        segment.clear();
        while (std::getline(iss, segment, ',')) {
            id = std::stoi(segment);
            light->Connect(getLight(id));
        }
    }

    // find the middle point in the lights grid:
    // 1. circle through the map and identify the edges (having 3 connections only)
    // 2. remove the edges from the grid and insert the edges into a memory queue of visited lights
    // 3. cycle through the grid to find all the lights that have at least one light id that is in the visited lights memory (this is our new border)
    // 4 once done, replace the visited lights with the new ones, and remove them from the grid
    // 5. continue until there are no lights in the grid anymore.
    // 6. Return the last light in the visited list (there should be only one light which is the middle of the grid)

    std::vector<int> visited;
    std::unordered_set<int> connected;
    for (auto& it : lights) {
        auto light_ptr = it.second.get();

        // if the connections are 3 or less, it is an edge in the grid.
        if (light_ptr->connections.size() <= 3) {
            visited.push_back(light_ptr->id);
            for (auto ptr : light_ptr->connections) {
                connected.insert(ptr->id);
            }
        }
    }

    while (lights.size() > 1) {
        std::cout << "cycle" << std::endl;  // debug

        // refresh connected and remove all the visited light ids from the grid.
        for (int id : visited) {
            auto _tmp = getLight(id);

            for (auto x : _tmp->connections) {
                connected.insert(x->id);
            }
            lights.erase(id);
        }

        std::cout << "lights count: " << lights.size() << std::endl;  // debug

        // find all the lights that have at least one light in the visited border
        std::vector<int> tmp;
        for (auto& it : lights) {
            int id = it.first;
            if (connected.find(id) != connected.end()) {
                tmp.push_back(id);
            }
        }

        visited = tmp;
    }

    return lights.begin()->first;
}

inline int Solver::Solve_Day06_part2() {
    return 0;
}

#endif  // ADVENTOFCODE_DAY06_H