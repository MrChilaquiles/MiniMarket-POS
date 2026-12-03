#include "Cajero.h"

// Crea un cajero vacio.
Cajero::Cajero() {
    id = 0;
    nombre = "";
}

// Crea un cajero con su id y nombre.
Cajero::Cajero(int id, string nombre) {
    this->id = id;
    this->nombre = nombre;
}

// Regresa el id del cajero.
int Cajero::getId() {
    return id;
}

// Regresa el nombre del cajero.
string Cajero::getNombre() {
    return nombre;
}
