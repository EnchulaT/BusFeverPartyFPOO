/**
 * @file CNivel.h
 * @brief Estructura de datos (DTO) con la configuracion de un nivel ya leida.
 *
 * @details
 * Es el "puente" entre CCargadorNivel (que lee el archivo .txt) y el resto del
 * modelo (CTablero, CFilaEstatica), que construyen sus objetos reales a partir de
 * estos datos simples. No tiene logica de negocio, es solo un contenedor.
 *
 * Ya esta implementada por completo (como CPosicion y CPasajero): no es un contrato
 * de ningun modulo en particular, pero CCargadorNivel SI debe llenarla correctamente
 * (eso si es parte de su contrato).
 *
 * @author Equipo Bus Fever Party! FPOO-C++ Edition
 */
#ifndef _CNIVEL_H_
#define _CNIVEL_H_
#include <vector>
#include "CTipos.h"
#include "CPosicion.h"
using namespace std;

/// Datos de un vehiculo tal como aparecen en una linea VEHICULO del archivo de nivel.
struct CVehiculoDatos {
    TipoVehiculo tipo;   ///< CARRO o BUS
    Color color;         ///< color del vehiculo
    CPosicion posicion;  ///< celda de menor fila y columna
    Direccion direccion; ///< borde por donde sale
    int largo;           ///< cuantas celdas ocupa
    int capacidad;       ///< cuantos pasajeros caben
};

/// Todo lo que trae un archivo de nivel. Los ceros significan "todavia no se leyo".
struct CNivel {
    int filas = 0;                     ///< filas del tablero
    int columnas = 0;                  ///< columnas del tablero
    int capacidadFilaRotatoria = 0;    ///< puestos de la fila rotatoria
    vector<CVehiculoDatos> vehiculos;  ///< en el orden del archivo (el primero sera el id 1)
    vector<Color> secuenciaPasajeros;  ///< en el orden exacto en que deben salir
};

#endif
