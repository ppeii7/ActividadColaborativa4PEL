//
// Created by Pei on 04/12/2026.
//

#include "Perfil.h"

#include <iostream>

Perfil::Perfil(std::string usuario, std::string nombre, int edad, std::string ciudad) {
    this->usuario = usuario;
    this->nombre = nombre;
    this->edad = edad;
    this->ciudad = ciudad;
}

bool Perfil::coincideUsuario(std::string usuario) {
    return this->usuario == usuario;
}

void Perfil::mostrarPerfil() {
    std::cout << "Usuario: " << this->usuario << std::endl;
    std::cout << "\t Nombre: " << this->nombre << std::endl;
    std::cout << "\t Edad: " << this->edad << std::endl;
    std::cout << "\t Ciudad: " << this->ciudad << std::endl;
}

void Perfil::mostrarContactos() {
    int cantidad = this->cantidadContactos();
    for (int i = 0; i < cantidad; i++) {
        std::cout << i << ": ";
        this->contactos.obtener(i).mostrar();
    }
}

bool Perfil::agregarContacto(Contacto contacto) {
    bool retorno = false;
    if (this->contactos.buscar(contacto) == -1) {
        retorno = true;
        this->contactos.insertarCabeza(contacto);
    }
    return retorno;
}

bool Perfil::modificarContacto(int id, std::string nombre, int edad, std::string ciudad, std::string correo) {
    bool encontrado = false;
    int cantidad = this->cantidadContactos();
    int contador = 0;
    while (!encontrado and contador < cantidad) {
        if (this->contactos.obtener(contador).coincideId(id)) {
            encontrado = true;
            this->contactos.obtener(contador).modificar(nombre, edad, ciudad, correo);
        } else {
            contador++;
        }
    }
    return encontrado;
}

bool Perfil::eliminarContacto(int id) {
    bool eliminado = false;
    int cantidad = this->cantidadContactos();
    int contador = 0;
    while (!eliminado and contador < cantidad) {
        if (this->contactos.obtener(contador).coincideId(id)) {
            eliminado = true;
            this->contactos.eliminar(contador);
        }else {
            contador++;
        }
    }
    return eliminado;
}

bool Perfil::buscarContacto(int id) {
    bool encontrado = false;
    int cantidad = this->cantidadContactos();
    int contador = 0;
    while (!encontrado and contador < cantidad) {
        if (this->contactos.obtener(contador).coincideId(id)) {
            this->contactos.obtener(contador).mostrar();
            encontrado = true;
        }else {
            contador++;
        }
    }
    return encontrado;
}

int Perfil::cantidadContactos() {
    return this->contactos.tamano();
}

int Perfil::copiarContactosA(Perfil &destino) {
    int cantidad = this->cantidadContactos();
    int copiados = 0;
    for (int i = 0; i < cantidad; i++) {
        if (destino.agregarContacto(this->contactos.obtener(i))) {
            copiados++;
        }
    }
    return copiados;
}