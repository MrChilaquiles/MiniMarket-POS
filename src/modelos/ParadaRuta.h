#ifndef PARADARUTA_H
#define PARADARUTA_H

class ParadaRuta {
private:
    int vertice;
    int codigoProducto;
    int cantidad;
    int distanciaDesdeAnterior;
public:
    // Crea una parada vacia.
    ParadaRuta();
    // Crea una parada: en el vertice tomar 'cantidad' piezas del producto (-1 = regreso a Entrada).
    ParadaRuta(int vertice, int codigoProducto, int cantidad, int distanciaDesdeAnterior);
    // Regresa el vertice de la parada.
    int getVertice();
    // Regresa el codigo del producto a tomar (-1 si es el regreso).
    int getCodigoProducto();
    // Regresa cuantas piezas se toman en la parada.
    int getCantidad();
    // Regresa la distancia recorrida desde la parada anterior.
    int getDistanciaDesdeAnterior();
};

#endif
