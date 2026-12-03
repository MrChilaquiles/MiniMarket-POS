#include "Categoria.h"

// Crea una categoria vacia.
Categoria::Categoria() {
    id = 0;
    nombre = "";
}

// Crea una categoria con su id y nombre.
Categoria::Categoria(int id, string nombre) {
    this->id = id;
    this->nombre = nombre;
}

// Regresa el id de la categoria.
int Categoria::getId() {
    return id;
}

// Regresa el nombre de la categoria.
string Categoria::getNombre() {
    return nombre;
}

// Cambia el nombre de la categoria.
void Categoria::setNombre(string nombre) {
    this->nombre = nombre;
}
