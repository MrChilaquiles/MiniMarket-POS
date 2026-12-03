#include "ParadaRuta.h"

// Crea una parada vacia.
ParadaRuta::ParadaRuta() {
    vertice = 0;
    codigoProducto = -1;
    cantidad = 0;
    distanciaDesdeAnterior = 0;
}

// Crea una parada: en el vertice tomar 'cantidad' piezas del producto (-1 = regreso a Entrada).
ParadaRuta::ParadaRuta(int vertice, int codigoProducto, int cantidad, int distanciaDesdeAnterior) {
    this->vertice = vertice;
    this->codigoProducto = codigoProducto;
    this->cantidad = cantidad;
    this->distanciaDesdeAnterior = distanciaDesdeAnterior;
}

// Regresa el vertice de la parada.
int ParadaRuta::getVertice() {
    return vertice;
}

// Regresa el codigo del producto a tomar (-1 si es el regreso).
int ParadaRuta::getCodigoProducto() {
    return codigoProducto;
}

// Regresa cuantas piezas se toman en la parada.
int ParadaRuta::getCantidad() {
    return cantidad;
}

// Regresa la distancia recorrida desde la parada anterior.
int ParadaRuta::getDistanciaDesdeAnterior() {
    return distanciaDesdeAnterior;
}
