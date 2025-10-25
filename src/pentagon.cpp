#define _USE_MATH_DEFINES
#include "pentagon.h"
#include <cmath>
#include <array>

Pentagon::Pentagon() : Figure(5) {
    points[0] = Point(0.0, 0.0);
    points[1] = Point(1.0, 0.0);
    points[2] = Point(1.5, 1.0);
    points[3] = Point(0.5, 1.5);
    points[4] = Point(-0.5, 1.0);
}

Pentagon::Pentagon(const std::array<std::pair<double, double>, 5>& verts) : Figure(5) {
    for (int i = 0; i < 5; ++i) {
        points[i] = Point(verts[i].first, verts[i].second);
    }
}

double Pentagon::area() const {
    if (!points) return 0.0;

    double area = 0.0;
    for (unsigned int i = 0; i < 5; ++i) {
        unsigned int j = (i + 1) % 5;
        area += points[i].x * points[j].y;
        area -= points[j].x * points[i].y;
    }
    return std::abs(area) / 2.0;
}

bool Pentagon::operator==(const Figure& otherFig) const {
    const Pentagon* other = dynamic_cast<const Pentagon*>(&otherFig);
    if (!other) return false;

    if (amountOfPoints != other->amountOfPoints) return false;

    for (unsigned int i = 0; i < amountOfPoints; ++i) {
        if (points[i].x != other->points[i].x || points[i].y != other->points[i].y) {
            return false;
        }
    }
    return true;
}

void Pentagon::print(std::ostream& os) const {
    os << "Pentagon: ";
    for (unsigned int i = 0; i < 5; ++i) {
        os << points[i];
        if (i < 4) os << ", ";
    }
    os << " | Center: " << center() << " | Area: " << area();
}

void Pentagon::read(std::istream& is) {
    for (unsigned int i = 0; i < 5; ++i) {
        char ch;
        is >> ch; // '('
        is >> points[i].x;
        is >> ch; // ','
        is >> points[i].y;
        is >> ch; // ')'
    }
}

Figure* Pentagon::clone() const {
    return new Pentagon(*this);
}