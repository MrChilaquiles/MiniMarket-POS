#include "Tienda.h"
#include "util/Utilidades.h"
#include <iostream>
#include <iomanip>

// Da de alta un producto con sus ubicaciones.
void Tienda::altaProducto() {
    limpiarPantalla();
    encabezado("Alta de producto");
    if (catalogo.lleno()) {
        cout << "\t!!! El catalogo ya tiene " << MAX_PRODUCTOS << " productos !!!\n";
        pausar();
        return;
    }
    int codigo = leerEntero("Codigo (4 digitos): ", 1000, 9999);
    if (catalogo.buscarBinaria(codigo) != -1) {
        cout << "\t!!! Ese codigo ya esta registrado (los codigos no se repiten) !!!\n";
        pausar();
        return;
    }
    string nombre = leerTextoValido("Nombre: ");
    if ((int)nombre.length() > LONG_NOMBRE - 1) {
        nombre = nombre.substr(0, LONG_NOMBRE - 1);
        cout << "\t(El nombre se recorto a " << LONG_NOMBRE - 1 << " caracteres)\n";
    }
    float precio = leerFlotante("Precio con IVA: $", 0.01f);
    categorias.mostrar();
    int categoria = leerEntero("Id de categoria: ", 1, MAX_CATEGORIAS - 1);
    Categoria cat;
    if (!categorias.buscar(categoria, cat)) {
        cout << "\t!!! Esa categoria no existe !!!\n";
        pausar();
        return;
    }
    Producto p(codigo, nombre, precio, categoria);
    int nUbic = leerEntero("Cuantas ubicaciones en almacen (0-5): ", 0, MAX_UBICACIONES);
    if (nUbic > 0) {
        mapa.mostrarVertices();
    }
    for (int i = 0; i < nUbic; i++) {
        cout << " Ubicacion " << (i + 1) << ":\n";
        int v = pedirVertice("   Vertice (no puede ser la Entrada): ", false);
        string pasillo = leerTextoValido("   Etiqueta (pasillo-rack-nivel): ");
        int existencia = leerEntero("   Existencia: ", 0, 100000);
        if (!p.agregarUbicacion(Ubicacion(v, pasillo, existencia))) {
            cout << "\t!!! Ese vertice ya estaba registrado para el producto !!!\n";
        }
    }
    if (catalogo.alta(p)) {
        archProductos.guardarTodos(catalogo);
        archDelim.guardarUbicaciones(catalogo);
        cout << "\n  Producto registrado:\n";
        p.mostrarDetalle();
    } else {
        cout << "\t!!! No se pudo registrar el producto !!!\n";
    }
    pausar();
}

// Baja logica de un producto; quita sus ubicaciones, relaciones y promocion.
void Tienda::bajaProducto() {
    limpiarPantalla();
    encabezado("Baja de producto");
    int pos = pedirProductoActivo("Codigo a dar de baja: ");
    if (pos == -1) {
        pausar();
        return;
    }
    Producto &p = catalogo.getProducto(pos);
    p.mostrarDetalle();
    if (carrito.buscar(p.getCodigo()) != NULL) {
        cout << "\t!!! El producto esta en el carrito de la venta en curso !!!\n";
        pausar();
        return;
    }
    if (leerEntero("Confirmar baja (1 = si, 0 = no): ", 0, 1) == 1) {
        catalogo.baja(p.getCodigo());
        p.limpiarUbicaciones();
        relacionados.eliminarProducto(p.getCodigo());
        promos.eliminar(p.getCodigo());
        RegistroProducto reg;
        reg.desdeProducto(p);
        archProductos.actualizarEnPosicion(pos, reg);
        guardarTexto();
        cout << "  Producto dado de baja (registro " << pos << " del archivo LF actualizado).\n";
    }
    pausar();
}

// Modifica nombre, precio y categoria; actualiza el registro en su posicion del archivo LF.
void Tienda::modificarProducto() {
    limpiarPantalla();
    encabezado("Modificar producto");
    int pos = pedirProductoActivo("Codigo a modificar: ");
    if (pos == -1) {
        pausar();
        return;
    }
    Producto &p = catalogo.getProducto(pos);
    p.mostrarDetalle();
    string nombre = leerTexto("Nuevo nombre (ENTER para conservar): ");
    if (nombre.length() == 0 || nombre.find('|') != string::npos) {
        nombre = p.getNombre();
    }
    if ((int)nombre.length() > LONG_NOMBRE - 1) {
        nombre = nombre.substr(0, LONG_NOMBRE - 1);
    }
    float precio = leerFlotante("Nuevo precio con IVA (0 para conservar): $", 0);
    if (precio <= 0) {
        precio = p.getPrecio();
    }
    categorias.mostrar();
    int categoria = leerEntero("Nueva categoria (0 para conservar): ", 0, MAX_CATEGORIAS - 1);
    Categoria cat;
    if (categoria == 0 || !categorias.buscar(categoria, cat)) {
        categoria = p.getCategoria();
    }
    catalogo.modificar(p.getCodigo(), nombre, precio, categoria);
    RegistroProducto reg;
    reg.desdeProducto(p);
    archProductos.actualizarEnPosicion(pos, reg);
    cout << "\n  Producto actualizado (acceso directo al registro " << pos << " del archivo LF):\n";
    p.mostrarDetalle();
    pausar();
}

// Consulta un producto por codigo con busqueda binaria.
void Tienda::consultarPorCodigo() {
    limpiarPantalla();
    encabezado("Buscar por codigo (busqueda binaria)");
    int codigo = leerEntero("Codigo: ", 1000, 9999);
    int pos = catalogo.buscarBinaria(codigo);
    if (pos == -1) {
        cout << "\t!!! No existe el codigo " << codigo << " !!!\n";
    } else {
        Producto &p = catalogo.getProducto(pos);
        cout << "  Encontrado en la posicion " << pos << " del arreglo.  Categoria: "
             << categorias.nombreDe(p.getCategoria());
        float promo = promos.porcentajePara(codigo);
        if (promo > 0) {
            cout << "  |  Promocion: " << promo << "%";
        }
        cout << "\n";
        p.mostrarDetalle();
    }
    pausar();
}

// Consulta productos por nombre con busqueda lineal.
void Tienda::consultarPorNombre() {
    limpiarPantalla();
    encabezado("Buscar por nombre (busqueda lineal)");
    string texto = leerTexto("Texto a buscar: ");
    int resultados[MAX_PRODUCTOS];
    int n = catalogo.buscarLineal(texto, resultados);
    if (n == 0) {
        cout << "\t!!! Ningun producto contiene \"" << texto << "\" !!!\n";
    } else {
        cout << "  " << n << " resultado(s):\n";
        for (int i = 0; i < n; i++) {
            catalogo.getProducto(resultados[i]).mostrar();
        }
    }
    pausar();
}

// Lista el catalogo por codigo (1), nombre (2, seleccion) o precio (3, burbuja).
void Tienda::listarOrdenado(int criterio) {
    limpiarPantalla();
    int idx[MAX_PRODUCTOS];
    if (criterio == 1) {
        encabezado("Catalogo por codigo (insercion)");
        catalogo.ordenarPorCodigoInsercion();
        catalogo.mostrarTodos();
    } else if (criterio == 2) {
        encabezado("Catalogo por nombre (seleccion)");
        catalogo.ordenarPorNombreSeleccion(idx);
        catalogo.mostrarSegunIndices(idx);
    } else {
        encabezado("Catalogo por precio (burbuja)");
        catalogo.ordenarPorPrecioBurbuja(idx);
        catalogo.mostrarSegunIndices(idx);
    }
    pausar();
}

// Agrega una ubicacion a un producto o reabastece una existente.
void Tienda::agregarUbicacion() {
    limpiarPantalla();
    encabezado("Ubicaciones de un producto");
    int pos = pedirProductoActivo("Codigo del producto: ");
    if (pos == -1) {
        pausar();
        return;
    }
    Producto &p = catalogo.getProducto(pos);
    p.mostrarDetalle();
    mapa.mostrarVertices();
    int v = pedirVertice("Vertice (no puede ser la Entrada): ", false);
    int u = p.buscarUbicacion(v);
    if (u != -1) {
        int piezas = leerEntero("Ya existe; piezas a sumar (reabastecer): ", 0, 100000);
        p.getUbicacion(u).setExistencia(p.getUbicacion(u).getExistencia() + piezas);
    } else {
        if (p.getNumUbicaciones() >= MAX_UBICACIONES) {
            cout << "\t!!! El producto ya tiene " << MAX_UBICACIONES << " ubicaciones !!!\n";
            pausar();
            return;
        }
        string pasillo = leerTextoValido("Etiqueta (pasillo-rack-nivel): ");
        int existencia = leerEntero("Existencia: ", 0, 100000);
        p.agregarUbicacion(Ubicacion(v, pasillo, existencia));
    }
    archDelim.guardarUbicaciones(catalogo);
    cout << "\n";
    p.mostrarDetalle();
    pausar();
}

// Navega las categorias hacia adelante y atras; permite agregar y eliminar.
void Tienda::navegarCategorias() {
    int op;
    do {
        limpiarPantalla();
        encabezado("Categorias (lista doble con encabezado)");
        categorias.mostrar();
        Categoria actual;
        if (categorias.getActual(actual)) {
            cout << "\n  Productos de \"" << actual.getNombre() << "\":\n";
            for (int i = 0; i < catalogo.getCantidad(); i++) {
                Producto &p = catalogo.getProducto(i);
                if (p.estaActivo() && p.getCategoria() == actual.getId()) {
                    p.mostrar();
                }
            }
        }
        cout << "\n  Total de categorias: " << categorias.getTotal() << "\n";
        cout << " 1) Siguiente  2) Anterior  3) Agregar  4) Eliminar actual  0) Regresar\n";
        op = leerEntero("Opcion: ", 0, 4);
        if (op == 1 && !categorias.siguiente()) {
            cout << "\t(Ya estas en la ultima)\n";
            pausar();
        } else if (op == 2 && !categorias.anterior()) {
            cout << "\t(Ya estas en la primera)\n";
            pausar();
        } else if (op == 3) {
            string nombre = leerTextoValido("Nombre de la nueva categoria: ");
            if (categorias.siguienteId() >= MAX_CATEGORIAS) {
                cout << "\t!!! Ya no caben mas categorias !!!\n";
            } else {
                categorias.insertar(Categoria(categorias.siguienteId(), nombre));
                archDelim.guardarCategorias(categorias);
            }
        } else if (op == 4 && categorias.getActual(actual)) {
            bool enUso = false;
            for (int i = 0; i < catalogo.getCantidad(); i++) {
                if (catalogo.getProducto(i).estaActivo() &&
                    catalogo.getProducto(i).getCategoria() == actual.getId()) {
                    enUso = true;
                }
            }
            if (enUso) {
                cout << "\t!!! No se puede eliminar: hay productos activos en ella !!!\n";
                pausar();
            } else {
                categorias.eliminar(actual.getId());
                archDelim.guardarCategorias(categorias);
            }
        }
    } while (op != 0);
}
