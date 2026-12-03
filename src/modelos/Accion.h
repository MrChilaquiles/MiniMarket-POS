#ifndef ACCION_H
#define ACCION_H

class Accion {
public:
    static const int AGREGAR = 1;
    static const int QUITAR  = 2;
private:
    int tipo;
    int codigo;
    int cantidad;
    float precioUnitario;
    float descuentoPct;
public:
    // Crea una accion vacia.
    Accion();
    // Crea una accion del carrito con todos sus datos para poder revertirla.
    Accion(int tipo, int codigo, int cantidad, float precioUnitario, float descuentoPct);
    // Regresa el tipo de accion (AGREGAR o QUITAR).
    int getTipo();
    // Regresa el codigo del producto afectado.
    int getCodigo();
    // Regresa la cantidad de piezas afectadas.
    int getCantidad();
    // Regresa el precio unitario con el que se registro el producto.
    float getPrecioUnitario();
    // Regresa el porcentaje de descuento con el que se registro el producto.
    float getDescuentoPct();
};

#endif
