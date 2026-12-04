#ifndef LISTADOBLE_H
#define LISTADOBLE_H

#include <iostream>
#include "Nodos.h"
using namespace std;

/*
 * Listas dobles propias. Los datos (T) deben tener getClave(), mostrar()
 * y aLinea() (igual que en ListaSimple.h).
 */

// =====================================================================
// Tema 12: Lista doble LINEAL SIN encabezado  (historial de tickets)
// =====================================================================
template <class T>
class ListaDLSE {
private:
    NodoDoble<T>* primero;
    NodoDoble<T>* ultimo;
    NodoDoble<T>* actual;   // ticket que se esta viendo
    int tam;
public:
    ListaDLSE() : primero(nullptr), ultimo(nullptr), actual(nullptr), tam(0) {}
    ~ListaDLSE() { vaciar(); }
    ListaDLSE(const ListaDLSE&) = delete;
    ListaDLSE& operator=(const ListaDLSE&) = delete;

    bool estaVacia() const { return primero == nullptr; }
    int getTam() const { return tam; }
    NodoDoble<T>* getPrimero() const { return primero; }

    // Inserta al final; el nuevo queda como actual (ticket mas reciente)
    void insertarFinal(const T& x) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(x);
        if (estaVacia()) primero = nuevo;
        else {
            ultimo->setSig(nuevo);
            nuevo->setAnt(ultimo);
        }
        ultimo = nuevo;
        actual = nuevo;
        tam++;
    }

    T* getActual() { return actual ? &actual->getDato() : nullptr; }

    bool siguiente() {
        if (actual == nullptr || actual->getSig() == nullptr) return false;
        actual = actual->getSig();
        return true;
    }
    bool anterior() {
        if (actual == nullptr || actual->getAnt() == nullptr) return false;
        actual = actual->getAnt();
        return true;
    }
    void irPrimero() { actual = primero; }
    void irUltimo() { actual = ultimo; }

    // Posicion (1..tam) del actual, para mostrar "ticket 3 de 7"
    int posicionActual() const {
        int i = 1;
        for (NodoDoble<T>* p = primero; p != nullptr; p = p->getSig(), i++)
            if (p == actual) return i;
        return 0;
    }

    T* buscar(int clave) {
        for (NodoDoble<T>* p = primero; p != nullptr; p = p->getSig())
            if (p->getDato().getClave() == clave) return &p->getDato();
        return nullptr;
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoDoble<T>* p = primero; p != nullptr; p = p->getSig())
            p->getDato().mostrar();
    }

    void mostrarInverso() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoDoble<T>* p = ultimo; p != nullptr; p = p->getAnt())
            p->getDato().mostrar();
    }

    void vaciar() {
        while (primero != nullptr) {
            NodoDoble<T>* aux = primero;
            primero = primero->getSig();
            delete aux;
        }
        ultimo = actual = nullptr;
        tam = 0;
    }
};

// =====================================================================
// Tema 13: Lista doble CIRCULAR SIN encabezado  (carrusel de promociones)
// =====================================================================
template <class T>
class ListaDCSE {
private:
    NodoDoble<T>* primero;
    NodoDoble<T>* actual;
    int tam;
public:
    ListaDCSE() : primero(nullptr), actual(nullptr), tam(0) {}
    ~ListaDCSE() { vaciar(); }
    ListaDCSE(const ListaDCSE&) = delete;
    ListaDCSE& operator=(const ListaDCSE&) = delete;

    bool estaVacia() const { return primero == nullptr; }
    int getTam() const { return tam; }

    // Inserta al final (antes del primero, porque es circular)
    void insertar(const T& x) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(x);
        if (estaVacia()) {
            nuevo->setSig(nuevo);
            nuevo->setAnt(nuevo);
            primero = actual = nuevo;
        } else {
            NodoDoble<T>* ult = primero->getAnt();
            nuevo->setSig(primero);
            nuevo->setAnt(ult);
            ult->setSig(nuevo);
            primero->setAnt(nuevo);
        }
        tam++;
    }

    T* getActual() { return actual ? &actual->getDato() : nullptr; }
    void siguiente() { if (actual) actual = actual->getSig(); }
    void anterior() { if (actual) actual = actual->getAnt(); }

    T* buscar(int clave) {
        if (estaVacia()) return nullptr;
        NodoDoble<T>* p = primero;
        do {
            if (p->getDato().getClave() == clave) return &p->getDato();
            p = p->getSig();
        } while (p != primero);
        return nullptr;
    }

    bool eliminar(int clave) {
        if (estaVacia()) return false;
        NodoDoble<T>* p = primero;
        do {
            if (p->getDato().getClave() == clave) {
                if (tam == 1) {
                    primero = actual = nullptr;
                } else {
                    p->getAnt()->setSig(p->getSig());
                    p->getSig()->setAnt(p->getAnt());
                    if (p == primero) primero = p->getSig();
                    if (p == actual) actual = p->getSig();
                }
                delete p;
                tam--;
                return true;
            }
            p = p->getSig();
        } while (p != primero);
        return false;
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        NodoDoble<T>* p = primero;
        do {
            cout << (p == actual ? "  -> " : "     ");
            p->getDato().mostrar();
            p = p->getSig();
        } while (p != primero);
    }

    void guardar(ostream& f) const {
        if (estaVacia()) return;
        NodoDoble<T>* p = primero;
        do {
            f << p->getDato().aLinea() << "\n";
            p = p->getSig();
        } while (p != primero);
    }

    void vaciar() {
        while (!estaVacia()) eliminar(primero->getDato().getClave());
    }
};

// =====================================================================
// Tema 16: Lista doble LINEAL CON encabezado  (categorias de productos)
// La cabecera no guarda datos: cabecera->sig es el primero y
// primero->ant es la cabecera. Se inserta ordenado por clave.
// =====================================================================
template <class T>
class ListaDLCE {
private:
    NodoDoble<T>* cabecera;
    NodoDoble<T>* ultimo;
    NodoDoble<T>* actual;
    int tam;
public:
    ListaDLCE() : tam(0) {
        cabecera = new NodoDoble<T>();
        ultimo = cabecera;
        actual = nullptr;
    }
    ~ListaDLCE() { vaciar(); delete cabecera; }
    ListaDLCE(const ListaDLCE&) = delete;
    ListaDLCE& operator=(const ListaDLCE&) = delete;

    bool estaVacia() const { return cabecera->getSig() == nullptr; }
    int getTam() const { return tam; }

    // Con cabecera no hay caso especial para insertar al inicio
    void insertarOrdenado(const T& x) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(x);
        NodoDoble<T>* p = cabecera;
        while (p->getSig() != nullptr && p->getSig()->getDato().getClave() < x.getClave())
            p = p->getSig();
        nuevo->setSig(p->getSig());
        nuevo->setAnt(p);
        if (p->getSig() != nullptr) p->getSig()->setAnt(nuevo);
        else ultimo = nuevo;
        p->setSig(nuevo);
        if (actual == nullptr) actual = nuevo;
        tam++;
    }

    T* getActual() { return actual ? &actual->getDato() : nullptr; }

    bool siguiente() {
        if (actual == nullptr || actual->getSig() == nullptr) return false;
        actual = actual->getSig();
        return true;
    }
    bool anterior() {
        if (actual == nullptr || actual->getAnt() == cabecera) return false;
        actual = actual->getAnt();
        return true;
    }

    T* buscar(int clave) {
        for (NodoDoble<T>* p = cabecera->getSig(); p != nullptr; p = p->getSig())
            if (p->getDato().getClave() == clave) return &p->getDato();
        return nullptr;
    }

    bool eliminar(int clave) {
        NodoDoble<T>* p = cabecera->getSig();
        while (p != nullptr && p->getDato().getClave() != clave) p = p->getSig();
        if (p == nullptr) return false;
        p->getAnt()->setSig(p->getSig());
        if (p->getSig() != nullptr) p->getSig()->setAnt(p->getAnt());
        else ultimo = p->getAnt();
        if (p == actual) {
            if (p->getSig() != nullptr) actual = p->getSig();
            else if (p->getAnt() != cabecera) actual = p->getAnt();
            else actual = nullptr;
        }
        delete p;
        tam--;
        return true;
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoDoble<T>* p = cabecera->getSig(); p != nullptr; p = p->getSig()) {
            cout << (p == actual ? "  -> " : "     ");
            p->getDato().mostrar();
        }
    }

    void guardar(ostream& f) const {
        for (NodoDoble<T>* p = cabecera->getSig(); p != nullptr; p = p->getSig())
            f << p->getDato().aLinea() << "\n";
    }

    void vaciar() {
        NodoDoble<T>* p = cabecera->getSig();
        while (p != nullptr) {
            NodoDoble<T>* aux = p;
            p = p->getSig();
            delete aux;
        }
        cabecera->setSig(nullptr);
        ultimo = cabecera;
        actual = nullptr;
        tam = 0;
    }
};

// =====================================================================
// Tema 17: Lista doble CIRCULAR CON encabezado  (ruta de surtido)
// cabecera->sig = primera parada, cabecera->ant = ultima parada.
// =====================================================================
template <class T>
class ListaDCCE {
private:
    NodoDoble<T>* cabecera;
    NodoDoble<T>* actual;
    int tam;
public:
    ListaDCCE() : actual(nullptr), tam(0) {
        cabecera = new NodoDoble<T>();
        cabecera->setSig(cabecera);
        cabecera->setAnt(cabecera);
    }
    ~ListaDCCE() { vaciar(); delete cabecera; }
    ListaDCCE(const ListaDCCE&) = delete;
    ListaDCCE& operator=(const ListaDCCE&) = delete;

    bool estaVacia() const { return cabecera->getSig() == cabecera; }
    int getTam() const { return tam; }
    NodoDoble<T>* getCabecera() const { return cabecera; }

    // Insertar parada al final (justo antes de la cabecera)
    void insertarFinal(const T& x) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(x);
        NodoDoble<T>* ult = cabecera->getAnt();
        nuevo->setSig(cabecera);
        nuevo->setAnt(ult);
        ult->setSig(nuevo);
        cabecera->setAnt(nuevo);
        if (actual == nullptr) actual = nuevo;
        tam++;
    }

    T* getActual() { return actual ? &actual->getDato() : nullptr; }
    void irPrimero() { actual = estaVacia() ? nullptr : cabecera->getSig(); }

    // Avanzar / retroceder de forma ciclica, saltando la cabecera
    void siguiente() {
        if (actual == nullptr) return;
        actual = actual->getSig();
        if (actual == cabecera) actual = cabecera->getSig();
    }
    void anterior() {
        if (actual == nullptr) return;
        actual = actual->getAnt();
        if (actual == cabecera) actual = cabecera->getAnt();
    }

    void mostrar() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoDoble<T>* p = cabecera->getSig(); p != cabecera; p = p->getSig())
            p->getDato().mostrar();
    }

    void mostrarInverso() const {
        if (estaVacia()) { cout << "  (vacia)\n"; return; }
        for (NodoDoble<T>* p = cabecera->getAnt(); p != cabecera; p = p->getAnt())
            p->getDato().mostrar();
    }

    void vaciar() {
        NodoDoble<T>* p = cabecera->getSig();
        while (p != cabecera) {
            NodoDoble<T>* aux = p;
            p = p->getSig();
            delete aux;
        }
        cabecera->setSig(cabecera);
        cabecera->setAnt(cabecera);
        actual = nullptr;
        tam = 0;
    }
};

#endif
