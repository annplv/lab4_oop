#ifndef HEXAGON_H
#define HEXAGON_H

#include "Figure.h"
#include <memory>
#include <cmath>

template <Scalar T>
class Hexagon : public Figure<T> {
    std::unique_ptr<Point<T>[]> vertices;

public:
    Hexagon() : vertices(std::make_unique<Point<T>[]>(6)) {}
    ~Hexagon() override = default;

    void read(std::istream& in) override {
        std::cout << "Введите 6 вершин (x y):\n";
        for (int i = 0; i < 6; ++i)
            in >> vertices[i];
    }

    void print(std::ostream& out) const override {
        out << "Шестиугольник: ";
        for (int i = 0; i < 6; ++i)
            out << vertices[i] << " ";
    }

    Point<T> center() const override {
        T cx = 0, cy = 0;
        for (int i = 0; i < 6; ++i) {
            cx += vertices[i].x;
            cy += vertices[i].y;
        }
        return { cx / 6, cy / 6 };
    }

    operator double() const override {
        double area = 0;
        for (int i = 0; i < 6; ++i) {
            int j = (i + 1) % 6;
            area += vertices[i].x * vertices[j].y - vertices[j].x * vertices[i].y;
        }
        return std::abs(area) / 2.0;
    }
};

#endif 
