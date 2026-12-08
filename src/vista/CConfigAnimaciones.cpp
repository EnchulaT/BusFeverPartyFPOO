#include <fstream>
#include <sstream>
#include "CConfigAnimaciones.h"

static CAnimacion crearAnimacion(const string& nombre, float duracion, Curva curva, float valor) {
    CAnimacion animacion;
    animacion.nombre = nombre;
    animacion.duracion = duracion;
    animacion.curva = curva;
    animacion.valor = valor;
    return animacion;
}

static bool textoACurva(const string& texto, Curva& curva) {
    if (texto == "lineal")  { curva = Curva::LINEAL;  return true; }
    if (texto == "entrada") { curva = Curva::ENTRADA; return true; }
    if (texto == "salida")  { curva = Curva::SALIDA;  return true; }
    return false;
}

CConfigAnimaciones::CConfigAnimaciones() {
    poner(crearAnimacion("retroceso", 0.12f, Curva::SALIDA, 0.25f));
    poner(crearAnimacion("salida", 0.35f, Curva::ENTRADA, 0.0f));
    poner(crearAnimacion("choque", 0.30f, Curva::LINEAL, 0.20f));
    poner(crearAnimacion("pop", 0.30f, Curva::LINEAL, 1.35f));
    poner(crearAnimacion("giro", 0.16f, Curva::SALIDA, 0.0f));
    poner(crearAnimacion("abordar", 0.28f, Curva::SALIDA, 0.0f));
    poner(crearAnimacion("llegada", 0.18f, Curva::LINEAL, 1.30f));
}

void CConfigAnimaciones::poner(const CAnimacion& animacion) {
    int cantidadAnimaciones = animaciones.size();
    for (int i = 0; i < cantidadAnimaciones; i++) {
        if (animaciones[i].nombre == animacion.nombre) {
            animaciones[i] = animacion;
            return;
        }
    }
    animaciones.push_back(animacion);
}

bool CConfigAnimaciones::cargar(const string& rutaArchivo) {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    // Se llena una copia: si una linea esta mala no queda nada a medias.
    CConfigAnimaciones copia = *this;
    string textoLinea;
    while (getline(archivo, textoLinea)) {
        istringstream linea(textoLinea);
        string palabra;
        if (!(linea >> palabra) || palabra[0] == '#') {
            continue;
        }

        string nombre;
        float duracion;
        string textoCurva;
        float valor;
        Curva curva;
        string sobra;
        if (palabra != "ANIMACION" || !(linea >> nombre >> duracion >> textoCurva >> valor) ||
            !textoACurva(textoCurva, curva) || duracion <= 0 || (linea >> sobra)) {
            return false;
        }
        copia.poner(crearAnimacion(nombre, duracion, curva, valor));
    }

    *this = copia;
    return true;
}

CAnimacion CConfigAnimaciones::obtener(const string& nombre) const {
    int cantidadAnimaciones = animaciones.size();
    for (int i = 0; i < cantidadAnimaciones; i++) {
        if (animaciones[i].nombre == nombre) {
            return animaciones[i];
        }
    }
    return crearAnimacion(nombre, 0.2f, Curva::LINEAL, 0.0f);
}

int CConfigAnimaciones::cantidad() const {
    return animaciones.size();
}

float CConfigAnimaciones::aplicarCurva(Curva curva, float t) {
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    if (curva == Curva::ENTRADA) {
        return t * t;
    }
    if (curva == Curva::SALIDA) {
        return 1 - (1 - t) * (1 - t);
    }
    return t;
}
