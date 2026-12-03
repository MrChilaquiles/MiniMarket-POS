#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <string>
#include "Ubicacion.h"
#include "../util/Constantes.h"
using namespace std;

class Producto {
private:
    int codigo;
    string nombre;
    float precio;
    int categoria;
    bool activo;
    Ubicacion ubicaciones[MAX_UBICACIONES];
    int numUbicaciones;
public:
    // Crea un producto vacio.
    Producto();
    // Crea un producto activo, sin ubicaciones.
    Producto(int codigo, string nombre, float precio, int categoria);
    // Regresa el codigo del producto.
    int getCodigo();
    // Regresa el nombre del producto.
    string getNombre();
    // Regresa el precio con IVA incluido.
    float getPrecio();
    // Regresa el id de la categoria.
    int getCategoria();
    // Indica si el producto no ha sido dado de baja.
    bool estaActivo();
    // Cambia el nombre del producto.
    void setNombre(string nombre);
    // Cambia el precio del producto.
    void setPrecio(float precio);
    // Cambia la categoria del producto.
    void setCategoria(int categoria);
    // Marca el producto como activo o dado de baja.
    void setActivo(bool activo);
    // Agrega una ubicacion al arreglo si hay espacio y el vertice no esta repetido.
    bool agregarUbicacion(Ubicacion u);
    // Quita la ubicacion de ese vertice recorriendo las demas a la izquierda.
    bool eliminarUbicacion(int vertice);
    // Borra todas las ubicaciones del producto.
    void limpiarUbicaciones();
    // Regresa cuantas ubicaciones tiene el producto.
    int getNumUbicaciones();
    // Regresa por referencia la ubicacion i para poder modificarla.
    Ubicacion& getUbicacion(int i);
    // Regresa el indice de la ubicacion con ese vertice o -1.
    int buscarUbicacion(int vertice);
    // Regresa la suma de existencias de todas sus ubicaciones.
    int getExistenciaTotal();
    // Descuenta piezas empezando por la primera ubicacion con existencia.
    bool descontarExistencia(int cantidad);
    // Muestra el producto en una linea (codigo, nombre, precio y existencia).
    void mostrar();
    // Muestra el producto con todas sus ubicaciones.
    void mostrarDetalle();
};

#endif
