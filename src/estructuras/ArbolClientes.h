#ifndef ARBOLCLIENTES_H
#define ARBOLCLIENTES_H

#include <fstream>
#include "../modelos/Cliente.h"
using namespace std;

class NodoArbol {
private:
    Cliente dato;
public:
    // Crea un nodo hoja con un cliente.
    NodoArbol(Cliente dato);
    // Regresa por referencia el cliente para poder modificarlo.
    Cliente& getDato();
    NodoArbol *izq;
    NodoArbol *der;
};

class ArbolClientes {
private:
    NodoArbol *raiz;
    int total;
    // Inserta recursivamente comparando folios; false si el folio ya existe.
    bool insertar(NodoArbol *&nodo, Cliente c);
    // Busca recursivamente el nodo con ese folio.
    NodoArbol* buscar(NodoArbol *nodo, int folio);
    // Elimina recursivamente: hoja, un hijo o dos hijos (sucesor inorden).
    bool eliminar(NodoArbol *&nodo, int folio);
    // Regresa el nodo con el folio menor de un subarbol.
    NodoArbol* minimo(NodoArbol *nodo);
    // Recorre izquierda-raiz-derecha mostrando los clientes ordenados.
    void inorden(NodoArbol *nodo);
    // Recorre raiz-izquierda-derecha escribiendo cada cliente en el archivo.
    void preordenGuardar(NodoArbol *nodo, ofstream &archivo);
    // Libera el arbol en postorden.
    void liberar(NodoArbol *nodo);
    // Regresa la altura de un subarbol.
    int altura(NodoArbol *nodo);
    // Dibuja el arbol de lado con sangria segun el nivel.
    void dibujar(NodoArbol *nodo, int nivel);
public:
    // Crea un arbol vacio.
    ArbolClientes();
    // Libera todos los nodos.
    ~ArbolClientes();
    // Indica si no hay clientes.
    bool vacio();
    // Inserta un cliente; false si el folio ya existe.
    bool insertar(Cliente c);
    // Busca un cliente por folio y regresa su apuntador (NULL si no existe).
    Cliente* buscar(int folio);
    // Elimina un cliente por folio.
    bool eliminar(int folio);
    // Muestra los clientes ordenados por folio (inorden).
    void listarOrdenado();
    // Escribe los clientes en preorden con formato folio|nombre|telefono|descuento.
    void guardar(ofstream &archivo);
    // Regresa cuantos clientes hay.
    int getTotal();
    // Regresa la altura del arbol.
    int getAltura();
    // Dibuja la forma del arbol en consola.
    void dibujar();
};

#endif
