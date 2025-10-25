#include "figure.h"
#include <numeric>
#include <stdexcept> 

Figure::Figure(unsigned int pointsAmount) : amountOfPoints(pointsAmount) {
    if (pointsAmount == 0) {
        points = nullptr;
    } else {
        points = new Point[pointsAmount];
    }
}

Figure::~Figure() {
    delete[] points;
}

Figure::Figure(const Figure& other)
    : amountOfPoints(other.amountOfPoints) {
    if (other.points) {
        points = new Point[amountOfPoints];
        for (unsigned int i = 0; i < amountOfPoints; ++i) {
            points[i] = other.points[i];
        }
    } else {
        points = nullptr;
    }
}

Figure::Figure(Figure&& other) noexcept
    : amountOfPoints(other.amountOfPoints), points(other.points) {
    other.amountOfPoints = 0;
    other.points = nullptr;
}

unsigned int Figure::getAmountOfPoints() const {
    return amountOfPoints;
}

Point* Figure::getPoints() const {
    return points;
}

Point Figure::center() const {
    if (!points || amountOfPoints == 0) {
        return Point(0.0, 0.0);
    }

    double sumX = 0, sumY = 0;
    for (unsigned int i = 0; i < amountOfPoints; ++i) {
        sumX += points[i].x;
        sumY += points[i].y;
    }
    return Point(sumX / amountOfPoints, sumY / amountOfPoints);
}


Figure& Figure::operator=(const Figure& otherFig) {
    if (this != &otherFig) {
        delete[] points;

        amountOfPoints = otherFig.amountOfPoints;
        if (otherFig.points) {
            points = new Point[amountOfPoints];
            for (unsigned int i = 0; i < amountOfPoints; ++i) {
                points[i] = otherFig.points[i];
            }
        } else {
            points = nullptr;
        }
    }
    return *this;
}

Figure& Figure::operator=(Figure&& otherFig) {
    if (this != &otherFig) {
        delete[] points;

        amountOfPoints = otherFig.amountOfPoints;
        points = otherFig.points;

        otherFig.amountOfPoints = 0;
        otherFig.points = nullptr;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Figure& fig) {
    fig.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, Figure& fig) {
    fig.read(is);
    return is;
}