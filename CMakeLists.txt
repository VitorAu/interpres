cmake_minimum_required(VERSION 3.31.6)
project(interpres VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(interpres main.cpp)

target_sources(interpres 
  PRIVATE
  src/interpres.cpp
  src/error_handler.cpp
  src/token.cpp
  src/scanner.cpp
  src/expr.cpp
  src/ast_printer.cpp
  src/parser.cpp
  src/interpreter.cpp
)
target_include_directories(interpres
  PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

