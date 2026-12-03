#include "MapaAlmacen.h"
#include <iostream>
#include <iomanip>

// Crea un mapa sin vertices ni aristas.
MapaAlmacen::MapaAlmacen() {
    numVertices = 0;
    pedN = 0;
    mejorCosto = INFINITO;
    nodosExplorados = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            matriz[i][j] = 0;
            distTabla[i][j] = INFINITO;
        }
    }
}

// Regresa cuantos vertices tiene el mapa.
int MapaAlmacen::getNumVertices() {
    return numVertices;
}

// Indica si v es un vertice valido del mapa.
bool MapaAlmacen::existeVertice(int v) {
    return v >= 0 && v < numVertices;
}

// Agrega un pasillo o seccion; false si ya hay 30 vertices.
bool MapaAlmacen::agregarVertice(string nombre) {
    if (numVertices >= MAX_VERTICES) {
        return false;
    }
    nombres[numVertices] = nombre;
    numVertices++;
    return true;
}

// Conecta dos vertices con una distancia mayor a 0 en ambos sentidos.
bool MapaAlmacen::agregarArista(int origen, int destino, int peso) {
    if (!existeVertice(origen) || !existeVertice(destino) || origen == destino || peso <= 0) {
        return false;
    }
    matriz[origen][destino] = peso;
    matriz[destino][origen] = peso;
    return true;
}

// Quita la conexion entre dos vertices.
bool MapaAlmacen::eliminarArista(int origen, int destino) {
    if (!existeVertice(origen) || !existeVertice(destino) || matriz[origen][destino] == 0) {
        return false;
    }
    matriz[origen][destino] = 0;
    matriz[destino][origen] = 0;
    return true;
}

// Regresa el peso de la arista directa (0 si no estan conectados).
int MapaAlmacen::pesoDirecto(int origen, int destino) {
    if (!existeVertice(origen) || !existeVertice(destino)) {
        return 0;
    }
    return matriz[origen][destino];
}

// Regresa el nombre de un vertice.
string MapaAlmacen::getNombre(int v) {
    if (!existeVertice(v)) {
        return "?";
    }
    return nombres[v];
}

// Muestra la lista de vertices con su numero.
void MapaAlmacen::mostrarVertices() {
    for (int i = 0; i < numVertices; i++) {
        cout << "  " << setw(2) << i << "  " << nombres[i] << "\n";
    }
}

// Muestra la matriz de adyacencia.
void MapaAlmacen::mostrarMatriz() {
    if (numVertices == 0) {
        cout << "\t!!! EL MAPA ESTA VACIO !!!\n";
        return;
    }
    cout << "     ";
    for (int j = 0; j < numVertices; j++) {
        cout << setw(4) << j;
    }
    cout << "\n";
    for (int i = 0; i < numVertices; i++) {
        cout << setw(4) << i << " ";
        for (int j = 0; j < numVertices; j++) {
            if (matriz[i][j] == 0) {
                cout << setw(4) << ".";
            } else {
                cout << setw(4) << matriz[i][j];
            }
        }
        cout << "   " << nombres[i] << "\n";
    }
}

// Recorrido en anchura usando una cola de arreglo.
void MapaAlmacen::recorridoBFS(int origen) {
    if (!existeVertice(origen)) {
        return;
    }
    bool visitado[MAX_VERTICES];
    int cola[MAX_VERTICES];
    int frente = 0;
    int final = 0;
    for (int i = 0; i < numVertices; i++) {
        visitado[i] = false;
    }
    visitado[origen] = true;
    cola[final++] = origen;
    cout << "  BFS:";
    while (frente < final) {
        int v = cola[frente++];
        cout << " " << v << "(" << nombres[v] << ")";
        for (int w = 0; w < numVertices; w++) {
            if (matriz[v][w] != 0 && !visitado[w]) {
                visitado[w] = true;
                cola[final++] = w;
            }
        }
    }
    cout << "\n";
}

// Recorrido en profundidad recursivo desde v.
void MapaAlmacen::dfs(int v, bool visitado[]) {
    visitado[v] = true;
    cout << " " << v << "(" << nombres[v] << ")";
    for (int w = 0; w < numVertices; w++) {
        if (matriz[v][w] != 0 && !visitado[w]) {
            dfs(w, visitado);
        }
    }
}

// Recorrido en profundidad desde el origen.
void MapaAlmacen::recorridoDFS(int origen) {
    if (!existeVertice(origen)) {
        return;
    }
    bool visitado[MAX_VERTICES];
    for (int i = 0; i < numVertices; i++) {
        visitado[i] = false;
    }
    cout << "  DFS:";
    dfs(origen, visitado);
    cout << "\n";
}

// Dijkstra O(V^2): llena dist[] y padre[] (arbol de caminos minimos) desde el origen.
void MapaAlmacen::dijkstra(int origen, int dist[], int padre[]) {
    bool visitado[MAX_VERTICES];
    for (int i = 0; i < numVertices; i++) {
        dist[i] = INFINITO;
        padre[i] = -1;
        visitado[i] = false;
    }
    if (!existeVertice(origen)) {
        return;
    }
    dist[origen] = 0;
    for (int k = 0; k < numVertices; k++) {
        int u = -1;
        for (int i = 0; i < numVertices; i++) {
            if (!visitado[i] && dist[i] < INFINITO && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        if (u == -1) {
            break;
        }
        visitado[u] = true;
        for (int v = 0; v < numVertices; v++) {
            if (matriz[u][v] != 0 && !visitado[v] && dist[u] + matriz[u][v] < dist[v]) {
                dist[v] = dist[u] + matriz[u][v];
                padre[v] = u;
            }
        }
    }
}

// Regresa la distancia minima entre dos vertices (INFINITO si no hay camino).
int MapaAlmacen::distanciaMinima(int origen, int destino) {
    if (!existeVertice(origen) || !existeVertice(destino)) {
        return INFINITO;
    }
    int dist[MAX_VERTICES];
    int padre[MAX_VERTICES];
    dijkstra(origen, dist, padre);
    return dist[destino];
}

// Imprime el camino minimo pasillo a pasillo reconstruido con padre[].
void MapaAlmacen::mostrarCamino(int origen, int destino) {
    int dist[MAX_VERTICES];
    int padre[MAX_VERTICES];
    dijkstra(origen, dist, padre);
    if (!existeVertice(destino) || dist[destino] >= INFINITO) {
        cout << "      (no hay camino)\n";
        return;
    }
    int camino[MAX_VERTICES];
    int n = 0;
    for (int v = destino; v != -1; v = padre[v]) {
        camino[n++] = v;
    }
    cout << "      ";
    for (int i = n - 1; i >= 0; i--) {
        cout << nombres[camino[i]];
        if (i > 0) {
            cout << " -(" << matriz[camino[i]][camino[i - 1]] << ")-> ";
        }
    }
    cout << "   = " << dist[destino] << "\n";
}

// Indica si la secuencia de vertices actual es menor que la mejor (desempate).
bool MapaAlmacen::secuenciaMenor() {
    for (int i = 0; i < pedN; i++) {
        if (verticeActual[i] != verticeMejor[i]) {
            return verticeActual[i] < verticeMejor[i];
        }
    }
    return false;
}

// Explora el arbol de decisiones (que producto sigue y de que ubicacion) con poda.
void MapaAlmacen::backtracking(int nivel, int posicion, int costo) {
    nodosExplorados++;
    if (costo >= mejorCosto) {
        return;
    }
    if (nivel == pedN) {
        int total = costo + distTabla[posicion][VERTICE_ENTRADA];
        if (total < mejorCosto || (total == mejorCosto && secuenciaMenor())) {
            mejorCosto = total;
            for (int i = 0; i < pedN; i++) {
                ordenMejor[i] = ordenActual[i];
                verticeMejor[i] = verticeActual[i];
            }
        }
        return;
    }
    for (int i = 0; i < pedN; i++) {
        if (usado[i]) {
            continue;
        }
        for (int c = 0; c < numCand[i]; c++) {
            int v = candVertice[i][c];
            usado[i] = true;
            ordenActual[nivel] = i;
            verticeActual[nivel] = v;
            backtracking(nivel + 1, v, costo + distTabla[posicion][v]);
            usado[i] = false;
        }
    }
}

// Calcula la ruta optima de surtido de un pedido; regresa el costo, -1 sin existencia o -2 sin camino.
int MapaAlmacen::rutaOptima(const int codigos[], const int cantidades[], int n,
                            Catalogo &catalogo, RutaSurtido &ruta) {
    if (n <= 0 || n > MAX_PEDIDO || !existeVertice(VERTICE_ENTRADA)) {
        return -1;
    }
    pedN = n;
    for (int i = 0; i < n; i++) {
        pedCodigo[i] = codigos[i];
        pedCantidad[i] = cantidades[i];
        numCand[i] = 0;
        int pos = catalogo.buscarBinaria(codigos[i]);
        if (pos == -1 || !catalogo.getProducto(pos).estaActivo()) {
            return -1;
        }
        Producto &p = catalogo.getProducto(pos);
        for (int u = 0; u < p.getNumUbicaciones(); u++) {
            Ubicacion &ub = p.getUbicacion(u);
            if (ub.getExistencia() >= cantidades[i] && existeVertice(ub.getVertice())) {
                int v = ub.getVertice();
                int j = numCand[i] - 1;
                while (j >= 0 && candVertice[i][j] > v) {
                    candVertice[i][j + 1] = candVertice[i][j];
                    j--;
                }
                candVertice[i][j + 1] = v;
                numCand[i]++;
            }
        }
        if (numCand[i] == 0) {
            return -1;
        }
    }
    int padre[MAX_VERTICES];
    dijkstra(VERTICE_ENTRADA, distTabla[VERTICE_ENTRADA], padre);
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < numCand[i]; c++) {
            dijkstra(candVertice[i][c], distTabla[candVertice[i][c]], padre);
        }
    }
    for (int i = 0; i < n; i++) {
        usado[i] = false;
    }
    mejorCosto = INFINITO;
    nodosExplorados = 0;
    backtracking(0, VERTICE_ENTRADA, 0);
    if (mejorCosto >= INFINITO) {
        return -2;
    }
    ruta.vaciar();
    int posicion = VERTICE_ENTRADA;
    for (int k = 0; k < n; k++) {
        int i = ordenMejor[k];
        int v = verticeMejor[k];
        ruta.insertarParada(ParadaRuta(v, pedCodigo[i], pedCantidad[i], distTabla[posicion][v]));
        Producto &p = catalogo.getProducto(catalogo.buscarBinaria(pedCodigo[i]));
        p.getUbicacion(p.buscarUbicacion(v)).descontar(pedCantidad[i]);
        posicion = v;
    }
    ruta.insertarParada(ParadaRuta(VERTICE_ENTRADA, -1, 0, distTabla[posicion][VERTICE_ENTRADA]));
    return mejorCosto;
}

// Regresa cuantos nodos del arbol de decisiones visito el ultimo backtracking.
int MapaAlmacen::getNodosExplorados() {
    return nodosExplorados;
}

// Ruta mas corta entre dos productos probando todas sus ubicaciones con existencia.
int MapaAlmacen::rutaEntreProductos(int codigoA, int codigoB, Catalogo &catalogo,
                                    int &verticeA, int &verticeB) {
    int posA = catalogo.buscarBinaria(codigoA);
    int posB = catalogo.buscarBinaria(codigoB);
    if (posA == -1 || posB == -1 || !catalogo.getProducto(posA).estaActivo() ||
        !catalogo.getProducto(posB).estaActivo()) {
        return -1;
    }
    Producto &a = catalogo.getProducto(posA);
    Producto &b = catalogo.getProducto(posB);
    int mejor = -1;
    verticeA = -1;
    verticeB = -1;
    int dist[MAX_VERTICES];
    int padre[MAX_VERTICES];
    for (int i = 0; i < a.getNumUbicaciones(); i++) {
        int va = a.getUbicacion(i).getVertice();
        if (a.getUbicacion(i).getExistencia() <= 0 || !existeVertice(va)) {
            continue;
        }
        dijkstra(va, dist, padre);
        for (int j = 0; j < b.getNumUbicaciones(); j++) {
            int vb = b.getUbicacion(j).getVertice();
            if (b.getUbicacion(j).getExistencia() <= 0 || !existeVertice(vb)) {
                continue;
            }
            bool mejora = (mejor == -1) || dist[vb] < mejor ||
                          (dist[vb] == mejor && (va < verticeA || (va == verticeA && vb < verticeB)));
            if (mejora) {
                mejor = dist[vb];
                verticeA = va;
                verticeB = vb;
            }
        }
    }
    return mejor;
}
