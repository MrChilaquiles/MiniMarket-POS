#include "ArchivosDelimitados.h"
#include "../util/Utilidades.h"
#include <fstream>
#include <cstdlib>
using namespace std;

// Carga codigoProducto|vertice|pasillo|existencia en los productos del catalogo.
bool ArchivosDelimitados::cargarUbicaciones(Catalogo &catalogo) {
    ifstream arch(RUTA_UBICACIONES);
    if (!arch) {
        return false;
    }
    string linea;
    string c[4];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 4) < 4) {
            continue;
        }
        int pos = catalogo.buscarBinaria(atoi(c[0].c_str()));
        if (pos != -1) {
            catalogo.getProducto(pos).agregarUbicacion(
                Ubicacion(atoi(c[1].c_str()), c[2], atoi(c[3].c_str())));
        }
    }
    arch.close();
    return true;
}

// Guarda las ubicaciones de los productos activos.
bool ArchivosDelimitados::guardarUbicaciones(Catalogo &catalogo) {
    ofstream arch(RUTA_UBICACIONES, ios::trunc);
    if (!arch) {
        return false;
    }
    for (int i = 0; i < catalogo.getCantidad(); i++) {
        Producto &p = catalogo.getProducto(i);
        if (!p.estaActivo()) {
            continue;
        }
        for (int u = 0; u < p.getNumUbicaciones(); u++) {
            Ubicacion &ub = p.getUbicacion(u);
            arch << p.getCodigo() << "|" << ub.getVertice() << "|" << ub.getPasillo() << "|"
                 << ub.getExistencia() << "\n";
        }
    }
    arch.close();
    return true;
}

// Carga id|nombre en la lista de categorias.
bool ArchivosDelimitados::cargarCategorias(ListaCategorias &lista) {
    ifstream arch(RUTA_CATEGORIAS);
    if (!arch) {
        return false;
    }
    string linea;
    string c[2];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 2) == 2) {
            lista.insertar(Categoria(atoi(c[0].c_str()), c[1]));
        }
    }
    arch.close();
    lista.irAlPrimero();
    return true;
}

// Guarda las categorias en el orden de la lista.
bool ArchivosDelimitados::guardarCategorias(ListaCategorias &lista) {
    ofstream arch(RUTA_CATEGORIAS, ios::trunc);
    if (!arch) {
        return false;
    }
    for (NodoCategoria *aux = lista.getPrimero(); aux != NULL; aux = aux->sig) {
        arch << aux->getDato().getId() << "|" << aux->getDato().getNombre() << "\n";
    }
    arch.close();
    return true;
}

// Carga lineas V|id|nombre y A|origen|destino|peso en el mapa.
bool ArchivosDelimitados::cargarAlmacen(MapaAlmacen &mapa) {
    ifstream arch(RUTA_ALMACEN);
    if (!arch) {
        return false;
    }
    string linea;
    string c[4];
    while (getline(arch, linea)) {
        int n = separarCampos(linea, '|', c, 4);
        if (n == 3 && c[0] == "V") {
            mapa.agregarVertice(c[2]);
        } else if (n == 4 && c[0] == "A") {
            mapa.agregarArista(atoi(c[1].c_str()), atoi(c[2].c_str()), atoi(c[3].c_str()));
        }
    }
    arch.close();
    return true;
}

// Guarda los vertices y cada arista una sola vez (i < j).
bool ArchivosDelimitados::guardarAlmacen(MapaAlmacen &mapa) {
    ofstream arch(RUTA_ALMACEN, ios::trunc);
    if (!arch) {
        return false;
    }
    for (int i = 0; i < mapa.getNumVertices(); i++) {
        arch << "V|" << i << "|" << mapa.getNombre(i) << "\n";
    }
    for (int i = 0; i < mapa.getNumVertices(); i++) {
        for (int j = i + 1; j < mapa.getNumVertices(); j++) {
            if (mapa.pesoDirecto(i, j) != 0) {
                arch << "A|" << i << "|" << j << "|" << mapa.pesoDirecto(i, j) << "\n";
            }
        }
    }
    arch.close();
    return true;
}

// Carga folio|nombre|telefono|descuento insertando en el arbol en el orden del archivo.
bool ArchivosDelimitados::cargarClientes(ArbolClientes &arbol) {
    ifstream arch(RUTA_CLIENTES);
    if (!arch) {
        return false;
    }
    string linea;
    string c[4];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 4) == 4) {
            arbol.insertar(Cliente(atoi(c[0].c_str()), c[1], c[2], (float)atof(c[3].c_str())));
        }
    }
    arch.close();
    return true;
}

// Guarda los clientes en preorden para conservar la forma del arbol.
bool ArchivosDelimitados::guardarClientes(ArbolClientes &arbol) {
    ofstream arch(RUTA_CLIENTES, ios::trunc);
    if (!arch) {
        return false;
    }
    arbol.guardar(arch);
    arch.close();
    return true;
}

// Carga id|nombre|empresa|telefono en la lista de proveedores.
bool ArchivosDelimitados::cargarProveedores(ListaProveedores &lista) {
    ifstream arch(RUTA_PROVEEDORES);
    if (!arch) {
        return false;
    }
    string linea;
    string c[4];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 4) == 4) {
            lista.alta(Proveedor(atoi(c[0].c_str()), c[1], c[2], c[3]));
        }
    }
    arch.close();
    return true;
}

// Guarda los proveedores en el orden de la lista.
bool ArchivosDelimitados::guardarProveedores(ListaProveedores &lista) {
    ofstream arch(RUTA_PROVEEDORES, ios::trunc);
    if (!arch) {
        return false;
    }
    for (NodoProveedor *aux = lista.getPrimero(); aux != NULL; aux = aux->sig) {
        Proveedor p = aux->getDato();
        arch << p.getId() << "|" << p.getNombre() << "|" << p.getEmpresa() << "|"
             << p.getTelefono() << "\n";
    }
    arch.close();
    return true;
}

// Carga id|nombre en la rotacion de cajeros.
bool ArchivosDelimitados::cargarCajeros(TurnoCajeros &turnos) {
    ifstream arch(RUTA_CAJEROS);
    if (!arch) {
        return false;
    }
    string linea;
    string c[2];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 2) == 2) {
            turnos.insertar(Cajero(atoi(c[0].c_str()), c[1]));
        }
    }
    arch.close();
    return true;
}

// Guarda los cajeros empezando por el que esta en turno.
bool ArchivosDelimitados::guardarCajeros(TurnoCajeros &turnos) {
    ofstream arch(RUTA_CAJEROS, ios::trunc);
    if (!arch) {
        return false;
    }
    Cajero cajeros[MAX_CAJEROS];
    int n = turnos.obtenerTodos(cajeros, MAX_CAJEROS);
    for (int i = 0; i < n; i++) {
        arch << cajeros[i].getId() << "|" << cajeros[i].getNombre() << "\n";
    }
    arch.close();
    return true;
}

// Carga codigoProducto|porcentaje|descripcion en el carrusel.
bool ArchivosDelimitados::cargarPromos(CarruselPromos &carrusel) {
    ifstream arch(RUTA_PROMOS);
    if (!arch) {
        return false;
    }
    string linea;
    string c[3];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 3) == 3) {
            carrusel.insertar(Promocion(atoi(c[0].c_str()), (float)atof(c[1].c_str()), c[2]));
        }
    }
    arch.close();
    return true;
}

// Guarda todas las promociones del carrusel.
bool ArchivosDelimitados::guardarPromos(CarruselPromos &carrusel) {
    ofstream arch(RUTA_PROMOS, ios::trunc);
    if (!arch) {
        return false;
    }
    Promocion promos[MAX_PRODUCTOS];
    int n = carrusel.obtenerTodas(promos, MAX_PRODUCTOS);
    for (int i = 0; i < n; i++) {
        arch << promos[i].getCodigoProducto() << "|" << promos[i].getPorcentaje() << "|"
             << promos[i].getDescripcion() << "\n";
    }
    arch.close();
    return true;
}

// Carga folio|cliente|direccion|surtido|cod,cant;cod,cant en la ruta de entregas.
bool ArchivosDelimitados::cargarEntregas(RutaEntregas &ruta) {
    ifstream arch(RUTA_ENTREGAS);
    if (!arch) {
        return false;
    }
    string linea;
    string c[5];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 5) < 5) {
            continue;
        }
        Entrega e(atoi(c[0].c_str()), c[1], c[2]);
        e.setSurtido(c[3] == "1");
        string pares[MAX_PEDIDO];
        int n = separarCampos(c[4], ';', pares, MAX_PEDIDO);
        for (int i = 0; i < n; i++) {
            string partes[2];
            if (separarCampos(pares[i], ',', partes, 2) == 2) {
                e.agregarProducto(atoi(partes[0].c_str()), atoi(partes[1].c_str()));
            }
        }
        ruta.registrar(e);
    }
    arch.close();
    return true;
}

// Guarda todos los pedidos de la ruta de entregas.
bool ArchivosDelimitados::guardarEntregas(RutaEntregas &ruta) {
    ofstream arch(RUTA_ENTREGAS, ios::trunc);
    if (!arch) {
        return false;
    }
    NodoEntrega *aux = ruta.getPrimero();
    if (aux != NULL) {
        do {
            Entrega &e = aux->getDato();
            arch << e.getFolio() << "|" << e.getCliente() << "|" << e.getDireccion() << "|"
                 << (e.estaSurtido() ? 1 : 0) << "|";
            for (int i = 0; i < e.getNumProductos(); i++) {
                if (i > 0) {
                    arch << ";";
                }
                arch << e.getCodigo(i) << "," << e.getCantidad(i);
            }
            arch << "\n";
            aux = aux->sig;
        } while (aux != ruta.getPrimero());
    }
    arch.close();
    return true;
}

// Carga codigoA|codigoB|peso en el grafo de relacionados.
bool ArchivosDelimitados::cargarRelacionados(GrafoRelacionados &grafo) {
    ifstream arch(RUTA_RELACIONADOS);
    if (!arch) {
        return false;
    }
    string linea;
    string c[3];
    while (getline(arch, linea)) {
        if (separarCampos(linea, '|', c, 3) == 3) {
            grafo.agregarRelacion(atoi(c[0].c_str()), atoi(c[1].c_str()), atoi(c[2].c_str()));
        }
    }
    arch.close();
    return true;
}

// Guarda cada par de productos relacionados una sola vez (A < B).
bool ArchivosDelimitados::guardarRelacionados(GrafoRelacionados &grafo) {
    ofstream arch(RUTA_RELACIONADOS, ios::trunc);
    if (!arch) {
        return false;
    }
    for (NodoVertice *v = grafo.getVertices(); v != NULL; v = v->sig) {
        for (NodoArista *a = v->aristas; a != NULL; a = a->sig) {
            if (v->getCodigo() < a->getDestino()) {
                arch << v->getCodigo() << "|" << a->getDestino() << "|" << a->getPeso() << "\n";
            }
        }
    }
    arch.close();
    return true;
}
