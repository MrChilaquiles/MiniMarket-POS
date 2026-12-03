#ifndef CAJERO_H
#define CAJERO_H

#include <string>
using namespace std;

class Cajero {
private:
    int id;
    string nombre;
public:
    // Crea un cajero vacio.
    Cajero();
    // Crea un cajero con su id y nombre.
    Cajero(int id, string nombre);
    // Regresa el id del cajero.
    int getId();
    // Regresa el nombre del cajero.
    string getNombre();
};

#endif
