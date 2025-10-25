#define _USE_MATH_DEFINES
#include "octagon.h"
#include <cmath>
#include <array>

Octagon::Octagon() : Figure(8) {
    points[0] = Point(0.0, 0.0);
    points[1] = Point(1.0, 0.0);
    points[2] = Point(1.5, 0.5);
    points[3] = Point(1.5, 1.0);
    points[4] = Point(1.0, 1.5);
    points[5] = Point(0.0, 1.5);
    points[6] = Point(-0.5, 1.0);
    points[7] = Point(-0.5, 0.5);
}

Octagon::Octagon(const std::array<std::pair<double, double>, 8>& verts) : Figure(8) {
    for (int i = 0; i < 8; ++i) {
        points[i] = Point(verts[i].first, verts[i].second);
    }
}
double Octagon::area() const {
    if (!points) return 0.0;

    double area = 0.0;
    for (unsigned int i = 0; i < 8; ++i) {
        unsigned int j = (i + 1) % 8;
        area += points[i].x * points[j].y;
        area -= points[j].x * points[i].y;
    }
    return std::abs(area) / 2.0;
}

bool Octagon::operator==(const Figure& otherFig) const {
    const Octagon* other = dynamic_cast<const Octagon*>(&otherFig);
    if (!other) return false;

    if (amountOfPoints != other->amountOfPoints) return false;

    for (unsigned int i = 0; i < amountOfPoints; ++i) {
        if (points[i].x != other->points[i].x || points[i].y != other->points[i].y) {
            return false;
        }
    }
    return true;
}

void Octagon::print(std::ostream& os) const {
    os << "Octagon: ";
    for (unsigned int i = 0; i < 8; ++i) {
        os << points[i];
        if (i < 7) os << ", ";
    }
    os << " | Center: " << center() << " | Area: " << area();
}

void Octagon::read(std::istream& is) {
    for (unsigned int i = 0; i < 8; ++i) {
        char ch;
        is >> ch; // '('
        is >> points[i].x;
        is >> ch; // ','
        is >> points[i].y;
        is >> ch; // ')'
    }
}

Figure* Octagon::clone() const {
    return new Octagon(*this);
}