#include "CarruselPromos.h"
#include <iostream>
#include <cstddef>

// Crea un nodo con una promocion.
NodoPromo::NodoPromo(Promocion dato) {
    this->dato = dato;
    sig = NULL;
    ant = NULL;
}

// Regresa la promocion guardada en el nodo.
Promocion NodoPromo::getDato() {
    return dato;
}

// Crea un carrusel vacio.
CarruselPromos::CarruselPromos() {
    actual = NULL;
}

// Corta el ciclo y libera todos los nodos.
CarruselPromos::~CarruselPromos() {
    if (vacia()) {
        return;
    }
    actual->ant->sig = NULL;
    while (actual != NULL) {
        NodoPromo *aux = actual;
        actual = actual->sig;
        delete(aux);
    }
}

// Indica si no hay promociones.
bool CarruselPromos::vacia() {
    return actual == NULL;
}

// Inserta la promocion detras de la actual; si el producto ya tenia promo la rechaza.
bool CarruselPromos::insertar(Promocion p) {
    if (porcentajePara(p.getCodigoProducto()) > 0) {
        return false;
    }
    NodoPromo *nuevo = new NodoPromo(p);
    if (vacia()) {
        nuevo->sig = nuevo;
        nuevo->ant = nuevo;
        actual = nuevo;
        return true;
    }
    NodoPromo *ultimo = actual->ant;
    nuevo->sig = actual;
    nuevo->ant = ultimo;
    ultimo->sig = nuevo;
    actual->ant = nuevo;
    return true;
}

// Elimina la promocion de un producto cuidando el caso de un solo nodo.
bool CarruselPromos::eliminar(int codigoProducto) {
    if (vacia()) {
        return false;
    }
    NodoPromo *aux = actual;
    do {
        if (aux->getDato().getCodigoProducto() == codigoProducto) {
            if (aux->sig == aux) {
                actual = NULL;
            } else {
                aux->ant->sig = aux->sig;
                aux->sig->ant = aux->ant;
                if (aux == actual) {
                    actual = aux->sig;
                }
            }
            delete(aux);
            return true;
        }
        aux = aux->sig;
    } while (aux != actual);
    return false;
}

// Gira el carrusel a la siguiente promocion.
void CarruselPromos::siguiente() {
    if (!vacia()) {
        actual = actual->sig;
    }
}

// Gira el carrusel a la promocion anterior.
void CarruselPromos::anterior() {
    if (!vacia()) {
        actual = actual->ant;
    }
}

// Regresa la promocion que se esta mostrando.
bool CarruselPromos::getActual(Promocion &salida) {
    if (vacia()) {
        return false;
    }
    salida = actual->getDato();
    return true;
}

// Da una vuelta y regresa el porcentaje de promo del producto (0 si no tiene).
float CarruselPromos::porcentajePara(int codigoProducto) {
    if (vacia()) {
        return 0;
    }
    NodoPromo *aux = actual;
    do {
        if (aux->getDato().getCodigoProducto() == codigoProducto) {
            return aux->getDato().getPorcentaje();
        }
        aux = aux->sig;
    } while (aux != actual);
    return 0;
}

// Copia las promociones empezando por la actual y regresa cuantas hay.
int CarruselPromos::obtenerTodas(Promocion arreglo[], int maximo) {
    int n = 0;
    if (vacia()) {
        return 0;
    }
    NodoPromo *aux = actual;
    do {
        if (n < maximo) {
            arreglo[n++] = aux->getDato();
        }
        aux = aux->sig;
    } while (aux != actual);
    return n;
}

// Muestra todas las promociones marcando la actual.
void CarruselPromos::mostrarTodas() {
    if (vacia()) {
        std::cout << "\t!!! NO HAY PROMOCIONES !!!\n";
        return;
    }
    NodoPromo *aux = actual;
    do {
        std::cout << (aux == actual ? " ->" : "   ");
        aux->getDato().mostrar();
        aux = aux->sig;
    } while (aux != actual);
}
