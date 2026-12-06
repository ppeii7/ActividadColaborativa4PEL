//
// Created by DiegoEC on 05/12/2026.
//

#ifndef ACTIVIDADCOLABORATIVA4PEL_SISTEMACONTACTOS_H
#define ACTIVIDADCOLABORATIVA4PEL_SISTEMACONTACTOS_H

#include <string>

#include "ListaEnlazada.h"
#include "Perfil.h"
#include "Contacto.h"

class SistemaContactos {
private:
    ListaEnlazada<Perfil*> perfiles;
    Perfil* perfilActivo;

    Perfil* buscarPerfil(std::string usuario);
    void cargarDatosIniciales();
public:
    SistemaContactos();
    ~SistemaContactos();

    bool  iniciarSesion(std::string usuario);
    void cerrarSesion();
    bool haySesionActiva ();
    void mostrarPerfiles ();

    void verMiPerfil();
    void verMisContactos();

    bool agregarContacto(int id, std::string nombre,int edad, std::string ciudad, std::string correo);
    bool modificarContacto(int id, std::string nombre,int edad, std::string ciudad,std::string correo);
    bool eliminarContacto(int id);
    bool buscarContacto(int id);

    int exportarContactosA(std::string usuarioDestino);
    int importarContactosDe(std::string usuarioOrigen);
};

#endif //ACTIVIDADCOLABORATIVA4PEL_SISTEMACONTACTOS_H