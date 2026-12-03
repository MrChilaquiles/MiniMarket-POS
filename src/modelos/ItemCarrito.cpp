#include "ItemCarrito.h"
#include <iostream>
#include <iomanip>

// Crea un renglon vacio.
ItemCarrito::ItemCarrito() {
    codigo = 0;
    nombre = "";
    cantidad = 0;
    precioUnitario = 0;
    descuentoPct = 0;
}

// Crea un renglon del carrito con producto, cantidad, precio y descuento.
ItemCarrito::ItemCarrito(int codigo, string nombre, int cantidad, float precioUnitario, float descuentoPct) {
    this->codigo = codigo;
    this->nombre = nombre;
    this->cantidad = cantidad;
    this->precioUnitario = precioUnitario;
    this->descuentoPct = descuentoPct;
}

// Regresa el codigo del producto.
int ItemCarrito::getCodigo() {
    return codigo;
}

// Regresa el nombre del producto.
string ItemCarrito::getNombre() {
    return nombre;
}

// Regresa la cantidad de piezas.
int ItemCarrito::getCantidad() {
    return cantidad;
}

// Regresa el precio unitario con IVA.
float ItemCarrito::getPrecioUnitario() {
    return precioUnitario;
}

// Regresa el porcentaje de descuento aplicado.
float ItemCarrito::getDescuentoPct() {
    return descuentoPct;
}

// Cambia la cantidad de piezas.
void ItemCarrito::setCantidad(int cantidad) {
    this->cantidad = cantidad;
}

// Cambia el porcentaje de descuento.
void ItemCarrito::setDescuentoPct(float pct) {
    descuentoPct = pct;
}

// Regresa cantidad * precio menos el descuento.
float ItemCarrito::getImporte() {
    return cantidad * precioUnitario * (1 - descuentoPct / 100);
}

// Regresa cuanto dinero se descuenta en este renglon.
float ItemCarrito::getAhorro() {
    return cantidad * precioUnitario * (descuentoPct / 100);
}

// Muestra el renglon con formato de ticket.
void ItemCarrito::mostrar() {
    cout << "  " << setw(5) << codigo << " " << left << setw(26) << nombre << right
         << setw(4) << cantidad << " x $" << setw(7) << fixed << setprecision(2) << precioUnitario;
    if (descuentoPct > 0) {
        cout << " (-" << setprecision(0) << descuentoPct << "%)" << setprecision(2);
    } else {
        cout << "       ";
    }
    cout << "  $" << setw(8) << getImporte() << "\n";
}
