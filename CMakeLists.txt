cmake_minimum_required(VERSION 3.25)

project(PstuLabs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab2
    sem1/lab2.cpp)

add_executable(lab3 
     sem1/lab3.cpp)

add_executable(lab4
     sem1/lab4.cpp)

add_executable(lab5
     sem1/lab5.cpp)

add_executable(lab6
     sem1/lab6.cpp)

add_executable(lab7_1
     sem1/lab7/task1.cpp)

add_executable(lab7_2
     sem1/lab7_2.cpp)

add_executable(lab11_1
     sem1/lab11/lab11_1.cpp)

add_executable(lab11_2
     sem1/lab11/lab11_2.cpp)

add_executable(lab11_3
     sem1/lab11/lab11_3.cpp)

add_executable(hanoi
     sem1/hanoi.cpp)

add_executable(ex1 
     sem1/tasks/ex1.cpp)

add_executable(ex2 
     sem1/tasks/ex2.cpp)

add_executable(sum_rows_matrix
     sem1/tasks/sum_rows_matrix.cpp)

add_executable(hollow_quad
     sem1/tasks/hollow_quad.cpp)

add_executable(bubble_sort
     sem1/tasks/bubble_sort.cpp)

add_executable(insertion_sort
     sem1/tasks/insert_sort.cpp)

add_executable(selection_sort
     sem1/tasks/selection_sort.cpp)