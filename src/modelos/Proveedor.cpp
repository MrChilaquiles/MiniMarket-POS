#include "Proveedor.h"
#include <iostream>
#include <iomanip>

// Crea un proveedor vacio.
Proveedor::Proveedor() {
    id = 0;
    nombre = "";
    empresa = "";
    telefono = "";
}

// Crea un proveedor con todos sus datos.
Proveedor::Proveedor(int id, string nombre, string empresa, string telefono) {
    this->id = id;
    this->nombre = nombre;
    this->empresa = empresa;
    this->telefono = telefono;
}

// Regresa el id del proveedor.
int Proveedor::getId() {
    return id;
}

// Regresa el nombre del contacto.
string Proveedor::getNombre() {
    return nombre;
}

// Regresa la empresa del proveedor.
string Proveedor::getEmpresa() {
    return empresa;
}

// Regresa el telefono del proveedor.
string Proveedor::getTelefono() {
    return telefono;
}

// Muestra los datos del proveedor en una linea.
void Proveedor::mostrar() {
    cout << "  " << setw(4) << id << "  " << left << setw(22) << nombre
         << setw(26) << empresa << telefono << right << "\n";
}
