#include "ListaProveedores.h"
#include <iostream>
#include <cstddef>

// Crea un nodo con un proveedor.
NodoProveedor::NodoProveedor(Proveedor dato) {
    this->dato = dato;
    sig = NULL;
}

// Regresa el proveedor guardado en el nodo.
Proveedor NodoProveedor::getDato() {
    return dato;
}

// Crea una lista vacia con encabezado (primero, final y total).
ListaProveedores::ListaProveedores() {
    primero = NULL;
    final = NULL;
    total = 0;
}

// Libera todos los nodos.
ListaProveedores::~ListaProveedores() {
    while (primero != NULL) {
        NodoProveedor *aux = primero;
        primero = primero->sig;
        delete(aux);
    }
    final = NULL;
    total = 0;
}

// Indica si no hay proveedores.
bool ListaProveedores::vacia() {
    return primero == NULL;
}

// Inserta al final usando el apuntador final; rechaza id repetido.
bool ListaProveedores::alta(Proveedor p) {
    Proveedor tmp;
    if (buscar(p.getId(), tmp)) {
        return false;
    }
    NodoProveedor *nuevo = new NodoProveedor(p);
    if (vacia()) {
        primero = nuevo;
    } else {
        final->sig = nuevo;
    }
    final = nuevo;
    total++;
    return true;
}

// Elimina por id (casos primero, en medio y final) y actualiza el total.
bool ListaProveedores::baja(int id) {
    NodoProveedor *anterior = NULL;
    NodoProveedor *aux = primero;
    while (aux != NULL && aux->getDato().getId() != id) {
        anterior = aux;
        aux = aux->sig;
    }
    if (aux == NULL) {
        return false;
    }
    if (anterior == NULL) {
        primero = aux->sig;
    } else {
        anterior->sig = aux->sig;
    }
    if (aux == final) {
        final = anterior;
    }
    delete(aux);
    total--;
    return true;
}

// Busca un proveedor por id y lo regresa en salida.
bool ListaProveedores::buscar(int id, Proveedor &salida) {
    for (NodoProveedor *aux = primero; aux != NULL; aux = aux->sig) {
        if (aux->getDato().getId() == id) {
            salida = aux->getDato();
            return true;
        }
    }
    return false;
}

// Regresa cuantos proveedores hay (dato del encabezado).
int ListaProveedores::getTotal() {
    return total;
}

// Regresa el mayor id + 1 para dar de alta uno nuevo.
int ListaProveedores::siguienteId() {
    int mayor = 0;
    for (NodoProveedor *aux = primero; aux != NULL; aux = aux->sig) {
        if (aux->getDato().getId() > mayor) {
            mayor = aux->getDato().getId();
        }
    }
    return mayor + 1;
}

// Muestra todos los proveedores.
void ListaProveedores::mostrar() {
    if (vacia()) {
        std::cout << "\t!!! NO HAY PROVEEDORES !!!\n";
        return;
    }
    for (NodoProveedor *aux = primero; aux != NULL; aux = aux->sig) {
        aux->getDato().mostrar();
    }
    std::cout << "  Total: " << total << "\n";
}

// Regresa el primer nodo para recorrer la lista desde afuera.
NodoProveedor* ListaProveedores::getPrimero() {
    return primero;
}
