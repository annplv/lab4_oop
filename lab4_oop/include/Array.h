#ifndef ARRAY_H
#define ARRAY_H

#include <memory>
#include <iostream>

template <class T>
class Array {
    size_t size_, capacity_;
    std::shared_ptr<T[]> data;

public:
    Array() : size_(0), capacity_(2), data(std::make_shared<T[]>(2)) {}
    ~Array() = default;

    void push_back(const T& val) {
        if (size_ >= capacity_) {
            capacity_ *= 2;
            auto newData = std::make_shared<T[]>(capacity_);
            for (size_t i = 0; i < size_; ++i)
                newData[i] = std::move(data[i]);
            data = std::move(newData);
        }
        data[size_++] = val;
    }

    void remove(size_t index) {
        if (index >= size_) return;
        for (size_t i = index; i + 1 < size_; ++i)
            data[i] = std::move(data[i + 1]);
        --size_;
    }

    double total_area() const {
        double sum = 0;
        for (size_t i = 0; i < size_; ++i)
            sum += static_cast<double>(*data[i]);
        return sum;
    }

    void print_all() const {
        for (size_t i = 0; i < size_; ++i) {
            std::cout << i << ": " << *data[i]
                << " | Центр: " << data[i]->center()
                << " | Площадь: " << static_cast<double>(*data[i]) << "\n";
        }
    }
};

#endif 
