#ifndef ENTREGA_H
#define ENTREGA_H

#include <string>
#include "../util/Constantes.h"
using namespace std;

class Entrega {
private:
    int folio;
    string cliente;
    string direccion;
    int codigos[MAX_PEDIDO];
    int cantidades[MAX_PEDIDO];
    int numProductos;
    bool surtido;
public:
    // Crea una entrega vacia.
    Entrega();
    // Crea un pedido a domicilio sin productos y sin surtir.
    Entrega(int folio, string cliente, string direccion);
    // Regresa el folio del pedido.
    int getFolio();
    // Regresa el nombre del cliente.
    string getCliente();
    // Regresa la direccion de entrega.
    string getDireccion();
    // Agrega un producto al pedido; si ya estaba suma la cantidad (maximo 6 productos).
    bool agregarProducto(int codigo, int cantidad);
    // Regresa cuantos productos distintos tiene el pedido.
    int getNumProductos();
    // Regresa el codigo del producto i.
    int getCodigo(int i);
    // Regresa la cantidad del producto i.
    int getCantidad(int i);
    // Regresa el arreglo de codigos del pedido.
    const int* getCodigos();
    // Regresa el arreglo de cantidades del pedido.
    const int* getCantidades();
    // Indica si el pedido ya se surtio en el almacen.
    bool estaSurtido();
    // Marca el pedido como surtido o pendiente.
    void setSurtido(bool surtido);
    // Muestra el pedido con sus productos.
    void mostrar();
};

#endif
