cmake_minimum_required(VERSION 3.10.0)
project(lab2 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_GENERATOR_TOOLSET "host=x64")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-fexec-charset=UTF-8 -finput-charset=UTF-8)


set(OpenCV_DIR "C:/Users/khaim/files/university/comp_graphics/opencv/build")
find_package(OpenCV REQUIRED)

add_executable(lab2 main.cpp)

target_link_libraries(${PROJECT_NAME} ${OpenCV_LIBS})