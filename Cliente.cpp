#include <iostream>
#include <iomanip>
#include "Cliente.h"
using namespace std;

Cliente::Cliente() : folio(0), nombre(""), telefono(""), descuento(0) {}

Cliente::Cliente(int folio, const string& nombre, const string& telefono, float descuento)
    : folio(folio), nombre(nombre), telefono(telefono), descuento(descuento) {}

int Cliente::getFolio() const { return folio; }
string Cliente::getNombre() const { return nombre; }
string Cliente::getTelefono() const { return telefono; }
float Cliente::getDescuento() const { return descuento; }
void Cliente::setNombre(const string& n) { nombre = n; }
void Cliente::setTelefono(const string& t) { telefono = t; }
void Cliente::setDescuento(float d) { descuento = d; }

void Cliente::mostrar() const {
    cout << "  " << left << setw(7) << folio << setw(24) << nombre << setw(13) << telefono
         << right << fixed << setprecision(1) << setw(5) << descuento << "%\n";
}

string Cliente::aLinea() const {
    return to_string(folio) + "|" + nombre + "|" + telefono + "|" + to_string(descuento);
}
