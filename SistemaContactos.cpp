//
// Created by DiegoEC on 05/12/2026.
//

#include "SistemaContactos.h"

#include <iostream>

SistemaContactos::SistemaContactos() {
    this->perfilActivo = nullptr;
    this->cargarDatosIniciales();
}

SistemaContactos::~SistemaContactos() {
    int cantidad = this->perfiles.tamano();
    for (int i = 0; i < cantidad; i++) {
        delete this->perfiles.obtener(i);
    }
}

void SistemaContactos::cargarDatosIniciales() {
    Perfil* p1 = new Perfil("carlos99", "Carlos Ruiz", 22, "Madrid");
    Perfil* p2 = new Perfil("laura_m", "Laura Mendez", 21, "Valencia");
    Perfil* p3 = new Perfil("diego_g", "Diego Gomez", 23, "Sevilla");

    p1->agregarContacto(Contacto(1, "Ana Lopez", 21, "Madrid", "ana@correo.com"));
    p1->agregarContacto(Contacto(2, "Javier Perez", 24, "Toledo", "javier@correo.com"));
    p1->agregarContacto(Contacto(3, "Sofia Martin", 22, "Madrid", "sofia@correo.com"));
    p1->agregarContacto(Contacto(4, "Pablo Diaz", 25, "Segovia", "pablo@correo.com"));
    p1->agregarContacto(Contacto(5, "Elena Torres", 20, "Madrid", "elena@correo.com"));

    p2->agregarContacto(Contacto(6, "Lucia Fernandez", 22, "Valencia", "lucia@correo.com"));
    p2->agregarContacto(Contacto(7, "Mario Sanchez", 23, "Alicante", "mario@correo.com"));
    p2->agregarContacto(Contacto(8, "Carmen Navarro", 21, "Castellon", "carmen@correo.com"));
    p2->agregarContacto(Contacto(9, "Hugo Romero", 24, "Valencia", "hugo@correo.com"));
    p2->agregarContacto(Contacto(10, "Marta Gil", 20, "Valencia", "marta@correo.com"));

    p3->agregarContacto(Contacto(11, "Alvaro Castro", 23, "Sevilla", "alvaro@correo.com"));
    p3->agregarContacto(Contacto(12, "Paula Ortiz", 22, "Malaga", "paula@correo.com"));
    p3->agregarContacto(Contacto(13, "David Rubio", 25, "Cordoba", "david@correo.com"));
    p3->agregarContacto(Contacto(14, "Irene Morales", 21, "Sevilla", "irene@correo.com"));
    p3->agregarContacto(Contacto(15, "Sergio Ramos", 24, "Cadiz", "sergio@correo.com"));
    this->perfiles.insertarFinal(p1);
    this->perfiles.insertarFinal(p2);
    this->perfiles.insertarFinal(p3);
}

Perfil* SistemaContactos::buscarPerfil(std::string usuario) {
    Perfil* encontrado = nullptr;
    int cantidad = this->perfiles.tamano();
    int contador = 0;
    while (encontrado == nullptr and contador < cantidad) {
        if (this->perfiles.obtener(contador)->coincideUsuario(usuario)) {
            encontrado = this->perfiles.obtener(contador);
        } else {
            contador++;
        }
    }
    return encontrado;
}

bool SistemaContactos::iniciarSesion(std::string usuario) {
    bool retorno = false;
    Perfil* encontrado = this->buscarPerfil(usuario);
    if (encontrado != nullptr) {
        this->perfilActivo = encontrado;
        retorno = true;
    }
     return retorno;
}

void SistemaContactos::cerrarSesion() {
       this->perfilActivo = nullptr;
}

bool SistemaContactos::haySesionActiva() {
    return this->perfilActivo != nullptr;
}

void SistemaContactos::mostrarPerfiles() {
    int cantidad = this->perfiles.tamano();
    for (int i = 0; i < cantidad; i++) {
         std::cout << i << ": ";
         this->perfiles.obtener(i)->mostrarPerfil();
    }
}

void SistemaContactos::verMiPerfil() {
    if ( this->perfilActivo != nullptr) {
        this->perfilActivo ->mostrarPerfil();
    }
}

void SistemaContactos::verMisContactos() {
    if (this->perfilActivo   != nullptr) {
        this->perfilActivo ->mostrarContactos();
    }
}

bool SistemaContactos::agregarContacto(int id, std::string nombre, int edad, std::string ciudad, std::string correo) {
    bool retorno = false;
    if (this->perfilActivo != nullptr) {
        Contacto nuevo(id, nombre, edad, ciudad, correo);
        retorno = this-> perfilActivo->agregarContacto(nuevo);
    }
    return retorno;
}

bool SistemaContactos::modificarContacto(int id, std::string nombre, int edad, std::string ciudad, std::string correo) {
    bool retorno = false;
    if ( this->perfilActivo != nullptr) {
        retorno = this->perfilActivo->modificarContacto(id, nombre, edad, ciudad, correo);
    }
    return retorno;
}
bool SistemaContactos::eliminarContacto(int id) {
    bool retorno = false;
    if(this->perfilActivo != nullptr) {
        retorno = this->perfilActivo->eliminarContacto(id);
    }
    return retorno;
}

bool SistemaContactos::buscarContacto(int id) {
    bool retorno = false;
    if (this->perfilActivo != nullptr) {
        retorno = this->perfilActivo->buscarContacto(id);
    }
    return retorno;
}

int SistemaContactos::exportarContactosA(std::string usuarioDestino) {
    int copiados = -1;
    if (this->perfilActivo != nullptr) {
        Perfil* destino = this->buscarPerfil(usuarioDestino);
        if (destino != nullptr and destino != this->perfilActivo) {
            copiados = this->perfilActivo->copiarContactosA(*destino);
        }
    }
    return copiados;
}

int SistemaContactos::importarContactosDe(std::string usuarioOrigen) {
    int copiados = -1;
    if (this->perfilActivo != nullptr) {
        Perfil* origen = this->buscarPerfil(usuarioOrigen);
        if (origen != nullptr and origen != this->perfilActivo) {
            copiados = origen->copiarContactosA(*this->perfilActivo);
        }
    }
    return copiados;
}