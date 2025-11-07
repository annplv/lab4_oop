#ifndef PENTAGON_H
#define PENTAGON_H

#include "Figure.h"
#include <memory>
#include <cmath>

template <Scalar T>
class Pentagon : public Figure<T> {
    std::unique_ptr<Point<T>[]> vertices;

public:
    Pentagon() : vertices(std::make_unique<Point<T>[]>(5)) {}
    ~Pentagon() override = default;

    void read(std::istream& in) override {
        std::cout << "Введите 5 вершин (x y):\n";
        for (int i = 0; i < 5; ++i)
            in >> vertices[i];
    }

    void print(std::ostream& out) const override {
        out << "Пятиугольник: ";
        for (int i = 0; i < 5; ++i)
            out << vertices[i] << " ";
    }

    Point<T> center() const override {
        T cx = 0, cy = 0;
        for (int i = 0; i < 5; ++i) {
            cx += vertices[i].x;
            cy += vertices[i].y;
        }
        return { cx / 5, cy / 5 };
    }

    operator double() const override {
        double area = 0;
        for (int i = 0; i < 5; ++i) {
            int j = (i + 1) % 5;
            area += vertices[i].x * vertices[j].y - vertices[j].x * vertices[i].y;
        }
        return std::abs(area) / 2.0;
    }
};

#endif 