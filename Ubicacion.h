#ifndef UBICACION_H
#define UBICACION_H

#include <string>
using namespace std;

// Lugar del almacen donde hay piezas de un producto (pasillo, rack y nivel)
class Ubicacion {
private:
    int vertice;        // vertice del grafo del almacen
    string pasillo;     // ej. "P2-R1-N3" (pasillo 2, rack 1, nivel 3)
    int existencia;     // piezas en esta ubicacion
public:
    Ubicacion();
    Ubicacion(int vertice, const string& pasillo, int existencia);

    int getVertice() const;
    string getPasillo() const;
    int getExistencia() const;
    void setVertice(int v);
    void setPasillo(const string& p);
    void setExistencia(int e);

    // codigoProducto|vertice|pasillo|existencia
    string aLinea(int codigoProducto) const;
};

#endif
