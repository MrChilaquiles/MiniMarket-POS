#include "Carrito.h"
#include <iostream>
#include <cstddef>

// Crea un nodo con un renglon del carrito.
NodoItem::NodoItem(ItemCarrito dato) {
    this->dato = dato;
    sig = NULL;
}

// Regresa por referencia el renglon para poder cambiar su cantidad.
ItemCarrito& NodoItem::getDato() {
    return dato;
}

// Crea un carrito vacio.
Carrito::Carrito() {
    primero = NULL;
}

// Libera todos los nodos del carrito.
Carrito::~Carrito() {
    vaciar();
}

// Indica si el carrito no tiene productos.
bool Carrito::vacia() {
    return primero == NULL;
}

// Agrega un producto al final; si ya existe solo suma la cantidad.
void Carrito::agregar(ItemCarrito item) {
    NodoItem *existente = buscar(item.getCodigo());
    if (existente != NULL) {
        existente->getDato().setCantidad(existente->getDato().getCantidad() + item.getCantidad());
        return;
    }
    NodoItem *nuevo = new NodoItem(item);
    if (vacia()) {
        primero = nuevo;
        return;
    }
    NodoItem *aux = primero;
    while (aux->sig != NULL) {
        aux = aux->sig;
    }
    aux->sig = nuevo;
}

// Resta piezas de un producto y elimina el nodo si llega a cero.
bool Carrito::quitar(int codigo, int cantidad) {
    NodoItem *anterior = NULL;
    NodoItem *aux = primero;
    while (aux != NULL && aux->getDato().getCodigo() != codigo) {
        anterior = aux;
        aux = aux->sig;
    }
    if (aux == NULL || cantidad > aux->getDato().getCantidad()) {
        return false;
    }
    aux->getDato().setCantidad(aux->getDato().getCantidad() - cantidad);
    if (aux->getDato().getCantidad() == 0) {
        if (anterior == NULL) {
            primero = aux->sig;
        } else {
            anterior->sig = aux->sig;
        }
        delete(aux);
    }
    return true;
}

// Regresa el nodo del producto con ese codigo o NULL.
NodoItem* Carrito::buscar(int codigo) {
    NodoItem *aux = primero;
    while (aux != NULL) {
        if (aux->getDato().getCodigo() == codigo) {
            return aux;
        }
        aux = aux->sig;
    }
    return NULL;
}

// Regresa cuantas piezas lleva de un producto (0 si no esta).
int Carrito::cantidadDe(int codigo) {
    NodoItem *nodo = buscar(codigo);
    return (nodo == NULL) ? 0 : nodo->getDato().getCantidad();
}

// Regresa el numero de renglones del carrito.
int Carrito::contarProductos() {
    int n = 0;
    for (NodoItem *aux = primero; aux != NULL; aux = aux->sig) {
        n++;
    }
    return n;
}

// Regresa la suma de los importes de todos los renglones.
float Carrito::calcularTotal() {
    float suma = 0;
    for (NodoItem *aux = primero; aux != NULL; aux = aux->sig) {
        suma += aux->getDato().getImporte();
    }
    return suma;
}

// Regresa la suma de lo que se ahorra por descuentos.
float Carrito::calcularDescuentoTotal() {
    float suma = 0;
    for (NodoItem *aux = primero; aux != NULL; aux = aux->sig) {
        suma += aux->getDato().getAhorro();
    }
    return suma;
}

// Muestra todos los renglones.
void Carrito::mostrar() {
    if (vacia()) {
        std::cout << "\t!!! EL CARRITO ESTA VACIO !!!\n";
        return;
    }
    for (NodoItem *aux = primero; aux != NULL; aux = aux->sig) {
        aux->getDato().mostrar();
    }
}

// Elimina todos los renglones.
void Carrito::vaciar() {
    while (primero != NULL) {
        NodoItem *aux = primero;
        primero = primero->sig;
        delete(aux);
    }
}

// Mueve los nodos de otro carrito a este sin copiarlos y deja vacio el otro.
void Carrito::tomarNodosDe(Carrito &otro) {
    if (otro.primero == NULL) {
        return;
    }
    if (vacia()) {
        primero = otro.primero;
    } else {
        NodoItem *aux = primero;
        while (aux->sig != NULL) {
            aux = aux->sig;
        }
        aux->sig = otro.primero;
    }
    otro.primero = NULL;
}

// Regresa el primer nodo para recorrer la lista desde afuera.
NodoItem* Carrito::getPrimero() {
    return primero;
}
