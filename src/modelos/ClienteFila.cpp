#include "ClienteFila.h"

// Crea un cliente de fila vacio.
ClienteFila::ClienteFila() {
    turno = 0;
    nombre = "";
    folioMembresia = 0;
}

// Crea un cliente de fila con su turno, nombre y folio (0 si no tiene membresia).
ClienteFila::ClienteFila(int turno, string nombre, int folioMembresia) {
    this->turno = turno;
    this->nombre = nombre;
    this->folioMembresia = folioMembresia;
}

// Regresa el numero de turno de llegada.
int ClienteFila::getTurno() {
    return turno;
}

// Regresa el nombre del cliente.
string ClienteFila::getNombre() {
    return nombre;
}

// Regresa el folio de membresia (0 si no tiene).
int ClienteFila::getFolioMembresia() {
    return folioMembresia;
}

// Indica si el cliente dijo tener membresia.
bool ClienteFila::tieneMembresia() {
    return folioMembresia != 0;
}
