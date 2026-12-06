//
// Created by DiegoEC on 05/12/2026.
//

#ifndef ACTIVIDADCOLABORATIVA4PEL_SISTEMACONTACTOS_H
#define ACTIVIDADCOLABORATIVA4PEL_SISTEMACONTACTOS_H


#include <string>
#include "ListaEnlazada.h"
#include "Perfil.h"

class SistemaContactos {
private:
    ListaEnlazada<Perfil*> perfiles;
    Perfil* perfilActivo;

    void mostrarMenu();
    Perfil* buscarPerfil(const std::string& usuario);

public:
    SistemaContactos();
    ~SistemaContactos();

    void ejecutar();
    void cargarDatos();
    bool iniciarSesion(const std::string& usuario);
    void cerrarSesion();
    void mostrarPerfiles();
    void mostrarMiPerfil();


    int importarContactos(const std::string& origen);
    int exportarContactos(const std::string& destino);
};

#endif //ACTIVIDADCOLABORATIVA4PEL_SISTEMACONTACTOS_H