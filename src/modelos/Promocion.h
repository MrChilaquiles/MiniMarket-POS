#ifndef PROMOCION_H
#define PROMOCION_H

#include <string>
using namespace std;

class Promocion {
private:
    int codigoProducto;
    float porcentaje;
    string descripcion;
public:
    // Crea una promocion vacia.
    Promocion();
    // Crea una promocion para un producto con su porcentaje y descripcion.
    Promocion(int codigoProducto, float porcentaje, string descripcion);
    // Regresa el codigo del producto en promocion.
    int getCodigoProducto();
    // Regresa el porcentaje de descuento.
    float getPorcentaje();
    // Regresa el texto de la promocion.
    string getDescripcion();
    // Muestra la promocion en una linea.
    void mostrar();
};

#endif
