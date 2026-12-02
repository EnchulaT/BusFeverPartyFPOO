/**
 * @file CCargadorNivel.cpp
 * @brief Implementacion de la lectura de niveles desde un archivo .txt.
 *
 * @details
 * Lee el archivo linea por linea (ifstream + getline) y separa cada linea en
 * palabras con istringstream. La primera palabra dice que tipo de linea es:
 *
 *     # comentario (se ignora, igual que las lineas vacias)
 *     TABLERO <filas> <columnas>
 *     VEHICULO <CARRO|BUS> <COLOR> <fila> <columna> <H|V> <largo> <capacidad>
 *     PASAJEROS <COLOR> <cantidad> <COLOR> <cantidad> ...
 *
 * Decisiones del equipo (el contrato esta en CCargadorNivel.h):
 * - Todo se llena primero en un CNivel de trabajo. Solo si el archivo completo
 *   esta bien se copia a 'nivelResultado'; si algo falla, este no se toca.
 * - El archivo esta mal formado (cargar() devuelve false) si:
 *   - una linea empieza con una palabra que no es TABLERO, VEHICULO ni PASAJEROS;
 *   - a una linea le faltan o le sobran datos, o trae texto donde va un numero;
 *   - un color, tipo de vehiculo u orientacion no existe;
 *   - filas, columnas, largo, capacidad o cantidad de pasajeros son 0 o menos;
 *   - una fila o columna de un vehiculo es negativa, o el vehiculo no cabe en
 *     el tablero;
 *   - no hay linea TABLERO, o hay mas de una;
 *   - no hay ningun vehiculo o ningun pasajero.
 * - Puede haber varias lineas PASAJEROS: los pasajeros se agregan en el orden
 *   en que aparecen.
 * - Que dos vehiculos se pisen NO lo revisa el cargador: eso es trabajo de
 *   CTablero::agregarVehiculo(), que es quien conoce las colisiones.
 *
 * @author Equipo Bus Fever Party! FPOO-C++ Edition
 */
#include <fstream>
#include <sstream>
#include "CCargadorNivel.h"

// -----------------------------------------------------------------------------
// Funciones auxiliares. Son "static": solo existen dentro de este archivo y no
// forman parte del contrato publico de CCargadorNivel.
// -----------------------------------------------------------------------------

/**
 * @brief Convierte el nombre de un color (por ejemplo "ROJO") a Color.
 * @param texto Nombre del color, en mayusculas.
 * @param color Donde se guarda el color si el nombre es valido.
 * @return true si el nombre corresponde a un color de CTipos.h.
 */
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

/**
 * @brief Convierte "CARRO" o "BUS" a TipoVehiculo.
 * @param texto Tipo escrito en el archivo.
 * @param tipo Donde se guarda el tipo si es valido.
 * @return true si el texto es "CARRO" o "BUS".
 */
static bool textoATipo(const string& texto, TipoVehiculo& tipo) {
    if (texto == "CARRO") { tipo = TipoVehiculo::CARRO; return true; }
    if (texto == "BUS")   { tipo = TipoVehiculo::BUS;   return true; }
    return false;
}

/**
 * @brief Convierte "H" o "V" a Orientacion.
 * @param texto Orientacion escrita en el archivo.
 * @param orientacion Donde se guarda la orientacion si es valida.
 * @return true si el texto es "H" o "V".
 */
static bool textoAOrientacion(const string& texto, Orientacion& orientacion) {
    if (texto == "H") { orientacion = Orientacion::HORIZONTAL; return true; }
    if (texto == "V") { orientacion = Orientacion::VERTICAL;   return true; }
    return false;
}

/**
 * @brief Dice si todavia quedan palabras sin leer en la linea.
 * @param linea Linea que se esta leyendo.
 * @return true si sobra texto (la linea trae datos de mas).
 */
static bool sobraTexto(istringstream& linea) {
    string resto;
    if (linea >> resto) {
        return true;
    }
    return false;
}

/**
 * @brief Lee el resto de una linea TABLERO: "<filas> <columnas>".
 * @param linea Linea, ya sin la palabra TABLERO.
 * @param nivel Nivel donde se guardan las dimensiones.
 * @return true si las dos dimensiones son numeros mayores que 0 y no sobra nada.
 */
static bool leerTablero(istringstream& linea, CNivel& nivel) {
    int filas;
    int columnas;
    if (!(linea >> filas >> columnas)) {
        return false;
    }
    if (filas <= 0 || columnas <= 0 || sobraTexto(linea)) {
        return false;
    }
    nivel.filas = filas;
    nivel.columnas = columnas;
    return true;
}

/**
 * @brief Lee el resto de una linea VEHICULO y lo agrega al nivel.
 * @details Formato: "<CARRO|BUS> <COLOR> <fila> <columna> <H|V> <largo> <capacidad>".
 * @param linea Linea, ya sin la palabra VEHICULO.
 * @param nivel Nivel donde se agrega el vehiculo.
 * @return true si todos los datos son validos.
 */
static bool leerVehiculo(istringstream& linea, CNivel& nivel) {
    string textoTipo;
    string textoColor;
    string textoOrientacion;
    CVehiculoDatos datos;

    if (!(linea >> textoTipo >> textoColor >> datos.posicion.fila >> datos.posicion.columna
                >> textoOrientacion >> datos.largo >> datos.capacidad)) {
        return false; // faltan datos o hay texto donde va un numero
    }
    if (!textoATipo(textoTipo, datos.tipo)) {
        return false;
    }
    if (!textoAColor(textoColor, datos.color)) {
        return false;
    }
    if (!textoAOrientacion(textoOrientacion, datos.orientacion)) {
        return false;
    }
    if (datos.posicion.fila < 0 || datos.posicion.columna < 0) {
        return false;
    }
    if (datos.largo <= 0 || datos.capacidad <= 0) {
        return false;
    }
    if (sobraTexto(linea)) {
        return false;
    }

    nivel.vehiculos.push_back(datos);
    return true;
}

/**
 * @brief Lee el resto de una linea PASAJEROS y agrega los pasajeros al nivel.
 * @details Formato: pares "<COLOR> <cantidad>". Por cada par agrega 'cantidad'
 *          veces ese color al final de la secuencia.
 * @param linea Linea, ya sin la palabra PASAJEROS.
 * @param nivel Nivel donde se agregan los pasajeros.
 * @return true si hay al menos un par y todos son validos.
 */
static bool leerPasajeros(istringstream& linea, CNivel& nivel) {
    string textoColor;
    int grupos = 0;

    while (linea >> textoColor) {
        Color color;
        int cantidad;
        if (!textoAColor(textoColor, color)) {
            return false;
        }
        if (!(linea >> cantidad)) {
            return false; // color sin cantidad, o cantidad que no es numero
        }
        if (cantidad <= 0) {
            return false;
        }
        for (int i = 0; i < cantidad; i++) {
            nivel.secuenciaPasajeros.push_back(color);
        }
        grupos++;
    }
    return grupos > 0;
}

/**
 * @brief Dice si un vehiculo cabe completo dentro del tablero del nivel.
 * @details Usa la misma convencion que CVehiculo::celdasOcupadas(): desde
 *          'posicion' crece hacia la derecha (H) o hacia abajo (V).
 * @param datos Vehiculo leido del archivo.
 * @param nivel Nivel con las dimensiones del tablero.
 * @return true si su ultima celda queda dentro del tablero.
 */
static bool cabeEnElTablero(const CVehiculoDatos& datos, const CNivel& nivel) {
    if (datos.orientacion == Orientacion::HORIZONTAL) {
        return datos.posicion.fila < nivel.filas &&
               datos.posicion.columna + datos.largo - 1 < nivel.columnas;
    }
    return datos.posicion.columna < nivel.columnas &&
           datos.posicion.fila + datos.largo - 1 < nivel.filas;
}

// -----------------------------------------------------------------------------
// Metodo de CCargadorNivel
// -----------------------------------------------------------------------------

/**
 * @details Lee el archivo completo en un CNivel de trabajo y, solo si todo
 *          esta bien, lo copia a 'nivelResultado' (ver la lista de errores al
 *          inicio de este archivo).
 * @param rutaArchivo Ruta del .txt del nivel, por ejemplo "niveles/nivel1.txt".
 * @param nivelResultado Donde queda el nivel leido. No cambia si hay error.
 * @return true si el archivo existe y esta bien formado.
 */
bool CCargadorNivel::cargar(const string& rutaArchivo, CNivel& nivelResultado) const {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return false;
    }

    CNivel nivel;
    bool tieneTablero = false;
    string textoLinea;

    while (getline(archivo, textoLinea)) {
        istringstream linea(textoLinea);
        string palabra;

        if (!(linea >> palabra)) {
            continue; // linea vacia
        }
        if (palabra[0] == '#') {
            continue; // comentario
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
            return false; // palabra que no es del formato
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
