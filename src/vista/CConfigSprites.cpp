#include <fstream>
#include <sstream>
#include "CConfigSprites.h"

static bool textoATipo(const string& texto, TipoVehiculo& tipo) {
    if (texto == "CARRO") { tipo = TipoVehiculo::CARRO; return true; }
    if (texto == "BUS")   { tipo = TipoVehiculo::BUS;   return true; }
    return false;
}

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

bool CConfigSprites::cargar(const string& rutaArchivo) {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    // Se llena una copia: si una linea esta mala no queda nada a medias.
    vector<CSpriteDatos> leidos = sprites;
    string textoLinea;
    while (getline(archivo, textoLinea)) {
        istringstream linea(textoLinea);
        string palabra;
        if (!(linea >> palabra) || palabra[0] == '#') {
            continue;
        }

        string textoTipo;
        string textoColor;
        string sobra;
        CSpriteDatos datos;
        if (palabra != "SPRITE" || !(linea >> textoTipo >> textoColor >> datos.archivo) ||
            !textoATipo(textoTipo, datos.tipo) || !textoAColor(textoColor, datos.color) || (linea >> sobra)) {
            return false;
        }

        bool reemplazado = false;
        int cantidadLeidos = leidos.size();
        for (int i = 0; i < cantidadLeidos; i++) {
            if (leidos[i].tipo == datos.tipo && leidos[i].color == datos.color) {
                leidos[i] = datos;
                reemplazado = true;
            }
        }
        if (!reemplazado) {
            leidos.push_back(datos);
        }
    }

    sprites = leidos;
    return true;
}

string CConfigSprites::archivoDe(TipoVehiculo tipo, Color color) const {
    int cantidadSprites = sprites.size();
    for (int i = 0; i < cantidadSprites; i++) {
        if (sprites[i].tipo == tipo && sprites[i].color == color) {
            return sprites[i].archivo;
        }
    }
    return "";
}

int CConfigSprites::cantidad() const {
    return sprites.size();
}
