#include <iostream>
#include "Inventario.h"
#include "Utilidades.h"
using namespace std;

Inventario::Inventario() : numProductos(0), orden(SIN_ORDEN) {}

int Inventario::getNumProductos() const { return numProductos; }
bool Inventario::estaLleno() const { return numProductos >= MAX_PRODUCTOS; }
int Inventario::getOrden() const { return orden; }
Producto& Inventario::getProducto(int i) { return catalogo[i]; }

void Inventario::intercambiar(int i, int j) {
    Producto aux = catalogo[i];
    catalogo[i] = catalogo[j];
    catalogo[j] = aux;
}

bool Inventario::existeCodigo(int codigo) const {
    for (int i = 0; i < numProductos; i++)
        if (catalogo[i].getCodigo() == codigo) return true;
    return false;
}

// Si el arreglo esta ordenado por codigo se inserta en su lugar
// (recorriendo a la derecha) para no perder el orden.
bool Inventario::alta(const Producto& p) {
    if (estaLleno() || existeCodigo(p.getCodigo())) return false;
    if (orden == POR_CODIGO) {
        int i = numProductos - 1;
        while (i >= 0 && catalogo[i].getCodigo() > p.getCodigo()) {
            catalogo[i + 1] = catalogo[i];
            i--;
        }
        catalogo[i + 1] = p;
    } else {
        catalogo[numProductos] = p;
        orden = SIN_ORDEN;
    }
    numProductos++;
    return true;
}

// Baja: se recorren los elementos a la izquierda (el orden se conserva)
bool Inventario::baja(int codigo) {
    for (int i = 0; i < numProductos; i++) {
        if (catalogo[i].getCodigo() == codigo) {
            for (int j = i; j < numProductos - 1; j++) catalogo[j] = catalogo[j + 1];
            numProductos--;
            return true;
        }
    }
    return false;
}

void Inventario::vaciar() { numProductos = 0; orden = SIN_ORDEN; }

// Tema 8: busqueda binaria. Solo funciona con el arreglo ordenado por codigo,
// asi que si esta ordenado por otro criterio primero se reordena (insercion).
int Inventario::buscarBinaria(int codigo) {
    if (orden != POR_CODIGO) ordenarInsercionCodigo();
    int inicio = 0, fin = numProductos - 1;
    while (inicio <= fin) {
        int medio = (inicio + fin) / 2;
        if (catalogo[medio].getCodigo() == codigo) return medio;
        if (catalogo[medio].getCodigo() < codigo) inicio = medio + 1;
        else fin = medio - 1;
    }
    return -1;
}

// Tema 7: busqueda lineal por nombre (coincidencia parcial, sin importar mayusculas)
int Inventario::buscarPorNombre(const string& texto, int resultados[]) const {
    int n = 0;
    for (int i = 0; i < numProductos; i++)
        if (contieneTexto(catalogo[i].getNombre(), texto)) resultados[n++] = i;
    return n;
}

// Tema 9: Insercion por codigo
void Inventario::ordenarInsercionCodigo() {
    for (int i = 1; i < numProductos; i++) {
        Producto actual = catalogo[i];
        int j = i - 1;
        while (j >= 0 && catalogo[j].getCodigo() > actual.getCodigo()) {
            catalogo[j + 1] = catalogo[j];
            j--;
        }
        catalogo[j + 1] = actual;
    }
    orden = POR_CODIGO;
}

// Tema 9: Seleccion por nombre
void Inventario::ordenarSeleccionNombre() {
    for (int i = 0; i < numProductos - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < numProductos; j++)
            if (minusculas(catalogo[j].getNombre()) < minusculas(catalogo[menor].getNombre())) menor = j;
        if (menor != i) intercambiar(i, menor);
    }
    orden = POR_NOMBRE;
}

// Tema 9: Burbuja por precio (con bandera para terminar antes si ya esta ordenado)
void Inventario::ordenarBurbujaPrecio() {
    for (int pasada = 0; pasada < numProductos - 1; pasada++) {
        bool huboCambio = false;
        for (int j = 0; j < numProductos - 1 - pasada; j++) {
            if (catalogo[j].getPrecio() > catalogo[j + 1].getPrecio()) {
                intercambiar(j, j + 1);
                huboCambio = true;
            }
        }
        if (!huboCambio) break;
    }
    orden = POR_PRECIO;
}

void Inventario::mostrar() const {
    if (numProductos == 0) { cout << "  (catalogo vacio)\n"; return; }
    Producto::encabezadoTabla();
    for (int i = 0; i < numProductos; i++) catalogo[i].mostrarFila();
    cout << "  Total: " << numProductos << " de " << MAX_PRODUCTOS << " productos\n";
}
