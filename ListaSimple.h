#ifndef LISTASIMPLE_H
#define LISTASIMPLE_H

#include <iostream>
#include <string>
#include "Nodos.h"
#include "Utilidades.h"
using namespace std;

/*
 * Listas simples propias. Los datos guardados (T) deben tener:
 *   int getClave() const   -> identificador para buscar/eliminar
 *   void mostrar() const   -> imprimir en pantalla
 *   string aLinea() const  -> registro con delimitadores para archivo
 */

// =====================================================================
// Tema 10: Lista simple LINEAL SIN encabezado  (carrito de compra)
// =====================================================================
template <class T>
class ListaSLSE {
private:
    NodoSimple<T>* primero;

    void copiarDe(const ListaSLSE<T>& otra) {
        for (NodoSimple<T>* p = otra.primero; p != nullptr; p = p->getSig())
            insertarFinal(p->getDato());
    }
public:
    ListaSLSE() : primero(nullptr) {}
    ListaSLSE(const ListaSLSE<T>& otra) : primero(nullptr) { copiarDe(otra); }
    ListaSLSE<T>& operator=(const ListaSLSE<T>& otra) {
        if (this != &otra) { vaciar(); copiarDe(otra); }
        return *this;
    }
    ~ListaSLSE() { vaciar(); }

    bool estaVacia() const { return primero == nullptr; }
    NodoSimple<T>* getPrimero() const { return primero; }

    void insertarFinal(const T& x) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(x);
        if (primero == nullptr) { primero = nuevo; return; }
        NodoSimple<T>* p = primero;
        while (p->getSig() != nullptr) p = p->getSig();
        p->setSig(nuevo);
    }

    T* buscar(int clave) {
        for (NodoSimple<T>* p = primero; p != nullptr; p = p->getSig())
            if (p->getDato().getClave() == clave) return &p->getDato();
        return nullptr;
    }

    // Elimina por clave; si copia != nullptr guarda ahi el dato eliminado
    bool eliminar(int clave, T* copia = nullptr) {
        NodoSimple<T>* ant = nullptr;
        NodoSimple<T>* p = primero;
        while (p != nullptr && p->getDato().getClave() != clave) {
            ant = p;
            p = p->getSig();
        }
        if (p == nullptr) return false;
        if (copia != nullptr) *copia = p->getDato();
        if (ant == nullptr) primero = p->getSig();
        else ant->setSig(p->getSig());
        delete p;
        return true;
    }

    int contar() const {
        int n = 0;
        for (NodoSimple<T>* p = primero; p != nullptr; p = p->getSig()) n++;
        return n;
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoSimple<T>* p = primero; p != nullptr; p = p->getSig())
            p->getDato().mostrar();
    }

    void vaciar() {
        while (primero != nullptr) {
            NodoSimple<T>* aux = primero;
            primero = primero->getSig();
            delete aux;
        }
    }
};

// =====================================================================
// Tema 11: Lista simple CIRCULAR SIN encabezado  (turnos de cajeros)
// Se guarda el ultimo nodo (ultimo->sig es el primero) y el turno actual
// =====================================================================
template <class T>
class ListaSCSE {
private:
    NodoSimple<T>* ultimo;
    NodoSimple<T>* actual;
    int tam;
public:
    ListaSCSE() : ultimo(nullptr), actual(nullptr), tam(0) {}
    ~ListaSCSE() { vaciar(); }
    ListaSCSE(const ListaSCSE&) = delete;
    ListaSCSE& operator=(const ListaSCSE&) = delete;

    bool estaVacia() const { return ultimo == nullptr; }
    int getTam() const { return tam; }

    void insertar(const T& x) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(x);
        if (estaVacia()) {
            nuevo->setSig(nuevo);
            ultimo = actual = nuevo;
        } else {
            nuevo->setSig(ultimo->getSig());
            ultimo->setSig(nuevo);
            ultimo = nuevo;
        }
        tam++;
    }

    // Avanza el turno: el siguiente nodo pasa a ser el actual (ciclico)
    void avanzar() { if (actual != nullptr) actual = actual->getSig(); }
    T* getActual() { return actual ? &actual->getDato() : nullptr; }

    T* buscar(int clave) {
        if (estaVacia()) return nullptr;
        NodoSimple<T>* p = ultimo->getSig();
        do {
            if (p->getDato().getClave() == clave) return &p->getDato();
            p = p->getSig();
        } while (p != ultimo->getSig());
        return nullptr;
    }

    // Tema 7: busqueda lineal por nombre (recorre una vuelta completa)
    T* buscarPorNombre(const string& texto) {
        if (estaVacia()) return nullptr;
        NodoSimple<T>* p = ultimo->getSig();
        do {
            if (contieneTexto(p->getDato().getNombre(), texto)) return &p->getDato();
            p = p->getSig();
        } while (p != ultimo->getSig());
        return nullptr;
    }

    bool eliminar(int clave) {
        if (estaVacia()) return false;
        NodoSimple<T>* ant = ultimo;
        NodoSimple<T>* p = ultimo->getSig();
        for (int i = 0; i < tam; i++) {
            if (p->getDato().getClave() == clave) {
                if (tam == 1) {
                    ultimo = actual = nullptr;
                } else {
                    ant->setSig(p->getSig());
                    if (p == ultimo) ultimo = ant;
                    if (p == actual) actual = p->getSig();
                }
                delete p;
                tam--;
                return true;
            }
            ant = p;
            p = p->getSig();
        }
        return false;
    }

    // Muestra una vuelta empezando por el turno activo
    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        NodoSimple<T>* p = actual;
        do {
            cout << (p == actual ? "  -> " : "     ");
            p->getDato().mostrar();
            p = p->getSig();
        } while (p != actual);
    }

    // Guarda empezando por el actual, asi al cargar el turno se conserva
    void guardar(ostream& f) const {
        if (estaVacia()) return;
        NodoSimple<T>* p = actual;
        do {
            f << p->getDato().aLinea() << "\n";
            p = p->getSig();
        } while (p != actual);
    }

    void vaciar() {
        while (!estaVacia()) eliminar(ultimo->getDato().getClave());
    }
};

// =====================================================================
// Tema 14: Lista simple LINEAL CON encabezado  (proveedores)
// El encabezado guarda el total de nodos, el primero y el ultimo.
// =====================================================================
template <class T>
class EncabezadoSimple {
private:
    int total;
    NodoSimple<T>* primero;
    NodoSimple<T>* ultimo;
public:
    EncabezadoSimple() : total(0), primero(nullptr), ultimo(nullptr) {}
    int getTotal() const { return total; }
    NodoSimple<T>* getPrimero() const { return primero; }
    NodoSimple<T>* getUltimo() const { return ultimo; }
    void setTotal(int t) { total = t; }
    void setPrimero(NodoSimple<T>* p) { primero = p; }
    void setUltimo(NodoSimple<T>* u) { ultimo = u; }
};

template <class T>
class ListaSLCE {
private:
    EncabezadoSimple<T> cab;
public:
    ListaSLCE() {}
    ~ListaSLCE() { vaciar(); }
    ListaSLCE(const ListaSLCE&) = delete;
    ListaSLCE& operator=(const ListaSLCE&) = delete;

    bool estaVacia() const { return cab.getTotal() == 0; }
    int getTotal() const { return cab.getTotal(); }
    const EncabezadoSimple<T>& getEncabezado() const { return cab; }

    // Insercion al final en O(1) gracias al puntero 'ultimo' del encabezado
    void insertar(const T& x) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(x);
        if (estaVacia()) cab.setPrimero(nuevo);
        else cab.getUltimo()->setSig(nuevo);
        cab.setUltimo(nuevo);
        cab.setTotal(cab.getTotal() + 1);
    }

    T* buscar(int clave) {
        for (NodoSimple<T>* p = cab.getPrimero(); p != nullptr; p = p->getSig())
            if (p->getDato().getClave() == clave) return &p->getDato();
        return nullptr;
    }

    bool eliminar(int clave) {
        NodoSimple<T>* ant = nullptr;
        NodoSimple<T>* p = cab.getPrimero();
        while (p != nullptr && p->getDato().getClave() != clave) {
            ant = p;
            p = p->getSig();
        }
        if (p == nullptr) return false;
        if (ant == nullptr) cab.setPrimero(p->getSig());
        else ant->setSig(p->getSig());
        if (p == cab.getUltimo()) cab.setUltimo(ant);
        delete p;
        cab.setTotal(cab.getTotal() - 1);
        return true;
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoSimple<T>* p = cab.getPrimero(); p != nullptr; p = p->getSig())
            p->getDato().mostrar();
    }

    void guardar(ostream& f) const {
        for (NodoSimple<T>* p = cab.getPrimero(); p != nullptr; p = p->getSig())
            f << p->getDato().aLinea() << "\n";
    }

    void vaciar() {
        NodoSimple<T>* p = cab.getPrimero();
        while (p != nullptr) {
            NodoSimple<T>* aux = p;
            p = p->getSig();
            delete aux;
        }
        cab.setPrimero(nullptr);
        cab.setUltimo(nullptr);
        cab.setTotal(0);
    }
};

// =====================================================================
// Tema 15: Lista simple CIRCULAR CON encabezado  (entregas a domicilio)
// El nodo cabecera no guarda datos; el ultimo nodo apunta a la cabecera.
// =====================================================================
template <class T>
class ListaSCCE {
private:
    NodoSimple<T>* cabecera;
    NodoSimple<T>* ultimo;
    NodoSimple<T>* actual;
    int tam;
public:
    ListaSCCE() : tam(0) {
        cabecera = new NodoSimple<T>();
        cabecera->setSig(cabecera);
        ultimo = cabecera;
        actual = nullptr;
    }
    ~ListaSCCE() { vaciar(); delete cabecera; }
    ListaSCCE(const ListaSCCE&) = delete;
    ListaSCCE& operator=(const ListaSCCE&) = delete;

    bool estaVacia() const { return cabecera->getSig() == cabecera; }
    int getTam() const { return tam; }
    NodoSimple<T>* getCabecera() const { return cabecera; }

    void insertar(const T& x) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(x, cabecera);
        ultimo->setSig(nuevo);
        ultimo = nuevo;
        if (actual == nullptr) actual = nuevo;
        tam++;
    }

    T* getActual() { return actual ? &actual->getDato() : nullptr; }

    // Siguiente entrega: al llegar a la cabecera se brinca al primero
    void siguiente() {
        if (actual == nullptr) return;
        actual = actual->getSig();
        if (actual == cabecera) actual = cabecera->getSig();
    }

    T* buscar(int clave) {
        for (NodoSimple<T>* p = cabecera->getSig(); p != cabecera; p = p->getSig())
            if (p->getDato().getClave() == clave) return &p->getDato();
        return nullptr;
    }

    bool eliminar(int clave) {
        NodoSimple<T>* ant = cabecera;
        NodoSimple<T>* p = cabecera->getSig();
        while (p != cabecera && p->getDato().getClave() != clave) {
            ant = p;
            p = p->getSig();
        }
        if (p == cabecera) return false;
        ant->setSig(p->getSig());
        if (p == ultimo) ultimo = ant;
        if (p == actual) {
            actual = p->getSig();
            if (actual == cabecera) actual = cabecera->getSig();
        }
        delete p;
        tam--;
        if (tam == 0) actual = nullptr;
        return true;
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoSimple<T>* p = cabecera->getSig(); p != cabecera; p = p->getSig()) {
            cout << (p == actual ? "  -> " : "     ");
            p->getDato().mostrar();
        }
    }

    void guardar(ostream& f) const {
        for (NodoSimple<T>* p = cabecera->getSig(); p != cabecera; p = p->getSig())
            f << p->getDato().aLinea() << "\n";
    }

    void vaciar() {
        NodoSimple<T>* p = cabecera->getSig();
        while (p != cabecera) {
            NodoSimple<T>* aux = p;
            p = p->getSig();
            delete aux;
        }
        cabecera->setSig(cabecera);
        ultimo = cabecera;
        actual = nullptr;
        tam = 0;
    }
};

#endif
