#include "Prueba.h"
#include "../src/estructuras/MapaAlmacen.h"
#include "../src/estructuras/GrafoRelacionados.h"
#include "../src/archivos/ArchivoProductosLF.h"
#include "../src/archivos/ArchivosDelimitados.h"

// Revisa que la ruta tenga exactamente los vertices esperados (sin contar el regreso).
bool rutaEs(RutaSurtido &ruta, const int esperados[], int n) {
    if (ruta.getTotal() != n + 1) {
        return false;
    }
    ruta.irAlPrimero();
    for (int i = 0; i < n; i++) {
        ParadaRuta p;
        ruta.getActual(p);
        if (p.getVertice() != esperados[i]) {
            return false;
        }
        ruta.avanzar();
    }
    ParadaRuta ultima;
    ruta.getActual(ultima);
    return ultima.getVertice() == VERTICE_ENTRADA && ultima.getCodigoProducto() == -1;
}

// Caso de prueba original de PLAN.md con el almacen de 7 vertices (costo 22).
void probarAlmacenChico() {
    cout << "Almacen de 7 vertices (caso original del plan)\n";
    MapaAlmacen m;
    const char *nombres[] = {"Entrada", "P1", "P2", "P3", "P4", "Refri", "Bodega"};
    for (int i = 0; i < 7; i++) {
        m.agregarVertice(nombres[i]);
    }
    int A[][3] = {{0,1,4},{0,5,9},{1,2,3},{1,5,4},{2,3,3},{2,6,7},{3,4,3},{4,6,2},{5,6,8}};
    for (int i = 0; i < 9; i++) {
        m.agregarArista(A[i][0], A[i][1], A[i][2]);
    }
    int dist[MAX_VERTICES];
    int padre[MAX_VERTICES];
    m.dijkstra(0, dist, padre);
    verificar(dist[1] == 4 && dist[2] == 7 && dist[5] == 8 && dist[3] == 10 && dist[4] == 13 && dist[6] == 14,
              "Dijkstra desde la Entrada: 4, 7, 10, 13, 8, 14");
    verificar(padre[5] == 1, "arbol de caminos minimos: a Refri se llega por P1");
    Catalogo c;
    Producto leche(1001, "Leche", 1, 1);
    leche.agregarUbicacion(Ubicacion(5, "Refri", 20));
    leche.agregarUbicacion(Ubicacion(6, "Bodega", 50));
    Producto refresco(1002, "Refresco", 1, 2);
    refresco.agregarUbicacion(Ubicacion(2, "P2", 15));
    refresco.agregarUbicacion(Ubicacion(4, "P4", 30));
    c.alta(leche);
    c.alta(refresco);
    int cod[] = {1001, 1002};
    int cant[] = {10, 10};
    RutaSurtido ruta;
    int costo = m.rutaOptima(cod, cant, 2, c, ruta);
    int esperado[] = {2, 5};
    verificar(costo == 22, "ruta optima cuesta 22");
    verificar(rutaEs(ruta, esperado, 2), "desempate: 0 -> 2 -> 5 -> 0 (secuencia menor)");
    verificar(ruta.distanciaTotal() == 22, "la lista doble circular suma 22");
    int mucho[] = {100, 10};
    verificar(m.rutaOptima(cod, mucho, 2, c, ruta) == -1, "sin ubicacion con existencia suficiente -> -1");
}

// Casos del almacen de 14 vertices de la demostracion (data/).
void probarAlmacenGrande() {
    cout << "Almacen de 14 vertices (datos de la demostracion)\n";
    MapaAlmacen m;
    Catalogo c;
    ArchivosDelimitados delim;
    ArchivoProductosLF lf;
    verificar(lf.cargarTodos(c) && delim.cargarUbicaciones(c) && delim.cargarAlmacen(m), "carga de archivos");
    verificar(m.getNumVertices() == 14 && c.getCantidad() == 28, "14 vertices y 28 productos");
    int esperadoD[] = {0, 4, 7, 10, 13, 16, 11, 14, 5, 3, 19, 16, 17, 15};
    int dist[MAX_VERTICES];
    int padre[MAX_VERTICES];
    m.dijkstra(0, dist, padre);
    bool iguales = true;
    for (int i = 0; i < 14; i++) {
        iguales = iguales && dist[i] == esperadoD[i];
    }
    verificar(iguales, "Dijkstra desde la Entrada coincide con la referencia");

    RutaSurtido ruta;
    int cod1[] = {1001, 1201, 1301};
    int cant1[] = {4, 2, 1};
    int ruta1[] = {1, 3, 6};
    verificar(m.rutaOptima(cod1, cant1, 3, c, ruta) == 29 && rutaEs(ruta, ruta1, 3),
              "entrega 1: costo 29, ruta 0-1-3-6-0");
    int pos = c.buscarBinaria(1001);
    Producto &leche = c.getProducto(pos);
    verificar(leche.getUbicacion(leche.buscarUbicacion(6)).getExistencia() == 20,
              "se desconto la existencia de la ubicacion elegida (24 -> 20)");
    int cod2[] = {1101, 1401, 1501, 1801};
    int cant2[] = {6, 3, 2, 1};
    int ruta2[] = {2, 4, 5, 7};
    verificar(m.rutaOptima(cod2, cant2, 4, c, ruta) == 34 && rutaEs(ruta, ruta2, 4),
              "entrega 2: costo 34, ruta 0-2-4-5-7-0");
    int cod3[] = {1002, 1203, 1702, 1602, 1503};
    int cant3[] = {2, 1, 3, 1, 2};
    int ruta3[] = {1, 5, 6, 8, 9};
    verificar(m.rutaOptima(cod3, cant3, 5, c, ruta) == 36 && rutaEs(ruta, ruta3, 5),
              "entrega 3: costo 36, ruta 0-1-5-6-8-9-0");

    int va;
    int vb;
    verificar(m.rutaEntreProductos(1101, 1401, c, va, vb) == 4 && va == 11 && vb == 12,
              "refresco -> papas: 4 (Bodega A -> Bodega B)");
    verificar(m.rutaEntreProductos(1001, 1801, c, va, vb) == 0 && va == 13 && vb == 13,
              "leche -> helado: 0 (ambos en el Cuarto frio)");
    verificar(m.rutaEntreProductos(1201, 1702, c, va, vb) == 4 && va == 1 && vb == 9,
              "arroz -> jitomate: 4 (Pasillo 1 -> Frutas y verduras)");
    verificar(m.rutaEntreProductos(1003, 1302, c, va, vb) == 8 && va == 6 && vb == 3,
              "queso -> cloro: 8 (Refrigeradores -> Pasillo 3)");
    verificar(m.rutaEntreProductos(1001, 9999, c, va, vb) == -1, "producto inexistente -> -1");
    Producto &chocolate = c.getProducto(c.buscarBinaria(1403));
    chocolate.getUbicacion(0).setExistencia(0);
    verificar(m.rutaEntreProductos(1001, 1403, c, va, vb) == -1, "producto sin existencia -> -1");

    m.agregarVertice("Isla aislada");
    leche.agregarUbicacion(Ubicacion(14, "Isla", 99));
    int cod4[] = {1001};
    int cant4[] = {90};
    verificar(m.rutaOptima(cod4, cant4, 1, c, ruta) == -2, "ubicacion sin camino -> -2");
    verificar(m.rutaEntreProductos(1001, 1702, c, va, vb) == 10 && va == 6, "la isla sin camino no gana: leche -> jitomate = 10");
}

// Prueba el grafo de productos relacionados (lista de adyacencia).
void probarRelacionados() {
    cout << "Productos relacionados (lista de adyacencia)\n";
    GrafoRelacionados g;
    int ticket1[] = {1001, 1601, 1204};
    int ticket2[] = {1001, 1601};
    g.registrarVenta(ticket1, 3);
    g.registrarVenta(ticket2, 2);
    g.agregarRelacion(1001, 1101, 1);
    int cod[5];
    int peso[5];
    int n = g.obtenerSugerencias(1001, 5, cod, peso);
    verificar(n == 3 && cod[0] == 1601 && peso[0] == 2, "la mas frecuente primero (1601 x2)");
    verificar(cod[1] == 1101 && cod[2] == 1204, "empate de peso: menor codigo primero");
    n = g.obtenerSugerencias(1601, 5, cod, peso);
    verificar(n == 2 && cod[0] == 1001, "la relacion es en ambos sentidos");
    g.eliminarProducto(1601);
    verificar(g.obtenerSugerencias(1001, 5, cod, peso) == 2 && g.obtenerSugerencias(1601, 5, cod, peso) == 0,
              "eliminar producto quita su vertice y las aristas hacia el");
}

// Ejecuta las pruebas de grafos (se corre dentro de una copia de data/).
int main() {
    cout << "===== PRUEBAS: grafos =====\n";
    probarAlmacenChico();
    probarAlmacenGrande();
    probarRelacionados();
    return resumen("grafos");
}
