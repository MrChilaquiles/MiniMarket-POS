#include "Tienda.h"
#include "util/Utilidades.h"
#include <iostream>
#include <iomanip>

// Crea la tienda con todas sus estructuras vacias.
Tienda::Tienda() {
    for (int i = 0; i < MAX_CATEGORIAS; i++) {
        for (int j = 0; j < MAX_CAJEROS; j++) {
            ventasPorCategoria[i][j] = 0;
        }
    }
    hayClienteEnCaja = false;
    clienteMembresia = NULL;
}

// Carga todos los archivos en el orden correcto (productos antes que ubicaciones).
void Tienda::cargarTodo() {
    archDelim.cargarCategorias(categorias);
    archProductos.cargarTodos(catalogo);
    archDelim.cargarUbicaciones(catalogo);
    archDelim.cargarAlmacen(mapa);
    archDelim.cargarClientes(clientes);
    archDelim.cargarProveedores(proveedores);
    archDelim.cargarCajeros(turnos);
    archDelim.cargarPromos(promos);
    archDelim.cargarEntregas(entregas);
    archDelim.cargarRelacionados(relacionados);
    archVentas.cargarDelDia(fechaHoy(), historial);
    for (NodoVenta *aux = historial.getPrimero(); aux != NULL; aux = aux->sig) {
        registrarEnMatriz(aux->getDato());
    }
    historial.irAlUltimo();
}

// Guarda todos los archivos al salir.
void Tienda::guardarTodo() {
    archProductos.guardarTodos(catalogo);
    guardarTexto();
}

// Guarda todos los archivos de texto con delimitadores.
void Tienda::guardarTexto() {
    archDelim.guardarCategorias(categorias);
    archDelim.guardarUbicaciones(catalogo);
    archDelim.guardarAlmacen(mapa);
    archDelim.guardarClientes(clientes);
    archDelim.guardarProveedores(proveedores);
    archDelim.guardarCajeros(turnos);
    archDelim.guardarPromos(promos);
    archDelim.guardarEntregas(entregas);
    archDelim.guardarRelacionados(relacionados);
}

// Pide un codigo y regresa el indice del producto activo en el catalogo (-1 si no existe).
int Tienda::pedirProductoActivo(string mensaje) {
    int codigo = leerEntero(mensaje, 1000, 9999);
    int pos = catalogo.buscarBinaria(codigo);
    if (pos == -1 || !catalogo.getProducto(pos).estaActivo()) {
        cout << "\t!!! No existe un producto activo con el codigo " << codigo << " !!!\n";
        return -1;
    }
    return pos;
}

// Pide un vertice existente del mapa del almacen.
int Tienda::pedirVertice(string mensaje, bool permitirEntrada) {
    int minimo = permitirEntrada ? 0 : 1;
    return leerEntero(mensaje, minimo, mapa.getNumVertices() - 1);
}

// Suma a la matriz de ventas las piezas de un ticket por categoria y cajero.
void Tienda::registrarEnMatriz(Venta *v) {
    Cajero cajero;
    if (!turnos.buscarPorNombre(v->getCajero(), cajero)) {
        return;
    }
    int col = cajero.getId();
    if (col < 0 || col >= MAX_CAJEROS) {
        return;
    }
    for (NodoItem *aux = v->getItems().getPrimero(); aux != NULL; aux = aux->sig) {
        int pos = catalogo.buscarBinaria(aux->getDato().getCodigo());
        if (pos == -1) {
            continue;
        }
        int fila = catalogo.getProducto(pos).getCategoria();
        if (fila >= 0 && fila < MAX_CATEGORIAS) {
            ventasPorCategoria[fila][col] += aux->getDato().getCantidad();
        }
    }
}

// Muestra la ruta de surtido parada por parada con el camino entre cada una.
void Tienda::mostrarRutaDetallada() {
    rutaSurtido.irAlPrimero();
    int anterior = VERTICE_ENTRADA;
    for (int i = 0; i < rutaSurtido.getTotal(); i++) {
        ParadaRuta p;
        rutaSurtido.getActual(p);
        cout << "  " << (i + 1) << ") ";
        if (p.getCodigoProducto() == -1) {
            cout << "Regresar a " << mapa.getNombre(p.getVertice());
        } else {
            int pos = catalogo.buscarBinaria(p.getCodigoProducto());
            Producto &prod = catalogo.getProducto(pos);
            int u = prod.buscarUbicacion(p.getVertice());
            cout << "Ir a " << mapa.getNombre(p.getVertice()) << " [" << prod.getUbicacion(u).getPasillo()
                 << "] y tomar " << p.getCantidad() << " x " << prod.getNombre();
        }
        cout << "  (+" << p.getDistanciaDesdeAnterior() << ")\n";
        mapa.mostrarCamino(anterior, p.getVertice());
        anterior = p.getVertice();
        rutaSurtido.avanzar();
    }
    rutaSurtido.irAlPrimero();
    cout << "  DISTANCIA TOTAL: " << rutaSurtido.distanciaTotal() << "\n";
}

// Muestra el carrito, el cliente en caja y el total parcial.
void Tienda::mostrarVentaEnCurso() {
    Cajero cajero;
    if (turnos.getActual(cajero)) {
        cout << "  Cajero en turno: " << cajero.getNombre() << "\n";
    }
    if (hayClienteEnCaja) {
        cout << "  Cliente en caja: " << clienteEnCaja.getNombre();
        if (clienteMembresia != NULL) {
            cout << "  (membresia " << clienteMembresia->getFolio() << ", " << fixed << setprecision(1)
                 << clienteMembresia->getDescuento() << "% de descuento)";
        }
        cout << "\n";
    } else {
        cout << "  No hay cliente en caja.\n";
    }
    cout << "  --------------------------------------------------------------\n";
    carrito.mostrar();
    if (!carrito.vacia()) {
        cout << "  --------------------------------------------------------------\n";
        cout << "  Total parcial: $" << fixed << setprecision(2) << carrito.calcularTotal() << "\n";
    }
}
