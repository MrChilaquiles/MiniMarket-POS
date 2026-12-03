#ifndef ARCHIVOVENTASCD_H
#define ARCHIVOVENTASCD_H

#include <fstream>
#include <string>
#include "../modelos/Venta.h"
#include "../estructuras/HistorialVentas.h"
using namespace std;

class ArchivoVentasCD {
private:
    // Escribe la longitud del texto (int) y despues sus caracteres.
    void escribirTexto(ofstream &arch, string texto);
    // Lee la longitud (int) y despues esa cantidad de caracteres.
    string leerTexto(ifstream &arch);
    // Lee una venta completa; regresa NULL si se llego al fin del archivo.
    Venta* leerVenta(ifstream &arch);
public:
    // Agrega una venta al final del archivo con campos de contador de caracteres.
    bool guardarVenta(Venta &v);
    // Lee todas las ventas e inserta en el historial las que tengan esa fecha.
    int cargarDelDia(string fecha, HistorialVentas &historial);
    // Recorre el archivo y regresa el mayor folio + 1 (1 si no existe).
    int siguienteFolio();
};

#endif
