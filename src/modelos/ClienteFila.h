#ifndef CLIENTEFILA_H
#define CLIENTEFILA_H

#include <string>
using namespace std;

class ClienteFila {
private:
    int turno;
    string nombre;
    int folioMembresia;
public:
    // Crea un cliente de fila vacio.
    ClienteFila();
    // Crea un cliente de fila con su turno, nombre y folio (0 si no tiene membresia).
    ClienteFila(int turno, string nombre, int folioMembresia);
    // Regresa el numero de turno de llegada.
    int getTurno();
    // Regresa el nombre del cliente.
    string getNombre();
    // Regresa el folio de membresia (0 si no tiene).
    int getFolioMembresia();
    // Indica si el cliente dijo tener membresia.
    bool tieneMembresia();
};

#endif
