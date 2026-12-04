#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
using namespace std;

// Cliente con membresia (se guarda en el ABB y en clientes.txt)
class Cliente {
private:
    int folio;          // 5 digitos
    string nombre;
    string telefono;
    float descuento;    // porcentaje, ej. 5 = 5%
public:
    Cliente();
    Cliente(int folio, const string& nombre, const string& telefono, float descuento);

    int getFolio() const;
    string getNombre() const;
    string getTelefono() const;
    float getDescuento() const;
    void setNombre(const string& n);
    void setTelefono(const string& t);
    void setDescuento(float d);

    void mostrar() const;
    string aLinea() const;   // folio|nombre|telefono|descuento
};

#endif
