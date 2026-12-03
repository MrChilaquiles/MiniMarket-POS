#include "Accion.h"

// Crea una accion vacia.
Accion::Accion() {
    tipo = 0;
    codigo = 0;
    cantidad = 0;
    precioUnitario = 0;
    descuentoPct = 0;
}

// Crea una accion del carrito con todos sus datos para poder revertirla.
Accion::Accion(int tipo, int codigo, int cantidad, float precioUnitario, float descuentoPct) {
    this->tipo = tipo;
    this->codigo = codigo;
    this->cantidad = cantidad;
    this->precioUnitario = precioUnitario;
    this->descuentoPct = descuentoPct;
}

// Regresa el tipo de accion (AGREGAR o QUITAR).
int Accion::getTipo() {
    return tipo;
}

// Regresa el codigo del producto afectado.
int Accion::getCodigo() {
    return codigo;
}

// Regresa la cantidad de piezas afectadas.
int Accion::getCantidad() {
    return cantidad;
}

// Regresa el precio unitario con el que se registro el producto.
float Accion::getPrecioUnitario() {
    return precioUnitario;
}

// Regresa el porcentaje de descuento con el que se registro el producto.
float Accion::getDescuentoPct() {
    return descuentoPct;
}
