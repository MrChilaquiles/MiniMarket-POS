#ifndef VENTA_H
#define VENTA_H

#include <string>
#include "../estructuras/Carrito.h"
using namespace std;

class Venta {
private:
    int folio;
    string fecha;
    string cajero;
    int folioCliente;
    float total;
    float pago;
    Carrito items;
public:
    // Crea una venta vacia.
    Venta();
    // Crea una venta con folio, fecha, cajero y cliente (0 si no tiene membresia).
    Venta(int folio, string fecha, string cajero, int folioCliente);
    // Regresa el folio del ticket.
    int getFolio();
    // Regresa la fecha de la venta.
    string getFecha();
    // Regresa el nombre del cajero que cobro.
    string getCajero();
    // Regresa el folio del cliente con membresia (0 si no tiene).
    int getFolioCliente();
    // Regresa el total a pagar con IVA y descuentos.
    float getTotal();
    // Regresa con cuanto pago el cliente.
    float getPago();
    // Guarda con cuanto pago el cliente.
    void setPago(float pago);
    // Regresa por referencia la lista de productos del ticket.
    Carrito& getItems();
    // Calcula el total sumando los importes de los productos.
    void calcularTotal();
    // Regresa el total sin IVA (total / 1.16).
    float getSubtotalSinIVA();
    // Regresa el IVA contenido en el total.
    float getIVA();
    // Regresa el cambio que se le da al cliente.
    float getCambio();
    // Imprime el ticket completo.
    void imprimirTicket();
};

#endif
