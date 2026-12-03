#include "Catalogo.h"
#include "../util/Utilidades.h"
#include <iostream>

// Crea un catalogo vacio.
Catalogo::Catalogo() {
    n = 0;
}

// Regresa cuantos productos hay (activos e inactivos).
int Catalogo::getCantidad() {
    return n;
}

// Indica si ya no caben mas productos.
bool Catalogo::lleno() {
    return n >= MAX_PRODUCTOS;
}

// Regresa por referencia el producto de la posicion i.
Producto& Catalogo::getProducto(int i) {
    return productos[i];
}

// Da de alta un producto validando codigo y precio e insertandolo en su lugar ordenado.
bool Catalogo::alta(Producto p) {
    if (lleno() || p.getCodigo() < 1000 || p.getCodigo() > 9999 || p.getPrecio() <= 0) {
        return false;
    }
    if (buscarBinaria(p.getCodigo()) != -1) {
        return false;
    }
    int j = n - 1;
    while (j >= 0 && productos[j].getCodigo() > p.getCodigo()) {
        productos[j + 1] = productos[j];
        j--;
    }
    productos[j + 1] = p;
    n++;
    return true;
}

// Agrega un producto al final sin ordenar (solo para cargar desde archivo).
bool Catalogo::agregarAlFinal(Producto p) {
    if (lleno()) {
        return false;
    }
    productos[n] = p;
    n++;
    return true;
}

// Baja logica: marca el producto como inactivo.
bool Catalogo::baja(int codigo) {
    int pos = buscarBinaria(codigo);
    if (pos == -1 || !productos[pos].estaActivo()) {
        return false;
    }
    productos[pos].setActivo(false);
    return true;
}

// Cambia nombre, precio y categoria de un producto.
bool Catalogo::modificar(int codigo, string nombre, float precio, int categoria) {
    int pos = buscarBinaria(codigo);
    if (pos == -1 || precio <= 0) {
        return false;
    }
    productos[pos].setNombre(nombre);
    productos[pos].setPrecio(precio);
    productos[pos].setCategoria(categoria);
    return true;
}

// Busqueda binaria por codigo; regresa el indice o -1.
int Catalogo::buscarBinaria(int codigo) {
    int inicio = 0;
    int fin = n - 1;
    while (inicio <= fin) {
        int medio = (inicio + fin) / 2;
        if (productos[medio].getCodigo() == codigo) {
            return medio;
        }
        if (productos[medio].getCodigo() < codigo) {
            inicio = medio + 1;
        } else {
            fin = medio - 1;
        }
    }
    return -1;
}

// Busqueda lineal: guarda los indices de productos activos cuyo nombre contiene el texto.
int Catalogo::buscarLineal(string texto, int resultados[]) {
    int encontrados = 0;
    string buscado = aMinusculas(texto);
    for (int i = 0; i < n; i++) {
        if (productos[i].estaActivo() &&
            aMinusculas(productos[i].getNombre()).find(buscado) != string::npos) {
            resultados[encontrados] = i;
            encontrados++;
        }
    }
    return encontrados;
}

// Ordenamiento por insercion del arreglo de productos por codigo.
void Catalogo::ordenarPorCodigoInsercion() {
    for (int i = 1; i < n; i++) {
        Producto aux = productos[i];
        int j = i - 1;
        while (j >= 0 && productos[j].getCodigo() > aux.getCodigo()) {
            productos[j + 1] = productos[j];
            j--;
        }
        productos[j + 1] = aux;
    }
}

// Ordenamiento por seleccion de un arreglo de indices comparando nombres.
void Catalogo::ordenarPorNombreSeleccion(int idx[]) {
    for (int i = 0; i < n; i++) {
        idx[i] = i;
    }
    for (int i = 0; i < n - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < n; j++) {
            if (aMinusculas(productos[idx[j]].getNombre()) < aMinusculas(productos[idx[menor]].getNombre())) {
                menor = j;
            }
        }
        if (menor != i) {
            int aux = idx[i];
            idx[i] = idx[menor];
            idx[menor] = aux;
        }
    }
}

// Ordenamiento burbuja de un arreglo de indices comparando precios.
void Catalogo::ordenarPorPrecioBurbuja(int idx[]) {
    for (int i = 0; i < n; i++) {
        idx[i] = i;
    }
    for (int i = 0; i < n - 1; i++) {
        bool huboCambio = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (productos[idx[j]].getPrecio() > productos[idx[j + 1]].getPrecio()) {
                int aux = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = aux;
                huboCambio = true;
            }
        }
        if (!huboCambio) {
            break;
        }
    }
}

// Muestra todos los productos activos en el orden del arreglo.
void Catalogo::mostrarTodos() {
    int mostrados = 0;
    for (int i = 0; i < n; i++) {
        if (productos[i].estaActivo()) {
            productos[i].mostrar();
            mostrados++;
        }
    }
    if (mostrados == 0) {
        std::cout << "\t!!! EL CATALOGO ESTA VACIO !!!\n";
    }
}

// Muestra los productos activos en el orden que indica el arreglo de indices.
void Catalogo::mostrarSegunIndices(int idx[]) {
    for (int i = 0; i < n; i++) {
        if (productos[idx[i]].estaActivo()) {
            productos[idx[i]].mostrar();
        }
    }
}

// Muestra los productos activos con existencia menor al minimo.
void Catalogo::reporteBajoInventario(int minimo) {
    int encontrados = 0;
    for (int i = 0; i < n; i++) {
        if (productos[i].estaActivo() && productos[i].getExistenciaTotal() < minimo) {
            productos[i].mostrar();
            encontrados++;
        }
    }
    if (encontrados == 0) {
        std::cout << "\tNingun producto por debajo de " << minimo << " piezas.\n";
    }
}
