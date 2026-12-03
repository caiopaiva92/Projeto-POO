cmake_minimum_required(VERSION 3.16)

project(ProjetoPOO VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Biblioteca com as classes: todos os .cpp de src/, exceto o main.cpp
file(GLOB FONTES_LIB CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM FONTES_LIB ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_library(poo ${FONTES_LIB})
target_include_directories(poo PUBLIC ${CMAKE_SOURCE_DIR}/include)

# Portao de avisos da Unidade I
if(MSVC)
    set(PORTAO /W4 /WX)
else()
    set(PORTAO
        -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
        -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
        -Wformat=2 -Werror)
endif()
target_compile_options(poo PRIVATE ${PORTAO})

# Executavel: so o main.cpp, ligado a biblioteca.
# O portao vale aqui tambem, porque os templates sao compilados onde sao usados.
add_executable(app ${CMAKE_SOURCE_DIR}/src/main.cpp)
target_link_libraries(app PRIVATE poo)
target_compile_options(app PRIVATE ${PORTAO})
