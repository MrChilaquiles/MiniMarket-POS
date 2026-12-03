#ifndef RUTAENTREGAS_H
#define RUTAENTREGAS_H

#include "../modelos/Entrega.h"

class NodoEntrega {
private:
    Entrega dato;
public:
    // Crea un nodo con un pedido a domicilio.
    NodoEntrega(Entrega dato);
    // Regresa por referencia el pedido para poder marcarlo como surtido.
    Entrega& getDato();
    NodoEntrega *sig;
};

class RutaEntregas {
private:
    NodoEntrega *primero;
    NodoEntrega *final;
    NodoEntrega *actual;
    int total;
public:
    // Crea una ruta vacia con encabezado (primero, final y total).
    RutaEntregas();
    // Corta el ciclo y libera todos los nodos.
    ~RutaEntregas();
    // Indica si no hay pedidos.
    bool vacia();
    // Inserta el pedido al final manteniendo final->sig = primero.
    void registrar(Entrega e);
    // Avanza a la siguiente entrega dando la vuelta al llegar al final.
    void siguienteEntrega();
    // Regresa la entrega en curso.
    bool getActual(Entrega &salida);
    // Busca un pedido por folio y regresa su apuntador (NULL si no existe).
    Entrega* buscar(int folio);
    // Elimina la entrega en curso de la ruta (ya se entrego).
    bool marcarEntregada();
    // Regresa cuantos pedidos hay (dato del encabezado).
    int getTotal();
    // Regresa el mayor folio + 1.
    int siguienteFolio();
    // Muestra todos los pedidos marcando la entrega en curso.
    void mostrar();
    // Regresa el primer nodo para recorrer la lista desde afuera.
    NodoEntrega* getPrimero();
};

#endif
