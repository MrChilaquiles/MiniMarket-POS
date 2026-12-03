#ifndef UBICACION_H
#define UBICACION_H

#include <string>
using namespace std;

class Ubicacion {
private:
    int vertice;
    string pasillo;
    int existencia;
public:
    // Crea una ubicacion vacia.
    Ubicacion();
    // Crea una ubicacion en un vertice del almacen con su etiqueta y existencia.
    Ubicacion(int vertice, string pasillo, int existencia);
    // Regresa el vertice del mapa del almacen.
    int getVertice();
    // Regresa la etiqueta legible (pasillo-rack-nivel).
    string getPasillo();
    // Regresa las piezas que hay en esta ubicacion.
    int getExistencia();
    // Cambia las piezas que hay en esta ubicacion.
    void setExistencia(int existencia);
    // Resta piezas si alcanzan; regresa false si no hay suficientes.
    bool descontar(int cantidad);
    // Muestra la ubicacion en una linea.
    void mostrar();
};

#endif
