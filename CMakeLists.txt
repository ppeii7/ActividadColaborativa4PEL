cmake_minimum_required(VERSION 3.16)
project(SistemaContactos)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SistemaContactos
        main.cpp
        SistemaContactos.cpp
        SistemaContactos.h
        Perfil.cpp
        Perfil.h
        Contacto.cpp
        Contacto.h
        ListaEnlazada.h
)
