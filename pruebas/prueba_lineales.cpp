#include "Prueba.h"
#include "../src/estructuras/PilaAcciones.h"
#include "../src/estructuras/ColaClientes.h"
#include "../src/estructuras/Carrito.h"
#include "../src/estructuras/TurnoCajeros.h"
#include "../src/estructuras/HistorialVentas.h"
#include "../src/estructuras/CarruselPromos.h"
#include "../src/estructuras/ListaProveedores.h"
#include "../src/estructuras/RutaEntregas.h"
#include "../src/estructuras/ListaCategorias.h"
#include "../src/estructuras/RutaSurtido.h"

// Prueba la pila de acciones (LIFO).
void probarPila() {
    cout << "Pila (deshacer)\n";
    PilaAcciones pila;
    Accion a;
    verificar(pila.vacia() && !pila.pop(a), "pila nueva vacia y pop falla");
    pila.push(Accion(Accion::AGREGAR, 1001, 2, 10, 0));
    pila.push(Accion(Accion::QUITAR, 1002, 1, 20, 0));
    verificar(pila.verTope(a) && a.getCodigo() == 1002, "verTope regresa el ultimo");
    pila.pop(a);
    verificar(a.getTipo() == Accion::QUITAR, "pop saca el ultimo (LIFO)");
    pila.pop(a);
    verificar(a.getCodigo() == 1001 && pila.vacia(), "pop del primero deja la pila vacia");
}

// Prueba la cola de clientes (FIFO).
void probarCola() {
    cout << "Cola (fila de caja)\n";
    ColaClientes cola;
    ClienteFila c;
    cola.encolar("Ana", 0);
    cola.encolar("Beto", 50210);
    cola.encolar("Caro", 0);
    verificar(cola.getTotal() == 3, "3 clientes formados");
    cola.desencolar(c);
    verificar(c.getNombre() == "Ana" && c.getTurno() == 1, "sale primero el primero (FIFO)");
    cola.desencolar(c);
    verificar(c.tieneMembresia() && c.getFolioMembresia() == 50210, "conserva la membresia");
    cola.desencolar(c);
    verificar(cola.vacia() && !cola.desencolar(c), "queda vacia");
    cola.encolar("Dani", 0);
    cola.verFrente(c);
    verificar(c.getTurno() == 4, "el turno sigue la numeracion");
}

// Prueba el carrito (lista simple lineal sin encabezado).
void probarCarrito() {
    cout << "Carrito (LSL sin encabezado)\n";
    Carrito carrito;
    carrito.agregar(ItemCarrito(1001, "Leche", 2, 28.5f, 10));
    carrito.agregar(ItemCarrito(1101, "Refresco", 3, 19, 0));
    carrito.agregar(ItemCarrito(1001, "Leche", 1, 28.5f, 10));
    verificar(carrito.contarProductos() == 2 && carrito.cantidadDe(1001) == 3, "agregar repetido suma cantidad");
    verificar(carrito.calcularTotal() > 133.9f && carrito.calcularTotal() < 134.0f, "total con descuento = 133.95");
    verificar(carrito.quitar(1001, 3) && carrito.buscar(1001) == NULL, "quitar todo elimina el primer nodo");
    verificar(!carrito.quitar(1101, 5), "no se puede quitar mas de lo que hay");
    Carrito otro;
    otro.tomarNodosDe(carrito);
    verificar(carrito.vacia() && otro.contarProductos() == 1, "tomarNodosDe mueve los nodos");
}

// Prueba los turnos de cajeros (lista simple circular sin encabezado).
void probarTurnos() {
    cout << "Turnos (LSC sin encabezado)\n";
    TurnoCajeros t;
    t.insertar(Cajero(1, "Ana"));
    t.insertar(Cajero(2, "Luis"));
    t.insertar(Cajero(3, "Marta"));
    verificar(!t.insertar(Cajero(2, "Otro")), "rechaza id repetido");
    Cajero c;
    t.avanzarTurno();
    t.avanzarTurno();
    t.avanzarTurno();
    t.getActual(c);
    verificar(c.getId() == 1, "tres avances regresan al primero (ciclo)");
    verificar(t.buscarPorNombre("marta", c) && c.getId() == 3, "busqueda lineal por nombre");
    verificar(t.eliminar(1), "elimina al cajero en turno");
    t.getActual(c);
    verificar(c.getId() == 2, "el turno pasa al siguiente");
    t.eliminar(2);
    t.eliminar(3);
    verificar(t.vacia(), "eliminar todos deja la lista vacia");
}

// Prueba el historial de ventas (lista doble lineal sin encabezado).
void probarHistorial() {
    cout << "Historial (LDL sin encabezado)\n";
    HistorialVentas h;
    for (int i = 1; i <= 3; i++) {
        Venta *v = new Venta(i, "01/01/2026", "Ana", 0);
        v->getItems().agregar(ItemCarrito(1001, "Leche", i, 10, 0));
        v->calcularTotal();
        h.insertarFinal(v);
    }
    verificar(h.cantidadTickets() == 3 && h.totalVendido() == 60, "3 tickets, total 60");
    verificar(h.piezasVendidas(1001) == 6, "piezas vendidas suma todos los tickets");
    h.irAlUltimo();
    verificar(h.getActual()->getFolio() == 3 && !h.siguiente(), "ultimo no tiene siguiente");
    h.anterior();
    h.anterior();
    verificar(h.getActual()->getFolio() == 1 && !h.anterior(), "navega hacia atras hasta el primero");
}

// Prueba el carrusel de promociones (lista doble circular sin encabezado).
void probarCarrusel() {
    cout << "Promociones (LDC sin encabezado)\n";
    CarruselPromos c;
    c.insertar(Promocion(1001, 10, "a"));
    c.insertar(Promocion(1002, 20, "b"));
    c.insertar(Promocion(1003, 30, "c"));
    verificar(!c.insertar(Promocion(1002, 5, "x")), "un producto no puede tener dos promociones");
    Promocion p;
    c.anterior();
    c.getActual(p);
    verificar(p.getCodigoProducto() == 1003, "anterior del primero es el ultimo");
    c.siguiente();
    c.siguiente();
    c.getActual(p);
    verificar(p.getCodigoProducto() == 1002, "siguiente avanza en ciclo");
    verificar(c.porcentajePara(1003) == 30 && c.porcentajePara(9999) == 0, "porcentajePara");
    verificar(c.eliminar(1002) && c.eliminar(1001) && c.eliminar(1003) && c.vacia(), "eliminar hasta vaciar");
}

// Prueba proveedores (lista simple lineal con encabezado).
void probarProveedores() {
    cout << "Proveedores (LSL con encabezado)\n";
    ListaProveedores l;
    l.alta(Proveedor(1, "A", "E1", "1"));
    l.alta(Proveedor(2, "B", "E2", "2"));
    l.alta(Proveedor(3, "C", "E3", "3"));
    verificar(!l.alta(Proveedor(2, "X", "X", "X")) && l.getTotal() == 3, "rechaza id repetido; total 3");
    verificar(l.baja(3) && l.baja(1) && l.getTotal() == 1, "baja del final y del primero");
    l.alta(Proveedor(4, "D", "E4", "4"));
    verificar(l.getPrimero()->sig->getDato().getId() == 4, "final se actualizo tras la baja");
    verificar(l.siguienteId() == 5, "siguienteId");
}

// Prueba la ruta de entregas (lista simple circular con encabezado).
void probarEntregas() {
    cout << "Entregas (LSC con encabezado)\n";
    RutaEntregas r;
    for (int i = 1; i <= 3; i++) {
        Entrega e(i, "Cliente", "Dir");
        e.agregarProducto(1001, i);
        r.registrar(e);
    }
    Entrega e;
    r.siguienteEntrega();
    r.siguienteEntrega();
    r.siguienteEntrega();
    r.getActual(e);
    verificar(e.getFolio() == 1, "la ruta da la vuelta");
    verificar(r.buscar(2) != NULL && r.buscar(9) == NULL, "buscar por folio");
    r.marcarEntregada();
    r.getActual(e);
    verificar(r.getTotal() == 2 && e.getFolio() == 2, "marcar entregada quita el primero");
    verificar(r.siguienteFolio() == 4, "siguienteFolio");
    Entrega grande(9, "x", "y");
    for (int i = 0; i < 7; i++) {
        grande.agregarProducto(1000 + i, 1);
    }
    verificar(grande.getNumProductos() == 6, "un pedido tiene maximo 6 productos");
}

// Prueba las categorias (lista doble lineal con encabezado).
void probarCategorias() {
    cout << "Categorias (LDL con encabezado)\n";
    ListaCategorias l;
    l.insertar(Categoria(1, "Lacteos"));
    l.insertar(Categoria(2, "Bebidas"));
    l.insertar(Categoria(3, "Limpieza"));
    Categoria c;
    l.siguiente();
    l.siguiente();
    verificar(!l.siguiente() && l.getActual(c) && c.getId() == 3, "no pasa del ultimo");
    l.eliminar(3);
    l.getActual(c);
    verificar(c.getId() == 2 && l.getTotal() == 2, "el cursor se mueve al eliminar su nodo");
    verificar(l.nombreDe(1) == "Lacteos" && l.nombreDe(9) == "Sin categoria", "nombreDe");
}

// Prueba la ruta de surtido (lista doble circular con encabezado).
void probarRutaSurtido() {
    cout << "Ruta de surtido (LDC con encabezado)\n";
    RutaSurtido r;
    r.insertarParada(ParadaRuta(2, 1001, 1, 7));
    r.insertarParada(ParadaRuta(5, 1002, 1, 7));
    r.insertarParada(ParadaRuta(0, -1, 0, 8));
    verificar(r.getTotal() == 3 && r.distanciaTotal() == 22, "3 paradas, distancia 22");
    ParadaRuta p;
    r.retroceder();
    r.getActual(p);
    verificar(p.getCodigoProducto() == -1 && r.posicionActual() == 3, "retroceder desde la primera va a la ultima");
    r.avanzar();
    r.getActual(p);
    verificar(p.getVertice() == 2, "avanzar desde la ultima va a la primera");
    r.vaciar();
    verificar(r.vacia() && r.getTotal() == 0, "vaciar");
}

// Ejecuta todas las pruebas de estructuras lineales.
int main() {
    cout << "===== PRUEBAS: estructuras lineales =====\n";
    probarPila();
    probarCola();
    probarCarrito();
    probarTurnos();
    probarHistorial();
    probarCarrusel();
    probarProveedores();
    probarEntregas();
    probarCategorias();
    probarRutaSurtido();
    return resumen("lineales");
}
