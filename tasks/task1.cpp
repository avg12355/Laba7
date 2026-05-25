#include "task1.h"

int get_mop_holder(int n, unsigned int time) {
    if (n <= 0) return -1;
    if (n == 1) return 1;
    
    int cycle = (n - 1) * 2;
    int rem = time % cycle;
    
    if (rem < n) {
        return 1 + rem; 
    } else {
        return n - (rem - (n - 1)); 
    }
}