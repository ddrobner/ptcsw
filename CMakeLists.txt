cmake_minimum_required(VERSION 3.20)

project(ptcsw VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(ptcsw
	src/main.cpp
	src/wib.cpp
    src/peekpoke.cpp
    src/crateid.cpp
	src/sensors.cpp
)

target_include_directories(ptcsw PRIVATE
	include
)
