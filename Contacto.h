//
// Created by Pei on 04/12/2026.
//

#ifndef ACTIVIDADCOLABORATIVA4PEL_CONTACTO_H
#define ACTIVIDADCOLABORATIVA4PEL_CONTACTO_H
#include <string>


class Contacto {

private:
    int id;
    std::string nombre;
    int edad;
    std::string ciudad;
    std::string correo;

public:
    Contacto();
    Contacto(int id, std:: string nombre, int edad, std::string ciudad, std::string correo);
    bool coincideId(int id);
    void modificar(std::string nombre, int edad, std::string ciudad, std::string correo);
    void mostrar();
    bool operator==(const Contacto& otro);
};


#endif //ACTIVIDADCOLABORATIVA4PEL_CONTACTO_H
