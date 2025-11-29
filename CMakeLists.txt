cmake_minimum_required(VERSION 3.15) 

set(PROJECT_NAME labb7) 			 
project("${PROJECT_NAME}")          

if (MSVC)
    add_compile_options(/utf-8)
endif()

set(CMAKE_CXX_STANDARD 20)		


add_executable("${PROJECT_NAME}" main.cpp csv_parser.cpp)