#include <iostream>
#include "util/Utilidades.h"
#include "Tienda.h"
using namespace std;

// Menu de inventario, busquedas, ordenamientos, ubicaciones y categorias.
void menuInventario(Tienda &tienda) {
    const string ops[] = {"Alta de producto", "Baja de producto", "Modificar producto",
                          "Buscar por codigo (binaria)", "Buscar por nombre (lineal)",
                          "Listar por codigo (insercion)", "Listar por nombre (seleccion)",
                          "Listar por precio (burbuja)", "Agregar ubicacion / reabastecer",
                          "Navegar categorias"};
    int op;
    while ((op = mostrarMenu("Inventario y ubicaciones", ops, 10)) != 0) {
        switch (op) {
            case 1:  tienda.altaProducto(); break;
            case 2:  tienda.bajaProducto(); break;
            case 3:  tienda.modificarProducto(); break;
            case 4:  tienda.consultarPorCodigo(); break;
            case 5:  tienda.consultarPorNombre(); break;
            case 6:  tienda.listarOrdenado(1); break;
            case 7:  tienda.listarOrdenado(2); break;
            case 8:  tienda.listarOrdenado(3); break;
            case 9:  tienda.agregarUbicacion(); break;
            case 10: tienda.navegarCategorias(); break;
        }
    }
}

// Menu de caja: fila, carrito, deshacer, cobro, historial y turnos.
void menuCaja(Tienda &tienda) {
    const string ops[] = {"Formar cliente en fila", "Atender siguiente cliente",
                          "Agregar producto al carrito", "Quitar producto del carrito",
                          "Deshacer ultima accion", "Cobrar y emitir ticket", "Cancelar venta",
                          "Ver venta en curso y fila", "Historial del dia", "Turnos de cajeros"};
    int op;
    while ((op = mostrarMenu("Caja (ventas)", ops, 10)) != 0) {
        switch (op) {
            case 1:  tienda.formarCliente(); break;
            case 2:  tienda.atenderSiguiente(); break;
            case 3:  tienda.agregarAlCarrito(); break;
            case 4:  tienda.quitarDelCarrito(); break;
            case 5:  tienda.deshacerUltimaAccion(); break;
            case 6:  tienda.cobrar(); break;
            case 7:  tienda.cancelarVenta(); break;
            case 8:  tienda.verCarritoYFila(); break;
            case 9:  tienda.navegarHistorial(); break;
            case 10: tienda.rotarTurno(); break;
        }
    }
}

// Menu de clientes con membresia, proveedores, promociones y relacionados.
void menuClientesProveedores(Tienda &tienda) {
    const string ops[] = {"Clientes con membresia", "Proveedores", "Promociones",
                          "Sugerir productos relacionados", "Ver grafo de relacionados"};
    int op;
    while ((op = mostrarMenu("Clientes y proveedores", ops, 5)) != 0) {
        switch (op) {
            case 1: tienda.menuClientes(); break;
            case 2: tienda.menuProveedores(); break;
            case 3: tienda.menuPromociones(); break;
            case 4: tienda.sugerirRelacionados(); break;
            case 5: tienda.verGrafoRelacionados(); break;
        }
    }
}

// Menu de logistica: mapa del almacen, rutas y entregas a domicilio.
void menuLogistica(Tienda &tienda) {
    const string ops[] = {"Ver mapa del almacen (matriz)", "Agregar pasillo/seccion (vertice)",
                          "Conectar pasillos (arista)", "Quitar conexion (arista)",
                          "Recorridos BFS y DFS", "Distancia entre dos puntos (Dijkstra)",
                          "Via mas corta entre dos productos", "Registrar entrega a domicilio",
                          "Surtir entrega (ruta optima)", "Recorrer ruta de surtido",
                          "Recorrer ruta de entregas"};
    int op;
    while ((op = mostrarMenu("Logistica y almacen", ops, 11)) != 0) {
        switch (op) {
            case 1:  tienda.verMapaAlmacen(); break;
            case 2:  tienda.agregarVerticeAlmacen(); break;
            case 3:  tienda.agregarAristaAlmacen(); break;
            case 4:  tienda.eliminarAristaAlmacen(); break;
            case 5:  tienda.recorridosAlmacen(); break;
            case 6:  tienda.distanciaEntreDosPuntos(); break;
            case 7:  tienda.rutaEntreProductos(); break;
            case 8:  tienda.registrarEntrega(); break;
            case 9:  tienda.surtirEntrega(); break;
            case 10: tienda.recorrerRutaSurtido(); break;
            case 11: tienda.recorrerEntregas(); break;
        }
    }
}

// Menu de reportes del dia y consulta directa del archivo LF.
void menuReportes(Tienda &tienda) {
    const string ops[] = {"Bajo inventario", "Ventas del dia", "Mas vendidos",
                          "Matriz ventas por categoria/cajero", "Leer productos.dat por posicion (LF)"};
    int op;
    while ((op = mostrarMenu("Reportes", ops, 5)) != 0) {
        switch (op) {
            case 1: tienda.reporteBajoInventario(); break;
            case 2: tienda.reporteVentasDelDia(); break;
            case 3: tienda.reporteMasVendidos(); break;
            case 4: tienda.reporteMatrizCategorias(); break;
            case 5: tienda.consultarArchivoLF(); break;
        }
    }
}

// Punto de entrada: carga los datos, muestra el menu principal y guarda al salir.
int main() {
    Tienda tienda;
    tienda.cargarTodo();

    const string ops[] = {"Inventario y ubicaciones", "Caja (ventas)",
                          "Clientes y proveedores", "Logistica y almacen", "Reportes"};
    int op;
    while ((op = mostrarMenu("Menu principal", ops, 5)) != 0) {
        switch (op) {
            case 1: menuInventario(tienda); break;
            case 2: menuCaja(tienda); break;
            case 3: menuClientesProveedores(tienda); break;
            case 4: menuLogistica(tienda); break;
            case 5: menuReportes(tienda); break;
        }
    }

    tienda.guardarTodo();
    cout << "\nDatos guardados. Hasta luego.\n";
    return 0;
}
