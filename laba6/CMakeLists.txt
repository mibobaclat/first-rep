cmake_minimum_required(VERSION 3.10)
project(TestingLab6 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(bank_account_tests
    src/main.cpp
)

add_test(NAME BankAccountUnitTests COMMAND bank_account_tests)
