#include "Promocion.h"
#include <iostream>
#include <iomanip>

// Crea una promocion vacia.
Promocion::Promocion() {
    codigoProducto = 0;
    porcentaje = 0;
    descripcion = "";
}

// Crea una promocion para un producto con su porcentaje y descripcion.
Promocion::Promocion(int codigoProducto, float porcentaje, string descripcion) {
    this->codigoProducto = codigoProducto;
    this->porcentaje = porcentaje;
    this->descripcion = descripcion;
}

// Regresa el codigo del producto en promocion.
int Promocion::getCodigoProducto() {
    return codigoProducto;
}

// Regresa el porcentaje de descuento.
float Promocion::getPorcentaje() {
    return porcentaje;
}

// Regresa el texto de la promocion.
string Promocion::getDescripcion() {
    return descripcion;
}

// Muestra la promocion en una linea.
void Promocion::mostrar() {
    cout << "  [" << codigoProducto << "] " << fixed << setprecision(0) << porcentaje
         << "% - " << descripcion << "\n";
}
