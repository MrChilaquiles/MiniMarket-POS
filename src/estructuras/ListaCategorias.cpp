#include "ListaCategorias.h"
#include <iostream>
#include <cstddef>

// Crea un nodo con una categoria.
NodoCategoria::NodoCategoria(Categoria dato) {
    this->dato = dato;
    sig = NULL;
    ant = NULL;
}

// Regresa la categoria guardada en el nodo.
Categoria NodoCategoria::getDato() {
    return dato;
}

// Crea una lista vacia con encabezado (primero, final y total).
ListaCategorias::ListaCategorias() {
    primero = NULL;
    final = NULL;
    cursor = NULL;
    total = 0;
}

// Libera todos los nodos.
ListaCategorias::~ListaCategorias() {
    while (primero != NULL) {
        NodoCategoria *aux = primero;
        primero = primero->sig;
        delete(aux);
    }
    final = NULL;
    cursor = NULL;
}

// Indica si no hay categorias.
bool ListaCategorias::vacia() {
    return primero == NULL;
}

// Inserta al final; rechaza id repetido.
bool ListaCategorias::insertar(Categoria c) {
    Categoria tmp;
    if (buscar(c.getId(), tmp)) {
        return false;
    }
    NodoCategoria *nuevo = new NodoCategoria(c);
    if (vacia()) {
        primero = nuevo;
        cursor = nuevo;
    } else {
        final->sig = nuevo;
        nuevo->ant = final;
    }
    final = nuevo;
    total++;
    return true;
}

// Elimina por id y mueve el cursor si apuntaba al nodo eliminado.
bool ListaCategorias::eliminar(int id) {
    NodoCategoria *aux = primero;
    while (aux != NULL && aux->getDato().getId() != id) {
        aux = aux->sig;
    }
    if (aux == NULL) {
        return false;
    }
    if (aux->ant == NULL) {
        primero = aux->sig;
    } else {
        aux->ant->sig = aux->sig;
    }
    if (aux->sig == NULL) {
        final = aux->ant;
    } else {
        aux->sig->ant = aux->ant;
    }
    if (cursor == aux) {
        cursor = (aux->sig != NULL) ? aux->sig : aux->ant;
    }
    delete(aux);
    total--;
    return true;
}

// Busca una categoria por id y la regresa en salida.
bool ListaCategorias::buscar(int id, Categoria &salida) {
    for (NodoCategoria *aux = primero; aux != NULL; aux = aux->sig) {
        if (aux->getDato().getId() == id) {
            salida = aux->getDato();
            return true;
        }
    }
    return false;
}

// Regresa el nombre de una categoria o "Sin categoria".
string ListaCategorias::nombreDe(int id) {
    Categoria c;
    if (buscar(id, c)) {
        return c.getNombre();
    }
    return "Sin categoria";
}

// Mueve el cursor a la siguiente categoria; false si ya esta en la ultima.
bool ListaCategorias::siguiente() {
    if (cursor == NULL || cursor->sig == NULL) {
        return false;
    }
    cursor = cursor->sig;
    return true;
}

// Mueve el cursor a la categoria anterior; false si ya esta en la primera.
bool ListaCategorias::anterior() {
    if (cursor == NULL || cursor->ant == NULL) {
        return false;
    }
    cursor = cursor->ant;
    return true;
}

// Regresa la categoria donde esta el cursor.
bool ListaCategorias::getActual(Categoria &salida) {
    if (cursor == NULL) {
        return false;
    }
    salida = cursor->getDato();
    return true;
}

// Coloca el cursor en la primera categoria.
void ListaCategorias::irAlPrimero() {
    cursor = primero;
}

// Regresa cuantas categorias hay (dato del encabezado).
int ListaCategorias::getTotal() {
    return total;
}

// Regresa el mayor id + 1.
int ListaCategorias::siguienteId() {
    int mayor = 0;
    for (NodoCategoria *aux = primero; aux != NULL; aux = aux->sig) {
        if (aux->getDato().getId() > mayor) {
            mayor = aux->getDato().getId();
        }
    }
    return mayor + 1;
}

// Muestra todas las categorias.
void ListaCategorias::mostrar() {
    if (vacia()) {
        std::cout << "\t!!! NO HAY CATEGORIAS !!!\n";
        return;
    }
    for (NodoCategoria *aux = primero; aux != NULL; aux = aux->sig) {
        std::cout << "  " << (aux == cursor ? "-> " : "   ") << aux->getDato().getId()
                  << "  " << aux->getDato().getNombre() << "\n";
    }
}

// Regresa el primer nodo para recorrer la lista desde afuera.
NodoCategoria* ListaCategorias::getPrimero() {
    return primero;
}
