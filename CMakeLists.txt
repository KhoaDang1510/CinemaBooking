cmake_minimum_required(VERSION 3.20)
project(CinemaBooking CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(cinema ${SOURCES})
target_include_directories(cinema PRIVATE include third_party/asio/include)

# Duong dan toi thu muc du lieu va giao dien (de chay o dau cung tim thay)
target_compile_definitions(cinema PRIVATE
    DATA_DIR="${CMAKE_SOURCE_DIR}/data"
    WEB_DIR="${CMAKE_SOURCE_DIR}/web")

if(WIN32)
    target_link_libraries(cinema PRIVATE ws2_32 mswsock)
    target_compile_definitions(cinema PRIVATE _WIN32_WINNT=0x0A00)
endif()

# Gop thu vien vao file exe de chay duoc tren may khac khong can cai MSYS2
if(MINGW)
    target_link_options(cinema PRIVATE -static)
endif()
