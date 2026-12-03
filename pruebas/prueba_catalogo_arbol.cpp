#include "Prueba.h"
#include "../src/estructuras/Catalogo.h"
#include "../src/estructuras/ArbolClientes.h"

// Prueba alta ordenada, busquedas y ordenamientos del catalogo.
void probarCatalogo() {
    cout << "Catalogo (arreglo, busquedas y ordenamientos)\n";
    Catalogo c;
    c.alta(Producto(5000, "Zanahoria", 15, 8));
    c.alta(Producto(1000, "Arroz", 32, 3));
    c.alta(Producto(3000, "Manzana", 40, 8));
    verificar(!c.alta(Producto(3000, "Otro", 1, 1)), "no permite codigos repetidos");
    verificar(!c.alta(Producto(999, "X", 1, 1)) && !c.alta(Producto(2000, "X", 0, 1)), "valida codigo y precio");
    verificar(c.buscarBinaria(5000) == 2 && c.buscarBinaria(1000) == 0 && c.buscarBinaria(3000) == 1,
              "binaria encuentra 5000, 1000 y 3000 (alta ordenada)");
    verificar(c.buscarBinaria(4000) == -1, "binaria regresa -1 si no existe");
    int r[MAX_PRODUCTOS];
    verificar(c.buscarLineal("AN", r) == 2, "lineal sin importar mayusculas (mANzana, zANahoria)");
    int idx[MAX_PRODUCTOS];
    c.ordenarPorNombreSeleccion(idx);
    verificar(c.getProducto(idx[0]).getNombre() == "Arroz" && c.getProducto(idx[2]).getNombre() == "Zanahoria",
              "seleccion por nombre");
    c.ordenarPorPrecioBurbuja(idx);
    verificar(c.getProducto(idx[0]).getPrecio() == 15 && c.getProducto(idx[2]).getPrecio() == 40, "burbuja por precio");
    verificar(c.getProducto(0).getCodigo() == 1000, "ordenar por indices no mueve el arreglo");
    Catalogo d;
    d.agregarAlFinal(Producto(4000, "a", 1, 1));
    d.agregarAlFinal(Producto(2000, "b", 1, 1));
    d.agregarAlFinal(Producto(3000, "c", 1, 1));
    d.ordenarPorCodigoInsercion();
    verificar(d.getProducto(0).getCodigo() == 2000 && d.getProducto(2).getCodigo() == 4000, "insercion por codigo");
    verificar(c.baja(3000) && !c.getProducto(1).estaActivo() && c.buscarLineal("manzana", r) == 0,
              "baja logica oculta el producto");
}

// Prueba las ubicaciones y la existencia calculada de un producto.
void probarProducto() {
    cout << "Producto (arreglo de 5 ubicaciones)\n";
    Producto p(1001, "Leche", 28.5f, 1);
    p.agregarUbicacion(Ubicacion(6, "Refri", 3));
    p.agregarUbicacion(Ubicacion(13, "Frio", 10));
    verificar(!p.agregarUbicacion(Ubicacion(6, "Dup", 1)), "no repite vertice");
    verificar(p.getExistenciaTotal() == 13, "existencia = suma de ubicaciones");
    verificar(p.descontarExistencia(5) && p.getUbicacion(0).getExistencia() == 0 &&
              p.getUbicacion(1).getExistencia() == 8, "descontar empieza por la primera ubicacion");
    verificar(!p.descontarExistencia(9), "no descuenta mas de lo que hay");
    for (int v = 1; v <= 5; v++) {
        p.agregarUbicacion(Ubicacion(v, "x", 1));
    }
    verificar(p.getNumUbicaciones() == 5, "maximo 5 ubicaciones");
    verificar(p.eliminarUbicacion(6) && p.getUbicacion(0).getVertice() == 13, "eliminar recorre a la izquierda");
}

// Prueba el arbol binario de busqueda de clientes.
void probarArbol() {
    cout << "Arbol binario de busqueda (clientes)\n";
    ArbolClientes a;
    int folios[] = {50210, 30150, 20100, 40330, 70420, 60500, 80760};
    for (int i = 0; i < 7; i++) {
        a.insertar(Cliente(folios[i], "C", "T", 5));
    }
    verificar(!a.insertar(Cliente(40330, "X", "X", 0)), "no permite folios repetidos");
    verificar(a.getTotal() == 7 && a.getAltura() == 3, "7 nodos en preorden balanceado, altura 3");
    verificar(a.buscar(60500) != NULL && a.buscar(12345) == NULL, "buscar");
    verificar(a.eliminar(20100) && a.buscar(20100) == NULL, "eliminar hoja");
    verificar(a.eliminar(50210) && a.buscar(50210) == NULL && a.buscar(60500) != NULL,
              "eliminar raiz con dos hijos (sucesor)");
    verificar(a.eliminar(30150) && a.getTotal() == 4, "eliminar nodo con un hijo");
    verificar(!a.eliminar(11111), "eliminar inexistente");
}

// Ejecuta las pruebas de catalogo y arbol.
int main() {
    cout << "===== PRUEBAS: catalogo, producto y arbol =====\n";
    probarCatalogo();
    probarProducto();
    probarArbol();
    return resumen("catalogo y arbol");
}
