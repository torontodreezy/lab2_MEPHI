cmake_minimum_required(VERSION 3.20)
project(lab2 LANGUAGES CXX)



add_executable(lab2 main.cpp
        include/IDictionary.h
        include/IDictionary.h
        include/ArraySequence.h)
target_compile_features(lab2 PRIVATE cxx_std_17)
