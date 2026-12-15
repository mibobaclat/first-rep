cmake_minimum_required(VERSION 3.10)
project(OrmLab7 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(orm_lab7
    src/main.cpp
)

add_test(NAME OrmLab7Tests COMMAND orm_lab7)
