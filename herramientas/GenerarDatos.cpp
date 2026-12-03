#include <iostream>
#include "../src/estructuras/Catalogo.h"
#include "../src/archivos/ArchivoProductosLF.h"
using namespace std;

// Da de alta en el catalogo los productos de ejemplo y los escribe en data/productos.dat.
int main() {
    Catalogo catalogo;
    catalogo.alta(Producto(1001, "Leche entera 1L", 28.50f, 1));
    catalogo.alta(Producto(1002, "Yogurt natural 1L", 42.00f, 1));
    catalogo.alta(Producto(1003, "Queso panela 400g", 78.00f, 1));
    catalogo.alta(Producto(1004, "Mantequilla 90g", 32.00f, 1));
    catalogo.alta(Producto(1101, "Refresco de cola 600ml", 19.00f, 2));
    catalogo.alta(Producto(1102, "Agua natural 1.5L", 16.50f, 2));
    catalogo.alta(Producto(1103, "Jugo de naranja 1L", 34.00f, 2));
    catalogo.alta(Producto(1104, "Cerveza clara 355ml", 24.00f, 2));
    catalogo.alta(Producto(1201, "Arroz 1kg", 32.00f, 3));
    catalogo.alta(Producto(1202, "Frijol negro 1kg", 41.00f, 3));
    catalogo.alta(Producto(1203, "Aceite vegetal 1L", 46.00f, 3));
    catalogo.alta(Producto(1204, "Azucar 1kg", 33.50f, 3));
    catalogo.alta(Producto(1205, "Atun en agua 140g", 22.00f, 3));
    catalogo.alta(Producto(1301, "Detergente 1kg", 52.00f, 4));
    catalogo.alta(Producto(1302, "Cloro 1L", 21.00f, 4));
    catalogo.alta(Producto(1303, "Lavatrastes 750ml", 38.00f, 4));
    catalogo.alta(Producto(1401, "Papas fritas 170g", 45.00f, 5));
    catalogo.alta(Producto(1402, "Galletas maria 170g", 18.00f, 5));
    catalogo.alta(Producto(1403, "Chocolate 100g", 29.00f, 5));
    catalogo.alta(Producto(1501, "Papel higienico 4 rollos", 39.00f, 6));
    catalogo.alta(Producto(1502, "Shampoo 400ml", 64.00f, 6));
    catalogo.alta(Producto(1503, "Pasta dental 100ml", 31.00f, 6));
    catalogo.alta(Producto(1601, "Pan de caja 680g", 49.00f, 7));
    catalogo.alta(Producto(1602, "Tortillas 1kg", 24.00f, 7));
    catalogo.alta(Producto(1701, "Platano 1kg", 22.00f, 8));
    catalogo.alta(Producto(1702, "Jitomate 1kg", 30.00f, 8));
    catalogo.alta(Producto(1801, "Helado de vainilla 1L", 69.00f, 9));
    catalogo.alta(Producto(1802, "Pizza congelada", 85.00f, 9));

    ArchivoProductosLF archivo;
    if (!archivo.guardarTodos(catalogo)) {
        cout << "No se pudo escribir data/productos.dat (ejecuta desde la raiz del proyecto)\n";
        return 1;
    }
    cout << "productos.dat generado con " << catalogo.getCantidad() << " productos ("
         << sizeof(RegistroProducto) << " bytes por registro).\n";
    return 0;
}
