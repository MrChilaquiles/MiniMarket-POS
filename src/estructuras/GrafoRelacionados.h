#ifndef GRAFORELACIONADOS_H
#define GRAFORELACIONADOS_H

class NodoArista {
private:
    int destino;
    int peso;
public:
    // Crea una arista hacia un producto con su peso.
    NodoArista(int destino, int peso);
    // Regresa el codigo del producto vecino.
    int getDestino();
    // Regresa cuantas veces se compraron juntos.
    int getPeso();
    // Suma al peso de la arista.
    void incrementar(int cuanto);
    NodoArista *sig;
};

class NodoVertice {
private:
    int codigo;
public:
    // Crea un vertice para un producto sin vecinos.
    NodoVertice(int codigo);
    // Regresa el codigo del producto del vertice.
    int getCodigo();
    NodoArista *aristas;
    NodoVertice *sig;
};

class GrafoRelacionados {
private:
    NodoVertice *vertices;
    // Busca el vertice de un producto (NULL si no existe).
    NodoVertice* buscarVertice(int codigo);
    // Regresa el vertice de un producto y lo crea al final si no existe.
    NodoVertice* obtenerOCrear(int codigo);
    // Suma peso a la arista v->destino o la crea si no existe.
    void sumarArista(NodoVertice *v, int destino, int cuanto);
    // Quita de la lista de un vertice la arista hacia destino.
    void quitarArista(NodoVertice *v, int destino);
public:
    // Crea un grafo vacio.
    GrafoRelacionados();
    // Libera las aristas de cada vertice y despues los vertices.
    ~GrafoRelacionados();
    // Agrega o refuerza la relacion en ambos sentidos (grafo no dirigido).
    void agregarRelacion(int codigoA, int codigoB, int peso);
    // Suma 1 a cada par de productos distintos de un ticket.
    void registrarVenta(const int codigos[], int n);
    // Llena los k vecinos de mayor peso de un producto y regresa cuantos encontro.
    int obtenerSugerencias(int codigo, int k, int codigos[], int pesos[]);
    // Elimina el vertice de un producto y todas las aristas que apuntan a el.
    void eliminarProducto(int codigo);
    // Muestra cada vertice con su lista de adyacencia.
    void mostrar();
    // Regresa el primer vertice para recorrer el grafo desde afuera.
    NodoVertice* getVertices();
};

#endif
