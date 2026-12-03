#include "Producto.h"
#include <iostream>
#include <iomanip>

// Crea un producto vacio.
Producto::Producto() {
    codigo = 0;
    nombre = "";
    precio = 0;
    categoria = 0;
    activo = false;
    numUbicaciones = 0;
}

// Crea un producto activo, sin ubicaciones.
Producto::Producto(int codigo, string nombre, float precio, int categoria) {
    this->codigo = codigo;
    this->nombre = nombre;
    this->precio = precio;
    this->categoria = categoria;
    activo = true;
    numUbicaciones = 0;
}

// Regresa el codigo del producto.
int Producto::getCodigo() {
    return codigo;
}

// Regresa el nombre del producto.
string Producto::getNombre() {
    return nombre;
}

// Regresa el precio con IVA incluido.
float Producto::getPrecio() {
    return precio;
}

// Regresa el id de la categoria.
int Producto::getCategoria() {
    return categoria;
}

// Indica si el producto no ha sido dado de baja.
bool Producto::estaActivo() {
    return activo;
}

// Cambia el nombre del producto.
void Producto::setNombre(string nombre) {
    this->nombre = nombre;
}

// Cambia el precio del producto.
void Producto::setPrecio(float precio) {
    this->precio = precio;
}

// Cambia la categoria del producto.
void Producto::setCategoria(int categoria) {
    this->categoria = categoria;
}

// Marca el producto como activo o dado de baja.
void Producto::setActivo(bool activo) {
    this->activo = activo;
}

// Agrega una ubicacion al arreglo si hay espacio y el vertice no esta repetido.
bool Producto::agregarUbicacion(Ubicacion u) {
    if (numUbicaciones >= MAX_UBICACIONES || buscarUbicacion(u.getVertice()) != -1) {
        return false;
    }
    ubicaciones[numUbicaciones] = u;
    numUbicaciones++;
    return true;
}

// Quita la ubicacion de ese vertice recorriendo las demas a la izquierda.
bool Producto::eliminarUbicacion(int vertice) {
    int pos = buscarUbicacion(vertice);
    if (pos == -1) {
        return false;
    }
    for (int i = pos; i < numUbicaciones - 1; i++) {
        ubicaciones[i] = ubicaciones[i + 1];
    }
    numUbicaciones--;
    return true;
}

// Borra todas las ubicaciones del producto.
void Producto::limpiarUbicaciones() {
    numUbicaciones = 0;
}

// Regresa cuantas ubicaciones tiene el producto.
int Producto::getNumUbicaciones() {
    return numUbicaciones;
}

// Regresa por referencia la ubicacion i para poder modificarla.
Ubicacion& Producto::getUbicacion(int i) {
    return ubicaciones[i];
}

// Regresa el indice de la ubicacion con ese vertice o -1.
int Producto::buscarUbicacion(int vertice) {
    for (int i = 0; i < numUbicaciones; i++) {
        if (ubicaciones[i].getVertice() == vertice) {
            return i;
        }
    }
    return -1;
}

// Regresa la suma de existencias de todas sus ubicaciones.
int Producto::getExistenciaTotal() {
    int suma = 0;
    for (int i = 0; i < numUbicaciones; i++) {
        suma += ubicaciones[i].getExistencia();
    }
    return suma;
}

// Descuenta piezas empezando por la primera ubicacion con existencia.
bool Producto::descontarExistencia(int cantidad) {
    if (cantidad > getExistenciaTotal()) {
        return false;
    }
    for (int i = 0; i < numUbicaciones && cantidad > 0; i++) {
        int hay = ubicaciones[i].getExistencia();
        int tomar = (hay < cantidad) ? hay : cantidad;
        ubicaciones[i].descontar(tomar);
        cantidad -= tomar;
    }
    return true;
}

// Muestra el producto en una linea (codigo, nombre, precio y existencia).
void Producto::mostrar() {
    cout << "  " << setw(5) << codigo << "  " << left << setw(28) << nombre << right
         << " $" << setw(8) << fixed << setprecision(2) << precio
         << setw(7) << getExistenciaTotal() << " pzas" << (activo ? "" : "  [BAJA]") << "\n";
}

// Muestra el producto con todas sus ubicaciones.
void Producto::mostrarDetalle() {
    mostrar();
    if (numUbicaciones == 0) {
        cout << "      (sin ubicaciones registradas)\n";
    }
    for (int i = 0; i < numUbicaciones; i++) {
        ubicaciones[i].mostrar();
    }
}
