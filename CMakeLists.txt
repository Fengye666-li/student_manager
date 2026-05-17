cmake_minimum_required(VERSION 3.10)

project(StudentManager)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(student_manager
    src/main.cpp
    src/Student.cpp
    src/Manager.cpp
)
