//
// Created by Pei on 04/12/2026.
//

#include "ListaEnlazada.h"
#include <cassert>

template <typename T>
ListaEnlazada<T>::ListaEnlazada() : primero(nullptr), cantidad(0) {}

template <typename T>
ListaEnlazada<T>::~ListaEnlazada() {
    Nodo<T>* actual = primero;
    while (actual != nullptr) {
        Nodo<T>* siguiente = actual->siguiente;
        delete actual;
        actual = siguiente;
    }
    primero = nullptr;
    cantidad = 0;
}

template <typename T>
bool ListaEnlazada<T>::vacia() const {
    return cantidad == 0;
}

template <typename T>
int ListaEnlazada<T>::tamano() const {
    return cantidad;
}

template <typename T>
Nodo<T>* ListaEnlazada<T>::nodoEn(int posicion) const {
    Nodo<T>* aux = primero;
    for (int i = 0; i < posicion; i++) {
        aux = aux->siguiente;
    }
    return aux;
}

template <typename T>
void ListaEnlazada<T>::insertarCabeza(const T& elemento) {
    primero = new Nodo<T>(elemento, primero);
    cantidad++;
}

template <typename T>
void ListaEnlazada<T>::insertarFinal(const T& elemento) {
    Nodo<T>* nuevo = new Nodo<T>(elemento, nullptr);
    if (primero == nullptr) {
        primero = nuevo;
    } else {
        nodoEn(cantidad - 1)->siguiente = nuevo;
    }
    cantidad++;
}

template <typename T>
bool ListaEnlazada<T>::insertar(int posicion, const T& elemento) {
    if (posicion < 0 || posicion > cantidad) {
        return false;
    }
    if (posicion == 0) {
        insertarCabeza(elemento);
    } else {
        Nodo<T>* anterior = nodoEn(posicion - 1);
        anterior->siguiente = new Nodo<T>(elemento, anterior->siguiente);
        cantidad++;
    }
    return true;
}

template <typename T>
bool ListaEnlazada<T>::eliminarCabeza() {
    if (primero == nullptr) {
        return false;
    }
    Nodo<T>* aux = primero;
    primero = primero->siguiente;
    delete aux;
    cantidad--;
    return true;
}

template <typename T>
bool ListaEnlazada<T>::eliminar(int posicion) {
    if (posicion < 0 || posicion >= cantidad) {
        return false;
    }
    if (posicion == 0) {
        return eliminarCabeza();
    }
    Nodo<T>* anterior = nodoEn(posicion - 1);
    Nodo<T>* aBorrar = anterior->siguiente;
    anterior->siguiente = aBorrar->siguiente;
    delete aBorrar;
    cantidad--;
    return true;
}

template <typename T>
int ListaEnlazada<T>::buscar(const T& elemento) const {
    Nodo<T>* aux = primero;
    int posicion = 0;
    while (aux != nullptr) {
        if (aux->elemento == elemento) {
            return posicion;
        }
        aux = aux->siguiente;
        posicion++;
    }
    return -1;
}

template <typename T>
T& ListaEnlazada<T>::obtener(int posicion) {
    assert(posicion >= 0 && posicion < cantidad);
    return nodoEn(posicion)->elemento;
}

