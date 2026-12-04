#ifndef SISTEMA_H
#define SISTEMA_H

#include <string>
#include "Constantes.h"
#include "Utilidades.h"
#include "Inventario.h"
#include "Pila.h"
#include "Cola.h"
#include "ListaSimple.h"
#include "ListaDoble.h"
#include "ArbolClientes.h"
#include "Grafo.h"
#include "Venta.h"
#include "Modelos.h"
#include "Archivos.h"
using namespace std;

// Clase principal: junta todas las estructuras y los menus del sistema
class Sistema {
private:
    string fecha;

    Inventario inventario;               // RF-01..03  arreglo fijo
    Cola<ClienteFila> fila;              // RF-04      cola
    ListaDLSE<Venta> historial;          // RF-08      lista doble lineal sin encabezado
    ArbolClientes clientes;              // RF-09      ABB
    ListaSLCE<Proveedor> proveedores;    // RF-10      lista simple lineal con encabezado
    ListaSCSE<Cajero> cajeros;           // RF-11      lista simple circular sin encabezado
    ListaDCSE<Promocion> promociones;    // RF-12      lista doble circular sin encabezado
    ListaDLCE<Categoria> categorias;     // RF-13      lista doble lineal con encabezado
    ListaSCCE<Entrega> entregas;         // RF-14      lista simple circular con encabezado
    Grafo almacen;                       // RF-16/21   matriz de adyacencia
    GrafoProductos relacionados;         // RF-17      lista de adyacencia
    ListaDCCE<Parada> rutaSurtido;       // RF-15/21   lista doble circular con encabezado

    bool rutaPendiente;      // hay una ruta calculada que aun no se surte
    int distanciaRuta;
    int siguienteFolioVenta;
    int siguienteFolioEntrega;

    // ---- arranque / cierre ----
    string pedirFecha();
    void cargarTodo();
    void guardarTodo();
    void datosInicialesCategorias();
    void datosInicialesMapa();
    void datosInicialesProductos();
    void datosInicialesClientes();
    void datosInicialesProveedores();
    void datosInicialesCajeros();
    void datosInicialesPromociones();
    void datosInicialesRelaciones();

    // ---- utilidades ----
    string nombreCategoria(int id);
    int pedirProducto(const string& mensaje);     // indice en el catalogo o -1
    int pedirCategoria();
    int pedirVertice(const string& mensaje);
    void mostrarDetalleProducto(Producto& p);
    void mostrarSugerencias(int codigo);
    void registrarEntrega(const string& cliente, float total);
    void guardarCatalogo();

    // ---- menus ----
    void menuInventario();
    void altaProducto();
    void bajaProducto();
    void modificarProducto();
    void buscarPorNombre();
    void menuOrdenar();
    void menuUbicaciones();
    void leerPorPosicionLF();

    void menuCaja();
    void atenderCliente();

    void menuHistorial();
    void menuClientes();
    void menuProveedores();
    void menuCajeros();
    void menuPromociones();
    void menuCategorias();
    void menuEntregas();

    void menuAlmacen();
    void agregarConexion();
    void rutaEntreDosPuntos();
    void calcularRutaSurtido();
    void aplicarSurtido();
    void menuRecorrerRuta();
    void menuRelacionados();

    void menuReportes();
    void reporteBajoInventario();
    void reporteVentasDelDia();
    void reporteMasVendidos();
    void reporteVentasPorCategoria();

public:
    Sistema();
    void iniciar();
};

#endif
