#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <iostream>
#include <string>
using namespace std;

// Se lanza cuando se acaba la entrada estandar (Ctrl+Z / Ctrl+D)
class FinDeEntrada {};

inline string leerLinea(const string& mensaje) {
    string s;
    cout << mensaje;
    if (!getline(cin, s)) throw FinDeEntrada();
    // quitar \r (archivos de Windows)
    if (!s.empty() && s[s.size() - 1] == '\r') s.erase(s.size() - 1);
    return s;
}

// Texto no vacio y sin el delimitador |
inline string leerTexto(const string& mensaje) {
    while (true) {
        string s = leerLinea(mensaje);
        if (s.empty()) { cout << "  No puede quedar vacio.\n"; continue; }
        if (s.find('|') != string::npos) { cout << "  No use el caracter |\n"; continue; }
        return s;
    }
}

inline bool esEntero(const string& s, int& valor) {
    if (s.empty() || s.size() > 9) return false;
    size_t i = 0;
    if (s[0] == '-') { if (s.size() == 1) return false; i = 1; }
    for (; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    valor = stoi(s);
    return true;
}

inline int leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        string s = leerLinea(mensaje);
        int v;
        if (esEntero(s, v) && v >= minimo && v <= maximo) return v;
        cout << "  Valor invalido. Escriba un entero entre " << minimo << " y " << maximo << ".\n";
    }
}

// Lee un numero real mayor (o igual, si se permite) al minimo
inline float leerReal(const string& mensaje, float minimo, bool permitirIgual) {
    while (true) {
        string s = leerLinea(mensaje);
        bool ok = false;
        float v = 0;
        try {
            size_t pos;
            v = stof(s, &pos);
            ok = (pos == s.size());
        } catch (...) { ok = false; }
        if (ok && (v > minimo || (permitirIgual && v == minimo))) return v;
        cout << "  Valor invalido. Debe ser " << (permitirIgual ? "mayor o igual a " : "mayor a ") << minimo << ".\n";
    }
}

inline bool confirmar(const string& mensaje) {
    while (true) {
        string s = leerLinea(mensaje + " (s/n): ");
        if (s == "s" || s == "S") return true;
        if (s == "n" || s == "N") return false;
    }
}

inline string minusculas(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] - 'A' + 'a';
    return s;
}

// Busqueda sin distinguir mayusculas/minusculas
inline bool contieneTexto(const string& texto, const string& patron) {
    return minusculas(texto).find(minusculas(patron)) != string::npos;
}

inline void pausa() {
    leerLinea("\nPresione Enter para continuar...");
}

inline void titulo(const string& t) {
    cout << "\n==================================================\n";
    cout << "  " << t << "\n";
    cout << "==================================================\n";
}

#endif
