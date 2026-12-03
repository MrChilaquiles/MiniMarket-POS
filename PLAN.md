# MiniMarket POS — Plan e implementación

Sistema de punto de venta en consola (C++11) que aplica los 20 temas de Estructuras de Datos.
**Estado: implementado completo.** Compila sin advertencias (`-Wall -Wextra`), pasa las 114
comprobaciones de `make test` y corre limpio con AddressSanitizer (sin fugas ni accesos inválidos).

```
make          # compila ./pos
make run      # compila y ejecuta
make datos    # restaura los datos de demostración (data/semilla -> data/ y genera productos.dat)
make test     # compila y corre las pruebas en build/pruebas (no toca data/)
make clean
```

En Windows: `mingw32-make`, `mingw32-make datos`, etc. El programa se ejecuta desde la raíz del proyecto.

---

## 1. Decisiones tomadas

| Tema | Decisión |
|---|---|
| Clases genéricas | **Una clase por uso**, sin `template`, cada lista con su propio `Nodo` (`NodoItem`, `NodoCajero`…), con el estilo de los apuntes de EDD (`primero`, `final`, `sig`, `ant`, `vacia()`, `delete(aux)`). |
| Encabezado | "Sin encabezado" = solo `primero` (o `actual`). "Con encabezado" = `primero`, `final` y `total`. |
| Pila / Cola | Dinámicas, con nodos. |
| Ordenar vs. binaria | `Catalogo::productos[]` **siempre ordenado por código** (el alta inserta en su lugar). Los listados por nombre/precio ordenan un arreglo de **índices**. |
| Existencia | `Producto` no tiene `existencia`: es la **suma de sus ubicaciones**. |
| Librerías | `iostream`, `fstream`, `string`, `iomanip` + `cstring` (LF), `cstdlib` (pantalla, `atoi`) y `ctime` (fecha). |
| IVA | El precio **ya incluye IVA**; el ticket lo desglosa (`total / 1.16`). |
| Promociones | Aplican descuento. Con membresía se aplica `max(promo, membresía)`, **no la suma**. |
| Relacionados | Se alimentan solos al cobrar (+1 por cada par de productos del ticket). |
| Ruta de surtido | **Óptima real**: Dijkstra + backtracking con poda. Máximo **6 productos** por pedido. Sale de la Entrada y regresa a ella. Empate → secuencia de vértices menor. |
| **Vía más corta producto n → m** | Prueba **todas** las combinaciones ubicación(n) × ubicación(m) **con existencia > 0**, corre Dijkstra desde cada ubicación de n y se queda con la menor (empate: menor vértice de n y luego de m). Imprime el camino pasillo a pasillo. Está en *Logística* y en *Sugerir relacionados* (distancia a cada sugerido). |
| Entregas | Todas las entregas viven en `RutaEntregas`; cada una está *pendiente de surtir* o *surtida*. Solo una entrega **surtida** puede marcarse como entregada. |
| Baja de producto | **Borrado lógico** (`activo = 0`); también borra sus ubicaciones, relaciones y promoción. |
| ABB | Se guarda en **preorden** para que al recargar quede igual. Listado en **inorden**. |
| Persistencia | Se guarda al momento: alta → reescribe `productos.dat`; modificar/baja → `actualizarEnPosicion` (acceso directo LF); venta → se agrega a `ventas.dat`; lo demás → archivos `.txt`. Al salir se guarda todo. |
| Entrada de consola | Toda la captura es por **línea completa** (`leerEntero` limpia el resto de la línea), así `pausar()` y "ENTER para conservar" funcionan siempre. |
| Comentarios | **Solo** un comentario encima de cada declaración (`.h`) y definición (`.cpp`) de función. No hay comentarios dentro de las funciones ni sobre atributos. |

---

## 2. Estructura del proyecto

```
MiniMarket-POS/
├── Makefile
├── PLAN.md
├── data/                  Datos que usa el programa (se ejecuta desde la raíz)
│   └── semilla/           Copia original de los .txt para "make datos"
├── herramientas/
│   └── GenerarDatos.cpp   Escribe data/productos.dat (28 productos)
├── pruebas/               Un main por grupo de estructuras (estilo prácticas de EDD)
│   ├── Prueba.h
│   ├── prueba_lineales.cpp        pila, cola y las 8 listas
│   ├── prueba_catalogo_arbol.cpp  arreglos, búsquedas, ordenamientos, ABB
│   ├── prueba_grafos.cpp          Dijkstra, ruta óptima, vía n→m, relacionados
│   └── prueba_archivos.cpp        LF, CD y delimitadores
└── src/
    ├── main.cpp               Menús
    ├── Tienda.h / Tienda.cpp  Fachada: carga, guardado y utilidades internas
    ├── TiendaInventario.cpp   RF-01, 02, 03, 13, 20
    ├── TiendaAlmacen.cpp      RF-15, 16, 21 y vía n→m
    ├── TiendaCaja.cpp         RF-04 a RF-08
    ├── TiendaClientes.cpp     RF-09 a RF-12, 14, 17
    ├── TiendaReportes.cpp     RF-18 y lectura directa LF
    ├── util/                  Constantes y utilidades de consola
    ├── modelos/               Producto, Ubicacion, Categoria, Cliente, ClienteFila, ItemCarrito,
    │                          Accion, Venta, Proveedor, Cajero, Promocion, Entrega, ParadaRuta
    ├── estructuras/           Una clase por tema
    └── archivos/              LF, CD y delimitadores
```

---

## 3. Tema → clase → archivo

| # | Tema | Clase | Uso |
|---|---|---|---|
| 1 | Arreglos | `Catalogo`, `Producto::ubicaciones[5]`, `Tienda::ventasPorCategoria[][]` | Catálogo de 100, ubicaciones, matriz de reporte |
| 2 | Pila | `PilaAcciones` | Deshacer del carrito |
| 3 | Cola | `ColaClientes` | Fila en caja |
| 4 | Archivo LF | `ArchivoProductosLF` + `RegistroProducto` (48 bytes) | `productos.dat`, lectura/actualización por posición |
| 5 | Delimitadores | `ArchivosDelimitados` | 9 archivos `.txt` |
| 6 | Archivo CD | `ArchivoVentasCD` | `ventas.dat` |
| 7 | Búsqueda lineal | `Catalogo::buscarLineal`, `TurnoCajeros::buscarPorNombre` | Producto por nombre, cajero |
| 8 | Búsqueda binaria | `Catalogo::buscarBinaria` | Producto por código |
| 9 | Ordenamiento | `Catalogo::ordenarPor…` | Inserción (código), Selección (nombre), Burbuja (precio) |
| 10 | LSL sin enc. | `Carrito` | Carrito e items de cada venta |
| 11 | LSC sin enc. | `TurnoCajeros` | Turnos de cajeros |
| 12 | LDL sin enc. | `HistorialVentas` | Tickets del día |
| 13 | LDC sin enc. | `CarruselPromos` | Promociones |
| 14 | LSL con enc. | `ListaProveedores` | Proveedores |
| 15 | LSC con enc. | `RutaEntregas` | Entregas a domicilio |
| 16 | LDL con enc. | `ListaCategorias` | Categorías |
| 17 | LDC con enc. | `RutaSurtido` | Paradas de la ruta óptima |
| 18 | Matriz de adyacencia | `MapaAlmacen` | Almacén: Dijkstra, BFS/DFS, ruta óptima, **vía n→m** |
| 19 | Lista de adyacencia | `GrafoRelacionados` | Productos que se compran juntos |
| 20 | Árbol | `ArbolClientes` (+ árbol de caminos mínimos de Dijkstra y árbol de decisiones del backtracking) | Clientes por folio |

---

## 4. Archivos y datos de demostración

| Archivo | Tipo | Formato |
|---|---|---|
| `productos.dat` | **LF** binario | `RegistroProducto { int codigo; char nombre[31]; float precio; int categoria; int activo; }` |
| `ventas.dat` | **CD** binario | `folio, [len]fecha, [len]cajero, folioCliente, total, pago, numItems` y por item `codigo, [len]nombre, cantidad, precio, descuento` |
| `clientes.txt` | Delim. | `folio\|nombre\|telefono\|descuento` (en **preorden**) |
| `ubicaciones.txt` | Delim. | `codigoProducto\|vertice\|pasillo\|existencia` |
| `proveedores.txt` | Delim. | `id\|nombre\|empresa\|telefono` |
| `cajeros.txt` | Delim. | `id\|nombre` (primero el cajero en turno) |
| `promos.txt` | Delim. | `codigoProducto\|porcentaje\|descripcion` |
| `categorias.txt` | Delim. | `id\|nombre` |
| `entregas.txt` | Delim. | `folio\|cliente\|direccion\|surtido\|cod,cant;cod,cant` |
| `almacen.txt` | Delim. | `V\|id\|nombre` y `A\|origen\|destino\|peso` |
| `relacionados.txt` | Delim. | `codigoA\|codigoB\|peso` (cada par una vez, A < B) |

**Orden de carga** (`Tienda::cargarTodo`): categorías → `productos.dat` (más ordenamiento por
inserción) → `ubicaciones.txt` → almacén → clientes → proveedores → cajeros → promos → entregas →
relacionados → ventas del día (`ventas.dat` filtrado por `fechaHoy()`, y con ellas se llena la matriz).

**Datos de demostración** (`make datos`): 9 categorías, 28 productos con 42 ubicaciones, almacén de
**14 vértices y 22 aristas**, 7 clientes (árbol balanceado de altura 3), 5 proveedores, 3 cajeros,
4 promociones, 3 entregas pendientes y 12 relaciones entre productos.

```
 0 Entrada            5 Pasillo 5 Higiene    10 Anden de carga
 1 Pasillo 1 Abarrot. 6 Refrigeradores       11 Bodega A
 2 Pasillo 2 Bebidas  7 Congeladores         12 Bodega B
 3 Pasillo 3 Limpieza 8 Panaderia            13 Cuarto frio
 4 Pasillo 4 Botanas  9 Frutas y verduras
```

Distancias mínimas desde la Entrada: `0, 4, 7, 10, 13, 16, 11, 14, 5, 3, 19, 16, 17, 15`.

---

## 5. Ruta óptima de surtido (RF-21)

**Entrada:** una `Entrega` pendiente con hasta 6 productos `(codigo, cantidad)`.

1. **Candidatos.** Para cada producto `i`, buscarlo en el catálogo (binaria) y guardar en
   `candVertice[i][]` (ordenados por inserción) los vértices de sus ubicaciones con
   `existencia >= cantidad`. Si `numCand[i] == 0` → regresa **-1**.
2. **Distancias.** `dijkstra()` desde la Entrada y desde cada vértice candidato llena
   `distTabla[a][b]`. El arreglo `padre[]` es el **árbol de caminos mínimos** y lo usa
   `mostrarCamino()` para imprimir el camino pasillo por pasillo.
3. **Backtracking** sobre el **árbol de decisiones** (nivel = qué producto sigue y de qué ubicación):

```
backtracking(nivel, posicion, costo):
    si costo >= mejorCosto: return                      // PODA
    si nivel == pedN:
        total = costo + distTabla[posicion][ENTRADA]
        si total < mejorCosto o (empata y la secuencia de vértices es menor):
            guardar la solución
        return
    para cada producto i no usado:
        para cada candidato v de i (ascendente):
            usado[i] = true; ordenActual[nivel] = i; verticeActual[nivel] = v
            backtracking(nivel+1, v, costo + distTabla[posicion][v])
            usado[i] = false
```

4. **Resultado.** Cada parada entra a `RutaSurtido` (lista doble circular con encabezado), más el
   regreso a la Entrada (`codigoProducto = -1`). Se descuenta la existencia de **esa** ubicación y la
   entrega queda surtida. Si alguna ubicación no tiene camino regresa **-2**.

### Casos de prueba (verificados en `pruebas/prueba_grafos.cpp`)

**Almacén original de 7 vértices** (se arma dentro de la prueba): pedido 1001×10 + 1002×10 →
**22**, ruta `0 → 2 → 5 → 0` (empata con `0 → 5 → 2 → 0` y gana por secuencia menor).

**Almacén de demostración (14 vértices):**

| Entrega | Pedido | Costo | Ruta |
|---|---|---|---|
| #1 Maria Lopez | 1001×4, 1201×2, 1301×1 | **29** | 0 → 1 → 3 → 6 → 0 (4 + 6 + 8 + 11) |
| #2 Jose Ramirez | 1101×6, 1401×3, 1501×2, 1801×1 | **34** | 0 → 2 → 4 → 5 → 7 → 0 |
| #3 Laura Gomez | 1002×2, 1203×1, 1702×3, 1602×1, 1503×2 | **36** | 0 → 1 → 5 → 6 → 8 → 9 → 0 |

En la entrega #1 hay 48 rutas completas posibles. `0→1→3→6→0` empata en 29 con `0→6→3→1→0` y gana
por secuencia menor; la siguiente mejor cuesta 30. El backtracking visita 79 nodos con la poda.

---

## 6. Vía más corta entre producto n y m

`MapaAlmacen::rutaEntreProductos(codigoA, codigoB, catalogo, verticeA, verticeB)`:

1. Busca ambos productos (binaria). Si no existen o están dados de baja → **-1**.
2. Para cada ubicación de A con existencia > 0: `dijkstra(va)`. Para cada ubicación de B con
   existencia > 0: compara `dist[vb]`.
3. Se queda con el menor (empate: menor `va`, luego menor `vb`). Sin ubicaciones con existencia → **-1**;
   sin camino → `INFINITO`.
4. `Tienda` imprime el par elegido (con la etiqueta pasillo-rack-nivel) y `mostrarCamino(va, vb)`.

| n → m | Distancia | Par elegido |
|---|---|---|
| 1101 Refresco → 1401 Papas | **4** | Bodega A → Bodega B |
| 1001 Leche → 1801 Helado | **0** | ambos en el Cuarto frío |
| 1201 Arroz → 1702 Jitomate | **4** | Pasillo 1 → Frutas y verduras |
| 1003 Queso → 1302 Cloro | **8** | Refrigeradores → Pasillo 2 → Pasillo 3 |

---

## 7. Flujo de venta (RF-04 a RF-08)

1. `atenderSiguiente()`: desencolar. Si trae folio → `clientes.buscar(folio)` (ABB). Si no hay cliente
   atendido al agregar, se registra como "Público en general".
2. `agregarAlCarrito()`: código → `buscarBinaria`. Valida activo y que
   `getExistenciaTotal() >= cantidad en carrito + nueva`. Descuento = `max(promo, membresía)`.
   `carrito.agregar(...)` y `deshacer.push(Accion(AGREGAR, ...))`.
3. `quitarDelCarrito()`: `carrito.quitar(...)` y `push(Accion(QUITAR, ...))`.
4. `deshacerUltimaAccion()`: `pop` y aplicar lo contrario **sin** volver a hacer `push`.
5. `cobrar()`: `new Venta(siguienteFolio, fechaHoy, cajero, folioCliente)` → `tomarNodosDe(carrito)`
   → pago ≥ total y cambio → descontar existencias → matriz `[categoria][cajero]` →
   `relacionados.registrarVenta` → `guardarVenta` (CD) → `historial.insertarFinal` → vaciar pila → ticket.
6. `cancelarVenta()`: vacía carrito y pila sin tocar existencias.

---

## 8. Errores típicos cuidados

- **Listas circulares:** los destructores cortan el ciclo (`final->sig = NULL`) antes de liberar;
  `mostrar()` usa `do { } while (aux != primero)`.
- **Eliminar en listas dobles:** se actualizan `ant`, `sig` y `primero`/`final`/`cursor`/`actual`.
  Caso especial de un solo nodo en todas las circulares.
- **Archivo LF:** nunca se escribe un objeto con `string`; para eso está `RegistroProducto`. `ios::binary` siempre.
- **Búsqueda binaria:** el alta inserta ordenado; la carga usa `agregarAlFinal` + `ordenarPorCodigoInsercion`.
- **Deshacer:** revertir no hace `push`.
- **Venta:** nunca se copia (tiene un `Carrito` dueño de sus nodos); se maneja como `Venta*`.
- **Solo `class`**, nunca `struct`. Sin `vector`, `list`, `stack`, `queue` ni `deque`.

---

## 9. Cambios aplicados en el documento v3

1. Librerías: se agregan `cstring`, `cstdlib` y `ctime`.
2. Restricciones: pedido a surtir máximo 6 productos; la ruta inicia y termina en la Entrada (vértice 0).
3. RF-21 con Dijkstra + backtracking con poda.
4. RF-14: una entrega solo se marca como entregada después de surtirse.
5. RF-12: promoción o membresía, la mayor; no se suman.
6. RF-17: relaciones automáticas en cada venta.
7. RF-05: precios con IVA incluido; el ticket lo desglosa.
8. RF-03: catálogo siempre ordenado por código; nombre/precio ordenan un índice auxiliar.
9. **RF-22 (nuevo): vía más corta entre dos productos** del almacén.
10. Diagrama de clases sin `existencia` en `Producto` y con `activo`.
11. 5.4 Archivos: los 11 archivos.
12. 5.5 Diagrama de surtido con backtracking.
13. Sección 6: árbol de caminos mínimos y árbol de decisiones en el tema 20.
14. Sección 7: distribución real de carpetas.
