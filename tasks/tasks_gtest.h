#pragma once
#include <string>
#include <vector>

std::string solve_equation(const std::string& eq);

int find_min_time_difference(const std::vector<std::string>& timePoints);

bool can_reach_target(unsigned int fx, unsigned int fy);

int calculate_expression(const std::string& expression);

int count_numbers_without_consecutive_ones(int n);

struct Point {
    int x, y;
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};
std::vector<Point> build_fence(std::vector<Point>& points);