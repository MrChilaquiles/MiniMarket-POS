#ifndef TIENDA_H
#define TIENDA_H

#include "estructuras/Catalogo.h"
#include "estructuras/PilaAcciones.h"
#include "estructuras/ColaClientes.h"
#include "estructuras/Carrito.h"
#include "estructuras/TurnoCajeros.h"
#include "estructuras/HistorialVentas.h"
#include "estructuras/CarruselPromos.h"
#include "estructuras/ListaProveedores.h"
#include "estructuras/RutaEntregas.h"
#include "estructuras/ListaCategorias.h"
#include "estructuras/RutaSurtido.h"
#include "estructuras/MapaAlmacen.h"
#include "estructuras/GrafoRelacionados.h"
#include "estructuras/ArbolClientes.h"
#include "archivos/ArchivoProductosLF.h"
#include "archivos/ArchivoVentasCD.h"
#include "archivos/ArchivosDelimitados.h"

class Tienda {
private:
    Catalogo catalogo;
    ListaCategorias categorias;
    MapaAlmacen mapa;
    RutaSurtido rutaSurtido;
    ColaClientes fila;
    Carrito carrito;
    PilaAcciones deshacer;
    HistorialVentas historial;
    ArbolClientes clientes;
    ListaProveedores proveedores;
    TurnoCajeros turnos;
    CarruselPromos promos;
    RutaEntregas entregas;
    GrafoRelacionados relacionados;
    int ventasPorCategoria[MAX_CATEGORIAS][MAX_CAJEROS];

    ArchivoProductosLF archProductos;
    ArchivoVentasCD archVentas;
    ArchivosDelimitados archDelim;

    bool hayClienteEnCaja;
    ClienteFila clienteEnCaja;
    Cliente *clienteMembresia;

    // Guarda todos los archivos de texto con delimitadores.
    void guardarTexto();
    // Pide un codigo y regresa el indice del producto activo en el catalogo (-1 si no existe).
    int pedirProductoActivo(string mensaje);
    // Pide un vertice existente del mapa del almacen.
    int pedirVertice(string mensaje, bool permitirEntrada);
    // Suma a la matriz de ventas las piezas de un ticket por categoria y cajero.
    void registrarEnMatriz(Venta *v);
    // Muestra la ruta de surtido parada por parada con el camino entre cada una.
    void mostrarRutaDetallada();
    // Muestra el carrito, el cliente en caja y el total parcial.
    void mostrarVentaEnCurso();
public:
    // Crea la tienda con todas sus estructuras vacias.
    Tienda();
    // Carga todos los archivos en el orden correcto (productos antes que ubicaciones).
    void cargarTodo();
    // Guarda todos los archivos al salir.
    void guardarTodo();

    // Da de alta un producto con sus ubicaciones.
    void altaProducto();
    // Baja logica de un producto; quita sus ubicaciones, relaciones y promocion.
    void bajaProducto();
    // Modifica nombre, precio y categoria; actualiza el registro en su posicion del archivo LF.
    void modificarProducto();
    // Consulta un producto por codigo con busqueda binaria.
    void consultarPorCodigo();
    // Consulta productos por nombre con busqueda lineal.
    void consultarPorNombre();
    // Lista el catalogo por codigo (1), nombre (2, seleccion) o precio (3, burbuja).
    void listarOrdenado(int criterio);
    // Agrega una ubicacion a un producto o reabastece una existente.
    void agregarUbicacion();
    // Navega las categorias hacia adelante y atras; permite agregar y eliminar.
    void navegarCategorias();

    // Agrega un pasillo o seccion al mapa del almacen.
    void agregarVerticeAlmacen();
    // Conecta dos pasillos con una distancia.
    void agregarAristaAlmacen();
    // Quita la conexion entre dos pasillos.
    void eliminarAristaAlmacen();
    // Muestra los vertices y la matriz de adyacencia del almacen.
    void verMapaAlmacen();
    // Muestra los recorridos BFS y DFS desde un vertice.
    void recorridosAlmacen();
    // Calcula con Dijkstra la distancia y el camino entre dos puntos del almacen.
    void distanciaEntreDosPuntos();
    // Calcula la via mas corta entre las ubicaciones de dos productos.
    void rutaEntreProductos();
    // Surte una entrega pendiente con la ruta optima (Dijkstra + backtracking).
    void surtirEntrega();
    // Recorre las paradas de la ruta de surtido hacia adelante y hacia atras.
    void recorrerRutaSurtido();

    // Forma un cliente en la fila de caja.
    void formarCliente();
    // Atiende al siguiente cliente de la fila y busca su membresia en el arbol.
    void atenderSiguiente();
    // Agrega un producto al carrito validando existencia y aplicando el mejor descuento.
    void agregarAlCarrito();
    // Quita piezas de un producto del carrito.
    void quitarDelCarrito();
    // Revierte la ultima accion del carrito sacandola de la pila.
    void deshacerUltimaAccion();
    // Cobra la venta, descuenta existencias, guarda el ticket y lo imprime.
    void cobrar();
    // Cancela la venta en curso sin cobrar.
    void cancelarVenta();
    // Muestra el carrito y la fila de espera.
    void verCarritoYFila();
    // Navega los tickets del dia hacia adelante y hacia atras.
    void navegarHistorial();

    // Menu de clientes con membresia (arbol binario de busqueda).
    void menuClientes();
    // Menu de proveedores (lista simple con encabezado).
    void menuProveedores();
    // Menu de turnos de cajeros (lista simple circular).
    void rotarTurno();
    // Menu del carrusel de promociones (lista doble circular).
    void menuPromociones();
    // Registra un pedido a domicilio de hasta 6 productos.
    void registrarEntrega();
    // Recorre la ruta de entregas en ciclo y marca entregas realizadas.
    void recorrerEntregas();
    // Sugiere productos que se compran juntos y su distancia en el almacen.
    void sugerirRelacionados();
    // Muestra la lista de adyacencia completa de productos relacionados.
    void verGrafoRelacionados();

    // Reporta los productos con existencia menor al minimo.
    void reporteBajoInventario();
    // Reporta los tickets y el total vendido del dia.
    void reporteVentasDelDia();
    // Reporta los productos con mas piezas vendidas en el dia.
    void reporteMasVendidos();
    // Muestra la matriz de piezas vendidas por categoria y cajero.
    void reporteMatrizCategorias();
    // Lee un registro del archivo de longitud fija por su posicion.
    void consultarArchivoLF();
};

#endif
