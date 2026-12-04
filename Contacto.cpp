//
// Created by Pei on 04/12/2026.
//

#include "Contacto.h"

#include <iostream>
#include <ostream>


Contacto::Contacto() {
    this->id=0;
    this->nombre="";
    this->edad=0;
    this->correo="";
    this->ciudad="";

}

Contacto::Contacto(int id,std::string nombre, int edad, std::string ciudad, std::string correo) {
    this->id=id;
    this->nombre=nombre;
    this->edad=edad;
    this->ciudad=ciudad;
    this->correo=correo;
}

bool Contacto::coincideId(int id) {
    bool coincide;
    if (this->id== 0) {
        std::cout<<"Id introducido nulo"<<std::endl;
        coincide=false;
    }else if (this->id == id) {
        coincide=true;
    }else {
        coincide=false;
    }
    return coincide;
}

void Contacto::modificar(std::string nombre, int edad, std::string ciudad, std::string correo) {

    if (nombre == "") {
        std::cout << "Nombre introducido vacio" << std::endl;
    } else if (this->nombre == nombre) {
        std::cout << "Nombre a cambiar es el mismo" << std::endl;
    } else {
        this->nombre = nombre;
    }

    if (edad <= 0 || edad > 120) {
        std::cout << "Edad introducida no valida" << std::endl;
    } else if (this->edad == edad) {
        std::cout << "Edad a cambiar es la misma" << std::endl;
    } else {
        this->edad = edad;
    }

    if (ciudad == "") {
        std::cout << "Ciudad introducida vacia" << std::endl;
    } else if (this->ciudad == ciudad) {
        std::cout << "Ciudad a cambiar es la misma" << std::endl;
    } else {
        this->ciudad = ciudad;
    }


    if (correo == "") {
        std::cout << "Correo introducido vacio" << std::endl;
    } else if (this->correo == correo) {
        std::cout << "Correo a cambiar es el mismo" << std::endl;
    } else {
        this->correo = correo;
    }
}

void Contacto::mostrar(){
    const int ANCHO = 38;
    std::string linea = "+" + std::string(ANCHO + 2, '-') + "+";

    std::string filas[5];
    filas[0] = "Contacto #" + std::to_string(id);
    filas[1] = "Nombre : " + nombre;
    filas[2] = "Edad   : " + std::to_string(edad);
    filas[3] = "Ciudad : " + ciudad;
    filas[4] = "Correo : " + correo;

    std::cout << linea << std::endl;
    for (int i = 0; i < 5; i++) {
        int relleno = ANCHO - (int)filas[i].size();
        if (relleno < 0) relleno = 0;
        std::cout << "| " << filas[i] << std::string(relleno, ' ') << " |" << std::endl;
        if (i == 0) std::cout << linea << std::endl;
    }
    std::cout << linea << std::endl;
}


bool Contacto::operator==(const Contacto& otro){
    return nombre == otro.nombre && correo == otro.correo;
}