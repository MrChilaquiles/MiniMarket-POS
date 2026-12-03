#ifndef ARCHIVOSDELIMITADOS_H
#define ARCHIVOSDELIMITADOS_H

#include "../estructuras/Catalogo.h"
#include "../estructuras/ArbolClientes.h"
#include "../estructuras/ListaProveedores.h"
#include "../estructuras/TurnoCajeros.h"
#include "../estructuras/CarruselPromos.h"
#include "../estructuras/ListaCategorias.h"
#include "../estructuras/RutaEntregas.h"
#include "../estructuras/MapaAlmacen.h"
#include "../estructuras/GrafoRelacionados.h"

class ArchivosDelimitados {
public:
    // Carga codigoProducto|vertice|pasillo|existencia en los productos del catalogo.
    bool cargarUbicaciones(Catalogo &catalogo);
    // Guarda las ubicaciones de los productos activos.
    bool guardarUbicaciones(Catalogo &catalogo);
    // Carga id|nombre en la lista de categorias.
    bool cargarCategorias(ListaCategorias &lista);
    // Guarda las categorias en el orden de la lista.
    bool guardarCategorias(ListaCategorias &lista);
    // Carga lineas V|id|nombre y A|origen|destino|peso en el mapa.
    bool cargarAlmacen(MapaAlmacen &mapa);
    // Guarda los vertices y cada arista una sola vez (i < j).
    bool guardarAlmacen(MapaAlmacen &mapa);
    // Carga folio|nombre|telefono|descuento insertando en el arbol en el orden del archivo.
    bool cargarClientes(ArbolClientes &arbol);
    // Guarda los clientes en preorden para conservar la forma del arbol.
    bool guardarClientes(ArbolClientes &arbol);
    // Carga id|nombre|empresa|telefono en la lista de proveedores.
    bool cargarProveedores(ListaProveedores &lista);
    // Guarda los proveedores en el orden de la lista.
    bool guardarProveedores(ListaProveedores &lista);
    // Carga id|nombre en la rotacion de cajeros.
    bool cargarCajeros(TurnoCajeros &turnos);
    // Guarda los cajeros empezando por el que esta en turno.
    bool guardarCajeros(TurnoCajeros &turnos);
    // Carga codigoProducto|porcentaje|descripcion en el carrusel.
    bool cargarPromos(CarruselPromos &carrusel);
    // Guarda todas las promociones del carrusel.
    bool guardarPromos(CarruselPromos &carrusel);
    // Carga folio|cliente|direccion|surtido|cod,cant;cod,cant en la ruta de entregas.
    bool cargarEntregas(RutaEntregas &ruta);
    // Guarda todos los pedidos de la ruta de entregas.
    bool guardarEntregas(RutaEntregas &ruta);
    // Carga codigoA|codigoB|peso en el grafo de relacionados.
    bool cargarRelacionados(GrafoRelacionados &grafo);
    // Guarda cada par de productos relacionados una sola vez (A < B).
    bool guardarRelacionados(GrafoRelacionados &grafo);
};

#endif
