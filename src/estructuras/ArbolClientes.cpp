#include "ArbolClientes.h"
#include <iostream>
#include <cstddef>

// Crea un nodo hoja con un cliente.
NodoArbol::NodoArbol(Cliente dato) {
    this->dato = dato;
    izq = NULL;
    der = NULL;
}

// Regresa por referencia el cliente para poder modificarlo.
Cliente& NodoArbol::getDato() {
    return dato;
}

// Crea un arbol vacio.
ArbolClientes::ArbolClientes() {
    raiz = NULL;
    total = 0;
}

// Libera todos los nodos.
ArbolClientes::~ArbolClientes() {
    liberar(raiz);
    raiz = NULL;
}

// Indica si no hay clientes.
bool ArbolClientes::vacio() {
    return raiz == NULL;
}

// Inserta recursivamente comparando folios; false si el folio ya existe.
bool ArbolClientes::insertar(NodoArbol *&nodo, Cliente c) {
    if (nodo == NULL) {
        nodo = new NodoArbol(c);
        return true;
    }
    if (c.getFolio() == nodo->getDato().getFolio()) {
        return false;
    }
    if (c.getFolio() < nodo->getDato().getFolio()) {
        return insertar(nodo->izq, c);
    }
    return insertar(nodo->der, c);
}

// Busca recursivamente el nodo con ese folio.
NodoArbol* ArbolClientes::buscar(NodoArbol *nodo, int folio) {
    if (nodo == NULL || nodo->getDato().getFolio() == folio) {
        return nodo;
    }
    if (folio < nodo->getDato().getFolio()) {
        return buscar(nodo->izq, folio);
    }
    return buscar(nodo->der, folio);
}

// Elimina recursivamente: hoja, un hijo o dos hijos (sucesor inorden).
bool ArbolClientes::eliminar(NodoArbol *&nodo, int folio) {
    if (nodo == NULL) {
        return false;
    }
    if (folio < nodo->getDato().getFolio()) {
        return eliminar(nodo->izq, folio);
    }
    if (folio > nodo->getDato().getFolio()) {
        return eliminar(nodo->der, folio);
    }
    if (nodo->izq != NULL && nodo->der != NULL) {
        NodoArbol *sucesor = minimo(nodo->der);
        nodo->getDato() = sucesor->getDato();
        return eliminar(nodo->der, sucesor->getDato().getFolio());
    }
    NodoArbol *borrar = nodo;
    nodo = (nodo->izq != NULL) ? nodo->izq : nodo->der;
    delete(borrar);
    return true;
}

// Regresa el nodo con el folio menor de un subarbol.
NodoArbol* ArbolClientes::minimo(NodoArbol *nodo) {
    while (nodo->izq != NULL) {
        nodo = nodo->izq;
    }
    return nodo;
}

// Recorre izquierda-raiz-derecha mostrando los clientes ordenados.
void ArbolClientes::inorden(NodoArbol *nodo) {
    if (nodo == NULL) {
        return;
    }
    inorden(nodo->izq);
    nodo->getDato().mostrar();
    inorden(nodo->der);
}

// Recorre raiz-izquierda-derecha escribiendo cada cliente en el archivo.
void ArbolClientes::preordenGuardar(NodoArbol *nodo, ofstream &archivo) {
    if (nodo == NULL) {
        return;
    }
    Cliente &c = nodo->getDato();
    archivo << c.getFolio() << "|" << c.getNombre() << "|" << c.getTelefono() << "|"
            << c.getDescuento() << "\n";
    preordenGuardar(nodo->izq, archivo);
    preordenGuardar(nodo->der, archivo);
}

// Libera el arbol en postorden.
void ArbolClientes::liberar(NodoArbol *nodo) {
    if (nodo == NULL) {
        return;
    }
    liberar(nodo->izq);
    liberar(nodo->der);
    delete(nodo);
}

// Regresa la altura de un subarbol.
int ArbolClientes::altura(NodoArbol *nodo) {
    if (nodo == NULL) {
        return 0;
    }
    int izquierda = altura(nodo->izq);
    int derecha = altura(nodo->der);
    return 1 + (izquierda > derecha ? izquierda : derecha);
}

// Dibuja el arbol de lado con sangria segun el nivel.
void ArbolClientes::dibujar(NodoArbol *nodo, int nivel) {
    if (nodo == NULL) {
        return;
    }
    dibujar(nodo->der, nivel + 1);
    for (int i = 0; i < nivel; i++) {
        cout << "        ";
    }
    cout << nodo->getDato().getFolio() << "\n";
    dibujar(nodo->izq, nivel + 1);
}

// Inserta un cliente; false si el folio ya existe.
bool ArbolClientes::insertar(Cliente c) {
    if (insertar(raiz, c)) {
        total++;
        return true;
    }
    return false;
}

// Busca un cliente por folio y regresa su apuntador (NULL si no existe).
Cliente* ArbolClientes::buscar(int folio) {
    NodoArbol *nodo = buscar(raiz, folio);
    return (nodo == NULL) ? NULL : &nodo->getDato();
}

// Elimina un cliente por folio.
bool ArbolClientes::eliminar(int folio) {
    if (eliminar(raiz, folio)) {
        total--;
        return true;
    }
    return false;
}

// Muestra los clientes ordenados por folio (inorden).
void ArbolClientes::listarOrdenado() {
    if (vacio()) {
        cout << "\t!!! NO HAY CLIENTES CON MEMBRESIA !!!\n";
        return;
    }
    inorden(raiz);
}

// Escribe los clientes en preorden con formato folio|nombre|telefono|descuento.
void ArbolClientes::guardar(ofstream &archivo) {
    preordenGuardar(raiz, archivo);
}

// Regresa cuantos clientes hay.
int ArbolClientes::getTotal() {
    return total;
}

// Regresa la altura del arbol.
int ArbolClientes::getAltura() {
    return altura(raiz);
}

// Dibuja la forma del arbol en consola.
void ArbolClientes::dibujar() {
    if (vacio()) {
        cout << "\t(arbol vacio)\n";
        return;
    }
    dibujar(raiz, 0);
}
