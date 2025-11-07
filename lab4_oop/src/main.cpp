#include <iostream>
#include <memory>
#include "Array.h"
#include "Pentagon.h"
#include "Hexagon.h"
#include "Octagon.h"

int main() {
    setlocale(LC_ALL, "Russian");

    Array<std::shared_ptr<Figure<double>>> arr;
    int choice;

    while (true) {
        std::cout << "\nМеню:\n"
            << "1. Добавить фигуру\n"
            << "2. Удалить фигуру по индексу\n"
            << "3. Показать все фигуры\n"
            << "4. Общая площадь\n"
            << "0. Выход\n> ";
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            std::cout << "Введите тип фигуры (5 - пятиугольник, 6 - шестиугольник, 8 - восьмиугольник): ";
            int type; std::cin >> type;
            std::shared_ptr<Figure<double>> fig;

            if (type == 5) fig = std::make_shared<Pentagon<double>>();
            else if (type == 6) fig = std::make_shared<Hexagon<double>>();
            else if (type == 8) fig = std::make_shared<Octagon<double>>();
            else {
                std::cout << "Неизвестный тип!\n";
                continue;
            }

            std::cin >> *fig;
            arr.push_back(fig);
        }
        else if (choice == 2) {
            size_t idx;
            std::cout << "Введите индекс: ";
            std::cin >> idx;
            arr.remove(idx);
        }
        else if (choice == 3) {
            arr.print_all();
        }
        else if (choice == 4) {
            std::cout << "Суммарная площадь всех фигур: " << arr.total_area() << "\n";
        }
    }

    return 0;
}
