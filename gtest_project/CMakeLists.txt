include(FetchContent)

cmake_policy(SET CMP0135 NEW)

set(gtest_force_shared_crt ON CACHE BOOL "Force shared crt" FORCE)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/609281088cfefc76f9d0ce82e1ff6c30cc3591e5.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(gtest_run tests.cpp)
target_link_libraries(gtest_run PRIVATE tasks_lib gtest gtest_main)

include(GoogleTest)
gtest_discover_tests(gtest_run)