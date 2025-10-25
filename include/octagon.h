#ifndef OCTAGON_H
#define OCTAGON_H

#include "figure.h"
#include "point.h"
#include <array>
class Octagon : public Figure {
    public:
        Octagon();
        Octagon(const std::array<std::pair<double, double>, 8>& verts);
        
        double area() const override;

        bool operator==(const Figure& otherFig) const override;

        void print(std::ostream& os) const override;
        void read(std::istream& is) override;
        Figure* clone() const override;
};

#endif