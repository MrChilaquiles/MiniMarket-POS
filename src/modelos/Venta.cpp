#include "Venta.h"
#include "../util/Constantes.h"
#include <iostream>
#include <iomanip>

// Crea una venta vacia.
Venta::Venta() {
    folio = 0;
    fecha = "";
    cajero = "";
    folioCliente = 0;
    total = 0;
    pago = 0;
}

// Crea una venta con folio, fecha, cajero y cliente (0 si no tiene membresia).
Venta::Venta(int folio, string fecha, string cajero, int folioCliente) {
    this->folio = folio;
    this->fecha = fecha;
    this->cajero = cajero;
    this->folioCliente = folioCliente;
    total = 0;
    pago = 0;
}

// Regresa el folio del ticket.
int Venta::getFolio() {
    return folio;
}

// Regresa la fecha de la venta.
string Venta::getFecha() {
    return fecha;
}

// Regresa el nombre del cajero que cobro.
string Venta::getCajero() {
    return cajero;
}

// Regresa el folio del cliente con membresia (0 si no tiene).
int Venta::getFolioCliente() {
    return folioCliente;
}

// Regresa el total a pagar con IVA y descuentos.
float Venta::getTotal() {
    return total;
}

// Regresa con cuanto pago el cliente.
float Venta::getPago() {
    return pago;
}

// Guarda con cuanto pago el cliente.
void Venta::setPago(float pago) {
    this->pago = pago;
}

// Regresa por referencia la lista de productos del ticket.
Carrito& Venta::getItems() {
    return items;
}

// Calcula el total sumando los importes de los productos.
void Venta::calcularTotal() {
    total = items.calcularTotal();
}

// Regresa el total sin IVA (total / 1.16).
float Venta::getSubtotalSinIVA() {
    return total / (1 + IVA);
}

// Regresa el IVA contenido en el total.
float Venta::getIVA() {
    return total - getSubtotalSinIVA();
}

// Regresa el cambio que se le da al cliente.
float Venta::getCambio() {
    return pago - total;
}

// Imprime el ticket completo.
void Venta::imprimirTicket() {
    cout << "\n================ MiniMarket POS ================\n";
    cout << "  Ticket #" << folio << "    Fecha: " << fecha << "\n";
    cout << "  Cajero: " << cajero;
    if (folioCliente != 0) {
        cout << "    Membresia: " << folioCliente;
    }
    cout << "\n------------------------------------------------\n";
    items.mostrar();
    cout << "------------------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "  Ahorro por descuentos:   $" << setw(10) << items.calcularDescuentoTotal() << "\n";
    cout << "  Subtotal (sin IVA):      $" << setw(10) << getSubtotalSinIVA() << "\n";
    cout << "  IVA (16%):               $" << setw(10) << getIVA() << "\n";
    cout << "  TOTAL:                   $" << setw(10) << total << "\n";
    cout << "  Pago:                    $" << setw(10) << pago << "\n";
    cout << "  Cambio:                  $" << setw(10) << getCambio() << "\n";
    cout << "================================================\n";
}
