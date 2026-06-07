cmake_minimum_required(VERSION 3.14)
project(atm_controller_example CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Create a library for the controller (we'll add actual implementation later)
add_library(ATMController src/ATMController.cpp)

# Testing options
option(ATM_BUILD_TESTS "Build the ATM tests" ON)

if(ATM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
