
# Opening
cmake_minimum_required(VERSION 3.13)
project(orbitTEST)

# Define C++ Standards
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Define Source Files and the executable
set(SOURCES
    orbitTEST.cpp
    fprime_tester/fprime_tester.cpp
)


# Define executable
add_executable(orbitTEST ${SOURCES})

# Link ZMQ
find_package(ZeroMQ REQUIRED)
target_include_directories(orbitTEST PRIVATE ${ZeroMQ_INCLUDE_DIRS})
target_link_libraries(orbitTEST PRIVATE zmq)

