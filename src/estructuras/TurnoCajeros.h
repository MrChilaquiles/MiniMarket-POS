#ifndef TURNOCAJEROS_H
#define TURNOCAJEROS_H

#include "../modelos/Cajero.h"

class NodoCajero {
private:
    Cajero dato;
public:
    // Crea un nodo con un cajero.
    NodoCajero(Cajero dato);
    // Regresa el cajero guardado en el nodo.
    Cajero getDato();
    NodoCajero *sig;
};

class TurnoCajeros {
private:
    NodoCajero *actual;
public:
    // Crea la rotacion de turnos vacia.
    TurnoCajeros();
    // Corta el ciclo y libera todos los nodos.
    ~TurnoCajeros();
    // Indica si no hay cajeros.
    bool vacia();
    // Inserta un cajero al final del ciclo (detras del actual); rechaza id repetido.
    bool insertar(Cajero c);
    // Elimina al cajero con ese id cuidando el caso de un solo nodo.
    bool eliminar(int id);
    // Pasa el turno al siguiente cajero del ciclo.
    void avanzarTurno();
    // Regresa al cajero en turno.
    bool getActual(Cajero &salida);
    // Busqueda lineal: da una vuelta completa comparando el nombre.
    bool buscarPorNombre(string nombre, Cajero &salida);
    // Copia los cajeros empezando por el actual y regresa cuantos hay.
    int obtenerTodos(Cajero arreglo[], int maximo);
    // Muestra el ciclo de turnos marcando al cajero actual.
    void mostrar();
};

#endif
