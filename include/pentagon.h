#ifndef PENTAGON_H
#define PENTAGON_H

#include "figure.h"
#include "point.h"
#include <array>

class Pentagon : public Figure {
    public:
        Pentagon();
        Pentagon(const std::array<std::pair<double, double>, 5>& verts);
        double area() const override;

        bool operator==(const Figure& otherFig) const override;

        void print(std::ostream& os) const override;
        void read(std::istream& is) override;
        Figure* clone() const override;
};

#endif