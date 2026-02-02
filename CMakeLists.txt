cmake_minimum_required(VERSION 3.10)
project(Codebound_Server)

# 强制使用 C++ 20 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件路径
include_directories(include)

# 收集源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 生成可执行文件
add_executable(Codebound_Server ${SOURCES}
        include/Core/CardFactory.h)