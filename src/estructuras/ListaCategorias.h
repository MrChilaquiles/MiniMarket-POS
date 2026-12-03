#ifndef LISTACATEGORIAS_H
#define LISTACATEGORIAS_H

#include "../modelos/Categoria.h"

class NodoCategoria {
private:
    Categoria dato;
public:
    // Crea un nodo con una categoria.
    NodoCategoria(Categoria dato);
    // Regresa la categoria guardada en el nodo.
    Categoria getDato();
    NodoCategoria *sig;
    NodoCategoria *ant;
};

class ListaCategorias {
private:
    NodoCategoria *primero;
    NodoCategoria *final;
    NodoCategoria *cursor;
    int total;
public:
    // Crea una lista vacia con encabezado (primero, final y total).
    ListaCategorias();
    // Libera todos los nodos.
    ~ListaCategorias();
    // Indica si no hay categorias.
    bool vacia();
    // Inserta al final; rechaza id repetido.
    bool insertar(Categoria c);
    // Elimina por id y mueve el cursor si apuntaba al nodo eliminado.
    bool eliminar(int id);
    // Busca una categoria por id y la regresa en salida.
    bool buscar(int id, Categoria &salida);
    // Regresa el nombre de una categoria o "Sin categoria".
    string nombreDe(int id);
    // Mueve el cursor a la siguiente categoria; false si ya esta en la ultima.
    bool siguiente();
    // Mueve el cursor a la categoria anterior; false si ya esta en la primera.
    bool anterior();
    // Regresa la categoria donde esta el cursor.
    bool getActual(Categoria &salida);
    // Coloca el cursor en la primera categoria.
    void irAlPrimero();
    // Regresa cuantas categorias hay (dato del encabezado).
    int getTotal();
    // Regresa el mayor id + 1.
    int siguienteId();
    // Muestra todas las categorias.
    void mostrar();
    // Regresa el primer nodo para recorrer la lista desde afuera.
    NodoCategoria* getPrimero();
};

#endif
