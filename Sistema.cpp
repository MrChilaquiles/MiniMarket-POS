#include <iostream>
#include <iomanip>
#include "Sistema.h"
using namespace std;

Sistema::Sistema()
    : rutaPendiente(false), distanciaRuta(0), siguienteFolioVenta(1), siguienteFolioEntrega(1) {}

// =====================================================================
//  ARRANQUE Y CIERRE  (RF-19)
// =====================================================================
string Sistema::pedirFecha() {
    while (true) {
        string f = leerLinea("Fecha de hoy (DD/MM/AAAA): ");
        if (f.size() == 10 && f[2] == '/' && f[5] == '/') {
            int d, m, a;
            if (esEntero(f.substr(0, 2), d) && esEntero(f.substr(3, 2), m) && esEntero(f.substr(6, 4), a) &&
                d >= 1 && d <= 31 && m >= 1 && m <= 12 && a >= 2000)
                return f;
        }
        cout << "  Formato invalido. Ejemplo: 24/11/2026\n";
    }
}

void Sistema::iniciar() {
    titulo("MINIMARKET POS - Sistema de punto de venta");
    try {
        fecha = pedirFecha();
        cargarTodo();

        int op;
        do {
            titulo("MENU PRINCIPAL   (" + fecha + ")");
            Cajero* c = cajeros.getActual();
            Promocion* pr = promociones.getActual();
            cout << "  Cajero en turno: " << (c ? c->getNombre() : "(ninguno)")
                 << "   |   Clientes en fila: " << fila.getTam() << "\n";
            if (pr) cout << "  Promocion: " << pr->getDescripcion() << "\n";
            cout << "--------------------------------------------------\n"
                 << "   1. Inventario y ubicaciones\n"
                 << "   2. Caja (fila, carrito y cobro)\n"
                 << "   3. Historial de ventas del dia\n"
                 << "   4. Clientes con membresia\n"
                 << "   5. Proveedores\n"
                 << "   6. Turnos de cajeros\n"
                 << "   7. Promociones\n"
                 << "   8. Categorias\n"
                 << "   9. Entregas a domicilio\n"
                 << "  10. Almacen y ruta de surtido\n"
                 << "  11. Reportes\n"
                 << "  12. Guardar datos ahora\n"
                 << "   0. Guardar y salir\n";
            op = leerEntero("Opcion: ", 0, 12);
            switch (op) {
                case 1: menuInventario(); break;
                case 2: menuCaja(); break;
                case 3: menuHistorial(); break;
                case 4: menuClientes(); break;
                case 5: menuProveedores(); break;
                case 6: menuCajeros(); break;
                case 7: menuPromociones(); break;
                case 8: menuCategorias(); break;
                case 9: menuEntregas(); break;
                case 10: menuAlmacen(); break;
                case 11: menuReportes(); break;
                case 12: guardarTodo(); cout << "  Datos guardados.\n"; break;
            }
        } while (op != 0);
    } catch (FinDeEntrada&) {
        cout << "\n  Fin de la entrada.\n";
    }
    guardarTodo();
    cout << "  Datos guardados en la carpeta data/. Hasta luego.\n";
}

void Sistema::cargarTodo() {
    if (!Archivos::cargarCategorias(categorias) || categorias.estaVacia()) datosInicialesCategorias();
    if (!Archivos::cargarMapa(almacen)) datosInicialesMapa();
    if (!Archivos::cargarProductos(inventario)) datosInicialesProductos();
    else Archivos::cargarUbicaciones(inventario, almacen);
    if (!Archivos::cargarClientes(clientes)) datosInicialesClientes();
    if (!Archivos::cargarProveedores(proveedores)) datosInicialesProveedores();
    if (!Archivos::cargarCajeros(cajeros) || cajeros.estaVacia()) datosInicialesCajeros();
    if (!Archivos::cargarPromociones(promociones)) datosInicialesPromociones();
    if (!Archivos::cargarRelaciones(relacionados)) datosInicialesRelaciones();

    int maxEntrega = 0, maxVenta = 0;
    Archivos::cargarEntregas(entregas, maxEntrega);
    Archivos::cargarVentas(historial, fecha, maxVenta);
    siguienteFolioEntrega = maxEntrega + 1;
    siguienteFolioVenta = maxVenta + 1;

    guardarTodo();   // crea los archivos que no existian
    cout << "  Datos cargados: " << inventario.getNumProductos() << " productos, "
         << clientes.getTotal() << " clientes, " << historial.getTam() << " ventas de hoy.\n";
}

void Sistema::guardarTodo() {
    bool ok = Archivos::guardarProductos(inventario);
    ok = Archivos::guardarUbicaciones(inventario) && ok;
    ok = Archivos::guardarClientes(clientes) && ok;
    ok = Archivos::guardarProveedores(proveedores) && ok;
    ok = Archivos::guardarCajeros(cajeros) && ok;
    ok = Archivos::guardarPromociones(promociones) && ok;
    ok = Archivos::guardarCategorias(categorias) && ok;
    ok = Archivos::guardarEntregas(entregas) && ok;
    ok = Archivos::guardarMapa(almacen) && ok;
    ok = Archivos::guardarRelaciones(relacionados) && ok;
    if (!ok) cout << "  AVISO: no se pudieron escribir los archivos. Verifique que exista la carpeta data/\n";
}

void Sistema::guardarCatalogo() {
    Archivos::guardarProductos(inventario);
    Archivos::guardarUbicaciones(inventario);
}

// ---------------- datos de ejemplo (primera ejecucion) ----------------
void Sistema::datosInicialesCategorias() {
    categorias.insertarOrdenado(Categoria(1, "Abarrotes"));
    categorias.insertarOrdenado(Categoria(2, "Lacteos"));
    categorias.insertarOrdenado(Categoria(3, "Bebidas"));
    categorias.insertarOrdenado(Categoria(4, "Limpieza"));
    categorias.insertarOrdenado(Categoria(5, "Botanas y dulces"));
    categorias.insertarOrdenado(Categoria(6, "Panaderia"));
}

void Sistema::datosInicialesMapa() {
    almacen.limpiar();
    almacen.agregarVertice("Entrada");          // 0
    almacen.agregarVertice("Pasillo 1");        // 1
    almacen.agregarVertice("Pasillo 2");        // 2
    almacen.agregarVertice("Pasillo 3");        // 3
    almacen.agregarVertice("Pasillo 4");        // 4
    almacen.agregarVertice("Refrigeradores");   // 5
    almacen.agregarVertice("Bodega A");         // 6
    almacen.agregarVertice("Bodega B");         // 7
    almacen.agregarVertice("Anden de carga");   // 8
    almacen.agregarArista(0, 1, 4);
    almacen.agregarArista(0, 5, 6);
    almacen.agregarArista(1, 2, 3);
    almacen.agregarArista(1, 5, 5);
    almacen.agregarArista(2, 3, 3);
    almacen.agregarArista(2, 7, 9);
    almacen.agregarArista(3, 4, 3);
    almacen.agregarArista(3, 6, 6);
    almacen.agregarArista(4, 6, 4);
    almacen.agregarArista(5, 7, 7);
    almacen.agregarArista(6, 7, 3);
    almacen.agregarArista(7, 8, 5);
}

void Sistema::datosInicialesProductos() {
    inventario.vaciar();
    Producto p;
    p = Producto(1001, "Arroz 1 kg", 32.50f, 20, 1);
    p.agregarUbicacion(Ubicacion(2, "P2-R1-N1", 30)); p.agregarUbicacion(Ubicacion(6, "BA-R3-N2", 50)); inventario.alta(p);
    p = Producto(1002, "Frijol negro 1 kg", 38.00f, 15, 1);
    p.agregarUbicacion(Ubicacion(2, "P2-R2-N1", 20)); p.agregarUbicacion(Ubicacion(7, "BB-R1-N1", 40)); inventario.alta(p);
    p = Producto(1003, "Aceite vegetal 1 L", 45.90f, 10, 1);
    p.agregarUbicacion(Ubicacion(3, "P3-R1-N2", 12)); p.agregarUbicacion(Ubicacion(6, "BA-R1-N1", 30)); inventario.alta(p);
    p = Producto(1004, "Azucar 1 kg", 29.00f, 3, 1);
    p.agregarUbicacion(Ubicacion(2, "P2-R3-N2", 8)); inventario.alta(p);
    p = Producto(2001, "Leche entera 1 L", 27.50f, 24, 2);
    p.agregarUbicacion(Ubicacion(5, "RF-1-N1", 40)); p.agregarUbicacion(Ubicacion(7, "BB-RF-N1", 60)); inventario.alta(p);
    p = Producto(2002, "Yogurt natural 1 L", 21.00f, 12, 2);
    p.agregarUbicacion(Ubicacion(5, "RF-2-N2", 18)); inventario.alta(p);
    p = Producto(2003, "Queso panela 400 g", 68.00f, 4, 2);
    p.agregarUbicacion(Ubicacion(5, "RF-3-N1", 10)); inventario.alta(p);
    p = Producto(3001, "Agua natural 1.5 L", 15.00f, 30, 3);
    p.agregarUbicacion(Ubicacion(4, "P4-R1-N1", 48)); p.agregarUbicacion(Ubicacion(8, "AN-R1-N1", 100)); inventario.alta(p);
    p = Producto(3002, "Refresco de cola 2 L", 36.00f, 18, 3);
    p.agregarUbicacion(Ubicacion(4, "P4-R2-N1", 24)); p.agregarUbicacion(Ubicacion(8, "AN-R2-N1", 60)); inventario.alta(p);
    p = Producto(3003, "Jugo de naranja 1 L", 26.50f, 2, 3);
    p.agregarUbicacion(Ubicacion(4, "P4-R3-N2", 12)); p.agregarUbicacion(Ubicacion(7, "BB-R2-N3", 20)); inventario.alta(p);
    p = Producto(4001, "Detergente en polvo 1 kg", 42.00f, 9, 4);
    p.agregarUbicacion(Ubicacion(3, "P3-R4-N1", 15)); p.agregarUbicacion(Ubicacion(6, "BA-R5-N2", 25)); inventario.alta(p);
    p = Producto(4002, "Cloro 1 L", 19.50f, 14, 4);
    p.agregarUbicacion(Ubicacion(3, "P3-R5-N1", 20)); inventario.alta(p);
    p = Producto(5001, "Papas fritas 45 g", 18.00f, 25, 5);
    p.agregarUbicacion(Ubicacion(1, "P1-R1-N2", 40)); inventario.alta(p);
    p = Producto(5002, "Galletas surtidas", 22.00f, 16, 5);
    p.agregarUbicacion(Ubicacion(1, "P1-R2-N1", 30)); p.agregarUbicacion(Ubicacion(6, "BA-R2-N3", 35)); inventario.alta(p);
    p = Producto(6001, "Pan de caja grande", 48.00f, 8, 6);
    p.agregarUbicacion(Ubicacion(1, "P1-R3-N1", 10)); inventario.alta(p);
    p = Producto(6002, "Bolillo", 3.00f, 40, 6);
    p.agregarUbicacion(Ubicacion(1, "P1-R4-N1", 60)); inventario.alta(p);
    inventario.ordenarInsercionCodigo();
}

void Sistema::datosInicialesClientes() {
    clientes.insertar(Cliente(20456, "Juan Perez", "3398765432", 10));
    clientes.insertar(Cliente(10234, "Maria Lopez", "3312345678", 5));
    clientes.insertar(Cliente(30789, "Luis Gomez", "3322223333", 5));
    clientes.insertar(Cliente(15000, "Ana Ruiz", "3311112222", 7));
}

void Sistema::datosInicialesProveedores() {
    proveedores.insertar(Proveedor(1, "Lacteos del Bajio", "3330001111", "Leche, yogurt, queso"));
    proveedores.insertar(Proveedor(2, "Panificadora Jalisco", "3330002222", "Pan de caja, bolillo"));
    proveedores.insertar(Proveedor(3, "Bebidas de Occidente", "3330003333", "Agua, refresco, jugo"));
    proveedores.insertar(Proveedor(4, "Abarrotera La Central", "3330004444", "Arroz, frijol, aceite, azucar"));
}

void Sistema::datosInicialesCajeros() {
    cajeros.insertar(Cajero(1, "Carlos"));
    cajeros.insertar(Cajero(2, "Sofia"));
    cajeros.insertar(Cajero(3, "Diego"));
}

void Sistema::datosInicialesPromociones() {
    promociones.insertar(Promocion(1, "2x1 en yogurt natural los martes"));
    promociones.insertar(Promocion(2, "10% de descuento en detergente"));
    promociones.insertar(Promocion(3, "Lleva 3 aguas de 1.5 L y paga 2"));
    promociones.insertar(Promocion(4, "Bolillo a $2.50 despues de las 7 pm"));
}

void Sistema::datosInicialesRelaciones() {
    relacionados.agregarRelacion(1001, 1002, 3);
    relacionados.agregarRelacion(2001, 6001, 4);
    relacionados.agregarRelacion(5001, 3002, 5);
    relacionados.agregarRelacion(1003, 1001, 2);
    relacionados.agregarRelacion(6002, 2001, 2);
}

// =====================================================================
//  UTILIDADES
// =====================================================================
string Sistema::nombreCategoria(int id) {
    Categoria* c = categorias.buscar(id);
    return c ? c->getNombre() : "(sin categoria)";
}

// Busca por codigo con busqueda binaria. Regresa el indice o -1.
int Sistema::pedirProducto(const string& mensaje) {
    int codigo = leerEntero(mensaje, 1000, 9999);
    int idx = inventario.buscarBinaria(codigo);
    if (idx == -1) cout << "  No existe un producto con el codigo " << codigo << ".\n";
    return idx;
}

int Sistema::pedirCategoria() {
    cout << "  Categorias disponibles:\n";
    categorias.mostrar();
    while (true) {
        int id = leerEntero("  Id de categoria: ", 1, MAX_CATEGORIAS);
        if (categorias.buscar(id) != nullptr) return id;
        cout << "  Esa categoria no existe.\n";
    }
}

int Sistema::pedirVertice(const string& mensaje) {
    return leerEntero(mensaje, 0, almacen.getNumVertices() - 1);
}

void Sistema::mostrarDetalleProducto(Producto& p) {
    cout << fixed << setprecision(2);
    cout << "  Codigo:     " << p.getCodigo() << "\n"
         << "  Nombre:     " << p.getNombre() << "\n"
         << "  Precio:     $" << p.getPrecio() << "\n"
         << "  Existencia: " << p.getExistencia() << " en piso de venta, "
         << p.getExistenciaAlmacen() << " en almacen\n"
         << "  Categoria:  " << p.getCategoria() << " - " << nombreCategoria(p.getCategoria()) << "\n";
    cout << "  Ubicaciones en almacen (" << p.getNumUbicaciones() << " de " << MAX_UBICACIONES << "):\n";
    if (p.getNumUbicaciones() == 0) cout << "     (ninguna)\n";
    for (int i = 0; i < p.getNumUbicaciones(); i++) {
        Ubicacion& u = p.getUbicacion(i);
        cout << "     Vertice " << setw(2) << u.getVertice() << " (" << almacen.getNombre(u.getVertice())
             << ")  " << left << setw(12) << u.getPasillo() << right << " existencia: " << u.getExistencia() << "\n";
    }
}

// Sugerencias con la lista de adyacencia, de mayor a menor peso
void Sistema::mostrarSugerencias(int codigo) {
    int cod[MAX_PRODUCTOS], peso[MAX_PRODUCTOS], n = 0;
    for (NodoAdyacencia* a = relacionados.getAdyacentes(codigo); a != nullptr && n < MAX_PRODUCTOS; a = a->getSig()) {
        cod[n] = a->getCodigo();
        peso[n] = a->getPeso();
        n++;
    }
    if (n == 0) return;
    for (int i = 0; i < n - 1; i++)           // burbuja descendente por peso
        for (int j = 0; j < n - 1 - i; j++)
            if (peso[j] < peso[j + 1]) {
                int t = peso[j]; peso[j] = peso[j + 1]; peso[j + 1] = t;
                t = cod[j]; cod[j] = cod[j + 1]; cod[j + 1] = t;
            }
    cout << "  Clientes que compran esto tambien llevan:\n";
    for (int i = 0; i < n && i < 3; i++) {
        int idx = inventario.buscarBinaria(cod[i]);
        if (idx != -1)
            cout << "     * " << cod[i] << " " << inventario.getProducto(idx).getNombre()
                 << " (juntos " << peso[i] << " veces)\n";
    }
}

void Sistema::registrarEntrega(const string& cliente, float total) {
    string dir = leerTexto("  Direccion de entrega: ");
    string tel = leerTexto("  Telefono: ");
    entregas.insertar(Entrega(siguienteFolioEntrega, cliente, dir, tel, total));
    cout << "  Pedido de entrega " << siguienteFolioEntrega << " agregado a la ruta.\n";
    siguienteFolioEntrega++;
    Archivos::guardarEntregas(entregas);
}

// =====================================================================
//  INVENTARIO  (RF-01, RF-02, RF-03, RF-20)
// =====================================================================
void Sistema::menuInventario() {
    int op;
    do {
        titulo("INVENTARIO");
        cout << "  1. Alta de producto\n"
             << "  2. Baja de producto\n"
             << "  3. Modificar producto\n"
             << "  4. Consultar por codigo (busqueda binaria)\n"
             << "  5. Buscar por nombre (busqueda lineal)\n"
             << "  6. Listar catalogo\n"
             << "  7. Ordenar catalogo\n"
             << "  8. Ubicaciones de un producto en almacen\n"
             << "  9. Leer registro de productos.dat por posicion (acceso directo)\n"
             << "  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 9);
        switch (op) {
            case 1: altaProducto(); break;
            case 2: bajaProducto(); break;
            case 3: modificarProducto(); break;
            case 4: {
                int idx = pedirProducto("Codigo (4 digitos): ");
                if (idx != -1) mostrarDetalleProducto(inventario.getProducto(idx));
                break;
            }
            case 5: buscarPorNombre(); break;
            case 6: inventario.mostrar(); break;
            case 7: menuOrdenar(); break;
            case 8: menuUbicaciones(); break;
            case 9: leerPorPosicionLF(); break;
        }
        if (op != 0 && op != 8) pausa();
    } while (op != 0);
}

void Sistema::altaProducto() {
    if (inventario.estaLleno()) { cout << "  El catalogo esta lleno (" << MAX_PRODUCTOS << " productos).\n"; return; }
    int codigo = leerEntero("Codigo (1000-9999): ", 1000, 9999);
    if (inventario.existeCodigo(codigo)) { cout << "  Ya existe un producto con ese codigo.\n"; return; }
    string nombre = leerTexto("Nombre: ");
    float precio = leerReal("Precio: ", 0, false);
    int existencia = leerEntero("Existencia en piso de venta: ", 0, 99999);
    int categoria = pedirCategoria();
    if (inventario.alta(Producto(codigo, nombre, precio, existencia, categoria))) {
        guardarCatalogo();
        cout << "  Producto dado de alta. Puede registrar sus ubicaciones en la opcion 8.\n";
    }
}

void Sistema::bajaProducto() {
    int idx = pedirProducto("Codigo del producto a eliminar: ");
    if (idx == -1) return;
    Producto& p = inventario.getProducto(idx);
    mostrarDetalleProducto(p);
    if (!confirmar("  Eliminar este producto?")) return;
    int codigo = p.getCodigo();
    inventario.baja(codigo);
    relacionados.eliminarProducto(codigo);
    guardarCatalogo();
    Archivos::guardarRelaciones(relacionados);
    cout << "  Producto eliminado.\n";
}

void Sistema::modificarProducto() {
    int idx = pedirProducto("Codigo del producto a modificar: ");
    if (idx == -1) return;
    Producto& p = inventario.getProducto(idx);
    mostrarDetalleProducto(p);
    cout << "  Que desea modificar?  1. Nombre  2. Precio  3. Existencia  4. Categoria  0. Nada\n";
    int op = leerEntero("Opcion: ", 0, 4);
    switch (op) {
        case 1: p.setNombre(leerTexto("Nuevo nombre: ")); break;
        case 2: p.setPrecio(leerReal("Nuevo precio: ", 0, false)); break;
        case 3: p.setExistencia(leerEntero("Nueva existencia: ", 0, 99999)); break;
        case 4: p.setCategoria(pedirCategoria()); break;
        default: return;
    }
    guardarCatalogo();
    cout << "  Producto actualizado.\n";
}

void Sistema::buscarPorNombre() {
    string texto = leerTexto("Texto a buscar: ");
    int res[MAX_PRODUCTOS];
    int n = inventario.buscarPorNombre(texto, res);
    if (n == 0) { cout << "  No se encontraron productos.\n"; return; }
    Producto::encabezadoTabla();
    for (int i = 0; i < n; i++) inventario.getProducto(res[i]).mostrarFila();
    cout << "  " << n << " coincidencia(s).\n";
}

void Sistema::menuOrdenar() {
    cout << "  1. Por codigo (insercion)\n  2. Por nombre (seleccion)\n  3. Por precio (burbuja)\n";
    int op = leerEntero("Criterio: ", 1, 3);
    if (op == 1) inventario.ordenarInsercionCodigo();
    else if (op == 2) inventario.ordenarSeleccionNombre();
    else inventario.ordenarBurbujaPrecio();
    inventario.mostrar();
    if (op != 1) cout << "  Nota: al buscar por codigo se vuelve a ordenar por codigo (la binaria lo necesita).\n";
}

void Sistema::menuUbicaciones() {
    int idx = pedirProducto("Codigo del producto: ");
    if (idx == -1) { pausa(); return; }
    Producto& p = inventario.getProducto(idx);
    int op;
    do {
        titulo("UBICACIONES DE " + p.getNombre());
        mostrarDetalleProducto(p);
        cout << "\n  1. Agregar ubicacion\n  2. Modificar existencia de una ubicacion\n"
             << "  3. Eliminar ubicacion\n  4. Ver vertices del almacen\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1) {
            if (p.getNumUbicaciones() >= MAX_UBICACIONES) { cout << "  Ya tiene " << MAX_UBICACIONES << " ubicaciones.\n"; continue; }
            almacen.mostrarVertices();
            int v = pedirVertice("Vertice: ");
            string pas = leerTexto("Pasillo-rack-nivel (ej. P2-R1-N3): ");
            int e = leerEntero("Existencia en esa ubicacion: ", 0, 99999);
            if (p.agregarUbicacion(Ubicacion(v, pas, e))) cout << "  Ubicacion agregada.\n";
            else cout << "  El producto ya tiene una ubicacion en ese vertice.\n";
        } else if (op == 2) {
            Ubicacion* u = p.buscarUbicacion(pedirVertice("Vertice de la ubicacion: "));
            if (u) u->setExistencia(leerEntero("Nueva existencia: ", 0, 99999));
            else cout << "  El producto no esta en ese vertice.\n";
        } else if (op == 3) {
            if (p.eliminarUbicacion(pedirVertice("Vertice de la ubicacion: "))) cout << "  Ubicacion eliminada.\n";
            else cout << "  El producto no esta en ese vertice.\n";
        } else if (op == 4) {
            almacen.mostrarVertices();
        }
        if (op >= 1 && op <= 3) Archivos::guardarUbicaciones(inventario);
    } while (op != 0);
}

void Sistema::leerPorPosicionLF() {
    int total = Archivos::contarRegistrosLF();
    if (total == 0) { cout << "  productos.dat esta vacio.\n"; return; }
    cout << "  productos.dat tiene " << total << " registros de " << sizeof(RegistroProducto) << " bytes.\n";
    int pos = leerEntero("Posicion (0 a " + to_string(total - 1) + "): ", 0, total - 1);
    Producto p;
    if (Archivos::leerRegistroLF(pos, p)) {
        cout << "  Registro " << pos << " (byte " << pos * (int)sizeof(RegistroProducto) << "):\n";
        Producto::encabezadoTabla();
        p.mostrarFila();
        cout << "  (El registro LF no incluye ubicaciones; esas se guardan en ubicaciones.txt)\n";
    }
}

// =====================================================================
//  CAJA  (RF-04, RF-05, RF-06, RF-07)
// =====================================================================
void Sistema::menuCaja() {
    int op;
    do {
        titulo("CAJA");
        Cajero* c = cajeros.getActual();
        cout << "  Cajero en turno: " << (c ? c->getNombre() : "(ninguno)") << "\n";
        cout << "  Clientes en fila: " << fila.getTam() << "\n\n";
        cout << "  1. Formar cliente en la fila\n  2. Ver fila de espera\n"
             << "  3. Atender al siguiente cliente\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 3);
        if (op == 1) {
            string nombre = leerTexto("Nombre del cliente: ");
            int folio = 0;
            if (confirmar("Tiene membresia?")) folio = leerEntero("Folio de membresia (5 digitos): ", 10000, 99999);
            fila.encolar(ClienteFila(nombre, folio));
            cout << "  " << nombre << " se formo en la posicion " << fila.getTam() << ".\n";
        } else if (op == 2) {
            fila.mostrar();
            pausa();
        } else if (op == 3) {
            atenderCliente();
        }
    } while (op != 0);
}

void Sistema::atenderCliente() {
    if (cajeros.estaVacia()) { cout << "  No hay cajeros registrados.\n"; pausa(); return; }
    ClienteFila cf;
    if (!fila.desencolar(cf)) { cout << "  No hay clientes en la fila. Esperando cliente...\n"; pausa(); return; }

    titulo("ATENDIENDO A " + cf.getNombre());
    float porcDescuento = 0;
    int folioCliente = 0;
    if (cf.getFolio() != 0) {
        Cliente* cli = clientes.buscar(cf.getFolio());      // busqueda en el ABB
        if (cli) {
            porcDescuento = cli->getDescuento();
            folioCliente = cli->getFolio();
            cout << "  Membresia " << folioCliente << " (" << cli->getNombre() << "): descuento del "
                 << porcDescuento << "%\n";
        } else {
            cout << "  El folio " << cf.getFolio() << " no esta registrado. Se cobra sin descuento.\n";
        }
    }
    Promocion* pr = promociones.getActual();
    if (pr) cout << "  Promocion vigente: " << pr->getDescripcion() << "\n";

    ListaSLSE<ItemCarrito> carrito;       // lista simple lineal sin encabezado
    Pila<AccionCarrito> acciones;         // pila para deshacer

    while (true) {
        cout << "\n  Carrito: " << carrito.contar() << " producto(s) | acciones para deshacer: " << acciones.getTam() << "\n";
        cout << "  1. Agregar producto\n  2. Quitar producto\n  3. Ver carrito\n  4. Deshacer ultima accion\n"
             << "  5. Buscar producto por nombre\n  6. Cobrar\n  0. Cancelar venta\n";
        int op = leerEntero("Opcion: ", 0, 6);

        if (op == 1) {
            int idx = pedirProducto("Codigo del producto: ");
            if (idx == -1) continue;
            Producto& p = inventario.getProducto(idx);
            ItemCarrito* enCarrito = carrito.buscar(p.getCodigo());
            int yaLleva = enCarrito ? enCarrito->getCantidad() : 0;
            int disponible = p.getExistencia() - yaLleva;
            if (disponible <= 0) {
                cout << "  Sin existencia de " << p.getNombre() << " en piso de venta";
                if (p.getExistenciaAlmacen() > 0) cout << " (hay " << p.getExistenciaAlmacen() << " en almacen, surtir)";
                cout << ".\n";
                continue;
            }
            cout << "  " << p.getNombre() << "  $" << fixed << setprecision(2) << p.getPrecio()
                 << "  (disponibles: " << disponible << ")\n";
            int cant = leerEntero("Cantidad: ", 1, 9999);
            if (cant > disponible) { cout << "  Solo hay " << disponible << " piezas disponibles.\n"; continue; }
            if (enCarrito) enCarrito->setCantidad(yaLleva + cant);
            else carrito.insertarFinal(ItemCarrito(p.getCodigo(), p.getNombre(), p.getPrecio(), cant));
            acciones.push(AccionCarrito(AccionCarrito::AGREGAR, ItemCarrito(p.getCodigo(), p.getNombre(), p.getPrecio(), cant)));
            cout << "  Agregado: " << cant << " x " << p.getNombre() << "\n";
            mostrarSugerencias(p.getCodigo());

        } else if (op == 2) {
            if (carrito.estaVacia()) { cout << "  El carrito esta vacio.\n"; continue; }
            carrito.mostrar();
            int codigo = leerEntero("Codigo a quitar: ", 1000, 9999);
            ItemCarrito quitado;
            if (carrito.eliminar(codigo, &quitado)) {
                acciones.push(AccionCarrito(AccionCarrito::QUITAR, quitado));
                cout << "  Se quito " << quitado.getNombre() << " del carrito.\n";
            } else cout << "  Ese producto no esta en el carrito.\n";

        } else if (op == 3) {
            if (carrito.estaVacia()) { cout << "  El carrito esta vacio.\n"; continue; }
            Venta preview(0, fecha, "", folioCliente, porcDescuento);
            preview.setItems(carrito);
            preview.calcularTotal();
            carrito.mostrar();
            cout << "  ----------------------------------------------------\n";
            preview.mostrarResumen();

        } else if (op == 4) {
            AccionCarrito a;
            if (!acciones.pop(a)) { cout << "  No hay acciones que deshacer.\n"; continue; }
            const ItemCarrito& it = a.getItem();
            if (a.getTipo() == AccionCarrito::AGREGAR) {
                ItemCarrito* enCarrito = carrito.buscar(it.getCodigo());
                if (enCarrito) {
                    int resta = enCarrito->getCantidad() - it.getCantidad();
                    if (resta > 0) enCarrito->setCantidad(resta);
                    else carrito.eliminar(it.getCodigo());
                }
                cout << "  Deshecho: se retiraron " << it.getCantidad() << " x " << it.getNombre() << "\n";
            } else {
                ItemCarrito* enCarrito = carrito.buscar(it.getCodigo());
                if (enCarrito) enCarrito->setCantidad(enCarrito->getCantidad() + it.getCantidad());
                else carrito.insertarFinal(it);
                cout << "  Deshecho: se regreso " << it.getCantidad() << " x " << it.getNombre() << " al carrito\n";
            }

        } else if (op == 5) {
            buscarPorNombre();

        } else if (op == 6) {
            if (carrito.estaVacia()) { cout << "  El carrito esta vacio.\n"; continue; }
            Venta v(siguienteFolioVenta, fecha, cajeros.getActual()->getNombre(), folioCliente, porcDescuento);
            v.setItems(carrito);
            v.calcularTotal();
            v.mostrarResumen();
            float pago;
            while (true) {
                pago = leerReal("Pago del cliente: $", 0, true);
                if (pago + 0.005f >= v.getTotal()) break;
                cout << "  El pago no cubre el total ($" << fixed << setprecision(2) << v.getTotal() << ").\n";
            }
            v.setPago(pago);

            // descontar existencias en memoria y en productos.dat (acceso directo LF)
            for (NodoSimple<ItemCarrito>* n = carrito.getPrimero(); n != nullptr; n = n->getSig()) {
                int idx = inventario.buscarBinaria(n->getDato().getCodigo());
                if (idx == -1) continue;
                Producto& p = inventario.getProducto(idx);
                p.setExistencia(p.getExistencia() - n->getDato().getCantidad());
                if (!Archivos::actualizarExistenciaLF(p.getCodigo(), p.getExistencia()))
                    Archivos::guardarProductos(inventario);
            }
            // productos comprados juntos -> lista de adyacencia
            for (NodoSimple<ItemCarrito>* a = carrito.getPrimero(); a != nullptr; a = a->getSig())
                for (NodoSimple<ItemCarrito>* b = a->getSig(); b != nullptr; b = b->getSig())
                    relacionados.agregarRelacion(a->getDato().getCodigo(), b->getDato().getCodigo());
            Archivos::guardarRelaciones(relacionados);

            Archivos::guardarVenta(v);        // archivo CD
            historial.insertarFinal(v);       // lista doble del historial
            siguienteFolioVenta++;
            v.mostrarTicket();

            if (confirmar("Enviar a domicilio?")) registrarEntrega(cf.getNombre(), v.getTotal());
            pausa();
            return;

        } else {
            if (carrito.estaVacia() || confirmar("Cancelar la venta y vaciar el carrito?")) {
                cout << "  Venta cancelada.\n";
                return;
            }
        }
    }
}

// =====================================================================
//  HISTORIAL DEL DIA  (RF-08)
// =====================================================================
void Sistema::menuHistorial() {
    if (historial.estaVacia()) { cout << "  No hay ventas registradas hoy (" << fecha << ").\n"; pausa(); return; }
    int op;
    do {
        titulo("HISTORIAL DEL DIA");
        cout << "  Ticket " << historial.posicionActual() << " de " << historial.getTam() << "\n";
        historial.getActual()->mostrarTicket();
        cout << "  1. Siguiente  2. Anterior  3. Primero  4. Ultimo  5. Listar todos  6. Listar al reves  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 6);
        if (op == 1 && !historial.siguiente()) cout << "  Ya esta en el ultimo ticket.\n";
        if (op == 2 && !historial.anterior()) cout << "  Ya esta en el primer ticket.\n";
        if (op == 3) historial.irPrimero();
        if (op == 4) historial.irUltimo();
        if (op == 5) { historial.mostrar(); pausa(); }
        if (op == 6) { historial.mostrarInverso(); pausa(); }
    } while (op != 0);
}

// =====================================================================
//  CLIENTES CON MEMBRESIA  (RF-09)
// =====================================================================
void Sistema::menuClientes() {
    int op;
    do {
        titulo("CLIENTES CON MEMBRESIA");
        cout << "  Clientes: " << clientes.getTotal() << "   Altura del arbol: " << clientes.getAltura() << "\n\n";
        cout << "  1. Alta de cliente\n  2. Buscar por folio\n  3. Listado ordenado por folio (inorden)\n"
             << "  4. Modificar descuento\n  5. Eliminar cliente\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 5);
        if (op == 1) {
            int folio = leerEntero("Folio (5 digitos): ", 10000, 99999);
            if (clientes.buscar(folio)) { cout << "  Ese folio ya existe.\n"; }
            else {
                string nombre = leerTexto("Nombre: ");
                string tel = leerTexto("Telefono: ");
                float desc = (float)leerEntero("Descuento (%) 0-50: ", 0, 50);
                clientes.insertar(Cliente(folio, nombre, tel, desc));
                Archivos::guardarClientes(clientes);
                cout << "  Cliente registrado.\n";
            }
        } else if (op == 2) {
            Cliente* c = clientes.buscar(leerEntero("Folio: ", 10000, 99999));
            if (c) c->mostrar(); else cout << "  No encontrado.\n";
        } else if (op == 3) {
            cout << "  " << left << setw(7) << "Folio" << setw(24) << "Nombre" << setw(13) << "Telefono" << "Desc.\n" << right;
            clientes.mostrarInorden();
        } else if (op == 4) {
            Cliente* c = clientes.buscar(leerEntero("Folio: ", 10000, 99999));
            if (c) {
                c->setDescuento((float)leerEntero("Nuevo descuento (%) 0-50: ", 0, 50));
                Archivos::guardarClientes(clientes);
                cout << "  Actualizado.\n";
            } else cout << "  No encontrado.\n";
        } else if (op == 5) {
            int folio = leerEntero("Folio a eliminar: ", 10000, 99999);
            if (clientes.eliminar(folio)) { Archivos::guardarClientes(clientes); cout << "  Cliente eliminado.\n"; }
            else cout << "  No encontrado.\n";
        }
        if (op != 0) pausa();
    } while (op != 0);
}

// =====================================================================
//  PROVEEDORES  (RF-10)
// =====================================================================
void Sistema::menuProveedores() {
    int op;
    do {
        titulo("PROVEEDORES");
        const EncabezadoSimple<Proveedor>& cab = proveedores.getEncabezado();
        cout << "  Encabezado -> total: " << cab.getTotal()
             << " | primero: " << (cab.getPrimero() ? cab.getPrimero()->getDato().getNombre() : "-")
             << " | ultimo: " << (cab.getUltimo() ? cab.getUltimo()->getDato().getNombre() : "-") << "\n\n";
        cout << "  1. Alta\n  2. Baja\n  3. Consulta por id\n  4. Listar\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1) {
            int id = leerEntero("Id (1-999): ", 1, 999);
            if (proveedores.buscar(id)) cout << "  Ese id ya existe.\n";
            else {
                string nombre = leerTexto("Nombre: ");
                string tel = leerTexto("Telefono: ");
                string surte = leerTexto("Productos que surte: ");
                proveedores.insertar(Proveedor(id, nombre, tel, surte));
                Archivos::guardarProveedores(proveedores);
                cout << "  Proveedor registrado.\n";
            }
        } else if (op == 2) {
            if (proveedores.eliminar(leerEntero("Id a eliminar: ", 1, 999))) {
                Archivos::guardarProveedores(proveedores);
                cout << "  Proveedor eliminado.\n";
            } else cout << "  No encontrado.\n";
        } else if (op == 3) {
            Proveedor* p = proveedores.buscar(leerEntero("Id: ", 1, 999));
            if (p) p->mostrar(); else cout << "  No encontrado.\n";
        } else if (op == 4) {
            proveedores.mostrar();
        }
        if (op != 0) pausa();
    } while (op != 0);
}

// =====================================================================
//  TURNOS DE CAJEROS  (RF-11)
// =====================================================================
void Sistema::menuCajeros() {
    int op;
    do {
        titulo("TURNOS DE CAJEROS");
        Cajero* c = cajeros.getActual();
        cout << "  Cajero activo: " << (c ? c->getNombre() : "(ninguno)") << "\n\n";
        cout << "  1. Rotar turno (siguiente cajero)\n  2. Ver rotacion de turnos\n  3. Agregar cajero\n"
             << "  4. Eliminar cajero\n  5. Buscar cajero por nombre\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 5);
        if (op == 1) {
            cajeros.avanzar();
            c = cajeros.getActual();
            if (c) cout << "  Ahora atiende: " << c->getNombre() << "\n";
        } else if (op == 2) {
            cajeros.mostrar();
        } else if (op == 3) {
            int id = leerEntero("Id del cajero (1-999): ", 1, 999);
            if (cajeros.buscar(id)) cout << "  Ese id ya existe.\n";
            else { cajeros.insertar(Cajero(id, leerTexto("Nombre: "))); cout << "  Cajero agregado al final de la rotacion.\n"; }
        } else if (op == 4) {
            if (cajeros.getTam() <= 1) cout << "  Debe quedar al menos un cajero.\n";
            else if (cajeros.eliminar(leerEntero("Id a eliminar: ", 1, 999))) cout << "  Cajero eliminado.\n";
            else cout << "  No encontrado.\n";
        } else if (op == 5) {
            Cajero* b = cajeros.buscarPorNombre(leerTexto("Nombre: "));
            if (b) { cout << "  Encontrado: "; b->mostrar(); } else cout << "  No encontrado.\n";
        }
        if (op >= 1) { Archivos::guardarCajeros(cajeros); pausa(); }
    } while (op != 0);
}

// =====================================================================
//  PROMOCIONES  (RF-12)
// =====================================================================
void Sistema::menuPromociones() {
    int op;
    do {
        titulo("CARRUSEL DE PROMOCIONES");
        Promocion* p = promociones.getActual();
        if (p) {
            cout << "  <<  " << p->getDescripcion() << "  >>\n";
            cout << "  (" << promociones.getTam() << " promociones)\n\n";
        } else cout << "  (sin promociones)\n\n";
        cout << "  1. Siguiente >>\n  2. << Anterior\n  3. Agregar promocion\n  4. Eliminar promocion\n"
             << "  5. Listar todas\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 5);
        if (op == 1) promociones.siguiente();
        else if (op == 2) promociones.anterior();
        else if (op == 3) {
            int id = leerEntero("Id (1-999): ", 1, 999);
            if (promociones.buscar(id)) cout << "  Ese id ya existe.\n";
            else promociones.insertar(Promocion(id, leerTexto("Descripcion: ")));
        } else if (op == 4) {
            if (!promociones.eliminar(leerEntero("Id a eliminar: ", 1, 999))) cout << "  No encontrada.\n";
        } else if (op == 5) {
            promociones.mostrar();
            pausa();
        }
        if (op >= 3 && op <= 4) Archivos::guardarPromociones(promociones);
    } while (op != 0);
}

// =====================================================================
//  CATEGORIAS  (RF-13)
// =====================================================================
void Sistema::menuCategorias() {
    int op;
    do {
        titulo("CATEGORIAS");
        Categoria* c = categorias.getActual();
        if (c) {
            cout << "  Categoria actual: [" << c->getId() << "] " << c->getNombre() << "\n";
            bool alguno = false;
            for (int i = 0; i < inventario.getNumProductos(); i++) {
                Producto& p = inventario.getProducto(i);
                if (p.getCategoria() == c->getId()) {
                    if (!alguno) Producto::encabezadoTabla();
                    p.mostrarFila();
                    alguno = true;
                }
            }
            if (!alguno) cout << "  (sin productos en esta categoria)\n";
        } else cout << "  (sin categorias)\n";
        cout << "\n  1. Siguiente  2. Anterior  3. Agregar  4. Eliminar  5. Listar  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 5);
        if (op == 1 && !categorias.siguiente()) { cout << "  Es la ultima categoria.\n"; pausa(); }
        if (op == 2 && !categorias.anterior()) { cout << "  Es la primera categoria.\n"; pausa(); }
        if (op == 3) {
            int id = leerEntero("Id (1-" + to_string(MAX_CATEGORIAS) + "): ", 1, MAX_CATEGORIAS);
            if (categorias.buscar(id)) cout << "  Ese id ya existe.\n";
            else { categorias.insertarOrdenado(Categoria(id, leerTexto("Nombre: "))); Archivos::guardarCategorias(categorias); }
        }
        if (op == 4) {
            int id = leerEntero("Id a eliminar: ", 1, MAX_CATEGORIAS);
            bool enUso = false;
            for (int i = 0; i < inventario.getNumProductos(); i++)
                if (inventario.getProducto(i).getCategoria() == id) enUso = true;
            if (enUso) cout << "  No se puede: hay productos en esa categoria.\n";
            else if (categorias.eliminar(id)) { Archivos::guardarCategorias(categorias); cout << "  Eliminada.\n"; }
            else cout << "  No encontrada.\n";
            pausa();
        }
        if (op == 5) { categorias.mostrar(); pausa(); }
    } while (op != 0);
}

// =====================================================================
//  ENTREGAS A DOMICILIO  (RF-14)
// =====================================================================
void Sistema::menuEntregas() {
    int op;
    do {
        titulo("RUTA DE ENTREGAS A DOMICILIO");
        Entrega* e = entregas.getActual();
        cout << "  Pedidos pendientes: " << entregas.getTam() << "\n";
        if (e) { cout << "  Entrega actual: "; e->mostrar(); }
        cout << "\n  1. Registrar pedido\n  2. Siguiente entrega (ciclico)\n  3. Marcar actual como entregada\n"
             << "  4. Ver ruta completa\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1) {
            string cliente = leerTexto("Cliente: ");
            float total = leerReal("Total del pedido: $", 0, false);
            registrarEntrega(cliente, total);
        } else if (op == 2) {
            entregas.siguiente();
        } else if (op == 3) {
            if (e) {
                int folio = e->getFolio();
                entregas.eliminar(folio);
                Archivos::guardarEntregas(entregas);
                cout << "  Pedido " << folio << " entregado y retirado de la ruta.\n";
            } else cout << "  No hay entregas pendientes.\n";
            pausa();
        } else if (op == 4) {
            entregas.mostrar();
            pausa();
        }
    } while (op != 0);
}

// =====================================================================
//  ALMACEN Y GRAFO  (RF-15, RF-16, RF-17, RF-21)
// =====================================================================
void Sistema::menuAlmacen() {
    int op;
    do {
        titulo("ALMACEN Y SURTIDO");
        cout << "  Vertices: " << almacen.getNumVertices() << " de " << MAX_VERTICES
             << "   |   Ruta de surtido: " << (rutaSurtido.estaVacia() ? "sin calcular" : (rutaPendiente ? "pendiente" : "surtida")) << "\n\n";
        cout << "   1. Ver mapa (vertices y conexiones)\n"
             << "   2. Ver matriz de adyacencia\n"
             << "   3. Agregar vertice (pasillo / seccion)\n"
             << "   4. Agregar o modificar conexion\n"
             << "   5. Eliminar conexion\n"
             << "   6. Distancia y ruta mas corta entre dos puntos (Dijkstra)\n"
             << "   7. Recorrido en anchura (BFS)\n"
             << "   8. Calcular ruta optima de surtido\n"
             << "   9. Recorrer ruta de surtido (adelante / atras)\n"
             << "  10. Productos relacionados\n"
             << "   0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 10);
        switch (op) {
            case 1: almacen.mostrarVertices(); break;
            case 2: almacen.mostrarMatriz(); break;
            case 3: {
                int v = almacen.agregarVertice(leerTexto("Nombre del vertice: "));
                if (v == -1) cout << "  El mapa ya tiene " << MAX_VERTICES << " vertices.\n";
                else { cout << "  Vertice " << v << " creado. Agregue sus conexiones (opcion 4).\n"; Archivos::guardarMapa(almacen); }
                break;
            }
            case 4: agregarConexion(); break;
            case 5: {
                int a = pedirVertice("Vertice A: "), b = pedirVertice("Vertice B: ");
                if (almacen.eliminarArista(a, b)) { Archivos::guardarMapa(almacen); cout << "  Conexion eliminada.\n"; }
                else cout << "  No existe esa conexion.\n";
                break;
            }
            case 6: rutaEntreDosPuntos(); break;
            case 7: almacen.bfs(pedirVertice("Vertice de inicio: ")); break;
            case 8: calcularRutaSurtido(); break;
            case 9: menuRecorrerRuta(); break;
            case 10: menuRelacionados(); break;
        }
        if (op != 0 && op != 9 && op != 10) pausa();
    } while (op != 0);
}

void Sistema::agregarConexion() {
    if (almacen.getNumVertices() < 2) { cout << "  Se necesitan al menos 2 vertices.\n"; return; }
    almacen.mostrarVertices();
    int a = pedirVertice("Vertice A: ");
    int b = pedirVertice("Vertice B: ");
    if (a == b) { cout << "  Deben ser vertices distintos.\n"; return; }
    int peso = leerEntero("Distancia (entero > 0): ", 1, 100000);
    almacen.agregarArista(a, b, peso);
    Archivos::guardarMapa(almacen);
    cout << "  Conexion " << almacen.getNombre(a) << " <-> " << almacen.getNombre(b) << " = " << peso << "\n";
}

void Sistema::rutaEntreDosPuntos() {
    almacen.mostrarVertices();
    int a = pedirVertice("Origen: ");
    int b = pedirVertice("Destino: ");
    int dist[MAX_VERTICES], previo[MAX_VERTICES];
    almacen.dijkstra(a, dist, previo);
    if (dist[b] >= INFINITO) { cout << "  No hay camino entre esos puntos.\n"; return; }
    cout << "  Distancia minima: " << dist[b] << "\n";
    cout << "  Ruta: " << almacen.camino(a, b, previo) << "\n";
}

// RF-21: para cada producto del pedido se elige, desde la posicion actual,
// la ubicacion mas cercana que tenga existencia suficiente (empate -> menor vertice).
void Sistema::calcularRutaSurtido() {
    if (almacen.getNumVertices() == 0) { cout << "  El mapa del almacen esta vacio.\n"; return; }
    const int ENTRADA = 0;

    int codigos[MAX_PEDIDO], cantidades[MAX_PEDIDO], n = 0;     // pedido en arreglos
    cout << "  Capture el pedido a surtir (codigo 0 para terminar, maximo " << MAX_PEDIDO << " productos)\n";
    while (n < MAX_PEDIDO) {
        int codigo = leerEntero("  Codigo: ", 0, 9999);
        if (codigo == 0) break;
        int idx = inventario.buscarBinaria(codigo);
        if (idx == -1) { cout << "  No existe ese producto.\n"; continue; }
        cout << "  " << inventario.getProducto(idx).getNombre() << "\n";
        int cant = leerEntero("  Cantidad: ", 1, 99999);
        int k = 0;
        while (k < n && codigos[k] != codigo) k++;
        if (k < n) cantidades[k] += cant;          // si se repite el codigo se suman
        else { codigos[n] = codigo; cantidades[n] = cant; n++; }
    }
    if (n == 0) { cout << "  Pedido vacio.\n"; return; }

    rutaSurtido.vaciar();
    distanciaRuta = 0;
    int actual = ENTRADA;
    int dist[MAX_VERTICES], previo[MAX_VERTICES];
    int numParada = 1;

    cout << "\n  Calculando desde " << almacen.getNombre(ENTRADA) << "...\n";
    for (int i = 0; i < n; i++) {
        int idx = inventario.buscarBinaria(codigos[i]);
        Producto& p = inventario.getProducto(idx);
        almacen.dijkstra(actual, dist, previo);

        cout << "\n  " << p.getNombre() << " (" << cantidades[i] << " pzas) desde " << almacen.getNombre(actual) << ":\n";
        int mejor = -1;
        for (int j = 0; j < p.getNumUbicaciones(); j++) {
            Ubicacion& u = p.getUbicacion(j);
            int v = u.getVertice();
            cout << "     " << left << setw(12) << u.getPasillo() << right << " en " << almacen.getNombre(v)
                 << ": existencia " << u.getExistencia();
            if (u.getExistencia() < cantidades[i]) { cout << " -> insuficiente\n"; continue; }
            if (!almacen.existeVertice(v) || dist[v] >= INFINITO) { cout << " -> sin camino\n"; continue; }
            cout << ", distancia " << dist[v] << "\n";
            if (mejor == -1 || dist[v] < dist[p.getUbicacion(mejor).getVertice()] ||
                (dist[v] == dist[p.getUbicacion(mejor).getVertice()] && v < p.getUbicacion(mejor).getVertice()))
                mejor = j;
        }
        if (mejor == -1) {
            cout << "     ** No hay ubicacion con existencia suficiente. Se omite del surtido.\n";
            continue;
        }
        Ubicacion& u = p.getUbicacion(mejor);
        int v = u.getVertice();
        cout << "     => Se elige " << u.getPasillo() << " (" << almacen.getNombre(v) << ")\n";
        rutaSurtido.insertarFinal(Parada(numParada++, v, almacen.getNombre(v), u.getPasillo(), p.getCodigo(),
                                         p.getNombre(), cantidades[i], dist[v], almacen.camino(actual, v, previo)));
        distanciaRuta += dist[v];
        actual = v;
    }
    if (rutaSurtido.estaVacia()) { cout << "\n  No se pudo surtir ningun producto.\n"; rutaPendiente = false; return; }

    almacen.dijkstra(actual, dist, previo);
    int regreso = dist[ENTRADA];
    distanciaRuta += regreso;

    titulo("RUTA DE SURTIDO");
    rutaSurtido.mostrar();
    cout << "  Regreso: " << almacen.camino(actual, ENTRADA, previo) << "  (distancia " << regreso << ")\n";
    cout << "  DISTANCIA TOTAL: " << distanciaRuta << "\n";
    rutaPendiente = true;

    if (confirmar("\nSurtir ahora? (se descuenta del almacen y se suma al piso de venta)")) aplicarSurtido();
    else cout << "  La ruta queda guardada; puede recorrerla en la opcion 9.\n";
}

void Sistema::aplicarSurtido() {
    if (!rutaPendiente) { cout << "  No hay una ruta pendiente de surtir.\n"; return; }
    NodoDoble<Parada>* cab = rutaSurtido.getCabecera();
    for (NodoDoble<Parada>* n = cab->getSig(); n != cab; n = n->getSig()) {
        Parada& par = n->getDato();
        int idx = inventario.buscarBinaria(par.getCodigoProducto());
        if (idx == -1) continue;
        Producto& p = inventario.getProducto(idx);
        Ubicacion* u = p.buscarUbicacion(par.getVertice());
        if (u == nullptr || u->getExistencia() < par.getCantidad()) {
            cout << "  Aviso: ya no hay existencia suficiente de " << p.getNombre() << " en esa ubicacion.\n";
            continue;
        }
        u->setExistencia(u->getExistencia() - par.getCantidad());
        p.setExistencia(p.getExistencia() + par.getCantidad());
    }
    guardarCatalogo();
    rutaPendiente = false;
    cout << "  Surtido aplicado. Existencias actualizadas en productos.dat y ubicaciones.txt.\n";
}

void Sistema::menuRecorrerRuta() {
    if (rutaSurtido.estaVacia()) { cout << "  Primero calcule una ruta de surtido (opcion 8).\n"; pausa(); return; }
    rutaSurtido.irPrimero();
    int op;
    do {
        titulo("RECORRIDO DE LA RUTA DE SURTIDO");
        cout << "  " << rutaSurtido.getTam() << " paradas | distancia total " << distanciaRuta << "\n\n";
        rutaSurtido.getActual()->mostrar();
        cout << "\n  1. Siguiente parada  2. Parada anterior  3. Ver ruta completa  4. Ver ruta al reves";
        if (rutaPendiente) cout << "  5. Surtir";
        cout << "  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 5);
        if (op == 1) rutaSurtido.siguiente();
        if (op == 2) rutaSurtido.anterior();
        if (op == 3) { rutaSurtido.mostrar(); pausa(); }
        if (op == 4) { rutaSurtido.mostrarInverso(); pausa(); }
        if (op == 5) { aplicarSurtido(); pausa(); }
    } while (op != 0);
}

void Sistema::menuRelacionados() {
    int op;
    do {
        titulo("PRODUCTOS RELACIONADOS (lista de adyacencia)");
        cout << "  1. Agregar relacion\n  2. Ver sugerencias de un producto\n  3. Ver lista de adyacencia\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 3);
        if (op == 1) {
            int a = pedirProducto("Codigo del producto A: ");
            if (a == -1) { pausa(); continue; }
            int codA = inventario.getProducto(a).getCodigo();
            int b = pedirProducto("Codigo del producto B: ");
            if (b == -1) { pausa(); continue; }
            int codB = inventario.getProducto(b).getCodigo();
            if (relacionados.agregarRelacion(codA, codB)) { Archivos::guardarRelaciones(relacionados); cout << "  Relacion registrada.\n"; }
            else cout << "  No se pudo (son el mismo producto).\n";
        } else if (op == 2) {
            int idx = pedirProducto("Codigo: ");
            if (idx != -1) {
                int cod = inventario.getProducto(idx).getCodigo();
                if (relacionados.getAdyacentes(cod) == nullptr) cout << "  Sin productos relacionados.\n";
                else mostrarSugerencias(cod);
            }
        } else if (op == 3) {
            relacionados.mostrarListas();
        }
        if (op != 0) pausa();
    } while (op != 0);
}

// =====================================================================
//  REPORTES  (RF-18)
// =====================================================================
void Sistema::menuReportes() {
    int op;
    do {
        titulo("REPORTES");
        cout << "  1. Productos con bajo inventario\n  2. Ventas del dia\n  3. Productos mas vendidos\n"
             << "  4. Ventas por categoria (matriz)\n  0. Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1) reporteBajoInventario();
        if (op == 2) reporteVentasDelDia();
        if (op == 3) reporteMasVendidos();
        if (op == 4) reporteVentasPorCategoria();
        if (op != 0) pausa();
    } while (op != 0);
}

void Sistema::reporteBajoInventario() {
    int limite = leerEntero("Mostrar productos con existencia en piso menor a (sugerido " +
                            to_string(STOCK_MINIMO) + "): ", 1, 99999);
    int n = 0;
    for (int i = 0; i < inventario.getNumProductos(); i++) {
        Producto& p = inventario.getProducto(i);
        if (p.getExistencia() < limite) {
            if (n == 0) Producto::encabezadoTabla();
            p.mostrarFila();
            n++;
        }
    }
    if (n == 0) cout << "  Ningun producto por debajo de " << limite << " piezas.\n";
    else cout << "  " << n << " producto(s) por surtir. Use Almacen > Calcular ruta de surtido.\n";
}

void Sistema::reporteVentasDelDia() {
    cout << "  Ventas del " << fecha << ":\n";
    if (historial.estaVacia()) { cout << "  (sin ventas)\n"; return; }
    historial.mostrar();
    float total = 0, iva = 0, desc = 0;
    for (NodoDoble<Venta>* n = historial.getPrimero(); n != nullptr; n = n->getSig()) {
        total += n->getDato().getTotal();
        iva += n->getDato().getIva();
        desc += n->getDato().getDescuento();
    }
    cout << fixed << setprecision(2);
    cout << "  --------------------------------------------------\n";
    cout << "  Tickets: " << historial.getTam() << "\n";
    cout << "  Descuentos otorgados: $" << desc << "\n";
    cout << "  IVA cobrado:          $" << iva << "\n";
    cout << "  TOTAL VENDIDO:        $" << total << "\n";
    cout << "  Ticket promedio:      $" << total / historial.getTam() << "\n";
}

void Sistema::reporteMasVendidos() {
    int cod[MAX_PRODUCTOS], cant[MAX_PRODUCTOS], n = 0;
    float imp[MAX_PRODUCTOS];
    string nom[MAX_PRODUCTOS];
    for (NodoDoble<Venta>* v = historial.getPrimero(); v != nullptr; v = v->getSig()) {
        for (NodoSimple<ItemCarrito>* it = v->getDato().getItems().getPrimero(); it != nullptr; it = it->getSig()) {
            const ItemCarrito& item = it->getDato();
            int k = 0;
            while (k < n && cod[k] != item.getCodigo()) k++;     // busqueda lineal
            if (k == n) {
                if (n >= MAX_PRODUCTOS) continue;
                cod[n] = item.getCodigo(); nom[n] = item.getNombre(); cant[n] = 0; imp[n] = 0; n++;
            }
            cant[k] += item.getCantidad();
            imp[k] += item.getImporte();
        }
    }
    if (n == 0) { cout << "  No hay ventas hoy.\n"; return; }
    for (int i = 0; i < n - 1; i++)          // burbuja descendente por cantidad
        for (int j = 0; j < n - 1 - i; j++)
            if (cant[j] < cant[j + 1]) {
                int t = cant[j]; cant[j] = cant[j + 1]; cant[j + 1] = t;
                t = cod[j]; cod[j] = cod[j + 1]; cod[j + 1] = t;
                float f = imp[j]; imp[j] = imp[j + 1]; imp[j + 1] = f;
                string s = nom[j]; nom[j] = nom[j + 1]; nom[j + 1] = s;
            }
    cout << "  #   " << left << setw(7) << "Codigo" << setw(24) << "Producto" << right << setw(8) << "Piezas" << setw(12) << "Importe" << "\n";
    for (int i = 0; i < n && i < 10; i++)
        cout << "  " << left << setw(4) << i + 1 << setw(7) << cod[i] << setw(24) << nom[i].substr(0, 23) << right
             << setw(8) << cant[i] << setw(12) << fixed << setprecision(2) << imp[i] << "\n";
}

// Tema 1: matriz [categoria][0 = piezas, 1 = importe]
void Sistema::reporteVentasPorCategoria() {
    float matriz[MAX_CATEGORIAS + 1][2];
    for (int i = 0; i <= MAX_CATEGORIAS; i++) matriz[i][0] = matriz[i][1] = 0;
    for (NodoDoble<Venta>* v = historial.getPrimero(); v != nullptr; v = v->getSig()) {
        for (NodoSimple<ItemCarrito>* it = v->getDato().getItems().getPrimero(); it != nullptr; it = it->getSig()) {
            int idx = inventario.buscarBinaria(it->getDato().getCodigo());
            int cat = (idx == -1) ? 0 : inventario.getProducto(idx).getCategoria();
            if (cat < 0 || cat > MAX_CATEGORIAS) cat = 0;
            matriz[cat][0] += it->getDato().getCantidad();
            matriz[cat][1] += it->getDato().getImporte();
        }
    }
    cout << "  " << left << setw(24) << "Categoria" << right << setw(8) << "Piezas" << setw(12) << "Importe" << "\n";
    bool alguna = false;
    for (int i = 0; i <= MAX_CATEGORIAS; i++) {
        if (matriz[i][0] == 0) continue;
        alguna = true;
        cout << "  " << left << setw(24) << (i == 0 ? "(producto eliminado)" : nombreCategoria(i)) << right
             << setw(8) << (int)matriz[i][0] << setw(12) << fixed << setprecision(2) << matriz[i][1] << "\n";
    }
    if (!alguna) cout << "  No hay ventas hoy.\n";
}
