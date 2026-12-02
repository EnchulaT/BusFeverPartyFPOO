/**
 * @file IVista.h
 * @brief CONTRATO: lo que toda vista del juego debe saber hacer (interfaz).
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * Estandar CRC:
 *   Clase: IVista (abstracta, solo metodos virtuales puros)
 *   Responsabilidades:
 *     - Definir las 4 cosas que el controlador le pide a cualquier vista:
 *       mostrar el estado, leer la jugada, mostrar lo que paso en el turno y
 *       mostrar el resultado final.
 *   Colaboradores:
 *     - CControladorJuego: la usa sin saber si es la consola o SFML.
 *     - CVistaConsola y CVistaSFML: la implementan.
 *
 * REGLAS DEL CONTRATO:
 *   - leerAccion() devuelve el id del vehiculo escogido, o -1 si el jugador
 *     quiere salir (se acabo la entrada o cerro la ventana).
 *   - Ninguna vista cambia el modelo: solo lo lee (por eso recibe referencias const).
 */
#ifndef _IVISTA_H_
#define _IVISTA_H_
#include <vector>
#include "CTipos.h"
#include "CEvento.h"
#include "CTablero.h"
#include "CFilaEstatica.h"
#include "CFilaRotatoria.h"
using namespace std;

class IVista
{
  public:
    virtual ~IVista() = default;

    /**
     * @brief Muestra el tablero, las zonas y las dos filas.
     * @param tablero Tablero de la partida.
     * @param filaEstatica Pasajeros que esperan.
     * @param filaRotatoria Fila rotatoria.
     */
    virtual void mostrarEstado(const CTablero& tablero, const CFilaEstatica& filaEstatica,
                               const CFilaRotatoria& filaRotatoria) = 0;

    /**
     * @brief Espera a que el jugador escoja un vehiculo.
     * @param tablero Tablero de la partida.
     * @return El id escogido, o -1 si el jugador quiere salir.
     */
    virtual int leerAccion(const CTablero& tablero) = 0;

    /**
     * @brief Cuenta (o anima) lo que paso en el turno.
     * @param resultado Lo que devolvio jugarTurno().
     * @param eventos Eventos del turno, en orden.
     */
    virtual void reproducirEventos(ResultadoMovimiento resultado, const vector<CEvento>& eventos) = 0;

    /// @param estado Estado final de la partida (o EN_CURSO si el jugador salio antes).
    virtual void mostrarFinal(EstadoJuego estado) = 0;
};

#endif
