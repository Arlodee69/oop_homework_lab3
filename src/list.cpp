#include "list.h"
#include <stdexcept>

list::list(unsigned int listSize) : amountOfFigures(0), maxAmount(listSize) {
    if (listSize == 0) {
        figures = nullptr;
    } else {
        figures = new Figure*[listSize];
        for (unsigned int i = 0; i < listSize; ++i) {
            figures[i] = nullptr;
        }
    }
}

list::~list() {
    for (unsigned int i = 0; i < amountOfFigures; ++i) {
        delete figures[i];
    }
    delete[] figures;
}

double list::allArea() const {
    double total = 0.0;
    for (unsigned int i = 0; i < amountOfFigures; ++i) {
        if (figures[i]) {
            total += static_cast<double>(*figures[i]);
        }
    }
    return total;
}

void list::allPrint() const {
    for (unsigned int i = 0; i < amountOfFigures; ++i) {
        if (figures[i]) {
            std::cout << *figures[i] << std::endl;
        } else {
            std::cout << "Figure at index " << i << " is null." << std::endl;
        }
    }
}

void list::addFigure(Figure* fig) {
    if (amountOfFigures >= maxAmount) {
        throw std::runtime_error("List is full, cannot add more figures.");
    }
    figures[amountOfFigures] = fig;
    ++amountOfFigures;
}

void list::remove(unsigned int index) {
    if (index >= amountOfFigures) {
        throw std::out_of_range("Index out of range");
    }

    delete figures[index];

    for (unsigned int i = index; i < amountOfFigures - 1; ++i) {
        figures[i] = figures[i + 1];
    }
    figures[amountOfFigures - 1] = nullptr;
    --amountOfFigures;
}

unsigned int list::getSize() const {
    return amountOfFigures;
}

unsigned int list::getMaxSize() const {
    return maxAmount;
}