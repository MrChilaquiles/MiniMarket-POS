#ifndef MODELOS_H
#define MODELOS_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Clases pequenas que se guardan dentro de las estructuras propias.
// Todas tienen getClave(), mostrar() y (si se guardan en archivo) aLinea().

// ---------- Producto dentro del carrito / ticket ----------
class ItemCarrito {
private:
    int codigo;
    string nombre;
    float precio;
    int cantidad;
public:
    ItemCarrito() : codigo(0), nombre(""), precio(0), cantidad(0) {}
    ItemCarrito(int c, const string& n, float p, int cant) : codigo(c), nombre(n), precio(p), cantidad(cant) {}
    int getClave() const { return codigo; }
    int getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    float getPrecio() const { return precio; }
    int getCantidad() const { return cantidad; }
    void setCantidad(int c) { cantidad = c; }
    float getImporte() const { return precio * cantidad; }
    void mostrar() const {
        cout << "  " << left << setw(6) << codigo << setw(24) << nombre.substr(0, 23) << right
             << setw(4) << cantidad << " x " << fixed << setprecision(2) << setw(8) << precio
             << " = " << setw(9) << getImporte() << "\n";
    }
};

// ---------- Accion guardada en la pila para deshacer ----------
class AccionCarrito {
public:
    static const int AGREGAR = 1;
    static const int QUITAR = 2;
private:
    int tipo;
    ItemCarrito item;   // lo que se agrego o se quito
public:
    AccionCarrito() : tipo(0), item() {}
    AccionCarrito(int t, const ItemCarrito& i) : tipo(t), item(i) {}
    int getTipo() const { return tipo; }
    const ItemCarrito& getItem() const { return item; }
};

// ---------- Cliente formado en la fila de caja ----------
class ClienteFila {
private:
    string nombre;
    int folioMembresia;   // 0 = sin membresia
public:
    ClienteFila() : nombre(""), folioMembresia(0) {}
    ClienteFila(const string& n, int f) : nombre(n), folioMembresia(f) {}
    string getNombre() const { return nombre; }
    int getFolio() const { return folioMembresia; }
    void mostrar() const {
        cout << nombre;
        if (folioMembresia != 0) cout << "  (membresia " << folioMembresia << ")";
        cout << "\n";
    }
};

// ---------- Proveedor ----------
class Proveedor {
private:
    int id;
    string nombre;
    string telefono;
    string surte;      // que productos surte
public:
    Proveedor() : id(0) {}
    Proveedor(int i, const string& n, const string& t, const string& s) : id(i), nombre(n), telefono(t), surte(s) {}
    int getClave() const { return id; }
    string getNombre() const { return nombre; }
    void setTelefono(const string& t) { telefono = t; }
    void setSurte(const string& s) { surte = s; }
    void mostrar() const {
        cout << "  " << left << setw(5) << id << setw(26) << nombre << setw(13) << telefono << surte << "\n";
    }
    string aLinea() const { return to_string(id) + "|" + nombre + "|" + telefono + "|" + surte; }
};

// ---------- Cajero ----------
class Cajero {
private:
    int id;
    string nombre;
public:
    Cajero() : id(0) {}
    Cajero(int i, const string& n) : id(i), nombre(n) {}
    int getClave() const { return id; }
    string getNombre() const { return nombre; }
    void mostrar() const { cout << "[" << id << "] " << nombre << "\n"; }
    string aLinea() const { return to_string(id) + "|" + nombre; }
};

// ---------- Promocion ----------
class Promocion {
private:
    int id;
    string descripcion;
public:
    Promocion() : id(0) {}
    Promocion(int i, const string& d) : id(i), descripcion(d) {}
    int getClave() const { return id; }
    string getDescripcion() const { return descripcion; }
    void mostrar() const { cout << "[" << id << "] " << descripcion << "\n"; }
    string aLinea() const { return to_string(id) + "|" + descripcion; }
};

// ---------- Categoria ----------
class Categoria {
private:
    int id;
    string nombre;
public:
    Categoria() : id(0) {}
    Categoria(int i, const string& n) : id(i), nombre(n) {}
    int getClave() const { return id; }
    int getId() const { return id; }
    string getNombre() const { return nombre; }
    void mostrar() const { cout << "[" << id << "] " << nombre << "\n"; }
    string aLinea() const { return to_string(id) + "|" + nombre; }
};

// ---------- Pedido de entrega a domicilio ----------
class Entrega {
private:
    int folio;
    string cliente;
    string direccion;
    string telefono;
    float total;
public:
    Entrega() : folio(0), total(0) {}
    Entrega(int f, const string& c, const string& d, const string& t, float tot)
        : folio(f), cliente(c), direccion(d), telefono(t), total(tot) {}
    int getClave() const { return folio; }
    int getFolio() const { return folio; }
    void mostrar() const {
        cout << "Pedido " << folio << " | " << cliente << " | " << direccion << " | Tel. " << telefono
             << " | $" << fixed << setprecision(2) << total << "\n";
    }
    string aLinea() const {
        return to_string(folio) + "|" + cliente + "|" + direccion + "|" + telefono + "|" + to_string(total);
    }
};

// ---------- Parada de la ruta de surtido ----------
class Parada {
private:
    int numero;
    int vertice;
    string nombreVertice;
    string pasillo;
    int codigoProducto;
    string nombreProducto;
    int cantidad;
    int distanciaTramo;    // distancia desde la parada anterior
    string camino;         // vertices recorridos en el tramo
public:
    Parada() : numero(0), vertice(-1), codigoProducto(0), cantidad(0), distanciaTramo(0) {}
    Parada(int num, int v, const string& nv, const string& pas, int cod, const string& np,
           int cant, int dist, const string& cam)
        : numero(num), vertice(v), nombreVertice(nv), pasillo(pas), codigoProducto(cod),
          nombreProducto(np), cantidad(cant), distanciaTramo(dist), camino(cam) {}
    int getClave() const { return numero; }
    int getVertice() const { return vertice; }
    int getCodigoProducto() const { return codigoProducto; }
    int getCantidad() const { return cantidad; }
    void mostrar() const {
        cout << "  Parada " << numero << ": " << nombreVertice << " [" << pasillo << "] -> tomar "
             << cantidad << " x " << nombreProducto << " (" << codigoProducto << ")\n"
             << "            tramo: " << camino << "  (distancia " << distanciaTramo << ")\n";
    }
};

#endif
