/**
 * @file CControladorJuego.h
 * @brief CONTRATO del modulo Controlador (logica de negocio del juego).
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * Estandar CRC:
 *   Clase: CControladorJuego
 *   Responsabilidades:
 *     - Procesar la jugada del usuario: mover un vehiculo (delega en CTablero).
 *     - Ejecutar el ciclo automatico de embarque de pasajeros descrito en el
 *       enunciado, cada vez que un vehiculo queda parqueado.
 *     - Calcular y exponer el estado de la partida (en curso / ganado / perdido).
 *     - Coordinar la partida completa: pide la jugada a la vista, la procesa y le
 *       pasa a la vista lo que paso (jugar).
 *     - Es la UNICA clase con logica de negocio "de alto nivel": no imprime nada
 *       ni lee cin directamente; todo eso lo hace la vista a traves de IVista.
 *   Colaboradores:
 *     - CTablero: mueve vehiculos, consulta zonas de parqueo.
 *     - CFilaEstatica / CFilaRotatoria: dirige el flujo de pasajeros.
 *     - CVehiculo: sube pasajeros, consulta color/capacidad.
 *     - IVista: cualquier vista (consola o SFML); el controlador no sabe cual es.
 *
 * REGLAS DEL CONTRATO (resumen del ciclo de embarque, ver enunciado seccion 2):
 *   1. Se examina el pasajero en la posicion de embarque de la fila rotatoria.
 *      Si hay un vehiculo PARQUEADO del mismo color con asientos libres, el
 *      pasajero aborda (subirPasajero + sacarPasajeroEnEmbarque) y la fila
 *      rotatoria se rellena desde la fila estatica (intentarRellenar).
 *   2. Si ningun vehiculo puede recibirlo, la fila rotatoria gira una posicion.
 *   3. El ciclo se repite hasta que NINGUN pasajero de la fila rotatoria (en
 *      cualquier posicion) pueda abordar, o hasta que no queden pasajeros.
 *   - Un vehiculo que completa su capacidad abandona su zona de parqueo: la
 *     zona queda libre y el vehiculo pasa a RETIRADO.
 *   - Victoria: no quedan pasajeros ni en la fila estatica ni en la rotatoria.
 *   - Derrota: las 4 zonas de parqueo estan ocupadas Y ningun pasajero de la
 *     fila rotatoria puede abordar ningun vehiculo estacionado (el trafico
 *     queda bloqueado para siempre).
 *   - Cada jugarTurno() borra los eventos anteriores y anota lo que va pasando
 *     (ver CEvento.h). Un id invalido o una partida terminada no anotan nada.
 */
#ifndef _CCONTROLADORJUEGO_H_
#define _CCONTROLADORJUEGO_H_

#include <vector>
#include "CTipos.h"
#include "CEvento.h"
#include "CTablero.h"
#include "CFilaEstatica.h"
#include "CFilaRotatoria.h"
#include "IVista.h"

class CControladorJuego {
private:
    CTablero& tablero;              ///< no es duenio: lo arma main
    CFilaEstatica& filaEstatica;    ///< no es duenio: lo arma main
    CFilaRotatoria& filaRotatoria;  ///< no es duenio: lo arma main
    EstadoJuego estado;             ///< empieza EN_CURSO
    vector<CEvento> eventos;        ///< lo que paso en el ultimo turno

    /// @return La zona (0 a 3) con un vehiculo de ese color y asientos libres; -1 si no hay.
    int buscarZonaParaColor(Color color) const;
    /// @return true si algun pasajero de la fila rotatoria (en cualquier puesto) puede subir.
    bool alguienPuedeAbordar() const;
    /// @return La zona (0 a 3) donde esta parqueado ese vehiculo; -1 si no esta en ninguna.
    int zonaDe(int idVehiculo) const;
    /// Agrega un evento al final de la lista del turno.
    void anotarEvento(TipoEvento tipo, int idVehiculo, int zona, Color color);

public:
    /**
     * @brief Arranca una partida EN_CURSO con el tablero y las filas ya armados.
     * @param tablero Tablero con los vehiculos del nivel.
     * @param filaEstatica Pasajeros que todavia no llegan a la fila rotatoria.
     * @param filaRotatoria Fila rotatoria (ya llena desde la estatica).
     */
    CControladorJuego(
        CTablero& tablero,
        CFilaEstatica& filaEstatica,
        CFilaRotatoria& filaRotatoria
    );

    /**
     * @brief Juega un turno: mueve el vehiculo y, si salio, corre el ciclo de embarque.
     * @param idVehiculo Id que escogio el jugador.
     * @return El resultado del movimiento. ID_INVALIDO tambien si la partida ya termino.
     */
    ResultadoMovimiento jugarTurno(int idVehiculo);

    /**
     * @brief Juega la partida completa con la vista que le pasen.
     * @details Repite: mostrar el estado, leer la jugada, jugar el turno y mostrar lo
     *          que paso. Termina cuando se gana, se pierde o la vista devuelve -1
     *          (el jugador quiere salir). Al final muestra el estado y el resultado.
     * @param vista Consola, SFML o una vista falsa de las pruebas.
     */
    void jugar(IVista& vista);

    /// Sube pasajeros y gira la fila hasta que nadie mas pueda subir (reglas arriba).
    void ejecutarCicloEmbarque();

    /// @return Si la partida sigue, se gano o se perdio.
    EstadoJuego getEstado() const;

    /// @return true si ya no quedan pasajeros en ninguna fila.
    bool verificarVictoria() const;

    /// @return true si las 4 zonas estan ocupadas, quedan pasajeros y ninguno puede subir.
    bool verificarDerrota() const;

    /// @return Los eventos del ultimo jugarTurno(), en orden.
    const vector<CEvento>& getEventosUltimoTurno() const;
};

#endif
