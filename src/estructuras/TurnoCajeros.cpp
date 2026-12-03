#include "TurnoCajeros.h"
#include "../util/Utilidades.h"
#include <iostream>
#include <cstddef>

// Crea un nodo con un cajero.
NodoCajero::NodoCajero(Cajero dato) {
    this->dato = dato;
    sig = NULL;
}

// Regresa el cajero guardado en el nodo.
Cajero NodoCajero::getDato() {
    return dato;
}

// Crea la rotacion de turnos vacia.
TurnoCajeros::TurnoCajeros() {
    actual = NULL;
}

// Corta el ciclo y libera todos los nodos.
TurnoCajeros::~TurnoCajeros() {
    if (vacia()) {
        return;
    }
    NodoCajero *aux = actual->sig;
    actual->sig = NULL;
    while (aux != NULL) {
        NodoCajero *borrar = aux;
        aux = aux->sig;
        delete(borrar);
    }
    actual = NULL;
}

// Indica si no hay cajeros.
bool TurnoCajeros::vacia() {
    return actual == NULL;
}

// Inserta un cajero al final del ciclo (detras del actual); rechaza id repetido.
bool TurnoCajeros::insertar(Cajero c) {
    NodoCajero *nuevo = new NodoCajero(c);
    if (vacia()) {
        nuevo->sig = nuevo;
        actual = nuevo;
        return true;
    }
    NodoCajero *aux = actual;
    do {
        if (aux->getDato().getId() == c.getId()) {
            delete(nuevo);
            return false;
        }
        aux = aux->sig;
    } while (aux != actual);
    NodoCajero *ultimo = actual;
    while (ultimo->sig != actual) {
        ultimo = ultimo->sig;
    }
    ultimo->sig = nuevo;
    nuevo->sig = actual;
    return true;
}

// Elimina al cajero con ese id cuidando el caso de un solo nodo.
bool TurnoCajeros::eliminar(int id) {
    if (vacia()) {
        return false;
    }
    NodoCajero *anterior = actual;
    NodoCajero *aux = actual->sig;
    do {
        if (aux->getDato().getId() == id) {
            if (aux == anterior) {
                actual = NULL;
            } else {
                anterior->sig = aux->sig;
                if (aux == actual) {
                    actual = aux->sig;
                }
            }
            delete(aux);
            return true;
        }
        anterior = aux;
        aux = aux->sig;
    } while (anterior != actual);
    return false;
}

// Pasa el turno al siguiente cajero del ciclo.
void TurnoCajeros::avanzarTurno() {
    if (!vacia()) {
        actual = actual->sig;
    }
}

// Regresa al cajero en turno.
bool TurnoCajeros::getActual(Cajero &salida) {
    if (vacia()) {
        return false;
    }
    salida = actual->getDato();
    return true;
}

// Busqueda lineal: da una vuelta completa comparando el nombre.
bool TurnoCajeros::buscarPorNombre(string nombre, Cajero &salida) {
    if (vacia()) {
        return false;
    }
    NodoCajero *aux = actual;
    do {
        if (aMinusculas(aux->getDato().getNombre()) == aMinusculas(nombre)) {
            salida = aux->getDato();
            return true;
        }
        aux = aux->sig;
    } while (aux != actual);
    return false;
}

// Copia los cajeros empezando por el actual y regresa cuantos hay.
int TurnoCajeros::obtenerTodos(Cajero arreglo[], int maximo) {
    int n = 0;
    if (vacia()) {
        return 0;
    }
    NodoCajero *aux = actual;
    do {
        if (n < maximo) {
            arreglo[n++] = aux->getDato();
        }
        aux = aux->sig;
    } while (aux != actual);
    return n;
}

// Muestra el ciclo de turnos marcando al cajero actual.
void TurnoCajeros::mostrar() {
    if (vacia()) {
        cout << "\t!!! NO HAY CAJEROS !!!\n";
        return;
    }
    NodoCajero *aux = actual;
    do {
        cout << "  " << (aux == actual ? "-> " : "   ") << aux->getDato().getId()
             << "  " << aux->getDato().getNombre() << "\n";
        aux = aux->sig;
    } while (aux != actual);
    cout << "  (despues del ultimo regresa al primero)\n";
}
