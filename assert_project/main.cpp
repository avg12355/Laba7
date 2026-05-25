#include <iostream>
#include <cassert>
#include "task1.h"

void test_mop_holder() {
    assert(get_mop_holder(5, 3) == 4);  
    assert(get_mop_holder(5, 4) == 5);  
    assert(get_mop_holder(5, 5) == 4);  
    assert(get_mop_holder(5, 8) == 1);  
    assert(get_mop_holder(1, 10) == 1);
}

int main() {
    std::cout << "Running assert tests for Task 1... " << std::flush;
    test_mop_holder();
    std::cout << "ALL PASSED (OK)" << std::endl;
    return 0;
}