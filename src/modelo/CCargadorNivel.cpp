#include <fstream>
#include <sstream>
#include "CCargadorNivel.h"

static bool textoAColor(const string& texto, Color& color) {
    if (texto == "ROJO")     { color = Color::ROJO;     return true; }
    if (texto == "AZUL")     { color = Color::AZUL;     return true; }
    if (texto == "AMARILLO") { color = Color::AMARILLO; return true; }
    if (texto == "VERDE")    { color = Color::VERDE;    return true; }
    if (texto == "MORADO")   { color = Color::MORADO;   return true; }
    if (texto == "NARANJA")  { color = Color::NARANJA;  return true; }
    if (texto == "ROSA")     { color = Color::ROSA;     return true; }
    if (texto == "CYAN")     { color = Color::CYAN;     return true; }
    return false;
}

static bool textoATipo(const string& texto, TipoVehiculo& tipo) {
    if (texto == "CARRO") { tipo = TipoVehiculo::CARRO; return true; }
    if (texto == "BUS")   { tipo = TipoVehiculo::BUS;   return true; }
    return false;
}

static bool textoAOrientacion(const string& texto, Orientacion& orientacion) {
    if (texto == "H") { orientacion = Orientacion::HORIZONTAL; return true; }
    if (texto == "V") { orientacion = Orientacion::VERTICAL;   return true; }
    return false;
}

static bool sobraTexto(istringstream& linea) {
    string resto;
    return (bool)(linea >> resto);
}

static bool leerTablero(istringstream& linea, CNivel& nivel) {
    int filas;
    int columnas;
    if (!(linea >> filas >> columnas) || filas <= 0 || columnas <= 0 || sobraTexto(linea)) {
        return false;
    }
    nivel.filas = filas;
    nivel.columnas = columnas;
    return true;
}

static bool leerVehiculo(istringstream& linea, CNivel& nivel) {
    string tipo;
    string color;
    string orientacion;
    CVehiculoDatos datos;

    if (!(linea >> tipo >> color >> datos.posicion.fila >> datos.posicion.columna
                >> orientacion >> datos.largo >> datos.capacidad)) {
        return false;
    }
    if (!textoATipo(tipo, datos.tipo) || !textoAColor(color, datos.color) ||
        !textoAOrientacion(orientacion, datos.orientacion)) {
        return false;
    }
    if (datos.posicion.fila < 0 || datos.posicion.columna < 0 ||
        datos.largo <= 0 || datos.capacidad <= 0 || sobraTexto(linea)) {
        return false;
    }

    nivel.vehiculos.push_back(datos);
    return true;
}

static bool leerPasajeros(istringstream& linea, CNivel& nivel) {
    string textoColor;
    int grupos = 0;

    while (linea >> textoColor) {
        Color color;
        int cantidad;
        if (!textoAColor(textoColor, color) || !(linea >> cantidad) || cantidad <= 0) {
            return false;
        }
        for (int i = 0; i < cantidad; i++) {
            nivel.secuenciaPasajeros.push_back(color);
        }
        grupos++;
    }
    return grupos > 0;
}

static bool cabeEnElTablero(const CVehiculoDatos& datos, const CNivel& nivel) {
    if (datos.orientacion == Orientacion::HORIZONTAL) {
        return datos.posicion.fila < nivel.filas &&
               datos.posicion.columna + datos.largo - 1 < nivel.columnas;
    }
    return datos.posicion.columna < nivel.columnas &&
           datos.posicion.fila + datos.largo - 1 < nivel.filas;
}

bool CCargadorNivel::cargar(const string& rutaArchivo, CNivel& nivelResultado) const {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    // Se llena una copia: nivelResultado solo cambia si TODO el archivo es valido.
    CNivel nivel;
    bool tieneTablero = false;
    string textoLinea;

    while (getline(archivo, textoLinea)) {
        istringstream linea(textoLinea);
        string palabra;

        if (!(linea >> palabra) || palabra[0] == '#') {
            continue;
        }

        if (palabra == "TABLERO") {
            if (tieneTablero || !leerTablero(linea, nivel)) {
                return false;
            }
            tieneTablero = true;
        } else if (palabra == "VEHICULO") {
            if (!leerVehiculo(linea, nivel)) {
                return false;
            }
        } else if (palabra == "PASAJEROS") {
            if (!leerPasajeros(linea, nivel)) {
                return false;
            }
        } else {
            return false;
        }
    }

    if (!tieneTablero || nivel.vehiculos.size() == 0 || nivel.secuenciaPasajeros.size() == 0) {
        return false;
    }

    int cantidadVehiculos = nivel.vehiculos.size();
    for (int i = 0; i < cantidadVehiculos; i++) {
        if (!cabeEnElTablero(nivel.vehiculos[i], nivel)) {
            return false;
        }
    }

    nivelResultado = nivel;
    return true;
}
