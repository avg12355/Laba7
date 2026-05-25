#include "tasks_gtest.h"
#include <sstream>
#include <cmath>
#include <algorithm>
#include <stack>
#include <climits>

// Задача 3
std::string solve_equation(const std::string& eq) {
    long long lhs_x = 0, lhs_const = 0;
    long long rhs_x = 0, rhs_const = 0;
    int sign = 1;
    long long current_num = 0;
    bool has_num = false;
    bool is_rhs = false;
    bool has_x = false;

    auto parse_term = [&]() {
        if (has_x) {
            long long coeff = (has_num ? current_num : 1) * sign;
            if (!is_rhs) lhs_x += coeff; else rhs_x += coeff;
        } else if (has_num) {
            long long val = current_num * sign;
            if (!is_rhs) lhs_const += val; else rhs_const += val;
        }
        current_num = 0;
        has_num = false;
        has_x = false;
    };

    for (size_t i = 0; i < eq.length(); ++i) {
        char ch = eq[i];
        if (ch == ' ') continue;
        if (ch == '+' || ch == '-') {
            parse_term(); 
            sign = (ch == '+') ? 1 : -1;
        } else if (ch == '=') {
            parse_term(); 
            is_rhs = true;
            sign = 1;
        } else if (ch == 'x') {
            has_x = true;
        } else if (std::isdigit(ch)) {
            current_num = current_num * 10 + (ch - '0');
            has_num = true;
        }
    }
    parse_term(); 

    long long final_x = lhs_x - rhs_x;
    long long final_const = rhs_const - lhs_const;

    if (final_x == 0) {
        if (final_const == 0) return "Infinite"; 
        return "NO"; 
    }
    if (final_const % final_x != 0) return "NO";
    return "x=" + std::to_string(final_const / final_x); 
}

// Задача 4
int find_min_time_difference(const std::vector<std::string>& timePoints) {
    std::vector<int> minutes;
    for (const auto& time : timePoints) {
        int h = std::stoi(time.substr(0, 2));
        int m = std::stoi(time.substr(3, 2));
        minutes.push_back(h * 60 + m);
    }
    std::sort(minutes.begin(), minutes.end());
    int min_diff = INT_MAX;
    for (size_t i = 1; i < minutes.size(); ++i) {
        min_diff = std::min(min_diff, minutes[i] - minutes[i-1]);
    }
    int midnight_diff = 1440 - minutes.back() + minutes.front();
    return std::min(min_diff, midnight_diff);
}

// Задача 5 
bool can_reach_target(unsigned int fx, unsigned int fy) {
    while (fx >= 1 && fy >= 1) {
        if (fx == 1 && fy == 1) return true;
        if (fx > fy) {
            if (fx % 2 == 0 && fx / 2 >= fy) fx /= 2;
            else fx -= fy;
        } else if (fy > fx) {
            if (fy % 2 == 0 && fy / 2 >= fx) fy /= 2;
            else fy -= fx;
        } else {
            break; 
        }
    }
    return false;
}

// Задача 6
int calculate_expression(const std::string& expression) {
    std::stack<int> nums;
    std::stack<int> ops; 
    int result = 0;
    int sign = 1;
    size_t n = expression.length();

    for (size_t i = 0; i < n; ++i) {
        char c = expression[i];
        if (std::isdigit(c)) {
            int val = 0;
            while (i < n && std::isdigit(expression[i])) {
                val = val * 10 + (expression[i] - '0');
                i++;
            }
            i--;
            result += sign * val;
        } else if (c == '+') {
            sign = 1;
        } else if (c == '-') {
            sign = -1;
        } else if (c == '(') {
            nums.push(result);
            ops.push(sign);
            result = 0;
            sign = 1;
        } else if (c == ')') {
            result = nums.top() + ops.top() * result;
            nums.pop();
            ops.pop();
        }
    }
    return result;
}

// Задача 7
int count_numbers_without_consecutive_ones(int n) {
    if (n < 0) return 0;
    std::vector<int> f(32);
    f[0] = 1; f[1] = 2;
    for (int i = 2; i < 32; ++i) f[i] = f[i-1] + f[i-2];

    int ans = 0, prev_bit = 0;
    for (int i = 30; i >= 0; --i) {
        if ((n & (1 << i)) != 0) {
            ans += f[i];
            if (prev_bit == 1) return ans; 
            prev_bit = 1;
        } else {
            prev_bit = 0;
        }
    }
    return ans + 1;
}

// --- Задача 8 ---
#include <vector>
#include <algorithm>
#include "tasks_gtest.h" 

long long cross_product(const Point& O, const Point& A, const Point& B) {
    return (long long)(A.x - O.x) * (B.y - O.y) - (long long)(A.y - O.y) * (B.x - O.x);
}

std::vector<Point> build_fence(std::vector<Point>& points) {
    size_t n = points.size();
    if (n <= 3) return points;

    std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });

    std::vector<Point> hull;

    for (size_t i = 0; i < n; ++i) {
        while (hull.size() >= 2 && cross_product(hull[hull.size() - 2], hull.back(), points[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(points[i]);
    }
    
  
    size_t lower_size = hull.size();
    for (int i = (int)n - 2; i >= 0; --i) {
        while (hull.size() > lower_size && cross_product(hull[hull.size() - 2], hull.back(), points[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(points[i]);
    }
    
    hull.pop_back(); 

    return hull;
}