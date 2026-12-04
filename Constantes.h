#ifndef CONSTANTES_H
#define CONSTANTES_H

// Limites y valores fijos del sistema (ver seccion 4 Restricciones)
const int MAX_PRODUCTOS   = 100;   // catalogo de tamano fijo
const int MAX_UBICACIONES = 5;     // ubicaciones por producto
const int MAX_VERTICES    = 30;    // vertices del mapa del almacen
const int MAX_CATEGORIAS  = 20;    // ids de categoria 1..20
const int MAX_PEDIDO      = 20;    // productos por pedido de surtido
const int INFINITO        = 1000000000;
const int STOCK_MINIMO    = 5;     // umbral de bajo inventario por defecto
const float TASA_IVA      = 0.16f;

#endif
