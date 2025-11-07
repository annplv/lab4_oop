#ifndef FIGURE_H
#define FIGURE_H

#include "Point.h"
#include <iostream>

template <Scalar T>
class Figure {
public:
    virtual Point<T> center() const = 0;
    virtual operator double() const = 0;
    virtual void print(std::ostream&) const = 0;
    virtual void read(std::istream&) = 0;
    virtual ~Figure() = default;
};

template <Scalar T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& fig) {
    fig.print(os);
    return os;
}

template <Scalar T>
std::istream& operator>>(std::istream& is, Figure<T>& fig) {
    fig.read(is);
    return is;
}

#endif
