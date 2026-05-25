set(CMAKE_POLICY_VERSION_MINIMUM "3.5")
cmake_minimum_required(VERSION 3.14)
project(Laba7 CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror -g)
endif()

add_library(tasks_lib 
    tasks/task1.cpp 
    tasks/task2.cpp 
    tasks/tasks_gtest.cpp
)
target_include_directories(tasks_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tasks)

include(CTest)

add_subdirectory(assert_project)
add_subdirectory(ctest_project)
add_subdirectory(gtest_project)