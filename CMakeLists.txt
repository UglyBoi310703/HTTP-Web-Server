cmake_minimum_required(VERSION 3.10)
project(CppHttpServer VERSION 1.0)

# C++17 trở lên
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Chỉ định thư mục chứa header files
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Gom tất cả file source
set(SOURCES
    src/main.cpp
    src/server.cpp
    src/parser.cpp
    src/response.cpp
    src/socket.cpp
    src/router.cpp
    src/thread_pool.cpp
    src/logger.cpp
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link thư viện WinSock2 cho Windows
if(WIN32)
    target_link_libraries(${PROJECT_NAME} ws2_32)
endif()