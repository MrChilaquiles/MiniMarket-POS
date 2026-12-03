#ifndef CARRITO_H
#define CARRITO_H

#include "../modelos/ItemCarrito.h"

class NodoItem {
private:
    ItemCarrito dato;
public:
    // Crea un nodo con un renglon del carrito.
    NodoItem(ItemCarrito dato);
    // Regresa por referencia el renglon para poder cambiar su cantidad.
    ItemCarrito& getDato();
    NodoItem *sig;
};

class Carrito {
private:
    NodoItem *primero;
public:
    // Crea un carrito vacio.
    Carrito();
    // Libera todos los nodos del carrito.
    ~Carrito();
    // Indica si el carrito no tiene productos.
    bool vacia();
    // Agrega un producto al final; si ya existe solo suma la cantidad.
    void agregar(ItemCarrito item);
    // Resta piezas de un producto y elimina el nodo si llega a cero.
    bool quitar(int codigo, int cantidad);
    // Regresa el nodo del producto con ese codigo o NULL.
    NodoItem* buscar(int codigo);
    // Regresa cuantas piezas lleva de un producto (0 si no esta).
    int cantidadDe(int codigo);
    // Regresa el numero de renglones del carrito.
    int contarProductos();
    // Regresa la suma de los importes de todos los renglones.
    float calcularTotal();
    // Regresa la suma de lo que se ahorra por descuentos.
    float calcularDescuentoTotal();
    // Muestra todos los renglones.
    void mostrar();
    // Elimina todos los renglones.
    void vaciar();
    // Mueve los nodos de otro carrito a este sin copiarlos y deja vacio el otro.
    void tomarNodosDe(Carrito &otro);
    // Regresa el primer nodo para recorrer la lista desde afuera.
    NodoItem* getPrimero();
};

#endif
