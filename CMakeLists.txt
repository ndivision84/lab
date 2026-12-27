cmake_minimum_required(VERSION 3.20)
project(lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS version")
    set(CMAKE_OSX_ARCHITECTURES "x86_64" CACHE STRING "Target architecture")
endif()

find_package(SDL3 REQUIRED CONFIG)

add_executable(lab src/main.cpp)
target_link_libraries(lab PRIVATE SDL3::SDL3)
target_sources(lab PRIVATE src/levels/level01.cpp src/levels/level_registry.cpp src/levels/level02.cpp src/levels/level03.cpp src/levels/level55.cpp src/levels/level_stubs.cpp src/levels/level04.cpp src/levels/level05.cpp src/levels/level06.cpp src/levels/level07.cpp src/levels/level08.cpp src/levels/level10.cpp src/levels/level11.cpp src/levels/level12.cpp src/levels/level13.cpp src/levels/level14.cpp src/levels/level15.cpp src/levels/level16.cpp src/levels/level17.cpp src/levels/level18.cpp src/levels/level20.cpp src/levels/level21.cpp src/levels/level22.cpp src/levels/level23.cpp src/levels/level24.cpp src/levels/level25.cpp src/levels/level26.cpp src/levels/level27.cpp src/levels/level28.cpp src/levels/level30.cpp src/levels/level31.cpp src/levels/level32.cpp src/levels/level33.cpp src/levels/level34.cpp src/levels/level35.cpp src/levels/level36.cpp src/levels/level37.cpp src/levels/level38.cpp src/levels/level40.cpp src/levels/level41.cpp src/levels/level42.cpp src/levels/level43.cpp src/levels/level44.cpp src/levels/level56.cpp src/levels/level57.cpp src/levels/level58.cpp src/levels/level45.cpp src/levels/level46.cpp src/levels/level47.cpp src/levels/level48.cpp src/levels/level50.cpp src/levels/level51.cpp src/levels/level52.cpp src/levels/level53.cpp src/levels/level00.cpp src/levels/level98.cpp src/levels/level54.cpp src/levels/level60.cpp src/levels/level70.cpp src/levels/level80.cpp src/levels/level90.cpp)
