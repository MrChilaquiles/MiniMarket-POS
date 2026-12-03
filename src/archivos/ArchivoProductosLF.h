#ifndef ARCHIVOPRODUCTOSLF_H
#define ARCHIVOPRODUCTOSLF_H

#include "../util/Constantes.h"
#include "../estructuras/Catalogo.h"

class RegistroProducto {
public:
    int codigo;
    char nombre[LONG_NOMBRE];
    float precio;
    int categoria;
    int activo;

    // Crea un registro en ceros con el nombre vacio.
    RegistroProducto();
    // Copia los datos de un producto al registro de tamano fijo.
    void desdeProducto(Producto &p);
    // Convierte el registro en un producto (sin ubicaciones).
    Producto aProducto();
};

class ArchivoProductosLF {
public:
    // Reescribe el archivo completo con los productos del catalogo en orden.
    bool guardarTodos(Catalogo &catalogo);
    // Lee registro por registro, los agrega al catalogo y lo ordena por insercion.
    bool cargarTodos(Catalogo &catalogo);
    // Lee directamente el registro de una posicion con seekg.
    bool leerPorPosicion(int posicion, RegistroProducto &salida);
    // Sobrescribe directamente el registro de una posicion con seekp.
    bool actualizarEnPosicion(int posicion, RegistroProducto &reg);
    // Regresa cuantos registros tiene el archivo (tamano / sizeof del registro).
    int contarRegistros();
};

#endif
