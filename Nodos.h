#ifndef NODOS_H
#define NODOS_H

// Nodo con un solo enlace (pila, cola y listas simples)
template <class T>
class NodoSimple {
private:
    T dato;
    NodoSimple<T>* sig;
public:
    NodoSimple() : dato(), sig(nullptr) {}
    NodoSimple(const T& d, NodoSimple<T>* s = nullptr) : dato(d), sig(s) {}
    T& getDato() { return dato; }
    const T& getDato() const { return dato; }
    void setDato(const T& d) { dato = d; }
    NodoSimple<T>* getSig() const { return sig; }
    void setSig(NodoSimple<T>* s) { sig = s; }
};

// Nodo con dos enlaces (listas dobles)
template <class T>
class NodoDoble {
private:
    T dato;
    NodoDoble<T>* sig;
    NodoDoble<T>* ant;
public:
    NodoDoble() : dato(), sig(nullptr), ant(nullptr) {}
    NodoDoble(const T& d) : dato(d), sig(nullptr), ant(nullptr) {}
    T& getDato() { return dato; }
    const T& getDato() const { return dato; }
    void setDato(const T& d) { dato = d; }
    NodoDoble<T>* getSig() const { return sig; }
    NodoDoble<T>* getAnt() const { return ant; }
    void setSig(NodoDoble<T>* s) { sig = s; }
    void setAnt(NodoDoble<T>* a) { ant = a; }
};

#endif
