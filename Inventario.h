#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <string>
#include "Constantes.h"
#include "Producto.h"
using namespace std;

// Tema 1, 7, 8 y 9: catalogo en arreglo fijo, busquedas y ordenamientos
class Inventario {
public:
    static const int SIN_ORDEN = 0, POR_CODIGO = 1, POR_NOMBRE = 2, POR_PRECIO = 3;
private:
    Producto catalogo[MAX_PRODUCTOS];
    int numProductos;
    int orden;     // criterio con el que esta ordenado el arreglo actualmente

    void intercambiar(int i, int j);
public:
    Inventario();

    int getNumProductos() const;
    bool estaLleno() const;
    int getOrden() const;
    Producto& getProducto(int i);

    bool existeCodigo(int codigo) const;    // busqueda lineal (no altera el orden)
    bool alta(const Producto& p);           // false si esta lleno o el codigo se repite
    bool baja(int codigo);
    void vaciar();

    int buscarBinaria(int codigo);          // ordena por codigo si hace falta
    int buscarPorNombre(const string& texto, int resultados[]) const;   // lineal

    void ordenarInsercionCodigo();
    void ordenarSeleccionNombre();
    void ordenarBurbujaPrecio();

    void mostrar() const;
};

#endif
