#ifndef VENTA_H
#define VENTA_H

#include <string>
#include "Modelos.h"
#include "ListaSimple.h"
using namespace std;

class Venta {
private:
    int folio;
    string fecha;
    string cajero;
    int folioCliente;        // 0 = publico en general
    float porcDescuento;
    float subtotal;
    float descuento;
    float iva;
    float total;
    float pago;
    float cambio;
    ListaSLSE<ItemCarrito> items;   // productos vendidos
public:
    Venta();
    Venta(int folio, const string& fecha, const string& cajero, int folioCliente, float porcDescuento);

    int getClave() const;
    int getFolio() const;
    string getFecha() const;
    string getCajero() const;
    int getFolioCliente() const;
    float getPorcDescuento() const;
    float getSubtotal() const;
    float getDescuento() const;
    float getIva() const;
    float getTotal() const;
    float getPago() const;
    float getCambio() const;
    ListaSLSE<ItemCarrito>& getItems();
    const ListaSLSE<ItemCarrito>& getItems() const;

    void setItems(const ListaSLSE<ItemCarrito>& lista);
    void agregarItem(const ItemCarrito& item);
    void setPago(float p);
    // Se usa al leer de archivo
    void setImportes(float sub, float desc, float iv, float tot, float pag, float cam);

    void calcularTotal();
    void mostrarResumen() const;   // subtotal, descuento, IVA y total
    void mostrarTicket() const;
    void mostrar() const;          // una linea, para listados
};

#endif
