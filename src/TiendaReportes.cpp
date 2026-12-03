#include "Tienda.h"
#include "util/Utilidades.h"
#include <iostream>
#include <iomanip>

// Reporta los productos con existencia menor al minimo.
void Tienda::reporteBajoInventario() {
    limpiarPantalla();
    encabezado("Productos con bajo inventario");
    cout << "  Productos con menos de " << STOCK_MINIMO << " piezas en total:\n\n";
    catalogo.reporteBajoInventario(STOCK_MINIMO);
    pausar();
}

// Reporta los tickets y el total vendido del dia.
void Tienda::reporteVentasDelDia() {
    limpiarPantalla();
    encabezado("Ventas del dia " + fechaHoy());
    if (historial.vacia()) {
        cout << "\t!!! Aun no hay ventas hoy !!!\n";
        pausar();
        return;
    }
    cout << "  Ticket  Cajero        Cliente  Renglones       Total\n";
    for (NodoVenta *aux = historial.getPrimero(); aux != NULL; aux = aux->sig) {
        Venta *v = aux->getDato();
        cout << "  " << setw(6) << v->getFolio() << "  " << left << setw(12) << v->getCajero() << right
             << setw(8) << v->getFolioCliente() << setw(11) << v->getItems().contarProductos()
             << "  $" << setw(10) << fixed << setprecision(2) << v->getTotal() << "\n";
    }
    float total = historial.totalVendido();
    int tickets = historial.cantidadTickets();
    cout << "\n  Tickets: " << tickets << "\n";
    cout << "  Total vendido: $" << total << "  (IVA incluido: $" << total - total / (1 + IVA) << ")\n";
    cout << "  Ticket promedio: $" << total / tickets << "\n";
    pausar();
}

// Reporta los productos con mas piezas vendidas en el dia.
void Tienda::reporteMasVendidos() {
    limpiarPantalla();
    encabezado("Productos mas vendidos del dia");
    int indices[MAX_PRODUCTOS];
    int piezas[MAX_PRODUCTOS];
    int n = 0;
    for (int i = 0; i < catalogo.getCantidad(); i++) {
        int vendidas = historial.piezasVendidas(catalogo.getProducto(i).getCodigo());
        if (vendidas > 0) {
            indices[n] = i;
            piezas[n] = vendidas;
            n++;
        }
    }
    if (n == 0) {
        cout << "\t!!! Aun no hay ventas hoy !!!\n";
        pausar();
        return;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (piezas[j] < piezas[j + 1]) {
                int aux = piezas[j];
                piezas[j] = piezas[j + 1];
                piezas[j + 1] = aux;
                aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }
    int limite = (n < 10) ? n : 10;
    for (int i = 0; i < limite; i++) {
        Producto &p = catalogo.getProducto(indices[i]);
        cout << "  " << setw(2) << (i + 1) << ". " << setw(5) << p.getCodigo() << "  " << left << setw(28)
             << p.getNombre() << right << setw(5) << piezas[i] << " pzas\n";
    }
    pausar();
}

// Muestra la matriz de piezas vendidas por categoria y cajero.
void Tienda::reporteMatrizCategorias() {
    limpiarPantalla();
    encabezado("Piezas vendidas por categoria y cajero (arreglo 2D)");
    Cajero cajeros[MAX_CAJEROS];
    int nc = turnos.obtenerTodos(cajeros, MAX_CAJEROS);
    for (int i = 1; i < nc; i++) {
        Cajero aux = cajeros[i];
        int j = i - 1;
        while (j >= 0 && cajeros[j].getId() > aux.getId()) {
            cajeros[j + 1] = cajeros[j];
            j--;
        }
        cajeros[j + 1] = aux;
    }
    cout << "  " << left << setw(20) << "Categoria" << right;
    for (int j = 0; j < nc; j++) {
        cout << setw(9) << cajeros[j].getNombre().substr(0, 8);
    }
    cout << setw(9) << "TOTAL" << "\n";
    int totalCol[MAX_CAJEROS] = {0};
    for (NodoCategoria *aux = categorias.getPrimero(); aux != NULL; aux = aux->sig) {
        int f = aux->getDato().getId();
        if (f < 0 || f >= MAX_CATEGORIAS) {
            continue;
        }
        int totalFila = 0;
        cout << "  " << left << setw(20) << aux->getDato().getNombre().substr(0, 19) << right;
        for (int j = 0; j < nc; j++) {
            int c = cajeros[j].getId();
            int valor = (c >= 0 && c < MAX_CAJEROS) ? ventasPorCategoria[f][c] : 0;
            cout << setw(9) << valor;
            totalFila += valor;
            totalCol[j] += valor;
        }
        cout << setw(9) << totalFila << "\n";
    }
    cout << "  " << left << setw(20) << "TOTAL" << right;
    int granTotal = 0;
    for (int j = 0; j < nc; j++) {
        cout << setw(9) << totalCol[j];
        granTotal += totalCol[j];
    }
    cout << setw(9) << granTotal << "\n";
    pausar();
}

// Lee un registro del archivo de longitud fija por su posicion.
void Tienda::consultarArchivoLF() {
    limpiarPantalla();
    encabezado("Acceso directo al archivo de longitud fija");
    int total = archProductos.contarRegistros();
    cout << "  productos.dat tiene " << total << " registros de " << sizeof(RegistroProducto)
         << " bytes cada uno.\n";
    if (total == 0) {
        pausar();
        return;
    }
    int pos = leerEntero("Posicion a leer (0 a " + to_string(total - 1) + "): ", 0, total - 1);
    RegistroProducto reg;
    if (archProductos.leerPorPosicion(pos, reg)) {
        cout << "\n  seekg(" << pos << " * " << sizeof(RegistroProducto) << ") = byte "
             << pos * sizeof(RegistroProducto) << "\n";
        cout << "  Codigo: " << reg.codigo << "\n  Nombre: " << reg.nombre << "\n  Precio: $"
             << fixed << setprecision(2) << reg.precio << "\n  Categoria: " << reg.categoria
             << " (" << categorias.nombreDe(reg.categoria) << ")\n  Activo: " << (reg.activo ? "si" : "no (baja logica)")
             << "\n";
    }
    pausar();
}
