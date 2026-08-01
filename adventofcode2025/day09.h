
#ifndef ADVENTOFCODE_DAY09_ALTERNATIVE_H
#define ADVENTOFCODE_DAY09_ALTERNATIVE_H

#ifndef UTILS_H
#include "utils2025.h"
#endif

#include <boost/geometry.hpp>
#include <boost/geometry/geometries/point_xy.hpp>
#include <boost/geometry/geometries/polygon.hpp>

struct Node {
    int x, y;
    bool isVertex = false;

    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }

    bool operator<(const Node& other) const {
        if (x != other.x)
            return x < other.x;
        return y < other.y;
    }

    std::string toString() const {
        return "x: " + std::to_string(x) + ", y: " + std::to_string(y) + ", isVertex: " + std::to_string(isVertex);
    }

};

inline long Solver::Solve_Day09_part1() {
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

    std::vector<Node> nodes;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string chunk;
        std::vector<int> coords;
        while (std::getline(iss, chunk, ',')) {
            coords.push_back(std::stoi(chunk));
        }
        Node node = {coords[0], coords[1]};
        nodes.push_back(node);
    }

    long area = 0;
    for (size_t i = 0; i < nodes.size(); ++i) {
        long dx, dy;
        for (size_t j = i + 1; j < nodes.size(); ++j) {
            dx = std::abs(nodes[j].x - nodes[i].x) + 1;
            dy = std::abs(nodes[j].y - nodes[i].y) + 1;

            area = std::max(area, dx * dy);
        }
    }

    return area;
}

typedef boost::geometry::model::d2::point_xy<int> point_type;
typedef boost::geometry::model::polygon<point_type> polygon_type;

inline bool arePointsEqual(const point_type& A, const point_type& B) {
    return A.x() == B.x() && A.y() == B.y();
}

bool pointsCompare (const point_type& A, const point_type& B) {
    return A.x() >= B.x() && A.y() >= B.y();
}

struct Rectangle {
    long area;
    std::vector<point_type> vertices;

    std::string toString() const {
        return  "area: " + std::to_string(area) + " - "
        + std::to_string(vertices[0].x()) + " " + std::to_string(vertices[0].y()) + " | "
        + std::to_string(vertices[1].x()) + " " + std::to_string(vertices[1].y()) + " | "
        + std::to_string(vertices[2].x()) + " " + std::to_string(vertices[2].y()) + " | "
        + std::to_string(vertices[3].x()) + " " + std::to_string(vertices[3].y());
    }
};

inline bool isRectangleInPolygon(const Rectangle& rectangle, polygon_type polygon) {
    const std::vector<point_type>& vertices = rectangle.vertices;
    point_type A = vertices[0];
    point_type B = vertices[1];
    point_type C = vertices[2];
    point_type D = vertices[3];

    // Check first if the vertices are all within the polygon
    if ( boost::geometry::covered_by(A, polygon) &&
            boost::geometry::covered_by(B, polygon) &&
            boost::geometry::covered_by(C, polygon) &&
            boost::geometry::covered_by(D, polygon)
            ) {
        // Proceed to check each point on the border.
        for (size_t i = 0; i < vertices.size(); ++i) {
            for (size_t j = i + 1; j < vertices.size(); ++j) {

                if (vertices[i].x() == vertices[j].x()) {
                    int top = std::min(vertices[i].y(), vertices[j].y());
                    int bottom = std::max(vertices[i].y(), vertices[j].y());
                    for (int k = top; k <= bottom; k++) {
                        point_type p {vertices[i].x(), k};
                        if (!boost::geometry::covered_by(p, polygon)) {
                            return false;
                        }
                    }
                } else if (vertices[i].y() == vertices[j].y()) {
                    int left = std::min(vertices[i].x(), vertices[j].x());
                    int right = std::max(vertices[i].x(), vertices[j].x());
                    for (int k = left; k <= right; k++) {
                        point_type p {k, vertices[i].y()};
                        if (!boost::geometry::covered_by(p, polygon)) {
                            return false;
                        }
                    }
                }
            }
        }

        return true;
    }

    return false;
}


inline long Solver::Solve_Day09_part2() {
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

    std::vector<point_type> vertices;

    // Get all the red tiles
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string chunk;
        std::vector<int> coords;
        while (std::getline(iss, chunk, ',')) {
            coords.push_back(std::stoi(chunk));
        }

        point_type vertex{coords[0], coords[1]};
        vertices.push_back(vertex);
    }

    // Create the polygon
    polygon_type polygon;
    polygon.outer().assign(vertices.begin(), vertices.end());
    if (!polygon.outer().empty()) {
        polygon.outer().push_back(polygon.outer().front());
    }
    boost::geometry::correct(polygon);

    std::vector<Rectangle> areas;

    for (point_type A : vertices) {
        long dx, dy;
        for (point_type B : vertices) {
            if ( arePointsEqual(A, B) || A.x() == B.x() || A.y() == B.y()) { continue; }
            dx = std::abs(A.x() - B.x()) + 1;
            dy = std::abs(A.y() - B.y()) + 1;

            point_type C = point_type{A.x(), B.y()};
            point_type D = point_type{B.x(), A.y()};

            const std::vector<point_type> rectangleVertices = {A, B, C, D};
            long area = dx * dy;

            Rectangle rectangle = {area, rectangleVertices};
            areas.push_back(rectangle);
        }
    }

    std::sort(areas.begin(), areas.end(), [](const Rectangle& a, const Rectangle& b) {
        return a.area > b.area;
    });

    long long area = 0;
    for (auto it = areas.begin(); it != areas.end(); ++it) {
        std::cout << it->toString() << std::endl;
        if (isRectangleInPolygon(*it, polygon)) {
            area = it->area;
            break;
        }
    }

    return area;
}


#endif //ADVENTOFCODE_DAY09_ALTERNATIVE_H