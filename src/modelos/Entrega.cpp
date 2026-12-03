#include "Entrega.h"
#include <iostream>

// Crea una entrega vacia.
Entrega::Entrega() {
    folio = 0;
    cliente = "";
    direccion = "";
    numProductos = 0;
    surtido = false;
}

// Crea un pedido a domicilio sin productos y sin surtir.
Entrega::Entrega(int folio, string cliente, string direccion) {
    this->folio = folio;
    this->cliente = cliente;
    this->direccion = direccion;
    numProductos = 0;
    surtido = false;
}

// Regresa el folio del pedido.
int Entrega::getFolio() {
    return folio;
}

// Regresa el nombre del cliente.
string Entrega::getCliente() {
    return cliente;
}

// Regresa la direccion de entrega.
string Entrega::getDireccion() {
    return direccion;
}

// Agrega un producto al pedido; si ya estaba suma la cantidad (maximo 6 productos).
bool Entrega::agregarProducto(int codigo, int cantidad) {
    for (int i = 0; i < numProductos; i++) {
        if (codigos[i] == codigo) {
            cantidades[i] += cantidad;
            return true;
        }
    }
    if (numProductos >= MAX_PEDIDO) {
        return false;
    }
    codigos[numProductos] = codigo;
    cantidades[numProductos] = cantidad;
    numProductos++;
    return true;
}

// Regresa cuantos productos distintos tiene el pedido.
int Entrega::getNumProductos() {
    return numProductos;
}

// Regresa el codigo del producto i.
int Entrega::getCodigo(int i) {
    return codigos[i];
}

// Regresa la cantidad del producto i.
int Entrega::getCantidad(int i) {
    return cantidades[i];
}

// Regresa el arreglo de codigos del pedido.
const int* Entrega::getCodigos() {
    return codigos;
}

// Regresa el arreglo de cantidades del pedido.
const int* Entrega::getCantidades() {
    return cantidades;
}

// Indica si el pedido ya se surtio en el almacen.
bool Entrega::estaSurtido() {
    return surtido;
}

// Marca el pedido como surtido o pendiente.
void Entrega::setSurtido(bool surtido) {
    this->surtido = surtido;
}

// Muestra el pedido con sus productos.
void Entrega::mostrar() {
    cout << "  Pedido #" << folio << "  " << cliente << " - " << direccion
         << (surtido ? "  [SURTIDO, listo para entregar]" : "  [PENDIENTE DE SURTIR]") << "\n";
    for (int i = 0; i < numProductos; i++) {
        cout << "      " << codigos[i] << " x " << cantidades[i] << "\n";
    }
}
