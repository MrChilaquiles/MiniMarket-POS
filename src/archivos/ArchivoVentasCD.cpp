#include "ArchivoVentasCD.h"
#include "../util/Constantes.h"

// Escribe la longitud del texto (int) y despues sus caracteres.
void ArchivoVentasCD::escribirTexto(ofstream &arch, string texto) {
    int longitud = texto.length();
    arch.write((char*)&longitud, sizeof(int));
    arch.write(texto.c_str(), longitud);
}

// Lee la longitud (int) y despues esa cantidad de caracteres.
string ArchivoVentasCD::leerTexto(ifstream &arch) {
    int longitud = 0;
    arch.read((char*)&longitud, sizeof(int));
    if (!arch || longitud < 0 || longitud > 1000) {
        return "";
    }
    char *buffer = new char[longitud + 1];
    arch.read(buffer, longitud);
    buffer[longitud] = '\0';
    string texto(buffer);
    delete[] buffer;
    return texto;
}

// Lee una venta completa; regresa NULL si se llego al fin del archivo.
Venta* ArchivoVentasCD::leerVenta(ifstream &arch) {
    int folio;
    if (!arch.read((char*)&folio, sizeof(int))) {
        return NULL;
    }
    string fecha = leerTexto(arch);
    string cajero = leerTexto(arch);
    int folioCliente;
    float total;
    float pago;
    int numItems;
    arch.read((char*)&folioCliente, sizeof(int));
    arch.read((char*)&total, sizeof(float));
    arch.read((char*)&pago, sizeof(float));
    arch.read((char*)&numItems, sizeof(int));
    if (!arch) {
        return NULL;
    }
    Venta *v = new Venta(folio, fecha, cajero, folioCliente);
    for (int i = 0; i < numItems; i++) {
        int codigo;
        int cantidad;
        float precio;
        float descuento;
        arch.read((char*)&codigo, sizeof(int));
        string nombre = leerTexto(arch);
        arch.read((char*)&cantidad, sizeof(int));
        arch.read((char*)&precio, sizeof(float));
        arch.read((char*)&descuento, sizeof(float));
        v->getItems().agregar(ItemCarrito(codigo, nombre, cantidad, precio, descuento));
    }
    v->setPago(pago);
    v->calcularTotal();
    return v;
}

// Agrega una venta al final del archivo con campos de contador de caracteres.
bool ArchivoVentasCD::guardarVenta(Venta &v) {
    ofstream arch(RUTA_VENTAS, ios::binary | ios::app);
    if (!arch) {
        return false;
    }
    int folio = v.getFolio();
    int folioCliente = v.getFolioCliente();
    float total = v.getTotal();
    float pago = v.getPago();
    int numItems = v.getItems().contarProductos();
    arch.write((char*)&folio, sizeof(int));
    escribirTexto(arch, v.getFecha());
    escribirTexto(arch, v.getCajero());
    arch.write((char*)&folioCliente, sizeof(int));
    arch.write((char*)&total, sizeof(float));
    arch.write((char*)&pago, sizeof(float));
    arch.write((char*)&numItems, sizeof(int));
    for (NodoItem *aux = v.getItems().getPrimero(); aux != NULL; aux = aux->sig) {
        ItemCarrito &item = aux->getDato();
        int codigo = item.getCodigo();
        int cantidad = item.getCantidad();
        float precio = item.getPrecioUnitario();
        float descuento = item.getDescuentoPct();
        arch.write((char*)&codigo, sizeof(int));
        escribirTexto(arch, item.getNombre());
        arch.write((char*)&cantidad, sizeof(int));
        arch.write((char*)&precio, sizeof(float));
        arch.write((char*)&descuento, sizeof(float));
    }
    arch.close();
    return true;
}

// Lee todas las ventas e inserta en el historial las que tengan esa fecha.
int ArchivoVentasCD::cargarDelDia(string fecha, HistorialVentas &historial) {
    ifstream arch(RUTA_VENTAS, ios::binary);
    if (!arch) {
        return 0;
    }
    int cargadas = 0;
    Venta *v;
    while ((v = leerVenta(arch)) != NULL) {
        if (v->getFecha() == fecha) {
            historial.insertarFinal(v);
            cargadas++;
        } else {
            delete(v);
        }
    }
    arch.close();
    return cargadas;
}

// Recorre el archivo y regresa el mayor folio + 1 (1 si no existe).
int ArchivoVentasCD::siguienteFolio() {
    ifstream arch(RUTA_VENTAS, ios::binary);
    if (!arch) {
        return 1;
    }
    int mayor = 0;
    Venta *v;
    while ((v = leerVenta(arch)) != NULL) {
        if (v->getFolio() > mayor) {
            mayor = v->getFolio();
        }
        delete(v);
    }
    arch.close();
    return mayor + 1;
}
