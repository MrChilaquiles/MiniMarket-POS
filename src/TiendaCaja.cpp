#include "Tienda.h"
#include "util/Utilidades.h"
#include <iostream>
#include <iomanip>

// Forma un cliente en la fila de caja.
void Tienda::formarCliente() {
    limpiarPantalla();
    encabezado("Formar cliente en fila (cola)");
    string nombre = leerTextoValido("Nombre del cliente: ");
    int folio = 0;
    if (leerEntero("Tiene membresia? (1 = si, 0 = no): ", 0, 1) == 1) {
        folio = leerEntero("Folio de membresia (5 digitos): ", 10000, 99999);
    }
    fila.encolar(nombre, folio);
    cout << "\n";
    fila.mostrar();
    pausar();
}

// Atiende al siguiente cliente de la fila y busca su membresia en el arbol.
void Tienda::atenderSiguiente() {
    limpiarPantalla();
    encabezado("Atender siguiente cliente");
    if (hayClienteEnCaja && !carrito.vacia()) {
        cout << "\t!!! Termina (cobra o cancela) la venta de " << clienteEnCaja.getNombre() << " !!!\n";
        pausar();
        return;
    }
    if (!fila.desencolar(clienteEnCaja)) {
        cout << "\t!!! No hay clientes en la fila !!!\n";
        pausar();
        return;
    }
    hayClienteEnCaja = true;
    clienteMembresia = NULL;
    deshacer.vaciar();
    cout << "  Atendiendo turno " << clienteEnCaja.getTurno() << ": " << clienteEnCaja.getNombre() << "\n";
    if (clienteEnCaja.tieneMembresia()) {
        clienteMembresia = clientes.buscar(clienteEnCaja.getFolioMembresia());
        if (clienteMembresia != NULL) {
            cout << "  Membresia encontrada en el arbol:\n";
            clienteMembresia->mostrar();
        } else {
            cout << "\t!!! El folio " << clienteEnCaja.getFolioMembresia()
                 << " no esta registrado; se cobra sin descuento !!!\n";
        }
    }
    cout << "  Quedan " << fila.getTotal() << " cliente(s) en la fila.\n";
    pausar();
}

// Agrega un producto al carrito validando existencia y aplicando el mejor descuento.
void Tienda::agregarAlCarrito() {
    limpiarPantalla();
    encabezado("Agregar producto al carrito");
    if (!hayClienteEnCaja) {
        clienteEnCaja = ClienteFila(0, "Publico en general", 0);
        clienteMembresia = NULL;
        hayClienteEnCaja = true;
        cout << "  (Sin cliente atendido: se registra como Publico en general)\n";
    }
    mostrarVentaEnCurso();
    cout << "\n";
    int pos = pedirProductoActivo("Codigo del producto: ");
    if (pos == -1) {
        pausar();
        return;
    }
    Producto &p = catalogo.getProducto(pos);
    int enCarrito = carrito.cantidadDe(p.getCodigo());
    int disponible = p.getExistenciaTotal() - enCarrito;
    cout << "  " << p.getNombre() << "  $" << fixed << setprecision(2) << p.getPrecio()
         << "  (disponibles: " << disponible << ")\n";
    if (disponible <= 0) {
        cout << "\t!!! Sin existencia suficiente !!!\n";
        pausar();
        return;
    }
    int cantidad = leerEntero("Cantidad: ", 1, disponible);
    float promo = promos.porcentajePara(p.getCodigo());
    float membresia = (clienteMembresia != NULL) ? clienteMembresia->getDescuento() : 0;
    float descuento = (promo > membresia) ? promo : membresia;
    ItemCarrito item = (enCarrito > 0) ? carrito.buscar(p.getCodigo())->getDato()
                                       : ItemCarrito(p.getCodigo(), p.getNombre(), 0, p.getPrecio(), descuento);
    item.setCantidad(cantidad);
    carrito.agregar(item);
    deshacer.push(Accion(Accion::AGREGAR, p.getCodigo(), cantidad, item.getPrecioUnitario(),
                         item.getDescuentoPct()));
    if (item.getDescuentoPct() > 0) {
        cout << "  Descuento aplicado: " << setprecision(0) << item.getDescuentoPct() << "% ("
             << (promo >= membresia ? "promocion" : "membresia") << ")\n";
    }
    cout << "\n";
    carrito.mostrar();
    pausar();
}

// Quita piezas de un producto del carrito.
void Tienda::quitarDelCarrito() {
    limpiarPantalla();
    encabezado("Quitar producto del carrito");
    if (carrito.vacia()) {
        cout << "\t!!! EL CARRITO ESTA VACIO !!!\n";
        pausar();
        return;
    }
    carrito.mostrar();
    int codigo = leerEntero("Codigo a quitar: ", 1000, 9999);
    NodoItem *nodo = carrito.buscar(codigo);
    if (nodo == NULL) {
        cout << "\t!!! Ese producto no esta en el carrito !!!\n";
        pausar();
        return;
    }
    ItemCarrito item = nodo->getDato();
    int cantidad = leerEntero("Cantidad a quitar: ", 1, item.getCantidad());
    carrito.quitar(codigo, cantidad);
    deshacer.push(Accion(Accion::QUITAR, codigo, cantidad, item.getPrecioUnitario(), item.getDescuentoPct()));
    cout << "\n";
    carrito.mostrar();
    pausar();
}

// Revierte la ultima accion del carrito sacandola de la pila.
void Tienda::deshacerUltimaAccion() {
    limpiarPantalla();
    encabezado("Deshacer ultima accion (pila)");
    Accion a;
    if (!deshacer.pop(a)) {
        cout << "\t!!! No hay acciones por deshacer !!!\n";
        pausar();
        return;
    }
    if (a.getTipo() == Accion::AGREGAR) {
        carrito.quitar(a.getCodigo(), a.getCantidad());
        cout << "  Se deshizo: AGREGAR " << a.getCantidad() << " de " << a.getCodigo() << "\n";
    } else {
        int pos = catalogo.buscarBinaria(a.getCodigo());
        string nombre = (pos != -1) ? catalogo.getProducto(pos).getNombre() : "";
        carrito.agregar(ItemCarrito(a.getCodigo(), nombre, a.getCantidad(), a.getPrecioUnitario(),
                                    a.getDescuentoPct()));
        cout << "  Se deshizo: QUITAR " << a.getCantidad() << " de " << a.getCodigo() << "\n";
    }
    cout << "\n";
    carrito.mostrar();
    pausar();
}

// Cobra la venta, descuenta existencias, guarda el ticket y lo imprime.
void Tienda::cobrar() {
    limpiarPantalla();
    encabezado("Cobrar y emitir ticket");
    if (carrito.vacia()) {
        cout << "\t!!! EL CARRITO ESTA VACIO !!!\n";
        pausar();
        return;
    }
    Cajero cajero;
    if (!turnos.getActual(cajero)) {
        cout << "\t!!! No hay cajero en turno !!!\n";
        pausar();
        return;
    }
    mostrarVentaEnCurso();
    int folioCliente = (clienteMembresia != NULL) ? clienteMembresia->getFolio() : 0;
    Venta *venta = new Venta(archVentas.siguienteFolio(), fechaHoy(), cajero.getNombre(), folioCliente);
    venta->getItems().tomarNodosDe(carrito);
    venta->calcularTotal();
    cout << "\n  TOTAL A PAGAR: $" << fixed << setprecision(2) << venta->getTotal() << "\n";
    float pago = leerFlotante("  Pago del cliente: $", venta->getTotal() - 0.001f);
    venta->setPago(pago);
    int codigos[MAX_PRODUCTOS];
    int n = 0;
    for (NodoItem *aux = venta->getItems().getPrimero(); aux != NULL; aux = aux->sig) {
        int pos = catalogo.buscarBinaria(aux->getDato().getCodigo());
        catalogo.getProducto(pos).descontarExistencia(aux->getDato().getCantidad());
        if (n < MAX_PRODUCTOS) {
            codigos[n++] = aux->getDato().getCodigo();
        }
    }
    registrarEnMatriz(venta);
    relacionados.registrarVenta(codigos, n);
    archVentas.guardarVenta(*venta);
    historial.insertarFinal(venta);
    historial.irAlUltimo();
    deshacer.vaciar();
    archDelim.guardarUbicaciones(catalogo);
    archDelim.guardarRelacionados(relacionados);
    venta->imprimirTicket();
    hayClienteEnCaja = false;
    clienteMembresia = NULL;
    pausar();
}

// Cancela la venta en curso sin cobrar.
void Tienda::cancelarVenta() {
    limpiarPantalla();
    encabezado("Cancelar venta");
    if (!hayClienteEnCaja && carrito.vacia()) {
        cout << "\t!!! No hay venta en curso !!!\n";
    } else if (leerEntero("Seguro que deseas cancelar la venta? (1 = si, 0 = no): ", 0, 1) == 1) {
        carrito.vaciar();
        deshacer.vaciar();
        hayClienteEnCaja = false;
        clienteMembresia = NULL;
        cout << "  Venta cancelada.\n";
    }
    pausar();
}

// Muestra el carrito y la fila de espera.
void Tienda::verCarritoYFila() {
    limpiarPantalla();
    encabezado("Venta en curso y fila");
    mostrarVentaEnCurso();
    Accion tope;
    if (deshacer.verTope(tope)) {
        cout << "  Ultima accion (tope de la pila): " << (tope.getTipo() == Accion::AGREGAR ? "AGREGAR " : "QUITAR ")
             << tope.getCantidad() << " de " << tope.getCodigo() << "\n";
    }
    cout << "\n  Fila de espera (" << fila.getTotal() << "):\n";
    fila.mostrar();
    pausar();
}

// Navega los tickets del dia hacia adelante y hacia atras.
void Tienda::navegarHistorial() {
    int op;
    do {
        limpiarPantalla();
        encabezado("Historial del dia (lista doble)");
        Venta *v = historial.getActual();
        if (v == NULL) {
            cout << "\t!!! Aun no hay ventas hoy !!!\n";
            pausar();
            return;
        }
        v->imprimirTicket();
        cout << "\n 1) Siguiente  2) Anterior  3) Primero  4) Ultimo  0) Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1 && !historial.siguiente()) {
            cout << "\t(Es el ultimo ticket)\n";
            pausar();
        } else if (op == 2 && !historial.anterior()) {
            cout << "\t(Es el primer ticket)\n";
            pausar();
        } else if (op == 3) {
            historial.irAlPrimero();
        } else if (op == 4) {
            historial.irAlUltimo();
        }
    } while (op != 0);
}
