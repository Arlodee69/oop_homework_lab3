#include <gtest/gtest.h>
#include <stdexcept>
#include <sstream>
#include <memory>
#include <array>
#include "../include/figure.h"
#include "../include/pentagon.h"
#include "../include/hexagon.h"
#include "../include/octagon.h"
#include "../include/list.h"
#include "../include/point.h"

// --- Тесты Point ---
TEST(PointTest, DefaultConstructor) {
    Point p;
    EXPECT_EQ(p.x, 0.0);
    EXPECT_EQ(p.y, 0.0);
}

TEST(PointTest, ValueConstructor) {
    Point p(1.5, -2.3);
    EXPECT_EQ(p.x, 1.5);
    EXPECT_EQ(p.y, -2.3);
}

TEST(PointTest, StreamOutput) {
    Point p(1.0, 2.0);
    std::ostringstream oss;
    oss << p;
    EXPECT_EQ(oss.str(), "(1, 2)");
}

TEST(FigureTest, Center) {
    Pentagon p;
    // Предположим, конструктор Pentagon() задаёт вершины (0,0), (1,0), (1.5,1), (0.5,1.5), (-0.5,1)
    // Центр = ((0+1+1.5+0.5-0.5)/5, (0+0+1+1.5+1)/5) = (0.5, 0.7)
    Point center = p.center();
    EXPECT_NEAR(center.x, 0.5, 1e-6);
    EXPECT_NEAR(center.y, 0.7, 1e-6);

    // Пентагон с заданными вершинами
    std::array<std::pair<double, double>, 5> verts = {{
        {0.0, 0.0}, {2.0, 0.0}, {2.0, 2.0}, {0.0, 2.0}, {-1.0, 1.0}
    }};
    Pentagon p2(verts);
    Point center2 = p2.center();
    EXPECT_NEAR(center2.x, (0.0 + 2.0 + 2.0 + 0.0 - 1.0) / 5.0, 1e-6);
    EXPECT_NEAR(center2.y, (0.0 + 0.0 + 2.0 + 2.0 + 1.0) / 5.0, 1e-6);
}

TEST(FigureTest, OperatorDouble) {
    Pentagon p;
    double area = static_cast<double>(p);
    double expected_area = p.area(); // Вызов чисто виртуального метода, реализованного в потомке
    EXPECT_NEAR(area, expected_area, 1e-6);
}

TEST(FigureTest, Getters) {
    Pentagon p;
    EXPECT_EQ(p.getAmountOfPoints(), 5);
    ASSERT_NE(p.getPoints(), nullptr); // Точка не должна быть nullptr

    bool has_non_zero_point = false;
    for (unsigned int i = 0; i < p.getAmountOfPoints(); ++i) {
        if (p.getPoints()[i].x != 0.0 || p.getPoints()[i].y != 0.0) {
            has_non_zero_point = true;
            break;
        }
    }
    EXPECT_TRUE(has_non_zero_point);
}

// --- Тесты Pentagon ---
TEST(PentagonTest, DefaultConstructor) {
    Pentagon p;
    EXPECT_EQ(p.getAmountOfPoints(), 5);
    ASSERT_NE(p.getPoints(), nullptr);
    // Проверим, что первая точка не равна (0,0), если это задано в конструкторе по умолчанию
    bool has_non_zero_point = false;
    for (unsigned int i = 0; i < p.getAmountOfPoints(); ++i) {
        if (p.getPoints()[i].x != 0.0 || p.getPoints()[i].y != 0.0) {
            has_non_zero_point = true;
            break;
        }
    }
    EXPECT_TRUE(has_non_zero_point);
    // Проверим, что площадь положительна (или ноль, если фигура вырождена)
    EXPECT_GE(p.area(), 0.0); // Площадь >= 0
}

TEST(PentagonTest, ValueConstructor) {
    std::array<std::pair<double, double>, 5> verts = {{
        {0.0, 0.0}, {1.0, 0.0}, {1.0, 1.0}, {0.0, 1.0}, {-0.5, 0.5}
    }};
    Pentagon p(verts);
    EXPECT_EQ(p.getAmountOfPoints(), 5);
    const Point* points = p.getPoints();
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(points[i].x, verts[i].first);
        EXPECT_EQ(points[i].y, verts[i].second);
    }
}

TEST(PentagonTest, Equality) {
    std::array<std::pair<double, double>, 5> verts1 = {{
        {0.0, 0.0}, {1.0, 0.0}, {1.0, 1.0}, {0.0, 1.0}, {-0.5, 0.5}
    }};
    std::array<std::pair<double, double>, 5> verts2 = {{
        {0.0, 0.0}, {1.0, 0.0}, {1.0, 1.0}, {0.0, 1.0}, {-0.5, 0.5}
    }};
    std::array<std::pair<double, double>, 5> verts3 = {{
        {0.0, 0.0}, {2.0, 0.0}, {2.0, 2.0}, {0.0, 2.0}, {-1.0, 1.0}
    }};

    Pentagon p1(verts1);
    Pentagon p2(verts2);
    Pentagon p3(verts3);

    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(PentagonTest, StreamInOut) {
    std::array<std::pair<double, double>, 5> verts = {{
        {0.0, 0.0}, {1.0, 0.0}, {1.0, 1.0}, {0.0, 1.0}, {-0.5, 0.5}
    }};
    Pentagon p(verts);

    std::ostringstream oss;
    oss << p;
    std::string output = oss.str();
    EXPECT_NE(output.find("Pentagon:"), std::string::npos);
    EXPECT_NE(output.find("(0, 0)"), std::string::npos);

    // Пример: "(0,0) (1,0) (1,1) (0,1) (-0.5,0.5)"
    std::istringstream iss("(0,0) (1,0) (1,1) (0,1) (-0.5,0.5)");
    Pentagon p_input;
    iss >> p_input;
    const Point* points = p_input.getPoints();
    EXPECT_NEAR(points[0].x, 0.0, 1e-6);
    EXPECT_NEAR(points[0].y, 0.0, 1e-6);
    EXPECT_NEAR(points[1].x, 1.0, 1e-6);
    EXPECT_NEAR(points[1].y, 0.0, 1e-6);
}

// --- Тесты Hexagon ---
TEST(HexagonTest, DefaultConstructor) {
    Hexagon h;
    EXPECT_EQ(h.getAmountOfPoints(), 6);
    ASSERT_NE(h.getPoints(), nullptr);
    // Проверим, что площадь >= 0
    EXPECT_GE(h.area(), 0.0);
}

TEST(HexagonTest, Equality) {
    Hexagon h1;
    Hexagon h2;
    EXPECT_TRUE(h1 == h2); // По умолчанию равны, если конструкторы одинаковые

    std::array<std::pair<double, double>, 6> verts = {{
        {0.0, 0.0}, {1.0, 0.0}, {1.5, 0.866}, {1.0, 1.732}, {0.0, 1.732}, {-0.5, 0.866}
    }};
    Hexagon h3(verts);
    EXPECT_FALSE(h1 == h3);
}

// --- Тесты Octagon ---
TEST(OctagonTest, DefaultConstructor) {
    Octagon o;
    EXPECT_EQ(o.getAmountOfPoints(), 8);
    ASSERT_NE(o.getPoints(), nullptr);
    // Проверим, что площадь >= 0
    EXPECT_GE(o.area(), 0.0);
}

TEST(OctagonTest, Equality) {
    Octagon o1;
    Octagon o2;
    EXPECT_TRUE(o1 == o2); // По умолчанию равны, если конструкторы одинаковые

    std::array<std::pair<double, double>, 8> verts = {{
        {1.0, 0.0}, {0.707, 0.707}, {0.0, 1.0}, {-0.707, 0.707},
        {-1.0, 0.0}, {-0.707, -0.707}, {0.0, -1.0}, {0.707, -0.707}
    }};
    Octagon o3(verts);
    EXPECT_FALSE(o1 == o3);
}

// --- Тесты List ---
TEST(ListTest, DefaultConstructor) {
    list l(5);
    EXPECT_EQ(l.getSize(), 0);
    EXPECT_EQ(l.getMaxSize(), 5);
}

TEST(ListTest, AddFigure) {
    list l(3);
    Pentagon* p = new Pentagon();
    Hexagon* h = new Hexagon();

    l.addFigure(p);
    EXPECT_EQ(l.getSize(), 1);

    l.addFigure(h);
    EXPECT_EQ(l.getSize(), 2);

    // Проверим, что площадь изменилась
    double total_area = l.allArea();
    EXPECT_GT(total_area, p->area());
    EXPECT_GT(total_area, h->area());
}

TEST(ListTest, AddFigureFull) {
    list l(1);
    Pentagon* p1 = new Pentagon();
    Pentagon* p2 = new Pentagon();

    l.addFigure(p1);
    EXPECT_THROW(l.addFigure(p2), std::runtime_error); // Попытка добавить в полный список
    delete p2; // Так как не добавилась
}

TEST(ListTest, RemoveFigure) {
    list l(3);
    Pentagon* p = new Pentagon();
    Hexagon* h = new Hexagon();
    Octagon* o = new Octagon();

    l.addFigure(p);
    l.addFigure(h);
    l.addFigure(o);

    EXPECT_EQ(l.getSize(), 3);

    l.remove(1); // Удаляем шестиугольник (индекс 1)
    EXPECT_EQ(l.getSize(), 2);

    // Проверим, что оставшиеся фигуры - пентагон и октагон
    // Пентагон был на индексе 0, октагон - на 2, после удаления октагон сместился на 1
    // Для простоты проверим общую площадь
    double area_after = l.allArea();
    double expected_area = p->area() + o->area();
    EXPECT_NEAR(area_after, expected_area, 1e-6);

    // Удаляем последнюю
    l.remove(1);
    EXPECT_EQ(l.getSize(), 1);

    // Удаляем первую
    l.remove(0);
    EXPECT_EQ(l.getSize(), 0);
}

TEST(ListTest, RemoveOutOfRange) {
    list l(3);
    EXPECT_THROW(l.remove(10), std::out_of_range);
    Pentagon* p = new Pentagon();
    l.addFigure(p);
    EXPECT_THROW(l.remove(1), std::out_of_range);
    EXPECT_NO_THROW(l.remove(0));
    EXPECT_THROW(l.remove(0), std::out_of_range); // Теперь индекс 0 тоже невалиден
}

TEST(ListTest, AllPrint) {
    list l(3);
    Pentagon* p = new Pentagon();
    Hexagon* h = new Hexagon();
    l.addFigure(p);
    l.addFigure(h);

    // Перенаправляем cout в stringstream для проверки вывода
    std::ostringstream oss;
    std::streambuf* old_cout_buf = std::cout.rdbuf(oss.rdbuf());

    l.allPrint();

    // Восстанавливаем cout
    std::cout.rdbuf(old_cout_buf);

    std::string output = oss.str();
    EXPECT_NE(output.find("Pentagon:"), std::string::npos);
    EXPECT_NE(output.find("Hexagon:"), std::string::npos);
}

TEST(ListTest, AllArea) {
    list l(3);
    Pentagon p; // Объект на стеке
    Hexagon h;
    Octagon o;

    double total_expected = p.area() + h.area() + o.area();
    l.addFigure(p.clone()); // clone() возвращает Figure*, владение передаётся в List
    l.addFigure(h.clone());
    l.addFigure(o.clone());

    EXPECT_NEAR(l.allArea(), total_expected, 1e-6);

    // В деструкторе List объекты будут удалены через delete
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}