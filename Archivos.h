#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <string>
#include "Inventario.h"
#include "ArbolClientes.h"
#include "Venta.h"
#include "ListaSimple.h"
#include "ListaDoble.h"
#include "Grafo.h"
#include "Modelos.h"
using namespace std;

// Registro de longitud fija para productos.dat (tema 4).
// Todos los registros miden sizeof(RegistroProducto) bytes, por eso se
// puede ir directo al registro i con seekg/seekp(i * sizeof(...)).
class RegistroProducto {
public:
    int codigo;
    char nombre[31];
    float precio;
    int existencia;
    int categoria;
};

class Archivos {
private:
    static void escribirCampoCD(ostream& f, const string& campo);
    static bool leerCampoCD(istream& f, string& campo);
public:
    static string ruta(const string& archivo);
    static int partir(const string& linea, string campos[], int maxCampos, char delimitador = '|');
    static bool aEntero(const string& s, int& v);
    static bool aReal(const string& s, float& v);

    // ---- Archivo LF: productos.dat ----
    static bool guardarProductos(Inventario& inv);
    static bool cargarProductos(Inventario& inv);
    static int contarRegistrosLF();
    static bool leerRegistroLF(int posicion, Producto& p);
    static bool actualizarExistenciaLF(int codigo, int existencia);

    // ---- Archivos con delimitadores ----
    static bool guardarUbicaciones(Inventario& inv);
    static bool cargarUbicaciones(Inventario& inv, const Grafo& mapa);
    static bool guardarClientes(const ArbolClientes& arbol);
    static bool cargarClientes(ArbolClientes& arbol);

    // ---- Archivo CD: ventas.dat ----
    static bool guardarVenta(const Venta& v);
    static bool cargarVentas(ListaDLSE<Venta>& historial, const string& fecha, int& maxFolio);

    // ---- Archivos de apoyo (tambien con delimitadores) ----
    static bool guardarProveedores(const ListaSLCE<Proveedor>& lista);
    static bool cargarProveedores(ListaSLCE<Proveedor>& lista);
    static bool guardarCajeros(const ListaSCSE<Cajero>& lista);
    static bool cargarCajeros(ListaSCSE<Cajero>& lista);
    static bool guardarPromociones(const ListaDCSE<Promocion>& lista);
    static bool cargarPromociones(ListaDCSE<Promocion>& lista);
    static bool guardarCategorias(const ListaDLCE<Categoria>& lista);
    static bool cargarCategorias(ListaDLCE<Categoria>& lista);
    static bool guardarEntregas(const ListaSCCE<Entrega>& lista);
    static bool cargarEntregas(ListaSCCE<Entrega>& lista, int& maxFolio);
    static bool guardarMapa(const Grafo& g);
    static bool cargarMapa(Grafo& g);
    static bool guardarRelaciones(const GrafoProductos& g);
    static bool cargarRelaciones(GrafoProductos& g);
};

#endif
