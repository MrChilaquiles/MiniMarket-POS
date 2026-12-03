#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
using namespace std;

class Cliente {
private:
    int folio;
    string nombre;
    string telefono;
    float descuento;
public:
    // Crea un cliente vacio.
    Cliente();
    // Crea un cliente con membresia con todos sus datos.
    Cliente(int folio, string nombre, string telefono, float descuento);
    // Regresa el folio de membresia.
    int getFolio();
    // Regresa el nombre del cliente.
    string getNombre();
    // Regresa el telefono del cliente.
    string getTelefono();
    // Regresa el porcentaje de descuento de la membresia.
    float getDescuento();
    // Cambia el nombre del cliente.
    void setNombre(string nombre);
    // Cambia el telefono del cliente.
    void setTelefono(string telefono);
    // Cambia el porcentaje de descuento de la membresia.
    void setDescuento(float descuento);
    // Muestra los datos del cliente en una linea.
    void mostrar();
};

#endif
