#include "Ubicacion.h"

Ubicacion::Ubicacion() : vertice(-1), pasillo(""), existencia(0) {}

Ubicacion::Ubicacion(int vertice, const string& pasillo, int existencia)
    : vertice(vertice), pasillo(pasillo), existencia(existencia) {}

int Ubicacion::getVertice() const { return vertice; }
string Ubicacion::getPasillo() const { return pasillo; }
int Ubicacion::getExistencia() const { return existencia; }
void Ubicacion::setVertice(int v) { vertice = v; }
void Ubicacion::setPasillo(const string& p) { pasillo = p; }
void Ubicacion::setExistencia(int e) { existencia = e; }

string Ubicacion::aLinea(int codigoProducto) const {
    return to_string(codigoProducto) + "|" + to_string(vertice) + "|" + pasillo + "|" + to_string(existencia);
}
