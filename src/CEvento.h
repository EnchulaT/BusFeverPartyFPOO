/**
 * @file CEvento.h
 * @brief CONTRATO: lo que paso en un turno, en orden.
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * CControladorJuego guarda la lista de eventos del ultimo turno y la vista la
 * lee para contarle al jugador que paso (en consola, o animarlo en SFML).
 *
 * Campos que llena cada tipo (zona va de 0 a 3):
 *   BUS_CHOCA        idVehiculo, color del vehiculo (no se movio)
 *   BUS_SALE         idVehiculo, color del vehiculo
 *   BUS_PARQUEA      idVehiculo, zona, color del vehiculo
 *   PASAJERO_ABORDA  idVehiculo, zona, color del pasajero
 *   FILA_RELLENA     color del pasajero que pasa de la fila estatica al embarque
 *                    (el puesto que acaba de quedar libre)
 *   FILA_GIRA        ninguno
 *   BUS_LLENO        idVehiculo, zona, color del vehiculo (se va y libera la zona)
 */
#ifndef _CEVENTO_H_
#define _CEVENTO_H_
#include "CTipos.h"

/// Que paso (ver arriba que campos llena cada uno).
enum class TipoEvento {
    BUS_CHOCA,       ///< el vehiculo no pudo salir
    BUS_SALE,        ///< el vehiculo salio del tablero
    BUS_PARQUEA,     ///< el vehiculo quedo en una zona de parqueo
    PASAJERO_ABORDA, ///< un pasajero subio a un vehiculo parqueado
    FILA_RELLENA,    ///< llego un pasajero de la fila estatica a la rotatoria
    FILA_GIRA,       ///< la fila rotatoria giro una posicion
    BUS_LLENO        ///< el vehiculo se lleno y dejo libre su zona
};

/// Un evento del turno. Los campos que no aplican quedan en -1 (o ROJO el color).
struct CEvento {
    TipoEvento tipo;           ///< que paso
    int idVehiculo = -1;       ///< vehiculo involucrado
    int zona = -1;             ///< zona de parqueo, de 0 a 3
    Color color = Color::ROJO; ///< color del vehiculo o del pasajero
};

#endif
