# MiniMarket POS — Proyecto de Estructuras de Datos

## Cómo compilar y ejecutar

```
g++ -std=c++11 *.cpp -o minimarket
./minimarket          (en Windows: minimarket.exe)
```

- En Dev-C++ / Code::Blocks: crear un proyecto de consola, agregar todos los `.cpp` y `.h`, y activar C++11.
- La carpeta `data/` tiene que estar junto al ejecutable (ahí se guardan los archivos).
- La primera vez que se ejecuta no hay archivos, así que el programa carga datos de ejemplo
  (16 productos, 4 clientes, 9 vértices del almacén, etc.) y los guarda.
- Al iniciar se pide la fecha del día (no se usa `<ctime>` porque solo se permiten iostream, fstream, string e iomanip).
  El historial carga solo las ventas de esa fecha.

## Dónde está cada tema

| # | Tema | Archivo / clase | Uso |
|---|------|-----------------|-----|
| 1 | Arreglos | `Inventario.h` (`Producto catalogo[100]`), `Producto.h` (`Ubicacion[5]`), `Sistema::reporteVentasPorCategoria` (matriz) | Catálogo, ubicaciones, reporte |
| 2 | Pila | `Pila.h` | Deshacer en el carrito; también reconstruye el camino de Dijkstra |
| 3 | Cola | `Cola.h` | Fila de clientes; también el BFS |
| 4 | Archivo LF | `Archivos.cpp` (`RegistroProducto`) | `productos.dat`, lectura por posición y actualización de existencia con `seekp` |
| 5 | Archivo con delimitadores | `Archivos.cpp` | `clientes.txt`, `ubicaciones.txt` (y los archivos de apoyo) |
| 6 | Archivo CD | `Archivos.cpp` (`escribirCampoCD/leerCampoCD`) | `ventas.dat` |
| 7 | Búsqueda lineal | `Inventario::buscarPorNombre`, `ListaSCSE::buscarPorNombre` | Productos y cajeros por nombre |
| 8 | Búsqueda binaria | `Inventario::buscarBinaria` | Captura de código en caja |
| 9 | Ordenamiento | `Inventario.cpp` | Inserción (código), selección (nombre), burbuja (precio) |
| 10 | Lista simple lineal sin encabezado | `ListaSLSE` | Carrito |
| 11 | Lista simple circular sin encabezado | `ListaSCSE` | Turnos de cajeros |
| 12 | Lista doble lineal sin encabezado | `ListaDLSE` | Historial del día |
| 13 | Lista doble circular sin encabezado | `ListaDCSE` | Promociones |
| 14 | Lista simple lineal con encabezado | `ListaSLCE` + `EncabezadoSimple` | Proveedores (total, primero, último) |
| 15 | Lista simple circular con encabezado | `ListaSCCE` | Entregas a domicilio |
| 16 | Lista doble lineal con encabezado | `ListaDLCE` | Categorías (inserción ordenada) |
| 17 | Lista doble circular con encabezado | `ListaDCCE` | Ruta de surtido |
| 18 | Matriz de adyacencia | `Grafo` | Mapa del almacén, Dijkstra, BFS |
| 19 | Lista de adyacencia | `GrafoProductos` | Productos relacionados (se actualiza en cada venta) |
| 20 | Árbol | `ArbolClientes` | ABB de clientes por folio (insertar, buscar, inorden, eliminar) |

## Archivos que genera (carpeta data/)

| Archivo | Formato |
|---------|---------|
| productos.dat | Longitud fija (binario, un registro de `sizeof(RegistroProducto)` bytes por producto) |
| ventas.dat | Campos con contador de caracteres: cada campo va precedido por su longitud (int) |
| clientes.txt | `folio\|nombre\|telefono\|descuento` (se guarda en preorden para que el ABB quede igual al cargar) |
| ubicaciones.txt | `codigoProducto\|vertice\|pasillo\|existencia` |
| proveedores.txt, cajeros.txt, promociones.txt, categorias.txt, entregas.txt, mapa.txt, relaciones.txt | Delimitadores, para que todos los módulos persistan |

## Decisiones de diseño

- **Existencia:** `Producto::existencia` es lo que hay en el piso de venta (lo que se vende en caja).
  Las ubicaciones guardan lo que hay en el almacén. Surtir (RF-21) pasa piezas del almacén al piso.
- **Ruta de surtido:** sigue el diagrama 5.5. Los productos se procesan en el orden en que se capturan; para cada uno
  se corre Dijkstra desde la posición actual, se descartan las ubicaciones sin existencia suficiente o sin camino, y se elige
  la de menor distancia (si hay empate, la de menor número de vértice). Al final se suma el regreso a la Entrada (vértice 0).
- **IVA:** se calcula como 16% sobre (subtotal − descuento de membresía).
- **Búsqueda binaria:** necesita el arreglo ordenado por código. Si el catálogo se ordenó por nombre o precio,
  `buscarBinaria` lo vuelve a ordenar por código (con inserción) antes de buscar.
- Solo se usan `class` (no `struct`) y solo `iostream`, `fstream`, `string` e `iomanip`.

## Prueba rápida sugerida para la demostración

1. Caja → formar a dos clientes (uno con membresía 20456).
2. Atender: agregar 2001 (leche) — aparecen sugerencias —, agregar 6001, quitar 6001, deshacer, deshacer, cobrar.
3. Historial del día → navegar adelante y atrás.
4. Reportes → bajo inventario (umbral 5).
5. Almacén → opción 8 con el pedido 2001×30, 3001×50, 1004×10: el agua descarta el Pasillo 4 por existencia insuficiente
   y la azúcar no se puede surtir. Luego opción 9 para recorrer la ruta.
