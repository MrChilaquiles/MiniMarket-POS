#ifndef ITEMCARRITO_H
#define ITEMCARRITO_H

#include <string>
using namespace std;

class ItemCarrito {
private:
    int codigo;
    string nombre;
    int cantidad;
    float precioUnitario;
    float descuentoPct;
public:
    // Crea un renglon vacio.
    ItemCarrito();
    // Crea un renglon del carrito con producto, cantidad, precio y descuento.
    ItemCarrito(int codigo, string nombre, int cantidad, float precioUnitario, float descuentoPct);
    // Regresa el codigo del producto.
    int getCodigo();
    // Regresa el nombre del producto.
    string getNombre();
    // Regresa la cantidad de piezas.
    int getCantidad();
    // Regresa el precio unitario con IVA.
    float getPrecioUnitario();
    // Regresa el porcentaje de descuento aplicado.
    float getDescuentoPct();
    // Cambia la cantidad de piezas.
    void setCantidad(int cantidad);
    // Cambia el porcentaje de descuento.
    void setDescuentoPct(float pct);
    // Regresa cantidad * precio menos el descuento.
    float getImporte();
    // Regresa cuanto dinero se descuenta en este renglon.
    float getAhorro();
    // Muestra el renglon con formato de ticket.
    void mostrar();
};

#endif
