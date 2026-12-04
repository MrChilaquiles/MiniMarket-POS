#ifndef COLA_H
#define COLA_H

#include <iostream>
#include "Nodos.h"
using namespace std;

// Tema 3: Cola dinamica (FIFO). Fila de clientes en caja y BFS del grafo.
template <class T>
class Cola {
private:
    NodoSimple<T>* frente;
    NodoSimple<T>* final;
    int tam;
public:
    Cola() : frente(nullptr), final(nullptr), tam(0) {}
    ~Cola() { vaciar(); }
    Cola(const Cola&) = delete;
    Cola& operator=(const Cola&) = delete;

    void encolar(const T& x) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(x);
        if (estaVacia()) frente = nuevo;
        else final->setSig(nuevo);
        final = nuevo;
        tam++;
    }

    bool desencolar(T& x) {
        if (estaVacia()) return false;
        NodoSimple<T>* aux = frente;
        x = aux->getDato();
        frente = aux->getSig();
        if (frente == nullptr) final = nullptr;
        delete aux;
        tam--;
        return true;
    }

    T* verFrente() { return estaVacia() ? nullptr : &frente->getDato(); }
    bool estaVacia() const { return frente == nullptr; }
    int getTam() const { return tam; }

    void mostrar() const {
        if (estaVacia()) { cout << "  (fila vacia)\n"; return; }
        int i = 1;
        for (NodoSimple<T>* p = frente; p != nullptr; p = p->getSig()) {
            cout << "  " << i++ << ". ";
            p->getDato().mostrar();
        }
    }

    void vaciar() {
        while (frente != nullptr) {
            NodoSimple<T>* aux = frente;
            frente = frente->getSig();
            delete aux;
        }
        final = nullptr;
        tam = 0;
    }
};

#endif
