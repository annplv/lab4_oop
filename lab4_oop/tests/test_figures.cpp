#include <gtest/gtest.h>
#include <sstream>
#include <memory>
#include "Point.h"
#include "Pentagon.h"
#include "Hexagon.h"
#include "Octagon.h"
#include "Array.h"

TEST(FigureTest, PentagonCenterAndArea) {
    Pentagon<double> p;
    std::istringstream iss("0 0  1 0  1 1  0 1  0.5 0.5");
    p.read(iss);

    auto c = p.center();
    EXPECT_DOUBLE_EQ(c.x, (0 + 1 + 1 + 0 + 0.5) / 5);
    EXPECT_DOUBLE_EQ(c.y, (0 + 0 + 1 + 1 + 0.5) / 5);

    double area = static_cast<double>(p);
    EXPECT_GT(area, 0.0);
}

TEST(FigureTest, HexagonPrintRead) {
    Hexagon<double> h;
    std::istringstream iss("0 0  2 0  3 1  2 2  0 2  -1 1");
    h.read(iss);

    std::ostringstream oss;
    h.print(oss);
    std::string output = oss.str();

    EXPECT_NE(output.find("(0, 0)"), std::string::npos);
    EXPECT_NE(output.find("(-1, 1)"), std::string::npos);

    double area = static_cast<double>(h);
    EXPECT_GT(area, 0.0);
}

TEST(FigureTest, OctagonAreaAndCenter) {
    Octagon<double> o;
    std::istringstream iss("0 0  1 0  2 1  2 2  1 3  0 3  -1 2  -1 1");
    o.read(iss);

    auto c = o.center();
    EXPECT_DOUBLE_EQ(c.x, (0 + 1 + 2 + 2 + 1 + 0 - 1 - 1) / 8.0);
    EXPECT_DOUBLE_EQ(c.y, (0 + 0 + 1 + 2 + 3 + 3 + 2 + 1) / 8.0);

    double area = static_cast<double>(o);
    EXPECT_GT(area, 0.0);
}

TEST(ArrayTest, TotalArea) {
    Array<std::shared_ptr<Figure<double>>> arr;

    auto p = std::make_shared<Pentagon<double>>();
    std::istringstream iss1("0 0  1 0  1 1  0 1  0.5 0.5");
    p->read(iss1);

    auto h = std::make_shared<Hexagon<double>>();
    std::istringstream iss2("0 0  2 0  3 1  2 2  0 2  -1 1");
    h->read(iss2);

    arr.push_back(p);
    arr.push_back(h);

    double expected_sum = static_cast<double>(*p) + static_cast<double>(*h);
    EXPECT_NEAR(arr.total_area(), expected_sum, 1e-9);
}

TEST(ArrayTest, RemoveElement) {
    Array<std::shared_ptr<Figure<double>>> arr;

    auto p1 = std::make_shared<Pentagon<double>>();
    std::istringstream iss1("0 0  1 0  1 1  0 1  0.5 0.5");
    p1->read(iss1);
    arr.push_back(p1);

    auto p2 = std::make_shared<Pentagon<double>>();
    std::istringstream iss2("0 0  2 0  2 2  0 2  1 1");
    p2->read(iss2);
    arr.push_back(p2);

    double before = arr.total_area();
    arr.remove(0);
    double after = arr.total_area();

    EXPECT_LT(after, before);
    EXPECT_GT(after, 0.0);
}

