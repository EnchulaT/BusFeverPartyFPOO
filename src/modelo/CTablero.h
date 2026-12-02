/**
 * @file CTablero.h
 * @brief CONTRATO del modulo Tablero.
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * Estandar CRC:
 *   Clase: CTablero
 *   Responsabilidades:
 *     - Ser el duenio de la grilla (N x M), de TODOS los vehiculos colocados en
 *       ella y de las 4 zonas de parqueo.
 *     - Detectar colisiones entre vehiculos y con los bordes del tablero.
 *     - Ejecutar el movimiento de un vehiculo: sacarlo del tablero por el borde
 *       al que mira y parquearlo, o dejarlo quieto si no puede.
 *   Colaboradores:
 *     - CVehiculo (y subclases CCarro/CBus): los administra.
 *     - CZonaParqueo: las 4 zonas, hijas del tablero.
 *     - CCargadorNivel / CNivel: a partir de ahi se construye el tablero inicial.
 *     - CControladorJuego: le pide mover vehiculos y consulta sus zonas de parqueo.
 *
 * REGLAS DEL CONTRATO:
 *   - El tablero es duenio de la memoria de los vehiculos (los recibe por
 *     unique_ptr en agregarVehiculo y los libera automaticamente al destruirse).
 *   - agregarVehiculo() devuelve nullptr si la posicion inicial del vehiculo choca
 *     con otro vehiculo ya colocado o se sale del tablero (y no lo agrega).
 *   - moverVehiculo(id) es "todo o nada" (ver ResultadoMovimiento en CTipos.h):
 *       ID_INVALIDO            si no existe el id o el vehiculo ya no esta EN_TABLERO;
 *       BLOQUEADO              si hay otro vehiculo en el camino hasta el borde;
 *       SIN_ZONA_PARQUEO_LIBRE si el camino esta libre pero las 4 zonas estan ocupadas;
 *       OK                     si sale: queda PARQUEADO en la primera zona libre.
 *     En los tres primeros casos el vehiculo no cambia en nada.
 *   - Solo los vehiculos EN_TABLERO ocupan celdas y pueden chocar.
 */
#ifndef _CTABLERO_H_
#define _CTABLERO_H_
#include <array>
#include <memory>
#include <vector>
#include "CTipos.h"
#include "CVehiculo.h"
#include "CZonaParqueo.h"
using namespace std;

/// Cantidad fija de zonas de parqueo (dice el enunciado).
const int CANTIDAD_ZONAS_PARQUEO = 4;

class CTablero
{
  private:
    int filas;                                                 ///< alto de la grilla
    int columnas;                                              ///< ancho de la grilla
    vector<unique_ptr<CVehiculo>> vehiculos;                   ///< todos, tambien los que ya salieron
    array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO> zonasParqueo;  ///< zonas 0 a 3

  public:
    /**
     * @brief Crea un tablero vacio con las 4 zonas libres.
     * @param filas Alto de la grilla.
     * @param columnas Ancho de la grilla.
     */
    CTablero(int filas, int columnas);

    /// @return Cuantas filas tiene.
    int getFilas() const;
    /// @return Cuantas columnas tiene.
    int getColumnas() const;

    /**
     * @brief Pone un vehiculo en el tablero (el tablero se queda con su memoria).
     * @param vehiculo Vehiculo a agregar.
     * @return Un puntero para usarlo, o nullptr si es nullptr, su id ya existe, choca
     *         con otro vehiculo o se sale del tablero (y no se agrega).
     */
    CVehiculo* agregarVehiculo(unique_ptr<CVehiculo> vehiculo);

    /**
     * @param id Id del vehiculo buscado.
     * @return El vehiculo (este donde este), o nullptr si no existe.
     */
    CVehiculo* obtenerVehiculoPorId(int id) const;
    /// @return Todos los vehiculos, en el orden en que se agregaron.
    const vector<unique_ptr<CVehiculo>>& getVehiculos() const;

    /**
     * @param vehiculo Vehiculo que quiere ocupar esas celdas (no choca consigo mismo).
     * @param posicionesDestino Celdas a revisar.
     * @return true si alguna celda esta fuera del tablero o la ocupa OTRO vehiculo EN_TABLERO.
     */
    bool hayColision(const CVehiculo& vehiculo, const vector<CPosicion>& posicionesDestino) const;

    /**
     * @brief Intenta sacar un vehiculo por el borde al que mira (todo o nada).
     * @param idVehiculo Id del vehiculo a mover.
     * @return Que paso (ver reglas del contrato arriba).
     */
    ResultadoMovimiento moverVehiculo(int idVehiculo);

    /// @return Las 4 zonas, para modificarlas (lo usa el controlador).
    array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO>& getZonasParqueo();
    /// @return Las 4 zonas, solo para consultar (lo usa la vista).
    const array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO>& getZonasParqueo() const;
    /// @return true si ninguna zona esta libre.
    bool todasLasZonasOcupadas() const;
};

#endif
