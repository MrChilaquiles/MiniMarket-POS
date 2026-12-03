#include "Tienda.h"
#include "util/Utilidades.h"
#include <iostream>
#include <iomanip>

// Menu de clientes con membresia (arbol binario de busqueda).
void Tienda::menuClientes() {
    const string ops[] = {"Alta de cliente", "Buscar por folio", "Modificar cliente",
                          "Eliminar cliente", "Listar ordenado (inorden)", "Ver forma del arbol"};
    int op;
    while ((op = mostrarMenu("Clientes con membresia (ABB)", ops, 6)) != 0) {
        if (op == 1) {
            int folio = leerEntero("Folio (5 digitos): ", 10000, 99999);
            if (clientes.buscar(folio) != NULL) {
                cout << "\t!!! Ese folio ya existe !!!\n";
            } else {
                string nombre = leerTextoValido("Nombre: ");
                string telefono = leerTextoValido("Telefono: ");
                float descuento = leerFlotante("Descuento de membresia (%): ", 0);
                if (descuento > 50) {
                    descuento = 50;
                }
                clientes.insertar(Cliente(folio, nombre, telefono, descuento));
                archDelim.guardarClientes(clientes);
                cout << "  Cliente registrado.\n";
            }
        } else if (op == 2 || op == 3) {
            int folio = leerEntero("Folio: ", 10000, 99999);
            Cliente *c = clientes.buscar(folio);
            if (c == NULL) {
                cout << "\t!!! No existe el folio " << folio << " !!!\n";
            } else {
                c->mostrar();
                if (op == 3) {
                    string nombre = leerTexto("Nuevo nombre (ENTER para conservar): ");
                    if (nombre.length() > 0 && nombre.find('|') == string::npos) {
                        c->setNombre(nombre);
                    }
                    string telefono = leerTexto("Nuevo telefono (ENTER para conservar): ");
                    if (telefono.length() > 0 && telefono.find('|') == string::npos) {
                        c->setTelefono(telefono);
                    }
                    float descuento = leerFlotante("Nuevo descuento % (-1 para conservar): ", -1);
                    if (descuento >= 0 && descuento <= 50) {
                        c->setDescuento(descuento);
                    }
                    archDelim.guardarClientes(clientes);
                    c->mostrar();
                }
            }
        } else if (op == 4) {
            int folio = leerEntero("Folio a eliminar: ", 10000, 99999);
            Cliente *c = clientes.buscar(folio);
            if (c != NULL && c == clienteMembresia) {
                cout << "\t!!! Ese cliente esta siendo atendido en caja !!!\n";
            } else if (clientes.eliminar(folio)) {
                archDelim.guardarClientes(clientes);
                cout << "  Cliente eliminado.\n";
            } else {
                cout << "\t!!! No existe el folio " << folio << " !!!\n";
            }
        } else if (op == 5) {
            cout << "  Folio   Nombre                   Telefono      Desc.\n";
            clientes.listarOrdenado();
            cout << "  Total: " << clientes.getTotal() << "\n";
        } else if (op == 6) {
            cout << "  (raiz a la izquierda, hijos derechos arriba)\n\n";
            clientes.dibujar();
            cout << "\n  Nodos: " << clientes.getTotal() << "   Altura: " << clientes.getAltura() << "\n";
        }
        pausar();
    }
}

// Menu de proveedores (lista simple con encabezado).
void Tienda::menuProveedores() {
    const string ops[] = {"Alta de proveedor", "Baja de proveedor", "Buscar por id", "Listar"};
    int op;
    while ((op = mostrarMenu("Proveedores (lista simple con encabezado)", ops, 4)) != 0) {
        if (op == 1) {
            int id = proveedores.siguienteId();
            string nombre = leerTextoValido("Nombre del contacto: ");
            string empresa = leerTextoValido("Empresa: ");
            string telefono = leerTextoValido("Telefono: ");
            proveedores.alta(Proveedor(id, nombre, empresa, telefono));
            archDelim.guardarProveedores(proveedores);
            cout << "  Proveedor registrado con id " << id << ".\n";
        } else if (op == 2) {
            proveedores.mostrar();
            int id = leerEntero("Id a dar de baja: ", 1, 1000000);
            if (proveedores.baja(id)) {
                archDelim.guardarProveedores(proveedores);
                cout << "  Proveedor eliminado.\n";
            } else {
                cout << "\t!!! No existe ese id !!!\n";
            }
        } else if (op == 3) {
            Proveedor p;
            if (proveedores.buscar(leerEntero("Id: ", 1, 1000000), p)) {
                p.mostrar();
            } else {
                cout << "\t!!! No existe ese id !!!\n";
            }
        } else if (op == 4) {
            proveedores.mostrar();
        }
        pausar();
    }
}

// Menu de turnos de cajeros (lista simple circular).
void Tienda::rotarTurno() {
    const string ops[] = {"Pasar turno al siguiente cajero", "Buscar cajero por nombre",
                          "Agregar cajero", "Eliminar cajero"};
    int op;
    do {
        limpiarPantalla();
        encabezado("Turnos de cajeros (lista circular)");
        turnos.mostrar();
        cout << "\n";
        for (int i = 0; i < 4; i++) {
            cout << " " << (i + 1) << ") " << ops[i] << "\n";
        }
        cout << " 0) Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1) {
            turnos.avanzarTurno();
        } else if (op == 2) {
            Cajero c;
            if (turnos.buscarPorNombre(leerTextoValido("Nombre: "), c)) {
                cout << "  Encontrado: id " << c.getId() << " - " << c.getNombre() << "\n";
            } else {
                cout << "\t!!! No hay un cajero con ese nombre !!!\n";
            }
            pausar();
        } else if (op == 3) {
            int id = leerEntero("Id (1-9): ", 1, MAX_CAJEROS - 1);
            string nombre = leerTextoValido("Nombre: ");
            if (!turnos.insertar(Cajero(id, nombre))) {
                cout << "\t!!! Ese id ya existe !!!\n";
                pausar();
            }
        } else if (op == 4) {
            if (!turnos.eliminar(leerEntero("Id a eliminar: ", 1, MAX_CAJEROS - 1))) {
                cout << "\t!!! No existe ese id !!!\n";
                pausar();
            }
        }
        if (op >= 1) {
            archDelim.guardarCajeros(turnos);
        }
    } while (op != 0);
}

// Menu del carrusel de promociones (lista doble circular).
void Tienda::menuPromociones() {
    int op;
    do {
        limpiarPantalla();
        encabezado("Promociones (lista doble circular)");
        Promocion actual;
        if (promos.getActual(actual)) {
            cout << "\n   +------------------------------------------------+\n";
            cout << "     PROMOCION: " << actual.getDescripcion() << "\n";
            cout << "     Producto " << actual.getCodigoProducto() << "  -" << fixed << setprecision(0)
                 << actual.getPorcentaje() << "%\n";
            cout << "   +------------------------------------------------+\n\n";
        } else {
            cout << "\t!!! NO HAY PROMOCIONES !!!\n\n";
        }
        cout << " 1) Siguiente  2) Anterior  3) Ver todas  4) Agregar  5) Eliminar  0) Regresar\n";
        op = leerEntero("Opcion: ", 0, 5);
        if (op == 1) {
            promos.siguiente();
        } else if (op == 2) {
            promos.anterior();
        } else if (op == 3) {
            promos.mostrarTodas();
            pausar();
        } else if (op == 4) {
            int pos = pedirProductoActivo("Codigo del producto: ");
            if (pos != -1) {
                Producto &p = catalogo.getProducto(pos);
                float pct = leerFlotante("Porcentaje de descuento: ", 1);
                if (pct > 90) {
                    pct = 90;
                }
                string desc = leerTextoValido("Descripcion: ");
                if (promos.insertar(Promocion(p.getCodigo(), pct, desc))) {
                    archDelim.guardarPromos(promos);
                } else {
                    cout << "\t!!! Ese producto ya tiene promocion !!!\n";
                    pausar();
                }
            } else {
                pausar();
            }
        } else if (op == 5) {
            if (promos.eliminar(leerEntero("Codigo del producto: ", 1000, 9999))) {
                archDelim.guardarPromos(promos);
            } else {
                cout << "\t!!! Ese producto no tiene promocion !!!\n";
                pausar();
            }
        }
    } while (op != 0);
}

// Registra un pedido a domicilio de hasta 6 productos.
void Tienda::registrarEntrega() {
    limpiarPantalla();
    encabezado("Registrar entrega a domicilio");
    string cliente = leerTextoValido("Cliente: ");
    string direccion = leerTextoValido("Direccion: ");
    Entrega e(entregas.siguienteFolio(), cliente, direccion);
    cout << "  Captura hasta " << MAX_PEDIDO << " productos distintos (codigo 0 para terminar).\n";
    while (e.getNumProductos() < MAX_PEDIDO) {
        int codigo = leerEntero("  Codigo: ", 0, 9999);
        if (codigo == 0) {
            break;
        }
        int pos = catalogo.buscarBinaria(codigo);
        if (pos == -1 || !catalogo.getProducto(pos).estaActivo()) {
            cout << "\t!!! No existe un producto activo con ese codigo !!!\n";
            continue;
        }
        cout << "    " << catalogo.getProducto(pos).getNombre() << "\n";
        int cantidad = leerEntero("  Cantidad: ", 1, 10000);
        e.agregarProducto(codigo, cantidad);
    }
    if (e.getNumProductos() == 0) {
        cout << "\t!!! El pedido no tiene productos; no se registro !!!\n";
    } else {
        entregas.registrar(e);
        archDelim.guardarEntregas(entregas);
        cout << "\n  Pedido registrado como PENDIENTE DE SURTIR:\n";
        e.mostrar();
    }
    pausar();
}

// Recorre la ruta de entregas en ciclo y marca entregas realizadas.
void Tienda::recorrerEntregas() {
    int op;
    do {
        limpiarPantalla();
        encabezado("Ruta de entregas (lista circular con encabezado)");
        Entrega actual;
        if (!entregas.getActual(actual)) {
            cout << "\t!!! NO HAY ENTREGAS REGISTRADAS !!!\n";
            pausar();
            return;
        }
        cout << "  Entrega en curso:\n";
        actual.mostrar();
        cout << "\n 1) Siguiente entrega  2) Marcar como entregada  3) Ver todas  0) Regresar\n";
        op = leerEntero("Opcion: ", 0, 3);
        if (op == 1) {
            entregas.siguienteEntrega();
        } else if (op == 2) {
            if (!actual.estaSurtido()) {
                cout << "\t!!! Primero hay que surtir el pedido en el almacen !!!\n";
            } else {
                entregas.marcarEntregada();
                archDelim.guardarEntregas(entregas);
                cout << "  Pedido #" << actual.getFolio() << " entregado y retirado de la ruta.\n";
            }
            pausar();
        } else if (op == 3) {
            entregas.mostrar();
            pausar();
        }
    } while (op != 0);
}

// Sugiere productos que se compran juntos y su distancia en el almacen.
void Tienda::sugerirRelacionados() {
    limpiarPantalla();
    encabezado("Productos relacionados (lista de adyacencia)");
    int pos = pedirProductoActivo("Codigo del producto: ");
    if (pos == -1) {
        pausar();
        return;
    }
    Producto &p = catalogo.getProducto(pos);
    int codigos[5];
    int pesos[5];
    int n = relacionados.obtenerSugerencias(p.getCodigo(), 5, codigos, pesos);
    cout << "  Quien compra " << p.getNombre() << " tambien compra:\n\n";
    if (n == 0) {
        cout << "\t(Aun no hay relaciones para este producto)\n";
        pausar();
        return;
    }
    cout << "  Codigo  Producto                      Veces  Distancia en almacen\n";
    for (int i = 0; i < n; i++) {
        int posR = catalogo.buscarBinaria(codigos[i]);
        string nombre = (posR != -1) ? catalogo.getProducto(posR).getNombre() : "?";
        int va;
        int vb;
        int d = mapa.rutaEntreProductos(p.getCodigo(), codigos[i], catalogo, va, vb);
        cout << "  " << setw(6) << codigos[i] << "  " << left << setw(28) << nombre << right
             << setw(6) << pesos[i] << "  ";
        if (d == -1) {
            cout << "sin existencia";
        } else if (d >= INFINITO) {
            cout << "sin camino";
        } else {
            cout << setw(4) << d << "  (" << mapa.getNombre(va) << " -> " << mapa.getNombre(vb) << ")";
        }
        cout << "\n";
    }
    int elegido = leerEntero("\nVer camino hacia cual codigo? (0 = ninguno): ", 0, 9999);
    for (int i = 0; i < n && elegido != 0; i++) {
        if (codigos[i] == elegido) {
            int va;
            int vb;
            if (mapa.rutaEntreProductos(p.getCodigo(), elegido, catalogo, va, vb) >= 0) {
                mapa.mostrarCamino(va, vb);
            }
        }
    }
    pausar();
}

// Muestra la lista de adyacencia completa de productos relacionados.
void Tienda::verGrafoRelacionados() {
    limpiarPantalla();
    encabezado("Grafo de productos relacionados");
    cout << "  [producto] -> relacionado(veces que se compraron juntos)\n\n";
    relacionados.mostrar();
    pausar();
}
