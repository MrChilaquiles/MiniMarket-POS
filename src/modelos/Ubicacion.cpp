#include "Ubicacion.h"
#include <iostream>
#include <iomanip>

// Crea una ubicacion vacia.
Ubicacion::Ubicacion() {
    vertice = 0;
    pasillo = "";
    existencia = 0;
}

// Crea una ubicacion en un vertice del almacen con su etiqueta y existencia.
Ubicacion::Ubicacion(int vertice, string pasillo, int existencia) {
    this->vertice = vertice;
    this->pasillo = pasillo;
    this->existencia = existencia;
}

// Regresa el vertice del mapa del almacen.
int Ubicacion::getVertice() {
    return vertice;
}

// Regresa la etiqueta legible (pasillo-rack-nivel).
string Ubicacion::getPasillo() {
    return pasillo;
}

// Regresa las piezas que hay en esta ubicacion.
int Ubicacion::getExistencia() {
    return existencia;
}

// Cambia las piezas que hay en esta ubicacion.
void Ubicacion::setExistencia(int existencia) {
    this->existencia = existencia;
}

// Resta piezas si alcanzan; regresa false si no hay suficientes.
bool Ubicacion::descontar(int cantidad) {
    if (cantidad > existencia) {
        return false;
    }
    existencia -= cantidad;
    return true;
}

// Muestra la ubicacion en una linea.
void Ubicacion::mostrar() {
    cout << "      Vertice " << setw(2) << vertice << "  " << left << setw(14) << pasillo
         << right << setw(5) << existencia << " pzas\n";
}
