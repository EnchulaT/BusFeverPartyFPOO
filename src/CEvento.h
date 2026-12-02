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
 *   FILA_GIRA        ninguno
 *   BUS_LLENO        idVehiculo, zona, color del vehiculo (se va y libera la zona)
 */
#ifndef _CEVENTO_H_
#define _CEVENTO_H_
#include "CTipos.h"

enum class TipoEvento { BUS_CHOCA, BUS_SALE, BUS_PARQUEA, PASAJERO_ABORDA, FILA_GIRA, BUS_LLENO };

struct CEvento {
    TipoEvento tipo;
    int idVehiculo = -1;
    int zona = -1;
    Color color = Color::ROJO;
};

#endif
