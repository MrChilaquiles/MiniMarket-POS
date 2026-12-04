#include <iostream>
#include <iomanip>
#include "Producto.h"
using namespace std;

Producto::Producto() : codigo(0), nombre(""), precio(0), existencia(0), categoria(0), numUbicaciones(0) {}

Producto::Producto(int codigo, const string& nombre, float precio, int existencia, int categoria)
    : codigo(codigo), nombre(nombre), precio(precio), existencia(existencia),
      categoria(categoria), numUbicaciones(0) {}

int Producto::getCodigo() const { return codigo; }
string Producto::getNombre() const { return nombre; }
float Producto::getPrecio() const { return precio; }
int Producto::getExistencia() const { return existencia; }
int Producto::getCategoria() const { return categoria; }
void Producto::setCodigo(int c) { codigo = c; }
void Producto::setNombre(const string& n) { nombre = n; }
void Producto::setPrecio(float p) { precio = p; }
void Producto::setExistencia(int e) { existencia = e; }
void Producto::setCategoria(int c) { categoria = c; }

bool Producto::agregarUbicacion(const Ubicacion& u) {
    if (numUbicaciones >= MAX_UBICACIONES) return false;
    if (buscarUbicacion(u.getVertice()) != nullptr) return false;
    ubicaciones[numUbicaciones++] = u;
    return true;
}

bool Producto::eliminarUbicacion(int vertice) {
    for (int i = 0; i < numUbicaciones; i++) {
        if (ubicaciones[i].getVertice() == vertice) {
            // recorrer a la izquierda para no dejar huecos en el arreglo
            for (int j = i; j < numUbicaciones - 1; j++)
                ubicaciones[j] = ubicaciones[j + 1];
            numUbicaciones--;
            return true;
        }
    }
    return false;
}

Ubicacion* Producto::buscarUbicacion(int vertice) {
    for (int i = 0; i < numUbicaciones; i++)
        if (ubicaciones[i].getVertice() == vertice) return &ubicaciones[i];
    return nullptr;
}

Ubicacion& Producto::getUbicacion(int i) { return ubicaciones[i]; }
const Ubicacion& Producto::getUbicacion(int i) const { return ubicaciones[i]; }
int Producto::getNumUbicaciones() const { return numUbicaciones; }

int Producto::getExistenciaAlmacen() const {
    int total = 0;
    for (int i = 0; i < numUbicaciones; i++) total += ubicaciones[i].getExistencia();
    return total;
}

void Producto::limpiarUbicaciones() { numUbicaciones = 0; }

void Producto::encabezadoTabla() {
    cout << left << setw(7) << "Codigo" << setw(24) << "Nombre" << right
         << setw(10) << "Precio" << setw(8) << "Piso" << setw(9) << "Almacen"
         << setw(6) << "Cat" << "\n";
    cout << string(64, '-') << "\n";
}

void Producto::mostrarFila() const {
    cout << left << setw(7) << codigo << setw(24) << nombre.substr(0, 23) << right
         << fixed << setprecision(2) << setw(10) << precio << setw(8) << existencia
         << setw(9) << getExistenciaAlmacen() << setw(6) << categoria << "\n";
}
