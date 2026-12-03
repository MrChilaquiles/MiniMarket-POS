#include "ArchivoProductosLF.h"
#include <fstream>
#include <cstring>
using namespace std;

// Crea un registro en ceros con el nombre vacio.
RegistroProducto::RegistroProducto() {
    codigo = 0;
    memset(nombre, 0, LONG_NOMBRE);
    precio = 0;
    categoria = 0;
    activo = 0;
}

// Copia los datos de un producto al registro de tamano fijo.
void RegistroProducto::desdeProducto(Producto &p) {
    codigo = p.getCodigo();
    memset(nombre, 0, LONG_NOMBRE);
    strncpy(nombre, p.getNombre().c_str(), LONG_NOMBRE - 1);
    precio = p.getPrecio();
    categoria = p.getCategoria();
    activo = p.estaActivo() ? 1 : 0;
}

// Convierte el registro en un producto (sin ubicaciones).
Producto RegistroProducto::aProducto() {
    Producto p(codigo, string(nombre), precio, categoria);
    p.setActivo(activo == 1);
    return p;
}

// Reescribe el archivo completo con los productos del catalogo en orden.
bool ArchivoProductosLF::guardarTodos(Catalogo &catalogo) {
    ofstream archivo(RUTA_PRODUCTOS, ios::binary | ios::trunc);
    if (!archivo) {
        return false;
    }
    for (int i = 0; i < catalogo.getCantidad(); i++) {
        RegistroProducto reg;
        reg.desdeProducto(catalogo.getProducto(i));
        archivo.write((char*)&reg, sizeof(RegistroProducto));
    }
    archivo.close();
    return true;
}

// Lee registro por registro, los agrega al catalogo y lo ordena por insercion.
bool ArchivoProductosLF::cargarTodos(Catalogo &catalogo) {
    ifstream archivo(RUTA_PRODUCTOS, ios::binary);
    if (!archivo) {
        return false;
    }
    RegistroProducto reg;
    while (archivo.read((char*)&reg, sizeof(RegistroProducto))) {
        catalogo.agregarAlFinal(reg.aProducto());
    }
    archivo.close();
    catalogo.ordenarPorCodigoInsercion();
    return true;
}

// Lee directamente el registro de una posicion con seekg.
bool ArchivoProductosLF::leerPorPosicion(int posicion, RegistroProducto &salida) {
    if (posicion < 0 || posicion >= contarRegistros()) {
        return false;
    }
    ifstream archivo(RUTA_PRODUCTOS, ios::binary);
    if (!archivo) {
        return false;
    }
    archivo.seekg(posicion * sizeof(RegistroProducto), ios::beg);
    archivo.read((char*)&salida, sizeof(RegistroProducto));
    archivo.close();
    return true;
}

// Sobrescribe directamente el registro de una posicion con seekp.
bool ArchivoProductosLF::actualizarEnPosicion(int posicion, RegistroProducto &reg) {
    if (posicion < 0 || posicion >= contarRegistros()) {
        return false;
    }
    fstream archivo(RUTA_PRODUCTOS, ios::in | ios::out | ios::binary);
    if (!archivo) {
        return false;
    }
    archivo.seekp(posicion * sizeof(RegistroProducto), ios::beg);
    archivo.write((char*)&reg, sizeof(RegistroProducto));
    archivo.close();
    return true;
}

// Regresa cuantos registros tiene el archivo (tamano / sizeof del registro).
int ArchivoProductosLF::contarRegistros() {
    ifstream archivo(RUTA_PRODUCTOS, ios::binary);
    if (!archivo) {
        return 0;
    }
    archivo.seekg(0, ios::end);
    int bytes = (int)archivo.tellg();
    archivo.close();
    return bytes / (int)sizeof(RegistroProducto);
}
