#include "RutaSurtido.h"
#include <iostream>
#include <iomanip>
#include <cstddef>

// Crea un nodo con una parada de la ruta.
NodoParada::NodoParada(ParadaRuta dato) {
    this->dato = dato;
    sig = NULL;
    ant = NULL;
}

// Regresa la parada guardada en el nodo.
ParadaRuta NodoParada::getDato() {
    return dato;
}

// Crea una ruta vacia con encabezado (primero, final y total).
RutaSurtido::RutaSurtido() {
    primero = NULL;
    final = NULL;
    actual = NULL;
    total = 0;
}

// Corta el ciclo y libera todos los nodos.
RutaSurtido::~RutaSurtido() {
    vaciar();
}

// Indica si la ruta no tiene paradas.
bool RutaSurtido::vacia() {
    return primero == NULL;
}

// Inserta una parada al final manteniendo los enlaces circulares en ambos sentidos.
void RutaSurtido::insertarParada(ParadaRuta p) {
    NodoParada *nuevo = new NodoParada(p);
    if (vacia()) {
        primero = nuevo;
        actual = nuevo;
    } else {
        final->sig = nuevo;
        nuevo->ant = final;
    }
    final = nuevo;
    final->sig = primero;
    primero->ant = final;
    total++;
}

// Avanza a la siguiente parada (de la ultima pasa a la primera).
void RutaSurtido::avanzar() {
    if (!vacia()) {
        actual = actual->sig;
    }
}

// Retrocede a la parada anterior (de la primera pasa a la ultima).
void RutaSurtido::retroceder() {
    if (!vacia()) {
        actual = actual->ant;
    }
}

// Coloca el recorrido en la primera parada.
void RutaSurtido::irAlPrimero() {
    actual = primero;
}

// Regresa la parada en curso.
bool RutaSurtido::getActual(ParadaRuta &salida) {
    if (vacia()) {
        return false;
    }
    salida = actual->getDato();
    return true;
}

// Indica en que numero de parada (1..total) va el recorrido.
int RutaSurtido::posicionActual() {
    if (vacia()) {
        return 0;
    }
    int pos = 1;
    for (NodoParada *aux = primero; aux != actual; aux = aux->sig) {
        pos++;
    }
    return pos;
}

// Regresa la suma de distancias de todas las paradas.
int RutaSurtido::distanciaTotal() {
    int suma = 0;
    if (vacia()) {
        return 0;
    }
    NodoParada *aux = primero;
    do {
        suma += aux->getDato().getDistanciaDesdeAnterior();
        aux = aux->sig;
    } while (aux != primero);
    return suma;
}

// Regresa cuantas paradas hay (dato del encabezado).
int RutaSurtido::getTotal() {
    return total;
}

// Muestra todas las paradas marcando la actual.
void RutaSurtido::mostrar() {
    if (vacia()) {
        std::cout << "\t!!! NO HAY RUTA DE SURTIDO CALCULADA !!!\n";
        return;
    }
    NodoParada *aux = primero;
    int i = 1;
    do {
        ParadaRuta p = aux->getDato();
        std::cout << (aux == actual ? " -> " : "    ") << std::setw(2) << i << ") Vertice "
                  << std::setw(2) << p.getVertice();
        if (p.getCodigoProducto() == -1) {
            std::cout << "  Regreso a la Entrada";
        } else {
            std::cout << "  Tomar " << p.getCantidad() << " de " << p.getCodigoProducto();
        }
        std::cout << "  (+" << p.getDistanciaDesdeAnterior() << ")\n";
        aux = aux->sig;
        i++;
    } while (aux != primero);
    std::cout << "    Distancia total: " << distanciaTotal() << "\n";
}

// Elimina todas las paradas.
void RutaSurtido::vaciar() {
    if (vacia()) {
        return;
    }
    final->sig = NULL;
    while (primero != NULL) {
        NodoParada *aux = primero;
        primero = primero->sig;
        delete(aux);
    }
    final = NULL;
    actual = NULL;
    total = 0;
}
