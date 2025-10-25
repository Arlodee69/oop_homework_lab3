#define _USE_MATH_DEFINES
#include "hexagon.h"
#include <cmath>
#include <array>

Hexagon::Hexagon() : Figure(6) {
    points[0] = Point(0.0, 0.0);
    points[1] = Point(1.0, 0.0);
    points[2] = Point(1.5, 0.5);
    points[3] = Point(1.0, 1.0);
    points[4] = Point(0.0, 1.0);
    points[5] = Point(-0.5, 0.5);
}

Hexagon::Hexagon(const std::array<std::pair<double, double>, 6>& verts) : Figure(6) {
    for (int i = 0; i < 6; ++i) {
        points[i] = Point(verts[i].first, verts[i].second);
    }
}

double Hexagon::area() const {
    if (!points) return 0.0;

    double area = 0.0;
    for (unsigned int i = 0; i < 6; ++i) {
        unsigned int j = (i + 1) % 6;
        area += points[i].x * points[j].y;
        area -= points[j].x * points[i].y;
    }
    return std::abs(area) / 2.0;
}

bool Hexagon::operator==(const Figure& otherFig) const {
    const Hexagon* other = dynamic_cast<const Hexagon*>(&otherFig);
    if (!other) return false;

    if (amountOfPoints != other->amountOfPoints) return false;

    for (unsigned int i = 0; i < amountOfPoints; ++i) {
        if (points[i].x != other->points[i].x || points[i].y != other->points[i].y) {
            return false;
        }
    }
    return true;
}

void Hexagon::print(std::ostream& os) const {
    os << "Hexagon: ";
    for (unsigned int i = 0; i < 6; ++i) {
        os << points[i];
        if (i < 5) os << ", ";
    }
    os << " | Center: " << center() << " | Area: " << area();
}

void Hexagon::read(std::istream& is) {
    for (unsigned int i = 0; i < 6; ++i) {
        char ch;
        is >> ch; // '('
        is >> points[i].x;
        is >> ch; // ','
        is >> points[i].y;
        is >> ch; // ')'
    }
}
Figure* Hexagon::clone() const {
    return new Hexagon(*this);
}