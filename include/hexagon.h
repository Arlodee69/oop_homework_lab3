#ifndef HEXAGON_H
#define HEXAGON_H

#include "figure.h"
#include "point.h"
#include <array>
class Hexagon : public Figure {
    public:
        Hexagon();
        Hexagon(const std::array<std::pair<double, double>, 6>& verts);
        
        double area() const override;

        bool operator==(const Figure& otherFig) const override;

        void print(std::ostream& os) const override;
        void read(std::istream& is) override;
        Figure* clone() const override;
};

#endif