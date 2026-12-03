#ifndef PROVEEDOR_H
#define PROVEEDOR_H

#include <string>
using namespace std;

class Proveedor {
private:
    int id;
    string nombre;
    string empresa;
    string telefono;
public:
    // Crea un proveedor vacio.
    Proveedor();
    // Crea un proveedor con todos sus datos.
    Proveedor(int id, string nombre, string empresa, string telefono);
    // Regresa el id del proveedor.
    int getId();
    // Regresa el nombre del contacto.
    string getNombre();
    // Regresa la empresa del proveedor.
    string getEmpresa();
    // Regresa el telefono del proveedor.
    string getTelefono();
    // Muestra los datos del proveedor en una linea.
    void mostrar();
};

#endif
