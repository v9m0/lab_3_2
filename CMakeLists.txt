cmake_minimum_required(VERSION 3.16)
project(lab32 LANGUAGES CXX)

add_executable(lab32 main.cpp parity_order.cpp)
target_compile_features(lab32 PRIVATE cxx_std_17)
set_target_properties(lab32 PROPERTIES CXX_EXTENSIONS OFF)
