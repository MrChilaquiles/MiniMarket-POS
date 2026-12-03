#ifndef CATALOGO_H
#define CATALOGO_H

#include "../modelos/Producto.h"
#include "../util/Constantes.h"

class Catalogo {
private:
    Producto productos[MAX_PRODUCTOS];
    int n;
public:
    // Crea un catalogo vacio.
    Catalogo();
    // Regresa cuantos productos hay (activos e inactivos).
    int getCantidad();
    // Indica si ya no caben mas productos.
    bool lleno();
    // Regresa por referencia el producto de la posicion i.
    Producto& getProducto(int i);
    // Da de alta un producto validando codigo y precio e insertandolo en su lugar ordenado.
    bool alta(Producto p);
    // Agrega un producto al final sin ordenar (solo para cargar desde archivo).
    bool agregarAlFinal(Producto p);
    // Baja logica: marca el producto como inactivo.
    bool baja(int codigo);
    // Cambia nombre, precio y categoria de un producto.
    bool modificar(int codigo, string nombre, float precio, int categoria);
    // Busqueda binaria por codigo; regresa el indice o -1.
    int buscarBinaria(int codigo);
    // Busqueda lineal: guarda los indices de productos activos cuyo nombre contiene el texto.
    int buscarLineal(string texto, int resultados[]);
    // Ordenamiento por insercion del arreglo de productos por codigo.
    void ordenarPorCodigoInsercion();
    // Ordenamiento por seleccion de un arreglo de indices comparando nombres.
    void ordenarPorNombreSeleccion(int idx[]);
    // Ordenamiento burbuja de un arreglo de indices comparando precios.
    void ordenarPorPrecioBurbuja(int idx[]);
    // Muestra todos los productos activos en el orden del arreglo.
    void mostrarTodos();
    // Muestra los productos activos en el orden que indica el arreglo de indices.
    void mostrarSegunIndices(int idx[]);
    // Muestra los productos activos con existencia menor al minimo.
    void reporteBajoInventario(int minimo);
};

#endif
