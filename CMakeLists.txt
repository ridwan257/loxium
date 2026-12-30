cmake_minimum_required(VERSION 3.16)

project(Loxium LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(loxium
    src/main.cpp
    src/scanner.cpp
    src/token.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/native_function.cpp
    src/lox_function.cpp
    src/ast_printer.cpp
    src/resolver.cpp
    src/lox_class.cpp
    src/lox_instance.cpp
)

target_include_directories(loxium PRIVATE include)