#ifndef MAPAALMACEN_H
#define MAPAALMACEN_H

#include <string>
#include "../util/Constantes.h"
#include "Catalogo.h"
#include "RutaSurtido.h"
using namespace std;

class MapaAlmacen {
private:
    int matriz[MAX_VERTICES][MAX_VERTICES];
    string nombres[MAX_VERTICES];
    int numVertices;

    int pedCodigo[MAX_PEDIDO];
    int pedCantidad[MAX_PEDIDO];
    int pedN;
    int candVertice[MAX_PEDIDO][MAX_UBICACIONES];
    int numCand[MAX_PEDIDO];
    int distTabla[MAX_VERTICES][MAX_VERTICES];
    bool usado[MAX_PEDIDO];
    int ordenActual[MAX_PEDIDO], verticeActual[MAX_PEDIDO];
    int ordenMejor[MAX_PEDIDO],  verticeMejor[MAX_PEDIDO];
    int mejorCosto;
    int nodosExplorados;

    // Explora el arbol de decisiones (que producto sigue y de que ubicacion) con poda.
    void backtracking(int nivel, int posicion, int costo);
    // Indica si la secuencia de vertices actual es menor que la mejor (desempate).
    bool secuenciaMenor();
    // Recorrido en profundidad recursivo desde v.
    void dfs(int v, bool visitado[]);
public:
    // Crea un mapa sin vertices ni aristas.
    MapaAlmacen();
    // Regresa cuantos vertices tiene el mapa.
    int getNumVertices();
    // Indica si v es un vertice valido del mapa.
    bool existeVertice(int v);
    // Agrega un pasillo o seccion; false si ya hay 30 vertices.
    bool agregarVertice(string nombre);
    // Conecta dos vertices con una distancia mayor a 0 en ambos sentidos.
    bool agregarArista(int origen, int destino, int peso);
    // Quita la conexion entre dos vertices.
    bool eliminarArista(int origen, int destino);
    // Regresa el peso de la arista directa (0 si no estan conectados).
    int pesoDirecto(int origen, int destino);
    // Regresa el nombre de un vertice.
    string getNombre(int v);
    // Muestra la lista de vertices con su numero.
    void mostrarVertices();
    // Muestra la matriz de adyacencia.
    void mostrarMatriz();
    // Recorrido en anchura usando una cola de arreglo.
    void recorridoBFS(int origen);
    // Recorrido en profundidad desde el origen.
    void recorridoDFS(int origen);
    // Dijkstra O(V^2): llena dist[] y padre[] (arbol de caminos minimos) desde el origen.
    void dijkstra(int origen, int dist[], int padre[]);
    // Regresa la distancia minima entre dos vertices (INFINITO si no hay camino).
    int distanciaMinima(int origen, int destino);
    // Imprime el camino minimo pasillo a pasillo reconstruido con padre[].
    void mostrarCamino(int origen, int destino);
    // Calcula la ruta optima de surtido de un pedido; regresa el costo, -1 sin existencia o -2 sin camino.
    int rutaOptima(const int codigos[], const int cantidades[], int n,
                   Catalogo &catalogo, RutaSurtido &ruta);
    // Regresa cuantos nodos del arbol de decisiones visito el ultimo backtracking.
    int getNodosExplorados();
    // Ruta mas corta entre dos productos probando todas sus ubicaciones con existencia.
    int rutaEntreProductos(int codigoA, int codigoB, Catalogo &catalogo,
                           int &verticeA, int &verticeB);
};

#endif
