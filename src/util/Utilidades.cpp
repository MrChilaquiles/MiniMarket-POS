#include "Utilidades.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Limpia la consola con cls en Windows o clear en Linux.
void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Detiene el programa hasta que el usuario presione ENTER (termina si se acabo la entrada).
void pausar() {
    cout << "\nPresiona ENTER para continuar...";
    string basura;
    if (!getline(cin, basura)) {
        exit(0);
    }
}

// Pide un entero y lo repite hasta que este dentro de [minimo, maximo].
int leerEntero(string mensaje, int minimo, int maximo) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minimo && valor <= maximo) {
            cin.ignore(10000, '\n');
            return valor;
        }
        if (cin.eof()) {
            exit(0);
        }
        cout << "\t!!! Valor invalido (" << minimo << " - " << maximo << ") !!!\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Pide un flotante y lo repite hasta que sea mayor o igual a minimo.
float leerFlotante(string mensaje, float minimo) {
    float valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minimo) {
            cin.ignore(10000, '\n');
            return valor;
        }
        if (cin.eof()) {
            exit(0);
        }
        cout << "\t!!! Valor invalido (minimo " << minimo << ") !!!\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Lee una linea completa de texto, con espacios, sin dejar basura en el buffer.
string leerTexto(string mensaje) {
    string texto;
    cout << mensaje;
    if (!getline(cin, texto)) {
        exit(0);
    }
    if (texto.length() > 0 && texto[texto.length() - 1] == '\r') {
        texto = texto.substr(0, texto.length() - 1);
    }
    return texto;
}

// Lee un texto que no este vacio ni contenga el delimitador '|'.
string leerTextoValido(string mensaje) {
    while (true) {
        string texto = leerTexto(mensaje);
        if (texto.length() > 0 && texto.find('|') == string::npos) {
            return texto;
        }
        cout << "\t!!! El texto no puede ir vacio ni contener '|' !!!\n";
    }
}

// Regresa la fecha actual con formato dd/mm/aaaa usando <ctime>.
string fechaHoy() {
    time_t ahora = time(0);
    tm *f = localtime(&ahora);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", f);
    return string(buffer);
}

// Parte una linea "a|b|c" en el arreglo campos[] y regresa cuantos campos hay.
int separarCampos(string linea, char delim, string campos[], int maxCampos) {
    int n = 0;
    string actual = "";
    for (int i = 0; i < (int)linea.length(); i++) {
        if (linea[i] == '\r') {
            continue;
        }
        if (linea[i] == delim) {
            if (n < maxCampos) campos[n++] = actual;
            actual = "";
        } else {
            actual += linea[i];
        }
    }
    if (n < maxCampos) campos[n++] = actual;
    return n;
}

// Convierte un texto a minusculas para comparar sin importar mayusculas.
string aMinusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] - 'A' + 'a';
        }
    }
    return texto;
}

// Muestra un titulo y una lista numerada de opciones; regresa la opcion elegida (0 = salir).
int mostrarMenu(string titulo, const string opciones[], int n) {
    limpiarPantalla();
    encabezado(titulo);
    for (int i = 0; i < n; i++) {
        cout << " " << (i + 1) << ") " << opciones[i] << "\n";
    }
    cout << " 0) Regresar / Salir\n";
    return leerEntero("Opcion: ", 0, n);
}

// Imprime un encabezado de seccion.
void encabezado(string titulo) {
    cout << "========================================================\n";
    cout << "   MiniMarket POS - " << titulo << "\n";
    cout << "========================================================\n";
}
