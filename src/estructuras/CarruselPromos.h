#ifndef CARRUSELPROMOS_H
#define CARRUSELPROMOS_H

#include "../modelos/Promocion.h"

class NodoPromo {
private:
    Promocion dato;
public:
    // Crea un nodo con una promocion.
    NodoPromo(Promocion dato);
    // Regresa la promocion guardada en el nodo.
    Promocion getDato();
    NodoPromo *sig;
    NodoPromo *ant;
};

class CarruselPromos {
private:
    NodoPromo *actual;
public:
    // Crea un carrusel vacio.
    CarruselPromos();
    // Corta el ciclo y libera todos los nodos.
    ~CarruselPromos();
    // Indica si no hay promociones.
    bool vacia();
    // Inserta la promocion detras de la actual; si el producto ya tenia promo la rechaza.
    bool insertar(Promocion p);
    // Elimina la promocion de un producto cuidando el caso de un solo nodo.
    bool eliminar(int codigoProducto);
    // Gira el carrusel a la siguiente promocion.
    void siguiente();
    // Gira el carrusel a la promocion anterior.
    void anterior();
    // Regresa la promocion que se esta mostrando.
    bool getActual(Promocion &salida);
    // Da una vuelta y regresa el porcentaje de promo del producto (0 si no tiene).
    float porcentajePara(int codigoProducto);
    // Copia las promociones empezando por la actual y regresa cuantas hay.
    int obtenerTodas(Promocion arreglo[], int maximo);
    // Muestra todas las promociones marcando la actual.
    void mostrarTodas();
};

#endif
