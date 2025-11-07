#ifndef OCTAGON_H
#define OCTAGON_H

#include "Figure.h"
#include <memory>
#include <cmath>

template <Scalar T>
class Octagon : public Figure<T> {
    std::unique_ptr<Point<T>[]> vertices;

public:
    Octagon() : vertices(std::make_unique<Point<T>[]>(8)) {}
    ~Octagon() override = default;

    void read(std::istream& in) override {
        std::cout << "Введите 8 вершин (x y):\n";
        for (int i = 0; i < 8; ++i)
            in >> vertices[i];
    }

    void print(std::ostream& out) const override {
        out << "Восьмиугольник: ";
        for (int i = 0; i < 8; ++i)
            out << vertices[i] << " ";
    }

    Point<T> center() const override {
        T cx = 0, cy = 0;
        for (int i = 0; i < 8; ++i) {
            cx += vertices[i].x;
            cy += vertices[i].y;
        }
        return { cx / 8, cy / 8 };
    }

    operator double() const override {
        double area = 0;
        for (int i = 0; i < 8; ++i) {
            int j = (i + 1) % 8;
            area += vertices[i].x * vertices[j].y - vertices[j].x * vertices[i].y;
        }
        return std::abs(area) / 2.0;
    }
};

#endif 
