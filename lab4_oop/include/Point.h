#ifndef POINT_H
#define POINT_H

#include <iostream>
#include <concepts>
#include <type_traits>

template <class T>
concept Scalar = std::is_scalar_v<T>;

template <Scalar T>
struct Point {
    T x{}, y{};

    Point() = default;
    Point(T x_, T y_) : x(x_), y(y_) {}

    friend std::ostream& operator<<(std::ostream& os, const Point<T>& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Point<T>& p) {
        is >> p.x >> p.y;
        return is;
    }
};

#endif 
