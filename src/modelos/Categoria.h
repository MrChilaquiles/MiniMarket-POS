#ifndef CATEGORIA_H
#define CATEGORIA_H

#include <string>
using namespace std;

class Categoria {
private:
    int id;
    string nombre;
public:
    // Crea una categoria vacia.
    Categoria();
    // Crea una categoria con su id y nombre.
    Categoria(int id, string nombre);
    // Regresa el id de la categoria.
    int getId();
    // Regresa el nombre de la categoria.
    string getNombre();
    // Cambia el nombre de la categoria.
    void setNombre(string nombre);
};

#endif
