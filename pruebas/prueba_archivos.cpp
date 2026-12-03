#include "Prueba.h"
#include "../src/archivos/ArchivoProductosLF.h"
#include "../src/archivos/ArchivoVentasCD.h"
#include "../src/archivos/ArchivosDelimitados.h"
#include "../src/util/Utilidades.h"

// Prueba el archivo de longitud fija: guardar, cargar y acceso directo.
void probarLF() {
    cout << "Archivo de longitud fija (productos.dat)\n";
    ArchivoProductosLF lf;
    Catalogo c;
    verificar(lf.cargarTodos(c) && c.getCantidad() == 28, "carga 28 productos");
    verificar(lf.contarRegistros() == 28, "contarRegistros = tamano / sizeof(registro)");
    RegistroProducto reg;
    verificar(lf.leerPorPosicion(4, reg) && reg.codigo == 1101, "leerPorPosicion(4) es el 1101");
    c.modificar(1101, "Refresco de cola 2L", 38.0f, 2);
    reg.desdeProducto(c.getProducto(4));
    verificar(lf.actualizarEnPosicion(4, reg), "actualizarEnPosicion");
    RegistroProducto leido;
    lf.leerPorPosicion(4, leido);
    verificar(string(leido.nombre) == "Refresco de cola 2L" && leido.precio == 38.0f, "el cambio quedo en el archivo");
    verificar(!lf.leerPorPosicion(28, leido), "posicion fuera de rango");
    Producto largo(1999, "Un nombre muy largo que pasa de treinta caracteres", 1, 1);
    reg.desdeProducto(largo);
    verificar(string(reg.nombre).length() == 30, "el nombre se corta a 30 caracteres");
}

// Prueba el archivo con contador de caracteres de ventas.
void probarCD() {
    cout << "Archivo con contador de caracteres (ventas.dat)\n";
    ArchivoVentasCD cd;
    verificar(cd.siguienteFolio() == 1, "sin archivo el primer folio es 1");
    Venta hoy(1, fechaHoy(), "Ana", 50210);
    hoy.getItems().agregar(ItemCarrito(1001, "Leche entera 1L", 2, 28.5f, 10));
    hoy.getItems().agregar(ItemCarrito(1401, "Papas fritas 170g", 1, 45, 20));
    hoy.calcularTotal();
    hoy.setPago(100);
    Venta ayer(2, "01/01/2000", "Luis", 0);
    ayer.getItems().agregar(ItemCarrito(1101, "Refresco", 1, 19, 0));
    ayer.calcularTotal();
    verificar(cd.guardarVenta(hoy) && cd.guardarVenta(ayer), "guardar dos ventas");
    verificar(cd.siguienteFolio() == 3, "siguienteFolio = mayor + 1");
    HistorialVentas h;
    verificar(cd.cargarDelDia(fechaHoy(), h) == 1, "solo carga las ventas de hoy");
    Venta *v = h.getActual();
    verificar(v->getCajero() == "Ana" && v->getFolioCliente() == 50210 && v->getPago() == 100,
              "textos y numeros se leen igual");
    verificar(v->getItems().contarProductos() == 2 && v->getItems().buscar(1401)->getDato().getNombre() == "Papas fritas 170g",
              "items de longitud variable");
    verificar(v->getTotal() > 87.29f && v->getTotal() < 87.31f, "total recalculado 87.30");
}

// Prueba los archivos con delimitadores (guardar y volver a cargar).
void probarDelimitados() {
    cout << "Archivos con delimitadores\n";
    ArchivosDelimitados d;
    ArbolClientes a;
    verificar(d.cargarClientes(a) && a.getTotal() == 7 && a.getAltura() == 3, "clientes cargados en preorden");
    a.insertar(Cliente(10000, "Nuevo", "1", 0));
    d.guardarClientes(a);
    ArbolClientes b;
    d.cargarClientes(b);
    verificar(b.getTotal() == 8 && b.getAltura() == 4, "el preorden conserva la forma del arbol");
    RutaEntregas r;
    verificar(d.cargarEntregas(r) && r.getTotal() == 3 && r.buscar(3)->getNumProductos() == 5,
              "entregas con lista cod,cant;cod,cant");
    r.buscar(2)->setSurtido(true);
    d.guardarEntregas(r);
    RutaEntregas r2;
    d.cargarEntregas(r2);
    verificar(r2.buscar(2)->estaSurtido() && !r2.buscar(1)->estaSurtido(), "el estado surtido se conserva");
    MapaAlmacen m;
    d.cargarAlmacen(m);
    d.guardarAlmacen(m);
    MapaAlmacen m2;
    d.cargarAlmacen(m2);
    verificar(m2.getNumVertices() == 14 && m2.pesoDirecto(10, 12) == 2 && m2.pesoDirecto(12, 10) == 2,
              "almacen guardado con aristas i<j y cargado simetrico");
    GrafoRelacionados g;
    d.cargarRelacionados(g);
    d.guardarRelacionados(g);
    GrafoRelacionados g2;
    d.cargarRelacionados(g2);
    int cod[5];
    int peso[5];
    verificar(g2.obtenerSugerencias(1101, 5, cod, peso) == 2 && cod[0] == 1401 && peso[0] == 10,
              "relacionados: cada par una vez, sin duplicar pesos");
    TurnoCajeros t;
    d.cargarCajeros(t);
    t.avanzarTurno();
    d.guardarCajeros(t);
    TurnoCajeros t2;
    d.cargarCajeros(t2);
    Cajero cj;
    t2.getActual(cj);
    verificar(cj.getNombre() == "Luis", "el cajero en turno se guarda primero");
}

// Ejecuta las pruebas de archivos (se corre dentro de una copia de data/).
int main() {
    cout << "===== PRUEBAS: archivos =====\n";
    probarLF();
    probarCD();
    probarDelimitados();
    return resumen("archivos");
}
