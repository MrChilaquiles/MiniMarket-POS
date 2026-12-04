#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <string>
#include "Constantes.h"
#include "Ubicacion.h"
using namespace std;

class Producto {
private:
    int codigo;          // 4 digitos
    string nombre;
    float precio;        // > 0
    int existencia;      // piezas en piso de venta (>= 0)
    int categoria;       // id de la categoria
    Ubicacion ubicaciones[MAX_UBICACIONES];   // arreglo fijo (tema 1)
    int numUbicaciones;
public:
    Producto();
    Producto(int codigo, const string& nombre, float precio, int existencia, int categoria);

    int getCodigo() const;
    string getNombre() const;
    float getPrecio() const;
    int getExistencia() const;
    int getCategoria() const;
    void setCodigo(int c);
    void setNombre(const string& n);
    void setPrecio(float p);
    void setExistencia(int e);
    void setCategoria(int c);

    // Ubicaciones en almacen (RF-20)
    bool agregarUbicacion(const Ubicacion& u);   // false si ya hay 5 o el vertice se repite
    bool eliminarUbicacion(int vertice);
    Ubicacion* buscarUbicacion(int vertice);
    Ubicacion& getUbicacion(int i);
    const Ubicacion& getUbicacion(int i) const;
    int getNumUbicaciones() const;
    int getExistenciaAlmacen() const;
    void limpiarUbicaciones();

    void mostrarFila() const;
    static void encabezadoTabla();
};

#endif
