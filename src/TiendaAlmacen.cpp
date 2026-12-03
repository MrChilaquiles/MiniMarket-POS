#include "Tienda.h"
#include "util/Utilidades.h"
#include <iostream>
#include <iomanip>

// Agrega un pasillo o seccion al mapa del almacen.
void Tienda::agregarVerticeAlmacen() {
    limpiarPantalla();
    encabezado("Agregar pasillo / seccion");
    mapa.mostrarVertices();
    string nombre = leerTextoValido("Nombre del nuevo vertice: ");
    if (mapa.agregarVertice(nombre)) {
        archDelim.guardarAlmacen(mapa);
        cout << "  Vertice " << mapa.getNumVertices() - 1 << " agregado. Conectalo con una arista.\n";
    } else {
        cout << "\t!!! El mapa ya tiene " << MAX_VERTICES << " vertices !!!\n";
    }
    pausar();
}

// Conecta dos pasillos con una distancia.
void Tienda::agregarAristaAlmacen() {
    limpiarPantalla();
    encabezado("Conectar pasillos (arista)");
    if (mapa.getNumVertices() < 2) {
        cout << "\t!!! Se necesitan al menos 2 vertices !!!\n";
        pausar();
        return;
    }
    mapa.mostrarVertices();
    int origen = pedirVertice("Origen: ", true);
    int destino = pedirVertice("Destino: ", true);
    int peso = leerEntero("Distancia (> 0): ", 1, 100000);
    if (mapa.agregarArista(origen, destino, peso)) {
        archDelim.guardarAlmacen(mapa);
        cout << "  Conexion " << mapa.getNombre(origen) << " <-> " << mapa.getNombre(destino)
             << " = " << peso << "\n";
    } else {
        cout << "\t!!! Conexion invalida !!!\n";
    }
    pausar();
}

// Quita la conexion entre dos pasillos.
void Tienda::eliminarAristaAlmacen() {
    limpiarPantalla();
    encabezado("Quitar conexion (arista)");
    mapa.mostrarMatriz();
    if (mapa.getNumVertices() < 2) {
        pausar();
        return;
    }
    int origen = pedirVertice("Origen: ", true);
    int destino = pedirVertice("Destino: ", true);
    if (mapa.eliminarArista(origen, destino)) {
        archDelim.guardarAlmacen(mapa);
        cout << "  Conexion eliminada.\n";
    } else {
        cout << "\t!!! Esos vertices no estaban conectados !!!\n";
    }
    pausar();
}

// Muestra los vertices y la matriz de adyacencia del almacen.
void Tienda::verMapaAlmacen() {
    limpiarPantalla();
    encabezado("Mapa del almacen (matriz de adyacencia)");
    mapa.mostrarMatriz();
    pausar();
}

// Muestra los recorridos BFS y DFS desde un vertice.
void Tienda::recorridosAlmacen() {
    limpiarPantalla();
    encabezado("Recorridos del almacen");
    if (mapa.getNumVertices() == 0) {
        cout << "\t!!! EL MAPA ESTA VACIO !!!\n";
        pausar();
        return;
    }
    mapa.mostrarVertices();
    int origen = pedirVertice("Vertice de inicio: ", true);
    mapa.recorridoBFS(origen);
    mapa.recorridoDFS(origen);
    pausar();
}

// Calcula con Dijkstra la distancia y el camino entre dos puntos del almacen.
void Tienda::distanciaEntreDosPuntos() {
    limpiarPantalla();
    encabezado("Distancia entre dos puntos (Dijkstra)");
    if (mapa.getNumVertices() == 0) {
        cout << "\t!!! EL MAPA ESTA VACIO !!!\n";
        pausar();
        return;
    }
    mapa.mostrarVertices();
    int origen = pedirVertice("Origen: ", true);
    int destino = pedirVertice("Destino: ", true);
    int d = mapa.distanciaMinima(origen, destino);
    if (d >= INFINITO) {
        cout << "\t!!! No hay camino entre esos puntos !!!\n";
    } else {
        cout << "\n  Distancia minima: " << d << "\n  Camino:\n";
        mapa.mostrarCamino(origen, destino);
    }
    pausar();
}

// Calcula la via mas corta entre las ubicaciones de dos productos.
void Tienda::rutaEntreProductos() {
    limpiarPantalla();
    encabezado("Via mas corta entre dos productos");
    int posA = pedirProductoActivo("Codigo del producto n (origen): ");
    if (posA == -1) {
        pausar();
        return;
    }
    catalogo.getProducto(posA).mostrarDetalle();
    int posB = pedirProductoActivo("Codigo del producto m (destino): ");
    if (posB == -1) {
        pausar();
        return;
    }
    catalogo.getProducto(posB).mostrarDetalle();
    Producto &a = catalogo.getProducto(posA);
    Producto &b = catalogo.getProducto(posB);
    int va;
    int vb;
    int d = mapa.rutaEntreProductos(a.getCodigo(), b.getCodigo(), catalogo, va, vb);
    if (d == -1) {
        cout << "\n\t!!! Alguno de los productos no tiene ubicaciones con existencia !!!\n";
    } else if (d >= INFINITO) {
        cout << "\n\t!!! Las ubicaciones de esos productos no estan conectadas !!!\n";
    } else {
        cout << "\n  Se compararon todas las combinaciones de ubicaciones (Dijkstra desde cada una).\n";
        cout << "  Mejor par: " << a.getNombre() << " en " << mapa.getNombre(va) << " ["
             << a.getUbicacion(a.buscarUbicacion(va)).getPasillo() << "]  ->  "
             << b.getNombre() << " en " << mapa.getNombre(vb) << " ["
             << b.getUbicacion(b.buscarUbicacion(vb)).getPasillo() << "]\n";
        cout << "  Distancia minima: " << d << "\n  Camino:\n";
        mapa.mostrarCamino(va, vb);
    }
    pausar();
}

// Surte una entrega pendiente con la ruta optima (Dijkstra + backtracking).
void Tienda::surtirEntrega() {
    limpiarPantalla();
    encabezado("Surtir entrega (ruta optima)");
    int pendientes = 0;
    NodoEntrega *aux = entregas.getPrimero();
    if (aux != NULL) {
        do {
            if (!aux->getDato().estaSurtido()) {
                aux->getDato().mostrar();
                pendientes++;
            }
            aux = aux->sig;
        } while (aux != entregas.getPrimero());
    }
    if (pendientes == 0) {
        cout << "\t!!! No hay entregas pendientes de surtir !!!\n";
        pausar();
        return;
    }
    int folio = leerEntero("Folio a surtir: ", 1, 1000000);
    Entrega *e = entregas.buscar(folio);
    if (e == NULL || e->estaSurtido()) {
        cout << "\t!!! Ese folio no existe o ya fue surtido !!!\n";
        pausar();
        return;
    }
    int costo = mapa.rutaOptima(e->getCodigos(), e->getCantidades(), e->getNumProductos(),
                                catalogo, rutaSurtido);
    if (costo == -1) {
        cout << "\n\t!!! No se puede surtir: algun producto no existe o ninguna de sus"
             << "\n\t    ubicaciones tiene la cantidad pedida !!!\n";
    } else if (costo == -2) {
        cout << "\n\t!!! No se puede surtir: hay ubicaciones sin camino desde la Entrada !!!\n";
    } else {
        e->setSurtido(true);
        guardarTexto();
        cout << "\n  Ruta optima encontrada (backtracking exploro " << mapa.getNodosExplorados()
             << " nodos del arbol de decisiones):\n\n";
        mostrarRutaDetallada();
        cout << "\n  Pedido marcado como SURTIDO; ya puede salir a la ruta de entregas.\n";
    }
    pausar();
}

// Recorre las paradas de la ruta de surtido hacia adelante y hacia atras.
void Tienda::recorrerRutaSurtido() {
    int op;
    do {
        limpiarPantalla();
        encabezado("Recorrido de pasillos (lista doble circular)");
        if (rutaSurtido.vacia()) {
            cout << "\t!!! Primero surte una entrega para calcular la ruta !!!\n";
            pausar();
            return;
        }
        rutaSurtido.mostrar();
        ParadaRuta p;
        rutaSurtido.getActual(p);
        cout << "\n  Parada " << rutaSurtido.posicionActual() << " de " << rutaSurtido.getTotal()
             << ": " << mapa.getNombre(p.getVertice());
        if (p.getCodigoProducto() != -1) {
            int pos = catalogo.buscarBinaria(p.getCodigoProducto());
            cout << " -> tomar " << p.getCantidad() << " x " << catalogo.getProducto(pos).getNombre();
        }
        cout << "\n\n 1) Siguiente parada  2) Parada anterior  3) Ver ruta detallada  0) Regresar\n";
        op = leerEntero("Opcion: ", 0, 3);
        if (op == 1) {
            rutaSurtido.avanzar();
        } else if (op == 2) {
            rutaSurtido.retroceder();
        } else if (op == 3) {
            mostrarRutaDetallada();
            pausar();
        }
    } while (op != 0);
}
