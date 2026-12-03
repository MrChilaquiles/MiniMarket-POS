#ifndef RUTASURTIDO_H
#define RUTASURTIDO_H

#include "../modelos/ParadaRuta.h"

class NodoParada {
private:
    ParadaRuta dato;
public:
    // Crea un nodo con una parada de la ruta.
    NodoParada(ParadaRuta dato);
    // Regresa la parada guardada en el nodo.
    ParadaRuta getDato();
    NodoParada *sig;
    NodoParada *ant;
};

class RutaSurtido {
private:
    NodoParada *primero;
    NodoParada *final;
    NodoParada *actual;
    int total;
public:
    // Crea una ruta vacia con encabezado (primero, final y total).
    RutaSurtido();
    // Corta el ciclo y libera todos los nodos.
    ~RutaSurtido();
    // Indica si la ruta no tiene paradas.
    bool vacia();
    // Inserta una parada al final manteniendo los enlaces circulares en ambos sentidos.
    void insertarParada(ParadaRuta p);
    // Avanza a la siguiente parada (de la ultima pasa a la primera).
    void avanzar();
    // Retrocede a la parada anterior (de la primera pasa a la ultima).
    void retroceder();
    // Coloca el recorrido en la primera parada.
    void irAlPrimero();
    // Regresa la parada en curso.
    bool getActual(ParadaRuta &salida);
    // Indica en que numero de parada (1..total) va el recorrido.
    int posicionActual();
    // Regresa la suma de distancias de todas las paradas.
    int distanciaTotal();
    // Regresa cuantas paradas hay (dato del encabezado).
    int getTotal();
    // Muestra todas las paradas marcando la actual.
    void mostrar();
    // Elimina todas las paradas.
    void vaciar();
};

#endif
