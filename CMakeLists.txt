cmake_minimum_required(VERSION 3.10)
project(LibrarySystem)

set(CMAKE_CXX_STANDARD 17)

# Source files
file(GLOB SOURCES "src/*.cpp")

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/includes)

# ✅ Link the MySQL C++ connector
find_library(MYSQLCPP_CONN_LIB mysqlcppconn HINTS /usr/lib /usr/lib/x86_64-linux-gnu)

if(NOT MYSQLCPP_CONN_LIB)
    message(FATAL_ERROR "❌ MySQL Connector/C++ library not found!")
endif()

add_executable(LibrarySystem ${SOURCES})

# ✅ Link MySQL library explicitly
target_link_libraries(LibrarySystem ${MYSQLCPP_CONN_LIB})
