cmake_minimum_required(VERSION 4.4)
project(ordenes_de_produccion_con_prioridades)

set(CMAKE_CXX_STANDARD 20)

add_executable(ordenes_de_produccion main_sin_prioridades.cpp)
add_executable(ordenes_de_produccion_con_prioridades main_con_prioridades.cpp
        main_con_prioridades.cpp
)
