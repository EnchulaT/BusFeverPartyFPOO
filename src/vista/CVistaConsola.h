/**
 * @file CVistaConsola.h
 * @brief CONTRATO del modulo Vista (interfaz de consola).
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * Estandar CRC:
 *   Clase: CVistaConsola (implementa IVista)
 *   Responsabilidades:
 *     - TODA la interaccion por consola: mostrar el tablero, las filas de
 *       pasajeros, las zonas de parqueo; pedir al usuario que vehiculo mover;
 *       mostrar mensajes y el resultado final (ganaste / perdiste).
 *     - NUNCA calcula logica de negocio: solo lee datos del Modelo/Controlador
 *       (via getters) y los imprime, o lee datos del usuario con cin.
 *   Colaboradores:
 *     - CTablero, CFilaEstatica, CFilaRotatoria, CControladorJuego: de ahi lee
 *       todo lo que muestra.
 *     - IVista: la interfaz que implementa para que el controlador la use.
 *
 * REGLAS DEL CONTRATO:
 *   - No se exige una representacion grafica elaborada: puede ser tan simple
 *     como imprimir ids/colores en texto. La prioridad (ver enunciado) es que
 *     la logica funcione, no la estetica.
 *   - pedirVehiculoAMover() debe devolver -1 si la entrada se termina (EOF),
 *     para que el programa pueda terminar en vez de quedarse esperando para
 *     siempre (importante para poder probar con stringstream/pruebas).
 *   - La conversion de Color a texto (para mostrarlo) es responsabilidad de
 *     este modulo (puede ser un metodo privado, no esta en el contrato publico).
 */
#ifndef _CVISTACONSOLA_H_
#define _CVISTACONSOLA_H_
#include <string>
#include <vector>
#include "CTipos.h"
#include "CEvento.h"
#include "CTablero.h"
#include "CFilaEstatica.h"
#include "CFilaRotatoria.h"
#include "IVista.h"
using namespace std;

class CVistaConsola : public IVista
{
  public:
    /// Imprime tablero, zonas, fila rotatoria y fila estatica (IVista).
    void mostrarEstado(const CTablero& tablero, const CFilaEstatica& filaEstatica,
                       const CFilaRotatoria& filaRotatoria) override;
    /// Igual que pedirVehiculoAMover() (IVista). @return El id, o -1 si termino la entrada.
    int leerAccion(const CTablero& tablero) override;
    /// Imprime los eventos y, si no se movio, por que (IVista).
    void reproducirEventos(ResultadoMovimiento resultado, const vector<CEvento>& eventos) override;
    /// Igual que mostrarResultadoFinal() (IVista).
    void mostrarFinal(EstadoJuego estado) override;

    /// Dibuja la grilla y la lista de vehiculos que siguen en el tablero.
    /// @param tablero Tablero a dibujar.
    void mostrarTablero(const CTablero& tablero) const;
    /// Muestra todos los puestos de la fila rotatoria, con el embarque entre corchetes.
    /// @param filaRotatoria Fila a mostrar.
    void mostrarFilaRotatoria(const CFilaRotatoria& filaRotatoria) const;
    /// Muestra cuantos pasajeros quedan y el color del siguiente.
    /// @param filaEstatica Fila a mostrar.
    void mostrarFilaEstatica(const CFilaEstatica& filaEstatica) const;
    /// Muestra las 4 zonas (numeradas desde 1) y que vehiculo hay en cada una.
    /// @param tablero Tablero duenio de las zonas.
    void mostrarZonasParqueo(const CTablero& tablero) const;

    /**
     * @brief Pide un id de vehiculo por cin (repite si no es un numero).
     * @param tablero Tablero de la partida.
     * @return El id escrito, o -1 si la entrada termino (EOF).
     */
    int pedirVehiculoAMover(const CTablero& tablero) const;

    /// @param mensaje Texto a imprimir en su propia linea.
    void mostrarMensaje(const string& mensaje) const;
    /// Explica por que no se movio el vehiculo; con OK no imprime nada.
    /// @param resultado Lo que devolvio jugarTurno().
    void mostrarResultadoMovimiento(ResultadoMovimiento resultado) const;
    /// Una linea por evento, en el orden en que pasaron.
    /// @param eventos Eventos del ultimo turno.
    void mostrarEventos(const vector<CEvento>& eventos) const;
    /// @param estado Estado final de la partida.
    void mostrarResultadoFinal(EstadoJuego estado) const;
};

#endif
