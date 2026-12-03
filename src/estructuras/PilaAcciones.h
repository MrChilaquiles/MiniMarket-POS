#ifndef PILAACCIONES_H
#define PILAACCIONES_H

#include "../modelos/Accion.h"

class NodoAccion {
private:
    Accion dato;
public:
    // Crea un nodo de la pila con una accion.
    NodoAccion(Accion dato);
    // Regresa la accion guardada en el nodo.
    Accion getDato();
    NodoAccion *sig;
};

class PilaAcciones {
private:
    NodoAccion *tope;
public:
    // Crea una pila vacia.
    PilaAcciones();
    // Libera todos los nodos de la pila.
    ~PilaAcciones();
    // Indica si la pila no tiene elementos.
    bool vacia();
    // Mete una accion en el tope de la pila.
    void push(Accion a);
    // Saca la accion del tope y la regresa en salida; false si esta vacia.
    bool pop(Accion &salida);
    // Consulta la accion del tope sin sacarla.
    bool verTope(Accion &salida);
    // Saca y libera todas las acciones.
    void vaciar();
};

#endif
