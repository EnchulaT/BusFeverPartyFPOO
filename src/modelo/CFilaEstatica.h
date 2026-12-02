/**
 * @file CFilaEstatica.h
 * @brief CONTRATO del modulo Fila Estatica de pasajeros.
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO.
 *
 * Estandar CRC:
 *   Clase: CFilaEstatica
 *   Responsabilidades:
 *     - Contener la secuencia COMPLETA y en orden de los pasajeros que aun no
 *       han pasado a la fila rotatoria.
 *     - Solo el primer pasajero de la fila puede salir (no rota, no se puede
 *       acceder a los demas).
 *   Colaboradores:
 *     - CPasajero: lo que contiene.
 *     - CFilaRotatoria: le pide pasajeros (sacarPrimero) para rellenarse.
 *     - CCargadorNivel / CNivel: a partir de ahi se construye la secuencia inicial.
 *
 * REGLAS DEL CONTRATO:
 *   - El constructor recibe la secuencia YA ORDENADA tal como debe salir.
 *   - verPrimero() NO saca al pasajero, solo permite consultarlo (nullptr si vacia).
 *   - sacarPrimero() SI lo quita de la fila. Devuelve false (y no modifica nada)
 *     si la fila ya estaba vacia.
 */
#ifndef _CFILAESTATICA_H_
#define _CFILAESTATICA_H_
#include <vector>
#include "CPasajero.h"
using namespace std;

class CFilaEstatica
{
  private:
    vector<CPasajero> pasajeros;  ///< el primero del vector es el siguiente en salir

  public:
    /// @param secuencia Pasajeros en el orden exacto en que deben salir.
    explicit CFilaEstatica(const vector<CPasajero>& secuencia);

    /// @return true si ya no quedan pasajeros.
    bool estaVacia() const;
    /// @return Cuantos pasajeros quedan.
    int cantidadRestante() const;

    /// @return El primer pasajero sin sacarlo, o nullptr si la fila esta vacia.
    const CPasajero* verPrimero() const;

    /**
     * @brief Saca al primer pasajero de la fila.
     * @param pasajeroSacado Aqui se copia el pasajero que salio.
     * @return false si la fila estaba vacia (no cambia nada).
     */
    bool sacarPrimero(CPasajero& pasajeroSacado);
};

#endif
