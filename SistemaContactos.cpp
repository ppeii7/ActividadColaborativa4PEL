//
// Created by DiegoEC on 05/12/2026.
//

#include "SistemaContactos.h"

#include <iostream>
#include "Contacto.h"
#include <string>



std::string leerTexto(const std::string& mensaje) {
    std::string texto;
    std::cout << mensaje;
    std::getline(std::cin, texto);
    return texto;
}

// Si no se escribe nada o no es un numero, devuelve porDefecto
int leerEntero(const std::string& mensaje, int porDefecto) {
    int resultado = porDefecto;
    std::string texto = leerTexto(mensaje);
    if (!texto.empty()) {
        try {
            resultado = std::stoi(texto);
        } catch (...) {
            resultado = porDefecto;
        }
    }
    return resultado;
}


// ---------- Constructor y destructor ----------
SistemaContactos::SistemaContactos() {
    this->perfilActivo = nullptr;
    this->cargarDatos();
}

SistemaContactos::~SistemaContactos() {
    // La lista guarda punteros: se libera cada Perfil antes de que
    // el destructor de ListaEnlazada libere los nodos.
    int cantidad = this->perfiles.tamano();
    for (int i = 0; i < cantidad; i++) {
        delete this->perfiles.obtener(i);
    }
    this->perfilActivo = nullptr;
}

// ---------- Carga inicial: 3 perfiles, 5 contactos cada uno, sin repetir ----------
void SistemaContactos::cargarDatos() {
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

// ---------- Busqueda interna ----------
Perfil* SistemaContactos::buscarPerfil(const std::string& usuario) {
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

// ---------- Sesion ----------
bool SistemaContactos::iniciarSesion(const std::string& usuario) {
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

// ---------- Visualizacion ----------
void SistemaContactos::mostrarPerfiles() {
    int cantidad = this->perfiles.tamano();
    for (int i = 0; i < cantidad; i++) {
        this->perfiles.obtener(i)->mostrarPerfil();
    }
}

void SistemaContactos::mostrarMiPerfil() {
    if (this->perfilActivo != nullptr) {
        this->perfilActivo->mostrarPerfil();
    } else {
        std::cout << "No hay ninguna sesion iniciada." << std::endl;
    }
}

// ---------- Importar / exportar ----------
int SistemaContactos::importarContactos(const std::string& origen) {
    int copiados = -1;
    if (this->perfilActivo != nullptr) {
        Perfil* perfilOrigen = this->buscarPerfil(origen);
        if (perfilOrigen != nullptr and perfilOrigen != this->perfilActivo) {
            copiados = perfilOrigen->copiarContactosA(*this->perfilActivo);
        }
    }
    return copiados;
}

int SistemaContactos::exportarContactos(const std::string& destino) {
    int copiados = -1;
    if (this->perfilActivo != nullptr) {
        Perfil* perfilDestino = this->buscarPerfil(destino);
        if (perfilDestino != nullptr and perfilDestino != this->perfilActivo) {
            copiados = this->perfilActivo->copiarContactosA(*perfilDestino);
        }
    }
    return copiados;
}

// ---------- Menu ----------
void SistemaContactos::mostrarMenu() {
    std::cout << std::endl;
    if (this->perfilActivo == nullptr) {
        std::cout << "=========== SISTEMA DE CONTACTOS ===========" << std::endl;
        std::cout << " 1. Ver perfiles disponibles" << std::endl;
        std::cout << " 2. Iniciar sesion" << std::endl;
        std::cout << " 0. Salir" << std::endl;
    } else {
        std::cout << "=========== MENU PRINCIPAL ===========" << std::endl;
        std::cout << " 1. Ver mi perfil" << std::endl;
        std::cout << " 2. Ver mis contactos" << std::endl;
        std::cout << " 3. Agregar contacto" << std::endl;
        std::cout << " 4. Modificar contacto" << std::endl;
        std::cout << " 5. Eliminar contacto" << std::endl;
        std::cout << " 6. Buscar contacto" << std::endl;
        std::cout << " 7. Importar contactos desde otro perfil" << std::endl;
        std::cout << " 8. Exportar contactos a otro perfil" << std::endl;
        std::cout << " 0. Cerrar sesion" << std::endl;
    }
}

void SistemaContactos::ejecutar() {
    int opcion = -1;

    do {
        this->mostrarMenu();
        opcion = leerEntero("Opcion: ", -1);
        std::cout << std::endl;

        if (std::cin.eof()) {
            break;
        }

        if (this->perfilActivo == nullptr) {
            // ----- Menu sin sesion -----
            switch (opcion) {
            case 1:
                this->mostrarPerfiles();
                break;
            case 2: {
                std::string usuario = leerTexto("Usuario: ");
                if (this->iniciarSesion(usuario)) {
                    std::cout << "Sesion iniciada. Bienvenido/a." << std::endl;
                } else {
                    std::cout << "El usuario no existe." << std::endl;
                }
                break;
            }
            case 0:
                std::cout << "Hasta pronto." << std::endl;
                break;
            default:
                std::cout << "Opcion no valida." << std::endl;
            }
        } else {
            // ----- Menu con sesion -----
            switch (opcion) {
            case 1:
                this->mostrarMiPerfil();
                break;
            case 2:
                this->perfilActivo->mostrarContactos();
                break;
            case 3: {
                int id = leerEntero("Id del contacto: ", -1);
                std::string nombre = leerTexto("Nombre: ");
                int edad = leerEntero("Edad: ", -1);
                std::string ciudad = leerTexto("Ciudad: ");
                std::string correo = leerTexto("Correo: ");
                if (id <= 0 || nombre.empty() || edad <= 0 || edad > 120
                    || ciudad.empty() || correo.empty()) {
                    std::cout << "Datos no validos: ningun campo puede quedar vacio "
                              << "y el id y la edad deben ser positivos." << std::endl;
                } else if (this->perfilActivo->buscarContacto(id)) {
                    std::cout << "Ya existe un contacto con ese id." << std::endl;
                } else if (this->perfilActivo->agregarContacto(Contacto(id, nombre, edad, ciudad, correo))) {
                    std::cout << "Contacto agregado." << std::endl;
                } else {
                    std::cout << "No se pudo agregar: el contacto ya existe (mismo nombre y correo)." << std::endl;
                }
                break;
            }
            case 4: {
                int id = leerEntero("Id del contacto a modificar: ", -1);
                std::cout << "Los campos vacios o iguales a los actuales no se modifican." << std::endl;
                std::string nombre = leerTexto("Nuevo nombre: ");
                int edad = leerEntero("Nueva edad: ", -1);
                std::string ciudad = leerTexto("Nueva ciudad: ");
                std::string correo = leerTexto("Nuevo correo: ");
                if (this->perfilActivo->modificarContacto(id, nombre, edad, ciudad, correo)) {
                    std::cout << "Contacto modificado." << std::endl;
                } else {
                    std::cout << "No existe un contacto con ese id." << std::endl;
                }
                break;
            }
            case 5: {
                int id = leerEntero("Id del contacto a eliminar: ", -1);
                if (this->perfilActivo->eliminarContacto(id)) {
                    std::cout << "Contacto eliminado." << std::endl;
                } else {
                    std::cout << "No existe un contacto con ese id." << std::endl;
                }
                break;
            }
            case 6: {
                int id = leerEntero("Id del contacto a buscar: ", -1);
                if (this->perfilActivo->buscarContacto(id)) {
                    std::cout << "Contacto encontrado." << std::endl;
                } else {
                    std::cout << "No existe un contacto con ese id." << std::endl;
                }
                break;
            }
            case 7: {
                std::string origen = leerTexto("Usuario del que importar: ");
                int copiados = this->importarContactos(origen);
                if (copiados < 0) {
                    std::cout << "Error: el perfil no existe o es el tuyo." << std::endl;
                } else {
                    std::cout << "Contactos importados: " << copiados << std::endl;
                }
                break;
            }
            case 8: {
                std::string destino = leerTexto("Usuario al que exportar: ");
                int copiados = this->exportarContactos(destino);
                if (copiados < 0) {
                    std::cout << "Error: el perfil no existe o es el tuyo." << std::endl;
                } else {
                    std::cout << "Contactos exportados: " << copiados << std::endl;
                }
                break;
            }
            case 0:
                this->cerrarSesion();
                opcion = -1;   // vuelve al menu de inicio en lugar de salir
                std::cout << "Sesion cerrada." << std::endl;
                break;
            default:
                std::cout << "Opcion no valida." << std::endl;
            }
        }
    } while (this->perfilActivo != nullptr || opcion != 0);
}