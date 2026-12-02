/**
 * @file CFilaRotatoria.h
 * @brief CONTRATO del modulo Fila Rotatoria de pasajeros.
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * Estandar CRC:
 *   Clase: CFilaRotatoria
 *   Responsabilidades:
 *     - Estructura circular de capacidad FIJA que contiene pasajeros listos
 *       para abordar. Tiene una posicion de embarque fija (por convencion, el
 *       indice 0), frente a las zonas de parqueo.
 *     - Girar una posicion a la vez.
 *     - Rellenarse desde la CFilaEstatica cada vez que queda un espacio libre.
 *   Colaboradores:
 *     - CPasajero: lo que contiene en cada posicion (puede haber posiciones vacias
 *       mientras la fila estatica todavia no la ha llenado por completo).
 *     - CFilaEstatica: de ahi saca pasajeros para rellenarse.
 *     - CControladorJuego: dirige el ciclo de embarque (ver ejecutarCicloEmbarque
 *       en CControladorJuego.h), llamando a estos metodos en el orden correcto.
 *
 * REGLAS DEL CONTRATO:
 *   - La posicion de embarque es siempre el mismo indice logico (el equipo decide
 *     si es el indice 0 u otro, pero debe documentarlo y ser consistente).
 *   - intentarRellenar() debe llenar como maximo UNA posicion vacia por llamada
 *     (saca un pasajero de la fila estatica), y devuelve false si no habia
 *     posicion vacia o si la fila estatica ya estaba vacia.
 *   - sacarPasajeroEnEmbarque() quita al pasajero que esta en la posicion de
 *     embarque (porque abordo un vehiculo). Devuelve false si esa posicion ya
 *     estaba vacia.
 *   - girar() rota todas las posiciones una celda (el sentido de giro lo define
 *     y documenta el equipo).
 *   - verPasajeroEn(i) deja ver cualquier posicion sin sacar a nadie: 0 es el
 *     embarque, 1 el siguiente en llegar al embarque, y asi sucesivamente.
 */
#ifndef _CFILAROTATORIA_H_
#define _CFILAROTATORIA_H_
#include <vector>
#include <optional>
#include "CPasajero.h"
#include "CFilaEstatica.h"
using namespace std;

class CFilaRotatoria
{
  private:
    vector<optional<CPasajero>> posiciones;  ///< indice 0 = embarque; vacio = puesto libre

  public:
    /// @param capacidad Cuantos puestos tiene. Empieza con todos vacios.
    explicit CFilaRotatoria(int capacidad);

    /// @return Cuantos puestos tiene.
    int getCapacidad() const;
    /// @return true si no hay ningun puesto vacio.
    bool estaLlena() const;
    /// @return true si todos los puestos estan vacios.
    bool estaVacia() const;

    /// @return El pasajero en el embarque, o nullptr si ese puesto esta vacio.
    const CPasajero* verPasajeroEnEmbarque() const;

    /**
     * @param indice Puesto a consultar (0 es el embarque).
     * @return El pasajero de ese puesto, o nullptr si esta vacio o no existe.
     */
    const CPasajero* verPasajeroEn(int indice) const;

    /**
     * @brief Llena el primer puesto vacio (desde el embarque) con el primero de la fila estatica.
     * @param filaEstatica De donde sale el pasajero.
     * @return false si no relleno nada (fila llena o filaEstatica vacia).
     */
    bool intentarRellenar(CFilaEstatica& filaEstatica);

    /**
     * @brief Quita al pasajero del embarque porque subio a un vehiculo.
     * @return false si el embarque ya estaba vacio.
     */
    bool sacarPasajeroEnEmbarque();

    /// Gira una posicion: el del puesto 1 pasa al embarque y el del embarque pasa al final.
    void girar();
};

#endif
