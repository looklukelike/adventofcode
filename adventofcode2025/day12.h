#ifndef ADVENTOFCODE_DAY12_H
#define ADVENTOFCODE_DAY12_H

#ifndef UTILS_H
#include "utils2025.h"
#endif

struct Shape {
    size_t idx = 0;
    std::array<std::array<char, 3>, 3> m;
    std::array<std::array<char, 3>, 3> m_copy;

    char at(size_t x, size_t y) {
        return m[y][x];
    }

    void insert(char c, size_t x, size_t y) {
        m[y][x] = c;
    }

    void rotate() {
        std::rotate(m.begin(), m.begin() + 1, m.end());
    }

    void reinstate() {
        m = m_copy;
    }

    long Area() const {
        long area = 0;
        for (size_t i = 0; i < m.size(); ++i) {
            for (size_t j = 0; j < m.size(); ++j) {
                if (m[i][j] == '#') {
                    area ++;
                }
            }
        }
        return area;
    }

    void print() const {
        std::cout << "index: " << idx << std::endl;
        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                std::cout << m[i][j];
            }
            std::cout << std::endl;
        }
    }

};

class Grid {
private:
    std::vector<std::vector<char>> grid_;
    size_t width_, height_;
public:
    std::vector<int> requirements;

    Grid(size_t _width, size_t _height, const std::vector<int> &_requirements) : width_(_width), height_(_height), requirements(_requirements) {
        grid_ = std::vector<std::vector<char> >(_width, std::vector<char>(_height));
    }

    constexpr long Area() const{
        return width_ * height_;
    }

    bool fitShapes(const std::vector<Shape>& shapes) const {
        if (shapes.size() != requirements.size()) { return false; };

        long areaSum = 0;
        for (size_t i = 0; i < shapes.size(); ++i) {
            int requirement = requirements[i];
            areaSum += requirement * shapes[i].Area();
        }

        return areaSum <= Area();
    }

};

inline long Solver::Solve_Day12_part1() {
    std::string line;

    std::vector<Shape> shapes;
    std::vector<Grid> grids;

    // Parse switchers data into vector of switchers
    size_t index = 0;
    size_t y = 0;
    while (std::getline(file, line)) {

        std::regex re1("^[0-9]:$");
        std::regex re2("^[.#]*$");
        std::regex re3("^[0-9]*x[0-9]*:[ 0-9]*$");
        std::smatch match;

        if (std::regex_match(line, match, re1)) {
            index = match[0].str().at(0) - '0';
            y = 0;
            Shape shape;
            shape.idx = index;
            shapes.push_back(shape);
        } else if (std::regex_match(line, match, re2)) {
            for (size_t x = 0; x < line.length(); ++x) {
                char c = line[x];
                shapes[index].insert(c, x, y);
            }
            ++y;
        } else if (std::regex_match(line, match, re3)) {
            std::istringstream iss(line);
            std::string chunk;

            std::getline(iss, chunk, 'x');
            int width = std::stoi(chunk);
            std::getline(iss, chunk, ':');
            int height = std::stoi(chunk);

            std::vector<int> requirements;
            while (std::getline(iss, chunk, ' ')) {
                if (chunk.length() > 0) {
                    int value = std::stoi(chunk);
                    requirements.push_back(value);
                }
            }
            Grid grid(width, height, requirements);
            grids.push_back(grid);
        }
    }

    long count = 0;
    for (const auto& grid : grids) {
        if (grid.fitShapes(shapes)) { count++;}
    }

    return count;
}

#endif //ADVENTOFCODE_DAY12_H