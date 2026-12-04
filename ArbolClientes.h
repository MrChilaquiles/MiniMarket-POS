#ifndef ARBOLCLIENTES_H
#define ARBOLCLIENTES_H

#include <iostream>
#include "Cliente.h"
using namespace std;

// Tema 20: Arbol binario de busqueda de clientes, ordenado por folio
class NodoArbol {
private:
    Cliente dato;
    NodoArbol* izq;
    NodoArbol* der;
public:
    NodoArbol(const Cliente& c) : dato(c), izq(nullptr), der(nullptr) {}
    Cliente& getDato() { return dato; }
    void setDato(const Cliente& c) { dato = c; }
    NodoArbol*& getIzq() { return izq; }   // por referencia para insertar/eliminar
    NodoArbol*& getDer() { return der; }
};

class ArbolClientes {
private:
    NodoArbol* raiz;
    int total;

    bool insertar(NodoArbol*& nodo, const Cliente& c) {
        if (nodo == nullptr) { nodo = new NodoArbol(c); return true; }
        if (c.getFolio() == nodo->getDato().getFolio()) return false;   // folio repetido
        if (c.getFolio() < nodo->getDato().getFolio()) return insertar(nodo->getIzq(), c);
        return insertar(nodo->getDer(), c);
    }

    void inorden(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        inorden(nodo->getIzq());
        nodo->getDato().mostrar();
        inorden(nodo->getDer());
    }

    // Preorden: al volver a cargar se reconstruye el mismo arbol
    void preorden(NodoArbol* nodo, ostream& f) const {
        if (nodo == nullptr) return;
        f << nodo->getDato().aLinea() << "\n";
        preorden(nodo->getIzq(), f);
        preorden(nodo->getDer(), f);
    }

    bool eliminar(NodoArbol*& nodo, int folio) {
        if (nodo == nullptr) return false;
        if (folio < nodo->getDato().getFolio()) return eliminar(nodo->getIzq(), folio);
        if (folio > nodo->getDato().getFolio()) return eliminar(nodo->getDer(), folio);
        // encontrado
        if (nodo->getIzq() == nullptr || nodo->getDer() == nullptr) {
            NodoArbol* aux = nodo;
            nodo = (nodo->getIzq() != nullptr) ? nodo->getIzq() : nodo->getDer();
            delete aux;
            return true;
        }
        // dos hijos: se reemplaza por el menor del subarbol derecho
        NodoArbol* menor = nodo->getDer();
        while (menor->getIzq() != nullptr) menor = menor->getIzq();
        nodo->setDato(menor->getDato());
        return eliminar(nodo->getDer(), menor->getDato().getFolio());
    }

    int altura(NodoArbol* nodo) const {
        if (nodo == nullptr) return 0;
        int a = altura(nodo->getIzq()), b = altura(nodo->getDer());
        return 1 + (a > b ? a : b);
    }

    void destruir(NodoArbol*& nodo) {
        if (nodo == nullptr) return;
        destruir(nodo->getIzq());
        destruir(nodo->getDer());
        delete nodo;
        nodo = nullptr;
    }

public:
    ArbolClientes() : raiz(nullptr), total(0) {}
    ~ArbolClientes() { destruir(raiz); }
    ArbolClientes(const ArbolClientes&) = delete;
    ArbolClientes& operator=(const ArbolClientes&) = delete;

    bool insertar(const Cliente& c) {
        if (!insertar(raiz, c)) return false;
        total++;
        return true;
    }

    // Busqueda iterativa: izquierda si es menor, derecha si es mayor
    Cliente* buscar(int folio) {
        NodoArbol* p = raiz;
        while (p != nullptr) {
            if (folio == p->getDato().getFolio()) return &p->getDato();
            p = (folio < p->getDato().getFolio()) ? p->getIzq() : p->getDer();
        }
        return nullptr;
    }

    bool eliminar(int folio) {
        if (!eliminar(raiz, folio)) return false;
        total--;
        return true;
    }

    void mostrarInorden() const {
        if (raiz == nullptr) { cout << "  (sin clientes)\n"; return; }
        inorden(raiz);
    }

    void guardarPreorden(ostream& f) const { preorden(raiz, f); }
    int getTotal() const { return total; }
    int getAltura() const { return altura(raiz); }
    bool estaVacio() const { return raiz == nullptr; }
};

#endif
