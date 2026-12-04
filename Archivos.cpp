#include <iostream>
#include <fstream>
#include "Archivos.h"
using namespace std;

static const string CARPETA = "data/";

string Archivos::ruta(const string& archivo) { return CARPETA + archivo; }

// Separa una linea por el delimitador; regresa cuantos campos encontro
int Archivos::partir(const string& linea, string campos[], int maxCampos, char delimitador) {
    int n = 0;
    string actual;
    for (size_t i = 0; i < linea.size(); i++) {
        if (linea[i] == delimitador) {
            if (n < maxCampos) campos[n] = actual;
            n++;
            actual = "";
        } else if (linea[i] != '\r') {
            actual += linea[i];
        }
    }
    if (n < maxCampos) campos[n] = actual;
    return n + 1;
}

bool Archivos::aEntero(const string& s, int& v) {
    try { size_t p; v = stoi(s, &p); return p == s.size(); } catch (...) { return false; }
}

bool Archivos::aReal(const string& s, float& v) {
    try { size_t p; v = stof(s, &p); return p == s.size(); } catch (...) { return false; }
}

// =====================================================================
//  ARCHIVO LF (longitud fija)  -  productos.dat
// =====================================================================
static RegistroProducto aRegistro(const Producto& p) {
    RegistroProducto r;
    r.codigo = p.getCodigo();
    string n = p.getNombre();
    int i = 0;
    for (; i < 30 && i < (int)n.size(); i++) r.nombre[i] = n[i];
    for (; i < 31; i++) r.nombre[i] = '\0';     // relleno para que mida siempre lo mismo
    r.precio = p.getPrecio();
    r.existencia = p.getExistencia();
    r.categoria = p.getCategoria();
    return r;
}

static Producto deRegistro(const RegistroProducto& r) {
    string n;
    for (int i = 0; i < 31 && r.nombre[i] != '\0'; i++) n += r.nombre[i];
    return Producto(r.codigo, n, r.precio, r.existencia, r.categoria);
}

bool Archivos::guardarProductos(Inventario& inv) {
    ofstream f(ruta("productos.dat"), ios::binary | ios::trunc);
    if (!f) return false;
    for (int i = 0; i < inv.getNumProductos(); i++) {
        RegistroProducto r = aRegistro(inv.getProducto(i));
        f.write(reinterpret_cast<const char*>(&r), sizeof(RegistroProducto));
    }
    return true;
}

bool Archivos::cargarProductos(Inventario& inv) {
    ifstream f(ruta("productos.dat"), ios::binary);
    if (!f) return false;
    inv.vaciar();
    RegistroProducto r;
    int leidos = 0;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(RegistroProducto))) {
        Producto p = deRegistro(r);
        if (p.getCodigo() >= 1000 && p.getCodigo() <= 9999 && p.getPrecio() > 0 && p.getExistencia() >= 0)
            if (inv.alta(p)) leidos++;
    }
    inv.ordenarInsercionCodigo();
    return leidos > 0;
}

int Archivos::contarRegistrosLF() {
    ifstream f(ruta("productos.dat"), ios::binary | ios::ate);
    if (!f) return 0;
    return (int)(f.tellg() / (streamoff)sizeof(RegistroProducto));
}

// Acceso directo: se salta al byte  posicion * tamanoRegistro
bool Archivos::leerRegistroLF(int posicion, Producto& p) {
    ifstream f(ruta("productos.dat"), ios::binary);
    if (!f || posicion < 0 || posicion >= contarRegistrosLF()) return false;
    RegistroProducto r;
    f.seekg((streamoff)posicion * sizeof(RegistroProducto), ios::beg);
    if (!f.read(reinterpret_cast<char*>(&r), sizeof(RegistroProducto))) return false;
    p = deRegistro(r);
    return true;
}

// Actualiza solo la existencia de un registro sin reescribir todo el archivo
bool Archivos::actualizarExistenciaLF(int codigo, int existencia) {
    fstream f(ruta("productos.dat"), ios::binary | ios::in | ios::out);
    if (!f) return false;
    RegistroProducto r;
    int pos = 0;
    while (f.read(reinterpret_cast<char*>(&r), sizeof(RegistroProducto))) {
        if (r.codigo == codigo) {
            r.existencia = existencia;
            f.seekp((streamoff)pos * sizeof(RegistroProducto), ios::beg);
            f.write(reinterpret_cast<const char*>(&r), sizeof(RegistroProducto));
            return true;
        }
        pos++;
    }
    return false;
}

// =====================================================================
//  ARCHIVOS CON DELIMITADORES
// =====================================================================
// ubicaciones.txt -> codigoProducto|vertice|pasillo|existencia
bool Archivos::guardarUbicaciones(Inventario& inv) {
    ofstream f(ruta("ubicaciones.txt"));
    if (!f) return false;
    for (int i = 0; i < inv.getNumProductos(); i++) {
        Producto& p = inv.getProducto(i);
        for (int j = 0; j < p.getNumUbicaciones(); j++)
            f << p.getUbicacion(j).aLinea(p.getCodigo()) << "\n";
    }
    return true;
}

bool Archivos::cargarUbicaciones(Inventario& inv, const Grafo& mapa) {
    ifstream f(ruta("ubicaciones.txt"));
    if (!f) return false;
    string linea, c[4];
    while (getline(f, linea)) {
        if (partir(linea, c, 4) != 4) continue;
        int codigo, vertice, existencia;
        if (!aEntero(c[0], codigo) || !aEntero(c[1], vertice) || !aEntero(c[3], existencia)) continue;
        if (!mapa.existeVertice(vertice) || existencia < 0) continue;
        int idx = inv.buscarBinaria(codigo);
        if (idx != -1) inv.getProducto(idx).agregarUbicacion(Ubicacion(vertice, c[2], existencia));
    }
    return true;
}

// clientes.txt -> folio|nombre|telefono|descuento  (guardado en preorden)
bool Archivos::guardarClientes(const ArbolClientes& arbol) {
    ofstream f(ruta("clientes.txt"));
    if (!f) return false;
    arbol.guardarPreorden(f);
    return true;
}

bool Archivos::cargarClientes(ArbolClientes& arbol) {
    ifstream f(ruta("clientes.txt"));
    if (!f) return false;
    string linea, c[4];
    while (getline(f, linea)) {
        if (partir(linea, c, 4) != 4) continue;
        int folio; float desc;
        if (!aEntero(c[0], folio) || !aReal(c[3], desc)) continue;
        arbol.insertar(Cliente(folio, c[1], c[2], desc));
    }
    return true;
}

// =====================================================================
//  ARCHIVO CD (campos con contador de caracteres)  -  ventas.dat
//  Cada campo se escribe como: [longitud (int)][caracteres]
//  Registro: folio, fecha, cajero, folioCliente, %desc, subtotal, descuento,
//            iva, total, pago, cambio, numItems, y por item:
//            codigo, nombre, precio, cantidad
// =====================================================================
void Archivos::escribirCampoCD(ostream& f, const string& campo) {
    int longitud = (int)campo.size();
    f.write(reinterpret_cast<const char*>(&longitud), sizeof(int));
    f.write(campo.c_str(), longitud);
}

bool Archivos::leerCampoCD(istream& f, string& campo) {
    int longitud;
    if (!f.read(reinterpret_cast<char*>(&longitud), sizeof(int))) return false;
    if (longitud < 0 || longitud > 1000) return false;
    campo.assign(longitud, ' ');
    if (longitud > 0 && !f.read(&campo[0], longitud)) return false;
    return true;
}

bool Archivos::guardarVenta(const Venta& v) {
    ofstream f(ruta("ventas.dat"), ios::binary | ios::app);
    if (!f) return false;
    escribirCampoCD(f, to_string(v.getFolio()));
    escribirCampoCD(f, v.getFecha());
    escribirCampoCD(f, v.getCajero());
    escribirCampoCD(f, to_string(v.getFolioCliente()));
    escribirCampoCD(f, to_string(v.getPorcDescuento()));
    escribirCampoCD(f, to_string(v.getSubtotal()));
    escribirCampoCD(f, to_string(v.getDescuento()));
    escribirCampoCD(f, to_string(v.getIva()));
    escribirCampoCD(f, to_string(v.getTotal()));
    escribirCampoCD(f, to_string(v.getPago()));
    escribirCampoCD(f, to_string(v.getCambio()));
    escribirCampoCD(f, to_string(v.getItems().contar()));
    for (NodoSimple<ItemCarrito>* p = v.getItems().getPrimero(); p != nullptr; p = p->getSig()) {
        const ItemCarrito& it = p->getDato();
        escribirCampoCD(f, to_string(it.getCodigo()));
        escribirCampoCD(f, it.getNombre());
        escribirCampoCD(f, to_string(it.getPrecio()));
        escribirCampoCD(f, to_string(it.getCantidad()));
    }
    return true;
}

bool Archivos::cargarVentas(ListaDLSE<Venta>& historial, const string& fecha, int& maxFolio) {
    maxFolio = 0;
    ifstream f(ruta("ventas.dat"), ios::binary);
    if (!f) return false;
    string c[12];
    while (true) {
        bool ok = true;
        for (int i = 0; i < 12 && ok; i++) ok = leerCampoCD(f, c[i]);
        if (!ok) break;
        int folio, folioCliente, numItems;
        float porc, sub, desc, iva, tot, pago, cambio;
        if (!aEntero(c[0], folio) || !aEntero(c[3], folioCliente) || !aReal(c[4], porc) ||
            !aReal(c[5], sub) || !aReal(c[6], desc) || !aReal(c[7], iva) || !aReal(c[8], tot) ||
            !aReal(c[9], pago) || !aReal(c[10], cambio) || !aEntero(c[11], numItems)) break;
        Venta v(folio, c[1], c[2], folioCliente, porc);
        v.setImportes(sub, desc, iva, tot, pago, cambio);
        string it[4];
        for (int k = 0; k < numItems && ok; k++) {
            for (int i = 0; i < 4 && ok; i++) ok = leerCampoCD(f, it[i]);
            int cod, cant; float precio;
            if (ok && aEntero(it[0], cod) && aReal(it[2], precio) && aEntero(it[3], cant))
                v.agregarItem(ItemCarrito(cod, it[1], precio, cant));
        }
        if (!ok) break;
        if (folio > maxFolio) maxFolio = folio;
        if (v.getFecha() == fecha) historial.insertarFinal(v);
    }
    return true;
}

// =====================================================================
//  ARCHIVOS DE APOYO (delimitados por |)
// =====================================================================
bool Archivos::guardarProveedores(const ListaSLCE<Proveedor>& lista) {
    ofstream f(ruta("proveedores.txt"));
    if (!f) return false;
    lista.guardar(f);
    return true;
}

bool Archivos::cargarProveedores(ListaSLCE<Proveedor>& lista) {
    ifstream f(ruta("proveedores.txt"));
    if (!f) return false;
    string linea, c[4];
    while (getline(f, linea)) {
        int id;
        if (partir(linea, c, 4) == 4 && aEntero(c[0], id) && lista.buscar(id) == nullptr)
            lista.insertar(Proveedor(id, c[1], c[2], c[3]));
    }
    return true;
}

bool Archivos::guardarCajeros(const ListaSCSE<Cajero>& lista) {
    ofstream f(ruta("cajeros.txt"));
    if (!f) return false;
    lista.guardar(f);
    return true;
}

bool Archivos::cargarCajeros(ListaSCSE<Cajero>& lista) {
    ifstream f(ruta("cajeros.txt"));
    if (!f) return false;
    string linea, c[2];
    while (getline(f, linea)) {
        int id;
        if (partir(linea, c, 2) == 2 && aEntero(c[0], id) && lista.buscar(id) == nullptr)
            lista.insertar(Cajero(id, c[1]));
    }
    return true;
}

bool Archivos::guardarPromociones(const ListaDCSE<Promocion>& lista) {
    ofstream f(ruta("promociones.txt"));
    if (!f) return false;
    lista.guardar(f);
    return true;
}

bool Archivos::cargarPromociones(ListaDCSE<Promocion>& lista) {
    ifstream f(ruta("promociones.txt"));
    if (!f) return false;
    string linea, c[2];
    while (getline(f, linea)) {
        int id;
        if (partir(linea, c, 2) == 2 && aEntero(c[0], id) && lista.buscar(id) == nullptr)
            lista.insertar(Promocion(id, c[1]));
    }
    return true;
}

bool Archivos::guardarCategorias(const ListaDLCE<Categoria>& lista) {
    ofstream f(ruta("categorias.txt"));
    if (!f) return false;
    lista.guardar(f);
    return true;
}

bool Archivos::cargarCategorias(ListaDLCE<Categoria>& lista) {
    ifstream f(ruta("categorias.txt"));
    if (!f) return false;
    string linea, c[2];
    while (getline(f, linea)) {
        int id;
        if (partir(linea, c, 2) == 2 && aEntero(c[0], id) && id >= 1 && id <= MAX_CATEGORIAS &&
            lista.buscar(id) == nullptr)
            lista.insertarOrdenado(Categoria(id, c[1]));
    }
    return true;
}

bool Archivos::guardarEntregas(const ListaSCCE<Entrega>& lista) {
    ofstream f(ruta("entregas.txt"));
    if (!f) return false;
    lista.guardar(f);
    return true;
}

bool Archivos::cargarEntregas(ListaSCCE<Entrega>& lista, int& maxFolio) {
    maxFolio = 0;
    ifstream f(ruta("entregas.txt"));
    if (!f) return false;
    string linea, c[5];
    while (getline(f, linea)) {
        int folio; float total;
        if (partir(linea, c, 5) == 5 && aEntero(c[0], folio) && aReal(c[4], total)) {
            lista.insertar(Entrega(folio, c[1], c[2], c[3], total));
            if (folio > maxFolio) maxFolio = folio;
        }
    }
    return true;
}

bool Archivos::guardarMapa(const Grafo& g) {
    ofstream f(ruta("mapa.txt"));
    if (!f) return false;
    g.guardar(f);
    return true;
}

bool Archivos::cargarMapa(Grafo& g) {
    ifstream f(ruta("mapa.txt"));
    if (!f) return false;
    g.limpiar();
    string linea, c[4];
    while (getline(f, linea)) {
        int n = partir(linea, c, 4);
        if (n == 3 && c[0] == "V") {
            g.agregarVertice(c[2]);     // se guardan en orden 0,1,2...
        } else if (n == 4 && c[0] == "A") {
            int a, b, peso;
            if (aEntero(c[1], a) && aEntero(c[2], b) && aEntero(c[3], peso)) g.agregarArista(a, b, peso);
        }
    }
    return g.getNumVertices() > 0;
}

bool Archivos::guardarRelaciones(const GrafoProductos& g) {
    ofstream f(ruta("relaciones.txt"));
    if (!f) return false;
    g.guardar(f);
    return true;
}

bool Archivos::cargarRelaciones(GrafoProductos& g) {
    ifstream f(ruta("relaciones.txt"));
    if (!f) return false;
    string linea, c[3];
    while (getline(f, linea)) {
        int a, b, peso;
        if (partir(linea, c, 3) == 3 && aEntero(c[0], a) && aEntero(c[1], b) && aEntero(c[2], peso))
            g.agregarRelacion(a, b, peso);
    }
    return true;
}
