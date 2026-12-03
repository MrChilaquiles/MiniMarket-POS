#include "RutaEntregas.h"
#include <iostream>
#include <cstddef>

// Crea un nodo con un pedido a domicilio.
NodoEntrega::NodoEntrega(Entrega dato) {
    this->dato = dato;
    sig = NULL;
}

// Regresa por referencia el pedido para poder marcarlo como surtido.
Entrega& NodoEntrega::getDato() {
    return dato;
}

// Crea una ruta vacia con encabezado (primero, final y total).
RutaEntregas::RutaEntregas() {
    primero = NULL;
    final = NULL;
    actual = NULL;
    total = 0;
}

// Corta el ciclo y libera todos los nodos.
RutaEntregas::~RutaEntregas() {
    if (vacia()) {
        return;
    }
    final->sig = NULL;
    while (primero != NULL) {
        NodoEntrega *aux = primero;
        primero = primero->sig;
        delete(aux);
    }
    final = NULL;
    actual = NULL;
    total = 0;
}

// Indica si no hay pedidos.
bool RutaEntregas::vacia() {
    return primero == NULL;
}

// Inserta el pedido al final manteniendo final->sig = primero.
void RutaEntregas::registrar(Entrega e) {
    NodoEntrega *nuevo = new NodoEntrega(e);
    if (vacia()) {
        primero = nuevo;
        actual = nuevo;
    } else {
        final->sig = nuevo;
    }
    final = nuevo;
    final->sig = primero;
    total++;
}

// Avanza a la siguiente entrega dando la vuelta al llegar al final.
void RutaEntregas::siguienteEntrega() {
    if (!vacia()) {
        actual = actual->sig;
    }
}

// Regresa la entrega en curso.
bool RutaEntregas::getActual(Entrega &salida) {
    if (vacia()) {
        return false;
    }
    salida = actual->getDato();
    return true;
}

// Busca un pedido por folio y regresa su apuntador (NULL si no existe).
Entrega* RutaEntregas::buscar(int folio) {
    if (vacia()) {
        return NULL;
    }
    NodoEntrega *aux = primero;
    do {
        if (aux->getDato().getFolio() == folio) {
            return &aux->getDato();
        }
        aux = aux->sig;
    } while (aux != primero);
    return NULL;
}

// Elimina la entrega en curso de la ruta (ya se entrego).
bool RutaEntregas::marcarEntregada() {
    if (vacia()) {
        return false;
    }
    if (primero == final) {
        delete(actual);
        primero = NULL;
        final = NULL;
        actual = NULL;
        total = 0;
        return true;
    }
    NodoEntrega *anterior = primero;
    while (anterior->sig != actual) {
        anterior = anterior->sig;
    }
    anterior->sig = actual->sig;
    if (actual == primero) {
        primero = actual->sig;
    }
    if (actual == final) {
        final = anterior;
    }
    NodoEntrega *borrar = actual;
    actual = actual->sig;
    delete(borrar);
    total--;
    return true;
}

// Regresa cuantos pedidos hay (dato del encabezado).
int RutaEntregas::getTotal() {
    return total;
}

// Regresa el mayor folio + 1.
int RutaEntregas::siguienteFolio() {
    int mayor = 0;
    if (!vacia()) {
        NodoEntrega *aux = primero;
        do {
            if (aux->getDato().getFolio() > mayor) {
                mayor = aux->getDato().getFolio();
            }
            aux = aux->sig;
        } while (aux != primero);
    }
    return mayor + 1;
}

// Muestra todos los pedidos marcando la entrega en curso.
void RutaEntregas::mostrar() {
    if (vacia()) {
        std::cout << "\t!!! NO HAY ENTREGAS REGISTRADAS !!!\n";
        return;
    }
    NodoEntrega *aux = primero;
    do {
        std::cout << (aux == actual ? "->" : "  ");
        aux->getDato().mostrar();
        aux = aux->sig;
    } while (aux != primero);
    std::cout << "  Total de pedidos: " << total << "\n";
}

// Regresa el primer nodo para recorrer la lista desde afuera.
NodoEntrega* RutaEntregas::getPrimero() {
    return primero;
}
