#ifndef LISTAPROVEEDORES_H
#define LISTAPROVEEDORES_H

#include "../modelos/Proveedor.h"

class NodoProveedor {
private:
    Proveedor dato;
public:
    // Crea un nodo con un proveedor.
    NodoProveedor(Proveedor dato);
    // Regresa el proveedor guardado en el nodo.
    Proveedor getDato();
    NodoProveedor *sig;
};

class ListaProveedores {
private:
    NodoProveedor *primero;
    NodoProveedor *final;
    int total;
public:
    // Crea una lista vacia con encabezado (primero, final y total).
    ListaProveedores();
    // Libera todos los nodos.
    ~ListaProveedores();
    // Indica si no hay proveedores.
    bool vacia();
    // Inserta al final usando el apuntador final; rechaza id repetido.
    bool alta(Proveedor p);
    // Elimina por id (casos primero, en medio y final) y actualiza el total.
    bool baja(int id);
    // Busca un proveedor por id y lo regresa en salida.
    bool buscar(int id, Proveedor &salida);
    // Regresa cuantos proveedores hay (dato del encabezado).
    int getTotal();
    // Regresa el mayor id + 1 para dar de alta uno nuevo.
    int siguienteId();
    // Muestra todos los proveedores.
    void mostrar();
    // Regresa el primer nodo para recorrer la lista desde afuera.
    NodoProveedor* getPrimero();
};

#endif
