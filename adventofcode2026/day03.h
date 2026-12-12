#ifndef ADVENTOFCODE_DAY03_H
#define ADVENTOFCODE_DAY03_H

#ifndef UTILS_H
#include "utils2026.h"
#endif

struct Square {
    std::set<utils::Point> points;
    bool valid = true;
    Square(utils::Point p1, utils::Point p2, utils::Point p3, utils::Point p4) {
        points.insert(p1);
        points.insert(p2);
        points.insert(p3);
        points.insert(p4);
    }

    bool operator==(const Square& right) const {
        return points == right.points;
    }

    bool operator<(const Square& right) const {
        return points < right.points;
    }
};

Square findSquareGivenTwoPoints(utils::Point p1, utils::Point p2, std::map<std::pair<int, int>, utils::Point>* _grid) {
    size_t distance = std::abs(p1.x - p2.x);
    utils::Point p3 = utils::Point(p1.x, p1.y + distance);
    utils::Point p4 = utils::Point(p2.x, p2.y + distance);

    bool valid = true;
    auto foundP3 = _grid->find({p3.x, p3.y});
    if (foundP3 != _grid->end()) {
        if (foundP3->second.c == '#') {
            p3 = foundP3->second;
            valid = false;
        }
    }

    auto foundP4 = _grid->find({p4.x, p4.y});
    if (foundP4 != _grid->end() && !valid) {
        if (foundP4->second.c == '#') {
            p4 = foundP4->second;
        } else {
            valid = true;
        }
    }

    if (!valid) {
        if (p3.c == '#' && p4.c == '#') {
            return Square(p1, p2, p3, p4);
        }
    }

    Square invalidSquare = Square(p1, p2, p3, p4);
    invalidSquare.valid = false;

    return invalidSquare;
}

inline int Solver::Solve_Day03_part1() {
    std::string line;

    std::map<std::pair<int, int>, utils::Point> grid;

    size_t y = 0;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        for (size_t x = 0; x < line.size(); ++x) {
            utils::Point p = utils::Point(x, y, line[x]);
            grid.insert({{x, y}, p});
        }
        y++;
    }

    utils::PrintGrid(grid, {line.size(), y});

    // Get combinations of 2 (tree #) points in each row and check if those same points
    // are available on the row below at the same distance to form a square.

    std::vector<Square> foundSquares;
    for (auto i = 0; i < y; i++) {
        std::vector<utils::Point> rowPoints;
        for (auto j = 0; j < line.size(); ++j) {
            auto found = grid.find({j, i});
            if (found != grid.end()) {
                if (found->second.c == '#') {
                    rowPoints.push_back(found->second);
                }
            }
        }

        std::cout << "Row " << i << " has " << rowPoints.size() << " tree points." << std::endl;

        for (size_t p1 = 0; p1 < rowPoints.size(); ++p1) {
            for (size_t p2 = p1 + 1; p2 < rowPoints.size(); ++p2) {
                Square square = findSquareGivenTwoPoints(rowPoints[p1], rowPoints[p2], &grid);
                if (square.valid) {
                    std::cout << "Found square with points: (" << rowPoints[p1].x << ", " << rowPoints[p1].y << "), ("
                              << rowPoints[p2].x << ", " << rowPoints[p2].y << ")" << std::endl;
                    foundSquares.push_back(square);
                }
            }
        }
    }

    return foundSquares.size();
}

Square findSquareGivenTwoCorners(utils::Point p1, utils::Point p2, std::map<std::pair<int, int>, utils::Point>* _grid) {
    using namespace utils;

    std::pair<float, float> midPoint = std::make_pair((p1.x + p2.x) / 2.0f, (p1.y + p2.y) / 2.0f);
    float halfDiagonalDistance_x = (p2.x - p1.x) / 2.0f;
    float halfDiagonalDistance_y = (p2.y - p1.y) / 2.0f;
    float p3_x = midPoint.first - halfDiagonalDistance_y, p3_y = midPoint.second + halfDiagonalDistance_x;
    float p4_x = midPoint.first + halfDiagonalDistance_y, p4_y = midPoint.second - halfDiagonalDistance_x;

    Point p3 = Point(p3_x, p3_y);
    Point p4 = Point(p4_x, p4_y);

    Square square = Square(p1, p2, p3, p4);
    square.valid = false;

    if (p3_x != static_cast<int>(p3_x) || p3_y != static_cast<int>(p3_y) || p4_x != static_cast<int>(p4_x) || p4_y != static_cast<int>(p4_y)) {
        return square;
    }

    auto foundP3 = _grid->find({p3.x, p3.y});
    auto foundP4 = _grid->find({p4.x, p4.y});
    if (foundP3 != _grid->end() && foundP4 != _grid->end()) {
        if (foundP3->second.c == '#' && foundP4->second.c == '#') {
            p3 = foundP3->second;
            p4 = foundP4->second;
            square = Square(p1, p2, p3, p4);
            square.valid = true;
        }
    }

    // std::cout << "Midpoint: (" << midPoint.first << ", " << midPoint.second << "), halfDiagonalDistance: (" << halfDiagonalDistance_x
    //           << ", " << halfDiagonalDistance_y << ")" << std::endl;
    // std::cout << "Given points: (" << p1.x << ", " << p1.y << "), (" << p2.x << ", " << p2.y
    //           << "), calculated points: (" << p3.x << ", " << p3.y << "), (" << p4.x << ", " << p4.y << ")" << std::endl;

    return square;
}

inline int Solver::Solve_Day03_part2() {
    std::string line;

    using namespace utils;

    std::map<std::pair<int, int>, Point> grid;
    std::vector<std::pair<int, int>> treeCoordinates;

    size_t y = 0;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        for (size_t x = 0; x < line.size(); ++x) {
            Point p = Point(x, y, line[x]);
            grid.insert({{x, y}, p});

            if (line[x] == '#') {
                treeCoordinates.push_back({x, y});
            }
        }
        y++;
    }

    std::cout << "Total tree points: " << treeCoordinates.size() << std::endl;

    PrintGrid(grid, {line.size(), y});

    // This time we get all the combinations of 2 (tree #) points from the grid and check if those same points
    // have the respective points at the same distance to form a square. This is on any orientation, not just the row below.

    std::set<Square> foundSquares;
    for (auto a = 0; a < treeCoordinates.size(); ++a) {
        for (auto b = a + 1; b < treeCoordinates.size(); ++b) {
            Point* A = &grid.at(treeCoordinates[a]);
            Point* B = &grid.at(treeCoordinates[b]);
            // std::cout << "DEBUG : (" << A->x << ", " << A->y << "), (" << B->x << ", " << B->y << ")" << std::endl;
            Square square = findSquareGivenTwoCorners(*A, *B, &grid);
            if (square.valid) {
                // std::cout << "Found square with points: (" << square.points.begin()->x << ", " << square.points.begin()->y << "), ("
                //           << std::next(square.points.begin())->x << ", " << std::next(square.points.begin())->y
                //           << "), (" << std::next(square.points.begin(), 2)->x << ", "
                //           << std::next(square.points.begin(), 2)->y << "), ("
                //           << std::next(square.points.begin(), 3)->x << ", "
                //           << std::next(square.points.begin(), 3)->y << ")" << std::endl;
                foundSquares.insert(square);
            }
        }
    }

    for (const auto& square : foundSquares) {
        std::cout << "Square points: ";
        for (const auto& point : square.points) {
            std::cout << "(" << point.x << ", " << point.y << ") ";
        }
        std::cout << std::endl;
    }

    return foundSquares.size();
}

#endif  // ADVENTOFCODE_DAY03_H