#ifndef GRAFO_H
#define GRAFO_H

#include <iostream>
#include <iomanip>
#include <string>
#include "Constantes.h"
#include "Pila.h"
#include "Cola.h"
using namespace std;

// =====================================================================
// Tema 18: Grafo con MATRIZ DE ADYACENCIA (mapa del almacen)
// Vertices = pasillos/secciones, peso = distancia (entero > 0).
// matriz[i][j] == 0 significa que no hay conexion directa.
// =====================================================================
class Grafo {
private:
    int numVertices;
    string nombres[MAX_VERTICES];
    int matriz[MAX_VERTICES][MAX_VERTICES];
public:
    Grafo() { limpiar(); }

    void limpiar() {
        numVertices = 0;
        for (int i = 0; i < MAX_VERTICES; i++) {
            nombres[i] = "";
            for (int j = 0; j < MAX_VERTICES; j++) matriz[i][j] = 0;
        }
    }

    int getNumVertices() const { return numVertices; }
    bool existeVertice(int v) const { return v >= 0 && v < numVertices; }
    string getNombre(int v) const { return existeVertice(v) ? nombres[v] : "?"; }
    int getPeso(int a, int b) const { return matriz[a][b]; }

    // Regresa el numero del vertice nuevo o -1 si ya hay 30
    int agregarVertice(const string& nombre) {
        if (numVertices >= MAX_VERTICES) return -1;
        nombres[numVertices] = nombre;
        return numVertices++;
    }

    void renombrarVertice(int v, const string& nombre) { if (existeVertice(v)) nombres[v] = nombre; }

    // Grafo no dirigido: se llena [a][b] y [b][a]
    bool agregarArista(int a, int b, int peso) {
        if (!existeVertice(a) || !existeVertice(b) || a == b || peso <= 0) return false;
        matriz[a][b] = peso;
        matriz[b][a] = peso;
        return true;
    }

    bool eliminarArista(int a, int b) {
        if (!existeVertice(a) || !existeVertice(b) || matriz[a][b] == 0) return false;
        matriz[a][b] = 0;
        matriz[b][a] = 0;
        return true;
    }

    // Dijkstra desde 'origen'. dist[v] = distancia minima, previo[v] = vertice anterior.
    // Si hay empate al elegir el siguiente vertice gana el de menor numero (se usa '<').
    void dijkstra(int origen, int dist[], int previo[]) const {
        bool visitado[MAX_VERTICES];
        for (int i = 0; i < numVertices; i++) {
            dist[i] = INFINITO;
            previo[i] = -1;
            visitado[i] = false;
        }
        if (!existeVertice(origen)) return;
        dist[origen] = 0;
        for (int k = 0; k < numVertices; k++) {
            int u = -1;
            for (int i = 0; i < numVertices; i++)
                if (!visitado[i] && dist[i] < INFINITO && (u == -1 || dist[i] < dist[u])) u = i;
            if (u == -1) break;          // los demas no son alcanzables
            visitado[u] = true;
            for (int v = 0; v < numVertices; v++) {
                if (matriz[u][v] > 0 && !visitado[v] && dist[u] + matriz[u][v] < dist[v]) {
                    dist[v] = dist[u] + matriz[u][v];
                    previo[v] = u;
                }
            }
        }
    }

    int distancia(int a, int b) const {
        int dist[MAX_VERTICES], previo[MAX_VERTICES];
        dijkstra(a, dist, previo);
        return existeVertice(b) ? dist[b] : INFINITO;
    }

    // Reconstruye el camino usando una pila propia (se recorre 'previo' al reves)
    string camino(int origen, int destino, const int previo[]) const {
        if (origen == destino) return nombres[origen];
        Pila<int> pila;
        int v = destino;
        while (v != -1) {
            pila.push(v);
            if (v == origen) break;
            v = previo[v];
        }
        if (v != origen) return "(sin camino)";
        string s;
        int x;
        while (pila.pop(x)) {
            s += nombres[x];
            if (!pila.estaVacia()) s += " -> ";
        }
        return s;
    }

    // Recorrido en anchura usando la cola propia
    void bfs(int origen) const {
        if (!existeVertice(origen)) return;
        bool visitado[MAX_VERTICES];
        for (int i = 0; i < numVertices; i++) visitado[i] = false;
        Cola<int> cola;
        cola.encolar(origen);
        visitado[origen] = true;
        int nivel = 0, v;
        cout << "  Orden BFS: ";
        while (cola.desencolar(v)) {
            if (nivel++ > 0) cout << ", ";
            cout << v << "-" << nombres[v];
            for (int w = 0; w < numVertices; w++) {
                if (matriz[v][w] > 0 && !visitado[w]) {
                    visitado[w] = true;
                    cola.encolar(w);
                }
            }
        }
        cout << "\n";
        for (int i = 0; i < numVertices; i++)
            if (!visitado[i]) cout << "  Aviso: " << nombres[i] << " no es alcanzable desde " << nombres[origen] << "\n";
    }

    void mostrarVertices() const {
        for (int i = 0; i < numVertices; i++) {
            cout << "  " << setw(2) << i << ". " << left << setw(18) << nombres[i] << right << " conecta con: ";
            bool alguno = false;
            for (int j = 0; j < numVertices; j++) {
                if (matriz[i][j] > 0) {
                    cout << (alguno ? ", " : "") << j << "(" << matriz[i][j] << ")";
                    alguno = true;
                }
            }
            if (!alguno) cout << "(ninguno)";
            cout << "\n";
        }
    }

    void mostrarMatriz() const {
        cout << "     ";
        for (int j = 0; j < numVertices; j++) cout << setw(4) << j;
        cout << "\n";
        for (int i = 0; i < numVertices; i++) {
            cout << setw(4) << i << " ";
            for (int j = 0; j < numVertices; j++) {
                if (matriz[i][j] == 0) cout << setw(4) << "-";
                else cout << setw(4) << matriz[i][j];
            }
            cout << "\n";
        }
    }

    // V|indice|nombre   y   A|a|b|peso  (cada arista una sola vez)
    void guardar(ostream& f) const {
        for (int i = 0; i < numVertices; i++) f << "V|" << i << "|" << nombres[i] << "\n";
        for (int i = 0; i < numVertices; i++)
            for (int j = i + 1; j < numVertices; j++)
                if (matriz[i][j] > 0) f << "A|" << i << "|" << j << "|" << matriz[i][j] << "\n";
    }
};

// =====================================================================
// Tema 19: Grafo con LISTA DE ADYACENCIA (productos relacionados)
// Cada producto tiene una lista enlazada de productos que se compran
// junto con el; el peso cuenta cuantas veces se compraron juntos.
// =====================================================================
class NodoAdyacencia {
private:
    int codigo;
    int peso;
    NodoAdyacencia* sig;
public:
    NodoAdyacencia(int c, int p, NodoAdyacencia* s) : codigo(c), peso(p), sig(s) {}
    int getCodigo() const { return codigo; }
    int getPeso() const { return peso; }
    void setPeso(int p) { peso = p; }
    NodoAdyacencia* getSig() const { return sig; }
    void setSig(NodoAdyacencia* s) { sig = s; }
};

class GrafoProductos {
private:
    int codigos[MAX_PRODUCTOS];
    NodoAdyacencia* listas[MAX_PRODUCTOS];
    int numVertices;

    int indice(int codigo) const {
        for (int i = 0; i < numVertices; i++)
            if (codigos[i] == codigo) return i;
        return -1;
    }

    int obtenerOCrear(int codigo) {
        int i = indice(codigo);
        if (i != -1) return i;
        if (numVertices >= MAX_PRODUCTOS) return -1;
        codigos[numVertices] = codigo;
        listas[numVertices] = nullptr;
        return numVertices++;
    }

    // Suma 'peso' a la arista i->destino (la crea al inicio de la lista si no existe)
    void sumarArista(int i, int destino, int peso) {
        for (NodoAdyacencia* p = listas[i]; p != nullptr; p = p->getSig()) {
            if (p->getCodigo() == destino) { p->setPeso(p->getPeso() + peso); return; }
        }
        listas[i] = new NodoAdyacencia(destino, peso, listas[i]);
    }

    void borrarLista(int i) {
        while (listas[i] != nullptr) {
            NodoAdyacencia* aux = listas[i];
            listas[i] = aux->getSig();
            delete aux;
        }
    }

    void quitarDeLista(int i, int codigo) {
        NodoAdyacencia* ant = nullptr;
        NodoAdyacencia* p = listas[i];
        while (p != nullptr && p->getCodigo() != codigo) { ant = p; p = p->getSig(); }
        if (p == nullptr) return;
        if (ant == nullptr) listas[i] = p->getSig();
        else ant->setSig(p->getSig());
        delete p;
    }

public:
    GrafoProductos() : numVertices(0) {}
    ~GrafoProductos() { for (int i = 0; i < numVertices; i++) borrarLista(i); }
    GrafoProductos(const GrafoProductos&) = delete;
    GrafoProductos& operator=(const GrafoProductos&) = delete;

    // Relacion no dirigida a <-> b
    bool agregarRelacion(int a, int b, int peso = 1) {
        if (a == b || peso <= 0) return false;
        int ia = obtenerOCrear(a), ib = obtenerOCrear(b);
        if (ia == -1 || ib == -1) return false;
        sumarArista(ia, b, peso);
        sumarArista(ib, a, peso);
        return true;
    }

    NodoAdyacencia* getAdyacentes(int codigo) const {
        int i = indice(codigo);
        return (i == -1) ? nullptr : listas[i];
    }

    // Cuando se da de baja un producto se quita el vertice y sus referencias
    void eliminarProducto(int codigo) {
        int i = indice(codigo);
        if (i == -1) return;
        for (NodoAdyacencia* p = listas[i]; p != nullptr; p = p->getSig()) {
            int j = indice(p->getCodigo());
            if (j != -1) quitarDeLista(j, codigo);
        }
        borrarLista(i);
        for (int k = i; k < numVertices - 1; k++) {
            codigos[k] = codigos[k + 1];
            listas[k] = listas[k + 1];
        }
        numVertices--;
    }

    void mostrarListas() const {
        if (numVertices == 0) { cout << "  (sin relaciones)\n"; return; }
        for (int i = 0; i < numVertices; i++) {
            cout << "  " << codigos[i] << " -> ";
            for (NodoAdyacencia* p = listas[i]; p != nullptr; p = p->getSig())
                cout << "[" << p->getCodigo() << ", " << p->getPeso() << "] -> ";
            cout << "NULL\n";
        }
    }

    // a|b|peso  (solo a < b para no duplicar)
    void guardar(ostream& f) const {
        for (int i = 0; i < numVertices; i++)
            for (NodoAdyacencia* p = listas[i]; p != nullptr; p = p->getSig())
                if (codigos[i] < p->getCodigo())
                    f << codigos[i] << "|" << p->getCodigo() << "|" << p->getPeso() << "\n";
    }
};

#endif
