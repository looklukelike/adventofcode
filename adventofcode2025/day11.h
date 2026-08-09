#ifndef ADVENTOFCODE_DAY11_H
#define ADVENTOFCODE_DAY11_H

#ifndef UTILS_H
#include "utils2025.h"
#endif

inline int descend_part1(const std::string& field, const std::map<std::string, std::vector<std::string>>& map) {
    const std::vector<std::string>& fields = map.at(field);
    if (std::find(fields.begin(), fields.end(), "out") != fields.end()) {
        return 1;
    }
    int count = 0;
    for (const std::string& f : fields) {
        count += descend_part1(f, map);
    }

    return count;
}

long descend(
    const std::string& field,
    const std::map<std::string, std::vector<std::string>>& map,
    std::map<std::tuple<std::string, bool, bool>, long>& memo,
    bool dac, bool fft) {
    dac = dac || field == "dac";
    fft = fft || field == "fft";

    const std::tuple<std::string, bool, bool> key = std::make_tuple(field, dac, fft);

    if (auto it = memo.find(key); it != memo.end()) {
        return it->second;
    }

    const std::vector<std::string>& fields = map.at(field);

    if (fields[0] == "out") {
        return memo[key] = (dac && fft) ? 1 : 0;
    }

    long count = 0;

    for (const std::string& f : fields) {
        count += descend(f, map, memo, dac, fft);
    }

    memo[key] = count;

    return count;
}

inline long Solver::Solve_Day11_part1() {
    std::string line;

    std::map<std::string, std::vector<std::string>> map;

    // Parse switchers data into vector of switchers
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string chunk;

        std::string key;
        std::vector<std::string> fields;
        while (std::getline(iss, chunk, ' ')) {
            if (chunk[chunk.size() - 1] == ':') {
                key = chunk.substr(0, chunk.size() - 1);
            } else {
                fields.push_back(chunk);
            }
        }
        map[key] = fields;
    }

    // debug print out
    for (const auto& key : map) {
        std::stringstream ss;
        ss << key.first << " : ";
        for (const auto& val : key.second) { ss << val << ", "; }
        std::cout << ss.str() << std::endl;
    }

    return descend_part1("you", map);
}

inline long Solver::Solve_Day11_part2() {
    std::string line;

    std::map<std::string, std::vector<std::string>> map;

    // Parse switchers data into vector of switchers
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string chunk;

        std::string key;
        std::vector<std::string> fields;
        while (std::getline(iss, chunk, ' ')) {
            if (chunk[chunk.size() - 1] == ':') {
                key = chunk.substr(0, chunk.size() - 1);
            } else {
                fields.push_back(chunk);
            }
        }
        map[key] = fields;
    }

    // debug print out
    for (const auto& key : map) {
        std::stringstream ss;
        ss << key.first << " : ";
        for (const auto& val : key.second) { ss << val << ", "; }
        std::cout << ss.str() << std::endl;
    }

    std::map<std::tuple<std::string, bool, bool>, long> memo;
    long result = descend("svr", map, memo, false, false);

    // for (auto it = memo.begin(); it != memo.end(); ++it) {
    //     std::cout << it->first << " : " << it->second.f << std::endl;
    // }

    return result;
}
#endif //ADVENTOFCODE_DAY11_H
