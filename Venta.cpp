#include <iostream>
#include <iomanip>
#include "Venta.h"
#include "Constantes.h"
using namespace std;

Venta::Venta() : folio(0), fecha(""), cajero(""), folioCliente(0), porcDescuento(0),
                 subtotal(0), descuento(0), iva(0), total(0), pago(0), cambio(0) {}

Venta::Venta(int folio, const string& fecha, const string& cajero, int folioCliente, float porcDescuento)
    : folio(folio), fecha(fecha), cajero(cajero), folioCliente(folioCliente), porcDescuento(porcDescuento),
      subtotal(0), descuento(0), iva(0), total(0), pago(0), cambio(0) {}

int Venta::getClave() const { return folio; }
int Venta::getFolio() const { return folio; }
string Venta::getFecha() const { return fecha; }
string Venta::getCajero() const { return cajero; }
int Venta::getFolioCliente() const { return folioCliente; }
float Venta::getPorcDescuento() const { return porcDescuento; }
float Venta::getSubtotal() const { return subtotal; }
float Venta::getDescuento() const { return descuento; }
float Venta::getIva() const { return iva; }
float Venta::getTotal() const { return total; }
float Venta::getPago() const { return pago; }
float Venta::getCambio() const { return cambio; }
ListaSLSE<ItemCarrito>& Venta::getItems() { return items; }
const ListaSLSE<ItemCarrito>& Venta::getItems() const { return items; }

void Venta::setItems(const ListaSLSE<ItemCarrito>& lista) { items = lista; }
void Venta::agregarItem(const ItemCarrito& item) { items.insertarFinal(item); }

void Venta::setPago(float p) {
    pago = p;
    cambio = pago - total;
}

void Venta::setImportes(float sub, float desc, float iv, float tot, float pag, float cam) {
    subtotal = sub; descuento = desc; iva = iv; total = tot; pago = pag; cambio = cam;
}

// subtotal -> descuento por membresia -> IVA sobre la base -> total
void Venta::calcularTotal() {
    subtotal = 0;
    for (NodoSimple<ItemCarrito>* p = items.getPrimero(); p != nullptr; p = p->getSig())
        subtotal += p->getDato().getImporte();
    descuento = subtotal * porcDescuento / 100.0f;
    iva = (subtotal - descuento) * TASA_IVA;
    total = subtotal - descuento + iva;
}

void Venta::mostrarResumen() const {
    cout << fixed << setprecision(2);
    cout << "  " << left << setw(40) << "Subtotal:" << right << "$" << setw(10) << subtotal << "\n";
    if (descuento > 0)
        cout << "  " << left << setw(40) << ("Descuento membresia (" + to_string((int)porcDescuento) + "%):")
             << right << "-$" << setw(9) << descuento << "\n";
    cout << "  " << left << setw(40) << "IVA (16%):" << right << "$" << setw(10) << iva << "\n";
    cout << "  " << left << setw(40) << "TOTAL:" << right << "$" << setw(10) << total << "\n";
}

void Venta::mostrarTicket() const {
    cout << "\n  ----------------------------------------------------\n";
    cout << "               MINIMARKET POS - Abarrotes\n";
    cout << "  ----------------------------------------------------\n";
    cout << "  Ticket: " << folio << "     Fecha: " << fecha << "\n";
    cout << "  Cajero: " << cajero << "\n";
    if (folioCliente != 0) cout << "  Cliente con membresia: " << folioCliente << "\n";
    cout << "  ----------------------------------------------------\n";
    items.mostrar();
    cout << "  ----------------------------------------------------\n";
    mostrarResumen();
    cout << fixed << setprecision(2);
    cout << "  " << left << setw(40) << "Pago:" << right << "$" << setw(10) << pago << "\n";
    cout << "  " << left << setw(40) << "Cambio:" << right << "$" << setw(10) << cambio << "\n";
    cout << "  ----------------------------------------------------\n";
    cout << "               Gracias por su compra\n";
    cout << "  ----------------------------------------------------\n";
}

void Venta::mostrar() const {
    cout << "  Ticket " << left << setw(6) << folio << setw(12) << fecha << setw(14) << cajero
         << right << setw(3) << items.contar() << " prod.   $" << fixed << setprecision(2)
         << setw(9) << total << "\n";
}
