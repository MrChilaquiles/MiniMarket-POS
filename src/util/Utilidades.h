#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <string>
using namespace std;

// Limpia la consola con cls en Windows o clear en Linux.
void limpiarPantalla();
// Detiene el programa hasta que el usuario presione ENTER (termina si se acabo la entrada).
void pausar();
// Pide un entero y lo repite hasta que este dentro de [minimo, maximo].
int leerEntero(string mensaje, int minimo, int maximo);
// Pide un flotante y lo repite hasta que sea mayor o igual a minimo.
float leerFlotante(string mensaje, float minimo);
// Lee una linea completa de texto, con espacios, sin dejar basura en el buffer.
string leerTexto(string mensaje);
// Lee un texto que no este vacio ni contenga el delimitador '|'.
string leerTextoValido(string mensaje);
// Regresa la fecha actual con formato dd/mm/aaaa usando <ctime>.
string fechaHoy();
// Parte una linea "a|b|c" en el arreglo campos[] y regresa cuantos campos hay.
int separarCampos(string linea, char delim, string campos[], int maxCampos);
// Convierte un texto a minusculas para comparar sin importar mayusculas.
string aMinusculas(string texto);
// Muestra un titulo y una lista numerada de opciones; regresa la opcion elegida (0 = salir).
int mostrarMenu(string titulo, const string opciones[], int n);
// Imprime un encabezado de seccion.
void encabezado(string titulo);

#endif
