#include "PilaAcciones.h"
#include <cstddef>

// Crea un nodo de la pila con una accion.
NodoAccion::NodoAccion(Accion dato) {
    this->dato = dato;
    sig = NULL;
}

// Regresa la accion guardada en el nodo.
Accion NodoAccion::getDato() {
    return dato;
}

// Crea una pila vacia.
PilaAcciones::PilaAcciones() {
    tope = NULL;
}

// Libera todos los nodos de la pila.
PilaAcciones::~PilaAcciones() {
    vaciar();
}

// Indica si la pila no tiene elementos.
bool PilaAcciones::vacia() {
    return tope == NULL;
}

// Mete una accion en el tope de la pila.
void PilaAcciones::push(Accion a) {
    NodoAccion *nuevo = new NodoAccion(a);
    nuevo->sig = tope;
    tope = nuevo;
}

// Saca la accion del tope y la regresa en salida; false si esta vacia.
bool PilaAcciones::pop(Accion &salida) {
    if (vacia()) {
        return false;
    }
    NodoAccion *aux = tope;
    salida = aux->getDato();
    tope = tope->sig;
    delete(aux);
    return true;
}

// Consulta la accion del tope sin sacarla.
bool PilaAcciones::verTope(Accion &salida) {
    if (vacia()) {
        return false;
    }
    salida = tope->getDato();
    return true;
}

// Saca y libera todas las acciones.
void PilaAcciones::vaciar() {
    while (tope != NULL) {
        NodoAccion *aux = tope;
        tope = tope->sig;
        delete(aux);
    }
}
