cmake_minimum_required(VERSION 3.20)
project(CinemaBooking CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(cinema ${SOURCES})
target_include_directories(cinema PRIVATE include)

if(WIN32)
    target_link_libraries(cinema PRIVATE ws2_32 mswsock)
    target_compile_definitions(cinema PRIVATE _WIN32_WINNT=0x0A00)
endif()