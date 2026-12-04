//
// Created by Pei on 04/12/2026.
//

#ifndef ACTIVIDADCOLABORATIVA4PEL_PERFIL_H
#define ACTIVIDADCOLABORATIVA4PEL_PERFIL_H
#include <string>

#include "ListaEnlazada.h"
#include "Contacto.h"


class Perfil {
private:
    std::string usuario;
    std::string nombre;
    int edad;
    std::string ciudad;
    ListaEnlazada<Contacto> contactos;
public:
    Perfil(std::string usuario, std::string nombre, int edad, std::string ciudad);
    bool coincideUsuario(std::string usuario);
    void mostrarPerfil();
    void mostrarContactos();
    bool agregarContacto(Contacto contacto);
    bool modificarContacto(int id, std::string nombre, int edad, std::string ciudad, std::string correo);
    bool eliminarContacto(int id);
    bool buscarContacto(int id);
    int cantidadContactos();
    int copiarContactosA(Perfil& destino);
};


#endif //ACTIVIDADCOLABORATIVA4PEL_PERFIL_H
