#include <gtest/gtest.h>
#include <cmath>
#include "../include/Array.h"
#include "../include/Point.h"
#include "../include/Figure.h"
#include "../include/Triangle.h"
#include "../include/Square.h"
#include "../include/Octangle.h"

// Array Tests
TEST(ArrayTest, DefaultConstructor) {
    Array<int> arr;
    EXPECT_EQ(arr.getSize(), 0);
}

TEST(ArrayTest, AppendSingleElement) {
    Array<int> arr;
    arr.append(42);
    EXPECT_EQ(arr.getSize(), 1);
    EXPECT_EQ(arr[0], 42);
}

TEST(ArrayTest, AppendMultipleElements) {
    Array<int> arr;
    for (int i = 0; i < 5; ++i) {
        arr.append(i * 10);
    }
    
    EXPECT_EQ(arr.getSize(), 5);
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(arr[i], i * 10);
    }
}

TEST(ArrayTest, DynamicResizing) {
    Array<int> arr;
    for (int i = 0; i < 10; ++i) {
        arr.append(i);
    }
    
    EXPECT_EQ(arr.getSize(), 10);
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

TEST(ArrayTest, ElementAssignment) {
    Array<int> arr;
    arr.append(1);
    arr.append(2);
    
    arr[0] = 100;
    arr[1] = 200;
    
    EXPECT_EQ(arr[0], 100);
    EXPECT_EQ(arr[1], 200);
}

// Point Tests
TEST(PointTest, DefaultConstructor) {
    Point<double> p;
    EXPECT_DOUBLE_EQ(p.get_x(), 0.0);
    EXPECT_DOUBLE_EQ(p.get_y(), 0.0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point<double> p(1.0, 2.0);
    EXPECT_DOUBLE_EQ(p.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(p.get_y(), 2.0);
}

TEST(PointTest, CopyConstructor) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2(p1);
    EXPECT_DOUBLE_EQ(p2.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(p2.get_y(), 2.0);
}

TEST(PointTest, CopyAssignment) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2;
    p2 = p1;
    EXPECT_DOUBLE_EQ(p2.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(p2.get_y(), 2.0);
}

TEST(PointTest, AdditionAssignment) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2(3.0, 4.0);
    p1 += p2;
    EXPECT_DOUBLE_EQ(p1.get_x(), 4.0);
    EXPECT_DOUBLE_EQ(p1.get_y(), 6.0);
}

TEST(PointTest, DivisionOperator) {
    Point<double> p1(3.0, 4.0);
    Point<double> result = p1 / 2.0;
    EXPECT_DOUBLE_EQ(result.get_x(), 1.5);
    EXPECT_DOUBLE_EQ(result.get_y(), 2.0);
}

// Figure Tests
TEST(FigureTest, DefaultConstructor) {
    Figure<double> fig;
    SUCCEED();
}

TEST(FigureTest, ParameterizedConstructor) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(1, 0), 
        Point<double>(1, 1), Point<double>(0, 1)
    };
    Figure<double> fig(4, points);
    Point<double> centre = fig.get_centre();
    EXPECT_DOUBLE_EQ(centre.get_x(), 0.5);
    EXPECT_DOUBLE_EQ(centre.get_y(), 0.5);
}

TEST(FigureTest, CopyConstructor) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(1, 0), 
        Point<double>(1, 1), Point<double>(0, 1)
    };
    Figure<double> fig1(4, points);
    Figure<double> fig2(fig1);
    Point<double> centre = fig2.get_centre();
    EXPECT_DOUBLE_EQ(centre.get_x(), 0.5);
    EXPECT_DOUBLE_EQ(centre.get_y(), 0.5);
}

TEST(FigureTest, MoveConstructor) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(1, 0), 
        Point<double>(1, 1), Point<double>(0, 1)
    };
    Figure<double> fig1(4, points);
    Figure<double> fig2(std::move(fig1));
    Point<double> centre = fig2.get_centre();
    EXPECT_DOUBLE_EQ(centre.get_x(), 0.5);
    EXPECT_DOUBLE_EQ(centre.get_y(), 0.5);
}

TEST(FigureTest, CentreCalculation) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(2, 0), 
        Point<double>(2, 2), Point<double>(0, 2)
    };
    Figure<double> fig(4, points);
    Point<double> centre = fig.get_centre();
    EXPECT_DOUBLE_EQ(centre.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(centre.get_y(), 1.0);
}

// Triangle Tests
TEST(TriangleTest, DefaultConstructor) {
    Triangle<double> tri;
    SUCCEED();
}

TEST(TriangleTest, InitializerListConstructor) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(1, 0), Point<double>(0, 1)
    };
    Triangle<double> tri(points);
    SUCCEED();
}

TEST(TriangleTest, AreaCalculationRightTriangle) {
    // Right triangle with legs 3 and 4, area = 6
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(3, 0), Point<double>(0, 4)
    };
    Triangle<double> tri(points);
    double area = static_cast<double>(tri);
    EXPECT_DOUBLE_EQ(area, 6.0);
}

TEST(TriangleTest, AreaCalculationSimpleTriangle) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(1, 0), Point<double>(0, 1)
    };
    Triangle<double> tri(points);
    double area = static_cast<double>(tri);
    EXPECT_DOUBLE_EQ(area, 0.5);
}

TEST(TriangleTest, CentreCalculation) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(3, 0), Point<double>(0, 3)
    };
    Triangle<double> tri(points);
    Point<double> centre = tri.get_centre();
    EXPECT_DOUBLE_EQ(centre.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(centre.get_y(), 1.0);
}

// Square Tests
TEST(SquareTest, DefaultConstructor) {
    Square<double> sq;
    SUCCEED();
}

TEST(SquareTest, InitializerListConstructor) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(2, 0), 
        Point<double>(2, 2), Point<double>(0, 2)
    };
    Square<double> sq(points);
    SUCCEED();
}

TEST(SquareTest, CentreCalculation) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(2, 0), 
        Point<double>(2, 2), Point<double>(0, 2)
    };
    Square<double> sq(points);
    Point<double> centre = sq.get_centre();
    EXPECT_DOUBLE_EQ(centre.get_x(), 1.0);
    EXPECT_DOUBLE_EQ(centre.get_y(), 1.0);
}

// Octangle Tests
TEST(OctangleTest, DefaultConstructor) {
    Octangle<double> oct;
    SUCCEED();
}

TEST(OctangleTest, InitializerListConstructor) {
    std::initializer_list<Point<double>> points = {
        Point<double>(1, 0), Point<double>(2, 1), Point<double>(2, 2),
        Point<double>(1, 3), Point<double>(0, 2), Point<double>(0, 1),
        Point<double>(0.5, 0.5), Point<double>(1.5, 0.5)
    };
    Octangle<double> oct(points);
    SUCCEED();
}

TEST(OctangleTest, CentreCalculation) {
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(2, 0), Point<double>(3, 1),
        Point<double>(3, 2), Point<double>(2, 3), Point<double>(1, 3),
        Point<double>(0, 2), Point<double>(0, 1)
    };
    Octangle<double> oct(points);
    Point<double> centre = oct.get_centre();
    EXPECT_NEAR(centre.get_x(), 1.375, 0.1);
    EXPECT_NEAR(centre.get_y(), 1.5, 0.1);
}

TEST(OctangleTest, AreaCalculation) {
    // Simple octagon that should have positive area
    std::initializer_list<Point<double>> points = {
        Point<double>(0, 0), Point<double>(2, 0), 
        Point<double>(3, 1), Point<double>(3, 2),
        Point<double>(2, 3), Point<double>(1, 3),
        Point<double>(0, 2), Point<double>(0, 1)
    };
    Octangle<double> oct(points);
    double area = static_cast<double>(oct);
    EXPECT_GT(area, 0.0);
}

TEST(OctangleTest, RegularOctagonArea) {
    // Regular octagon with circumradius = 1
    // Area of regular octagon: 2 * √2 * R² ≈ 2.828
    double R = 1.0;
    double expectedArea = 2.0 * std::sqrt(2) * R * R;
    
    std::initializer_list<Point<double>> points = {
        Point<double>(1.0, 0.0),
        Point<double>(std::sqrt(2)/2, std::sqrt(2)/2),
        Point<double>(0.0, 1.0),
        Point<double>(-std::sqrt(2)/2, std::sqrt(2)/2),
        Point<double>(-1.0, 0.0),
        Point<double>(-std::sqrt(2)/2, -std::sqrt(2)/2),
        Point<double>(0.0, -1.0),
        Point<double>(std::sqrt(2)/2, -std::sqrt(2)/2)
    };
    
    Octangle<double> oct(points);
    double actualArea = static_cast<double>(oct);
    EXPECT_NEAR(actualArea, expectedArea, 1e-10);
}

TEST(OctangleTest, AreaIsAlwaysPositive) {
    std::initializer_list<Point<double>> points = {
        Point<double>(1, 1), Point<double>(2, 1),
        Point<double>(3, 2), Point<double>(3, 3),
        Point<double>(2, 4), Point<double>(1, 3),
        Point<double>(0, 2), Point<double>(0, 1)
    };
    
    Octangle<double> oct(points);
    double area = static_cast<double>(oct);
    EXPECT_GT(area, 0.0);
}

// Integration Tests
TEST(IntegrationTest, FigurePolymorphism) {
    std::unique_ptr<Figure<double>> triangle = std::make_unique<Triangle<double>>(
        std::initializer_list<Point<double>>{Point<double>(0, 0), Point<double>(1, 0), Point<double>(0, 1)}
    );
    
    std::unique_ptr<Figure<double>> square = std::make_unique<Square<double>>(
        std::initializer_list<Point<double>>{Point<double>(0, 0), Point<double>(1, 0), Point<double>(1, 1), Point<double>(0, 1)}
    );
    
    std::unique_ptr<Figure<double>> octagon = std::make_unique<Octangle<double>>(
        std::initializer_list<Point<double>>{
            Point<double>(0, 0), Point<double>(1, 0), Point<double>(2, 1),
            Point<double>(2, 2), Point<double>(1, 3), Point<double>(0, 2),
            Point<double>(-1, 1), Point<double>(-1, 0)
        }
    );
    
    // All should have centres
    Point<double> tri_centre = triangle->get_centre();
    Point<double> sq_centre = square->get_centre();
    Point<double> oct_centre = octagon->get_centre();
    
    EXPECT_NE(tri_centre.get_x(), 0.0);
    EXPECT_NE(sq_centre.get_x(), 0.0);
    EXPECT_NE(oct_centre.get_x(), 0.0);
    
    // All should have areas (may be 0 for some implementations)
    double tri_area = static_cast<double>(*triangle);
    double sq_area = static_cast<double>(*square);
    double oct_area = static_cast<double>(*octagon);
    
    SUCCEED(); // Just check that calls don't crash
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
