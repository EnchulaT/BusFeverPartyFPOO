/**
 * @file CPosicion.h
 * @brief Representa una celda (fila, columna) del tablero.
 *
 * @details
 * Estructura de datos simple (sin logica propia mas alla de comparar). Se usa en todo
 * el proyecto para ubicar vehiculos y validar colisiones.
 *
 * Ya esta implementada por completo (igual que CMedicamento en el Taller 5): no es un
 * contrato de ningun modulo, se puede usar libremente.
 *
 * @author Equipo Bus Fever Party! FPOO-C++ Edition
 */
#ifndef _CPOSICION_H_
#define _CPOSICION_H_

/// Una celda del tablero. La fila 0 es la de arriba y la columna 0 la de la izquierda.
struct CPosicion {
    int fila;    ///< fila de la celda (crece hacia abajo)
    int columna; ///< columna de la celda (crece hacia la derecha)

    /// true si las dos posiciones son la misma celda.
    bool operator==(const CPosicion& otra) const {
        return fila == otra.fila && columna == otra.columna;
    }
    /// true si son celdas distintas.
    bool operator!=(const CPosicion& otra) const {
        return !(*this == otra);
    }
};

#endif
