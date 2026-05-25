#include <gtest/gtest.h>
#include <algorithm>
#include <iostream>
#include <vector>
#include <string>

#ifdef _WIN32
#include <windows.h> 
#endif

#include "tasks_gtest.h"


// Задача 3
TEST(Task3_Equation, OneSolution) {
    EXPECT_EQ(solve_equation("x+2x+1-2=6+x-1"), "x=3");
}

TEST(Task3_Equation, NoSolutions) {
    EXPECT_EQ(solve_equation("x=x+5"), "NO");
}

TEST(Task3_Equation, InfiniteSolutions) {
    EXPECT_EQ(solve_equation("x=x"), "Infinite");
}


// Задача 4
TEST(Task4_TimeDiff, MidnightTransition) {
    std::vector<std::string> timePoints = {"23:59", "00:00"};
    EXPECT_EQ(find_min_time_difference(timePoints), 1);
}

TEST(Task4_TimeDiff, IdenticalTimes) {
    std::vector<std::string> timePoints = {"12:30", "14:15", "12:30"};
    EXPECT_EQ(find_min_time_difference(timePoints), 0);
}

TEST(Task4_TimeDiff, NormalDayTimes) {
    std::vector<std::string> timePoints = {"00:00", "23:50", "01:00"};
    EXPECT_EQ(find_min_time_difference(timePoints), 10); // Между 23:50 и 00:00
}


// Задача 5
TEST(Task5_Reachability, TargetReachable) {
    EXPECT_TRUE(can_reach_target(5, 2));
}
TEST(Task5_Reachability, StartingPoint) {
    EXPECT_TRUE(can_reach_target(1, 1));
}
TEST(Task5_Reachability, TargetUnreachable) {
    EXPECT_FALSE(can_reach_target(2, 2));
}


// Задача 6
TEST(Task6_Calculator, ComplexExpression) {
    EXPECT_EQ(calculate_expression("(1+(4+5+2)-3)+(6+8)"), 23);
}

TEST(Task6_Calculator, UnaryMinus) {
    EXPECT_EQ(calculate_expression("-5 + (-2 + 3)"), -4);
}

TEST(Task6_Calculator, SimpleAddition) {
    EXPECT_EQ(calculate_expression("10 + 20 - 5"), 25);
}


// Задача 7
TEST(Task7_BinaryOnes, LimitFive) {
    EXPECT_EQ(count_numbers_without_consecutive_ones(5), 5); 
}

TEST(Task7_BinaryOnes, LimitOne) {
    EXPECT_EQ(count_numbers_without_consecutive_ones(1), 2);
}

TEST(Task7_BinaryOnes, LimitTen) {
    EXPECT_EQ(count_numbers_without_consecutive_ones(10), 8);
}


// Задача 8
TEST(Task8_Fence, RandomPointsLayout) {
#ifdef _WIN32
    unsigned int old_cp = GetConsoleOutputCP();
    SetConsoleOutputCP(65001); 
#endif

    std::vector<Point> points = {{1, 1}, {2, 2}, {2, 0}, {2, 4}, {3, 3}, {4, 2}};
    std::vector<Point> expected = {{1, 1}, {2, 0}, {2, 4}, {4, 2}};

    auto result = build_fence(points);
    
    std::cout << "\n\n";
    std::cout << "[ OUTPUT - Тест 1 ] Кусты помидоров на периметре забора:\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "  -> Куст #" << (i + 1) << ": (" << result[i].x << ", " << result[i].y << ")\n";
    }
    std::cout << "\n\n";

    ASSERT_EQ(result.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        auto it = std::find_if(result.begin(), result.end(), [&](const Point& p) {
            return p.x == expected[i].x && p.y == expected[i].y;
        });
        EXPECT_NE(it, result.end()) << "Куст (" << expected[i].x << ", " << expected[i].y << ") не найден!";
    }

#ifdef _WIN32
    SetConsoleOutputCP(old_cp);
#endif
}

TEST(Task8_Fence, PerfectSquareLayout) {
    std::vector<Point> points = {{0, 0}, {0, 5}, {5, 5}, {5, 0}, {2, 2}};
    std::vector<Point> expected = {{0, 0}, {0, 5}, {5, 5}, {5, 0}}; 

    auto result = build_fence(points);

    ASSERT_EQ(result.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        auto it = std::find_if(result.begin(), result.end(), [&](const Point& p) {
            return p.x == expected[i].x && p.y == expected[i].y;
        });
        EXPECT_NE(it, result.end());
    }
}

TEST(Task8_Fence, TriangleLayout) {
    std::vector<Point> points = {{0, 0}, {4, 0}, {2, 4}};
    std::vector<Point> expected = {{0, 0}, {4, 0}, {2, 4}};

    auto result = build_fence(points);

    ASSERT_EQ(result.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        auto it = std::find_if(result.begin(), result.end(), [&](const Point& p) {
            return p.x == expected[i].x && p.y == expected[i].y;
        });
        EXPECT_NE(it, result.end());
    }
}