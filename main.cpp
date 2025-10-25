#include <iostream>
#include "include/figure.h"
#include "include/pentagon.h"
#include "include/hexagon.h"
#include "include/octagon.h"
#include "include/list.h"
#include "include/point.h"

int main() {
    std::cout << "Тестируем List..." << std::endl;

    // Создаём список фигур с максимальным размером 5
    list figures_list(5);

    // --- Добавление пятиугольника ---
    Pentagon* pent = new Pentagon();
    std::cout << "Введите 5 вершин пятиугольника в формате (x,y) (x,y) ... (x,y): ";
    std::cin >> *pent;
    figures_list.addFigure(pent);
    std::cout << "Пятиугольник добавлен." << std::endl;

    // --- Добавление шестиугольника ---
    Hexagon* hex = new Hexagon();
    std::cout << "Введите 6 вершин шестиугольника в формате (x,y) (x,y) ... (x,y): ";
    std::cin >> *hex;
    figures_list.addFigure(hex);
    std::cout << "Шестиугольник добавлен." << std::endl;

    // --- Добавление восьмиугольника ---
    Octagon* oct = new Octagon();
    std::cout << "Введите 8 вершин восьмиугольника в формате (x,y) (x,y) ... (x,y): ";
    std::cin >> *oct;
    figures_list.addFigure(oct);
    std::cout << "Восьмиугольник добавлен." << std::endl;

    // --- Вывод всех фигур ---
    std::cout << "\n--- Все фигуры в списке ---" << std::endl;
    figures_list.allPrint();

    // --- Вывод общей площади ---
    std::cout << "\nОбщая площадь всех фигур: " << figures_list.allArea() << std::endl;

    // --- Удаление фигуры по индексу (например, второй фигуры - шестиугольника) ---
    std::cout << "\nУдаляем фигуру с индексом 1 (шестиугольник)." << std::endl;
    figures_list.remove(1); // Индексация с 0, значит 1 - это вторая фигура

    // --- Вывод оставшихся фигур ---
    std::cout << "\n--- Оставшиеся фигуры в списке ---" << std::endl;
    figures_list.allPrint();

    // --- Вывод новой общей площади ---
    std::cout << "\nНовая общая площадь: " << figures_list.allArea() << std::endl;

    return 0;
}