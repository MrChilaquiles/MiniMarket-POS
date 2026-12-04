#ifndef PILA_H
#define PILA_H

#include "Nodos.h"

// Tema 2: Pila dinamica (LIFO). Se usa para deshacer acciones del carrito.
template <class T>
class Pila {
private:
    NodoSimple<T>* tope;
    int tam;
public:
    Pila() : tope(nullptr), tam(0) {}
    ~Pila() { vaciar(); }
    Pila(const Pila&) = delete;
    Pila& operator=(const Pila&) = delete;

    void push(const T& x) {
        tope = new NodoSimple<T>(x, tope);
        tam++;
    }

    bool pop(T& x) {
        if (estaVacia()) return false;
        NodoSimple<T>* aux = tope;
        x = aux->getDato();
        tope = aux->getSig();
        delete aux;
        tam--;
        return true;
    }

    T* verTope() { return estaVacia() ? nullptr : &tope->getDato(); }
    bool estaVacia() const { return tope == nullptr; }
    int getTam() const { return tam; }

    void vaciar() {
        while (tope != nullptr) {
            NodoSimple<T>* aux = tope;
            tope = tope->getSig();
            delete aux;
        }
        tam = 0;
    }
};

#endif
