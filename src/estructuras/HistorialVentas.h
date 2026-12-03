#ifndef HISTORIALVENTAS_H
#define HISTORIALVENTAS_H

#include "../modelos/Venta.h"

class NodoVenta {
private:
    Venta *dato;
public:
    // Crea un nodo que apunta a una venta creada con new.
    NodoVenta(Venta *dato);
    // Regresa el apuntador a la venta.
    Venta* getDato();
    NodoVenta *sig;
    NodoVenta *ant;
};

class HistorialVentas {
private:
    NodoVenta *primero;
    NodoVenta *cursor;
public:
    // Crea un historial vacio.
    HistorialVentas();
    // Libera cada venta y cada nodo.
    ~HistorialVentas();
    // Indica si no hay tickets en el dia.
    bool vacia();
    // Recorre hasta el ultimo nodo e inserta la venta al final.
    void insertarFinal(Venta *v);
    // Coloca el cursor en el primer ticket.
    void irAlPrimero();
    // Coloca el cursor en el ultimo ticket.
    void irAlUltimo();
    // Avanza el cursor; false si ya esta en el ultimo.
    bool siguiente();
    // Retrocede el cursor; false si ya esta en el primero.
    bool anterior();
    // Regresa la venta donde esta el cursor (NULL si esta vacia).
    Venta* getActual();
    // Regresa la suma de los totales de todos los tickets.
    float totalVendido();
    // Regresa cuantos tickets hay.
    int cantidadTickets();
    // Regresa cuantas piezas de un producto se vendieron en todos los tickets.
    int piezasVendidas(int codigo);
    // Regresa el primer nodo para recorrer la lista desde afuera.
    NodoVenta* getPrimero();
};

#endif
