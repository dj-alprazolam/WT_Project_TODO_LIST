cmake_minimum_required(VERSION 3.30)
project(todo_wt CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Wt REQUIRED COMPONENTS 
    Wt 
    HTTP 
    Dbo              
    DboSqlite3
    Test
)
add_executable(todo_wt 
    main.cpp 
    src/todo.cpp
    src/LoadData.cpp
    src/row_worker.cpp
    src/add_task.cpp
    src/delete_task.cpp
    src/update_task.cpp
    src/completed_task.cpp
)

target_include_directories(todo_wt PRIVATE ${CMAKE_SOURCE_DIR}/includes)
target_link_libraries(todo_wt PRIVATE 
    Wt::Wt Wt::HTTP Wt::Dbo Wt::DboSqlite3
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/todo.css $<TARGET_FILE_DIR:${PROJECT_NAME}>/todo.css)


enable_testing()
include(FetchContent)
FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(todo_tests 
    tests/test.cpp 
    src/add_task.cpp 
    src/delete_task.cpp 
    src/update_task.cpp 
    src/completed_task.cpp
    src/row_worker.cpp
)

target_include_directories(todo_tests PRIVATE ${CMAKE_SOURCE_DIR}/includes)


target_link_libraries(todo_tests PRIVATE 
    Wt::Wt Wt::Dbo Wt::DboSqlite3 Wt::Test GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(todo_tests)