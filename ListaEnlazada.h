//
// Created by Pei on 04/12/2026.
//

#ifndef LISTAENLAZADA_LISTAENLAZADA_H
#define LISTAENLAZADA_LISTAENLAZADA_H

template <typename T>
class ListaEnlazada;

// Nodo sin getters ni setters: ListaEnlazada es friend.
template <typename T>
class Nodo {
    friend class ListaEnlazada<T>;
private:
    T elemento;
    Nodo<T>* siguiente;
public:
    Nodo(const T& elemento, Nodo<T>* siguiente)
        : elemento(elemento), siguiente(siguiente) {}
};

template <typename T>
class ListaEnlazada {
private:
    Nodo<T>* primero;
    int cantidad;

    // Devuelve el nodo en 'posicion' (precondicion: 0 <= posicion < cantidad)
    Nodo<T>* nodoEn(int posicion) const;

public:
    ListaEnlazada();
    ~ListaEnlazada();

    // La lista es duena de sus nodos: no se permite copiar
    ListaEnlazada(const ListaEnlazada&) = delete;
    ListaEnlazada& operator=(const ListaEnlazada&) = delete;

    bool vacia() const;
    int tamano() const;

    void insertarCabeza(const T& elemento);
    void insertarFinal(const T& elemento);
    bool insertar(int posicion, const T& elemento);   // false si posicion fuera de [0, tamano]

    bool eliminarCabeza();                            // false si vacia
    bool eliminar(int posicion);                      // false si posicion fuera de [0, tamano-1]

    int buscar(const T& elemento) const;              // posicion o -1 (usa operator==)
    T& obtener(int posicion);                         // precondicion: 0 <= posicion < tamano()
};

#include "ListaEnlazada.cpp"

#endif //LISTAENLAZADA_LISTAENLAZADA_H
