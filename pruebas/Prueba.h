#ifndef PRUEBA_H
#define PRUEBA_H

#include <iostream>
#include <string>
using namespace std;

static int pruebasOk = 0;
static int pruebasFalla = 0;

// Registra el resultado de una comprobacion e imprime OK o FALLA.
static void verificar(bool condicion, string descripcion) {
    if (condicion) {
        pruebasOk++;
        cout << "  [OK]    " << descripcion << "\n";
    } else {
        pruebasFalla++;
        cout << "  [FALLA] " << descripcion << "\n";
    }
}

// Imprime el resumen y regresa 0 si todo paso o 1 si hubo fallas.
static int resumen(string nombre) {
    cout << "  -> " << nombre << ": " << pruebasOk << " correctas, " << pruebasFalla << " fallidas\n\n";
    return pruebasFalla == 0 ? 0 : 1;
}

#endif
