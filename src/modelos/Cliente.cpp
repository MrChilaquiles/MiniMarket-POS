#include "Cliente.h"
#include <iostream>
#include <iomanip>

// Crea un cliente vacio.
Cliente::Cliente() {
    folio = 0;
    nombre = "";
    telefono = "";
    descuento = 0;
}

// Crea un cliente con membresia con todos sus datos.
Cliente::Cliente(int folio, string nombre, string telefono, float descuento) {
    this->folio = folio;
    this->nombre = nombre;
    this->telefono = telefono;
    this->descuento = descuento;
}

// Regresa el folio de membresia.
int Cliente::getFolio() {
    return folio;
}

// Regresa el nombre del cliente.
string Cliente::getNombre() {
    return nombre;
}

// Regresa el telefono del cliente.
string Cliente::getTelefono() {
    return telefono;
}

// Regresa el porcentaje de descuento de la membresia.
float Cliente::getDescuento() {
    return descuento;
}

// Cambia el nombre del cliente.
void Cliente::setNombre(string nombre) {
    this->nombre = nombre;
}

// Cambia el telefono del cliente.
void Cliente::setTelefono(string telefono) {
    this->telefono = telefono;
}

// Cambia el porcentaje de descuento de la membresia.
void Cliente::setDescuento(float descuento) {
    this->descuento = descuento;
}

// Muestra los datos del cliente en una linea.
void Cliente::mostrar() {
    cout << "  " << setw(6) << folio << "  " << left << setw(25) << nombre
         << setw(14) << telefono << right << setw(6) << fixed << setprecision(1)
         << descuento << "%\n";
}
