#ifndef LIST_H
#define LIST_H

#include "figure.h"
#include "pentagon.h"
#include "hexagon.h"
#include "octagon.h"

class list {
    public:
        list(unsigned int listSize = 10);
        ~list();


        double allArea() const;
        void allPrint() const;

        void addFigure(Figure* fig);
        void remove(unsigned int index);

        unsigned int getSize() const;
        unsigned int getMaxSize() const;
    private:
        unsigned int amountOfFigures;
        unsigned int maxAmount;
        Figure** figures;
};

#endif