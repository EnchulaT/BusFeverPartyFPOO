/**
 * @file CTipos.h
 * @brief Tipos y enumeraciones compartidas por todo el proyecto Bus Fever Party!
 *
 * @details
 * Este archivo centraliza los "vocabularios" comunes (colores, direccion, tipos de
 * vehiculo, estado de la partida) para que todos los modulos (modelo, vista, controlador)
 * hablen el mismo idioma. No contiene logica de negocio.
 *
 * No es un contrato de un modulo en particular: es de uso libre para todo el equipo.
 * Si se necesita un color o estado nuevo, se agrega aqui y se avisa al resto del equipo
 * (afecta a CCargadorNivel, que parsea estos nombres desde el archivo de nivel, y a
 * CVistaConsola, que los imprime).
 *
 * @author Equipo Bus Fever Party! FPOO-C++ Edition
 */
#ifndef _CTIPOS_H_
#define _CTIPOS_H_

/// Colores posibles de vehiculos y pasajeros. Ampliar esta lista si el nivel lo requiere.
enum class Color {
    ROJO,
    AZUL,
    AMARILLO,
    VERDE,
    MORADO,
    NARANJA,
    ROSA,
    CYAN
};

/// Hacia donde mira un vehiculo (fija desde su creacion). Solo avanza en esa
/// direccion y sale del tablero por ese borde.
enum class Direccion {
    NORTE, ///< sale por arriba (vertical)
    SUR,   ///< sale por abajo (vertical)
    ESTE,  ///< sale por la derecha (horizontal)
    OESTE  ///< sale por la izquierda (horizontal)
};

/// Donde esta un vehiculo en este momento.
enum class EstadoVehiculo {
    EN_TABLERO, ///< sigue en la grilla y ocupa celdas
    PARQUEADO,  ///< salio del tablero y esta en una zona de parqueo
    RETIRADO    ///< se lleno y se fue, dejando libre su zona
};

/// Tipo de vehiculo (determina tamanio/capacidad tipicos, ver CCarro y CBus).
enum class TipoVehiculo {
    CARRO,
    BUS
};

/// Estado general de la partida, calculado por CControladorJuego.
enum class EstadoJuego {
    EN_CURSO,
    GANADO,
    PERDIDO
};

/// Resultado de intentar mover un vehiculo (CTablero::moverVehiculo / CControladorJuego::jugarTurno).
enum class ResultadoMovimiento {
    OK,                    ///< el vehiculo salio del tablero y quedo en una zona de parqueo
    ID_INVALIDO,           ///< no hay un vehiculo con ese id en el tablero
    BLOQUEADO,             ///< no se movio: hay otro vehiculo en el camino hasta el borde
    SIN_ZONA_PARQUEO_LIBRE ///< no se movio: el camino esta libre pero no hay zona de parqueo libre
};

#endif
