#include "task2.h"
#include <cmath>
#include <algorithm>

bool can_reach_in_k_steps(int sx, int sy, int fx, int fy, unsigned int k) {
    unsigned int dx = std::abs(fx - sx);
    unsigned int dy = std::abs(fy - sy);
    
    unsigned int min_moves = std::max(dx, dy);
    
    if (k < min_moves) return false;
    
    return true; 
}