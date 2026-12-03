#include "GrafoRelacionados.h"
#include <iostream>
#include <cstddef>

// Crea una arista hacia un producto con su peso.
NodoArista::NodoArista(int destino, int peso) {
    this->destino = destino;
    this->peso = peso;
    sig = NULL;
}

// Regresa el codigo del producto vecino.
int NodoArista::getDestino() {
    return destino;
}

// Regresa cuantas veces se compraron juntos.
int NodoArista::getPeso() {
    return peso;
}

// Suma al peso de la arista.
void NodoArista::incrementar(int cuanto) {
    peso += cuanto;
}

// Crea un vertice para un producto sin vecinos.
NodoVertice::NodoVertice(int codigo) {
    this->codigo = codigo;
    aristas = NULL;
    sig = NULL;
}

// Regresa el codigo del producto del vertice.
int NodoVertice::getCodigo() {
    return codigo;
}

// Crea un grafo vacio.
GrafoRelacionados::GrafoRelacionados() {
    vertices = NULL;
}

// Libera las aristas de cada vertice y despues los vertices.
GrafoRelacionados::~GrafoRelacionados() {
    while (vertices != NULL) {
        NodoVertice *v = vertices;
        vertices = vertices->sig;
        while (v->aristas != NULL) {
            NodoArista *a = v->aristas;
            v->aristas = a->sig;
            delete(a);
        }
        delete(v);
    }
}

// Busca el vertice de un producto (NULL si no existe).
NodoVertice* GrafoRelacionados::buscarVertice(int codigo) {
    for (NodoVertice *v = vertices; v != NULL; v = v->sig) {
        if (v->getCodigo() == codigo) {
            return v;
        }
    }
    return NULL;
}

// Regresa el vertice de un producto y lo crea al final si no existe.
NodoVertice* GrafoRelacionados::obtenerOCrear(int codigo) {
    NodoVertice *v = buscarVertice(codigo);
    if (v != NULL) {
        return v;
    }
    NodoVertice *nuevo = new NodoVertice(codigo);
    if (vertices == NULL) {
        vertices = nuevo;
    } else {
        NodoVertice *aux = vertices;
        while (aux->sig != NULL) {
            aux = aux->sig;
        }
        aux->sig = nuevo;
    }
    return nuevo;
}

// Suma peso a la arista v->destino o la crea si no existe.
void GrafoRelacionados::sumarArista(NodoVertice *v, int destino, int cuanto) {
    for (NodoArista *a = v->aristas; a != NULL; a = a->sig) {
        if (a->getDestino() == destino) {
            a->incrementar(cuanto);
            return;
        }
    }
    NodoArista *nueva = new NodoArista(destino, cuanto);
    nueva->sig = v->aristas;
    v->aristas = nueva;
}

// Quita de la lista de un vertice la arista hacia destino.
void GrafoRelacionados::quitarArista(NodoVertice *v, int destino) {
    NodoArista *anterior = NULL;
    NodoArista *a = v->aristas;
    while (a != NULL && a->getDestino() != destino) {
        anterior = a;
        a = a->sig;
    }
    if (a == NULL) {
        return;
    }
    if (anterior == NULL) {
        v->aristas = a->sig;
    } else {
        anterior->sig = a->sig;
    }
    delete(a);
}

// Agrega o refuerza la relacion en ambos sentidos (grafo no dirigido).
void GrafoRelacionados::agregarRelacion(int codigoA, int codigoB, int peso) {
    if (codigoA == codigoB || peso <= 0) {
        return;
    }
    sumarArista(obtenerOCrear(codigoA), codigoB, peso);
    sumarArista(obtenerOCrear(codigoB), codigoA, peso);
}

// Suma 1 a cada par de productos distintos de un ticket.
void GrafoRelacionados::registrarVenta(const int codigos[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            agregarRelacion(codigos[i], codigos[j], 1);
        }
    }
}

// Llena los k vecinos de mayor peso de un producto y regresa cuantos encontro.
int GrafoRelacionados::obtenerSugerencias(int codigo, int k, int codigos[], int pesos[]) {
    NodoVertice *v = buscarVertice(codigo);
    if (v == NULL) {
        return 0;
    }
    int n = 0;
    for (NodoArista *a = v->aristas; a != NULL; a = a->sig) {
        n++;
    }
    int *tmpCod = new int[n];
    int *tmpPeso = new int[n];
    int i = 0;
    for (NodoArista *a = v->aristas; a != NULL; a = a->sig) {
        tmpCod[i] = a->getDestino();
        tmpPeso[i] = a->getPeso();
        i++;
    }
    for (int x = 0; x < n - 1; x++) {
        int mejor = x;
        for (int y = x + 1; y < n; y++) {
            if (tmpPeso[y] > tmpPeso[mejor] ||
                (tmpPeso[y] == tmpPeso[mejor] && tmpCod[y] < tmpCod[mejor])) {
                mejor = y;
            }
        }
        int auxC = tmpCod[x];
        int auxP = tmpPeso[x];
        tmpCod[x] = tmpCod[mejor];
        tmpPeso[x] = tmpPeso[mejor];
        tmpCod[mejor] = auxC;
        tmpPeso[mejor] = auxP;
    }
    int cuantos = (n < k) ? n : k;
    for (int x = 0; x < cuantos; x++) {
        codigos[x] = tmpCod[x];
        pesos[x] = tmpPeso[x];
    }
    delete[] tmpCod;
    delete[] tmpPeso;
    return cuantos;
}

// Elimina el vertice de un producto y todas las aristas que apuntan a el.
void GrafoRelacionados::eliminarProducto(int codigo) {
    for (NodoVertice *v = vertices; v != NULL; v = v->sig) {
        quitarArista(v, codigo);
    }
    NodoVertice *anterior = NULL;
    NodoVertice *v = vertices;
    while (v != NULL && v->getCodigo() != codigo) {
        anterior = v;
        v = v->sig;
    }
    if (v == NULL) {
        return;
    }
    if (anterior == NULL) {
        vertices = v->sig;
    } else {
        anterior->sig = v->sig;
    }
    while (v->aristas != NULL) {
        NodoArista *a = v->aristas;
        v->aristas = a->sig;
        delete(a);
    }
    delete(v);
}

// Muestra cada vertice con su lista de adyacencia.
void GrafoRelacionados::mostrar() {
    if (vertices == NULL) {
        std::cout << "\t!!! AUN NO HAY RELACIONES !!!\n";
        return;
    }
    for (NodoVertice *v = vertices; v != NULL; v = v->sig) {
        std::cout << "  [" << v->getCodigo() << "]";
        for (NodoArista *a = v->aristas; a != NULL; a = a->sig) {
            std::cout << " -> " << a->getDestino() << "(" << a->getPeso() << ")";
        }
        std::cout << "\n";
    }
}

// Regresa el primer vertice para recorrer el grafo desde afuera.
NodoVertice* GrafoRelacionados::getVertices() {
    return vertices;
}
