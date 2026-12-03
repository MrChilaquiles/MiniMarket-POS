#ifndef COLACLIENTES_H
#define COLACLIENTES_H

#include "../modelos/ClienteFila.h"

class NodoClienteFila {
private:
    ClienteFila dato;
public:
    // Crea un nodo de la cola con un cliente.
    NodoClienteFila(ClienteFila dato);
    // Regresa el cliente guardado en el nodo.
    ClienteFila getDato();
    NodoClienteFila *sig;
};

class ColaClientes {
private:
    NodoClienteFila *frente;
    NodoClienteFila *final;
    int contadorTurnos;
    int total;
public:
    // Crea una cola vacia.
    ColaClientes();
    // Libera todos los nodos de la cola.
    ~ColaClientes();
    // Indica si no hay clientes formados.
    bool vacia();
    // Forma un cliente al final de la fila con el siguiente numero de turno.
    void encolar(string nombre, int folioMembresia);
    // Saca al cliente del frente y lo regresa en salida; false si esta vacia.
    bool desencolar(ClienteFila &salida);
    // Consulta al cliente del frente sin sacarlo.
    bool verFrente(ClienteFila &salida);
    // Regresa cuantos clientes hay formados.
    int getTotal();
    // Muestra la fila del frente al final.
    void mostrar();
};

#endif
