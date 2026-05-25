file(GLOB TEST_SRCS "test_task2_*.cpp")

foreach(test_src ${TEST_SRCS})
    get_filename_component(test_name ${test_src} NAME_WE)
    add_executable(${test_name} ${test_src})
    target_link_libraries(${test_name} PRIVATE tasks_lib)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()