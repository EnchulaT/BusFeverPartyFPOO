/**
 * @file CVehiculo.h
 * @brief CONTRATO del modulo Vehiculo (clase base abstracta).
 *
 * ATENCION: ESTE ARCHIVO ES UN CONTRATO. En principio no se edita; si el equipo
 * decide que falta o sobra un metodo, se discute entre todos antes de cambiarlo
 * (aqui no hay 'profesor' que arbitre, asi que el acuerdo lo toman ustedes).
 *
 * Estandar CRC:
 *   Clase: CVehiculo (abstracta)
 *   Responsabilidades:
 *     - Representar un vehiculo del tablero: id, color, direccion fija,
 *       tamanio (cuantas celdas ocupa), capacidad de pasajeros, posicion y
 *       estado (en el tablero, parqueado o retirado).
 *     - Calcular que celdas ocupa segun su posicion, direccion y largo.
 *     - Llevar la cuenta de pasajeros que ha recogido (sin superar su capacidad).
 *     - NO decide si puede moverse (eso es responsabilidad de CTablero, que conoce
 *       a TODOS los vehiculos y puede detectar colisiones entre ellos).
 *   Colaboradores:
 *     - CTablero: pregunta las celdas ocupadas para detectar colisiones, y lo
 *       marca PARQUEADO cuando sale del tablero.
 *     - CZonaParqueo: guarda un puntero al vehiculo que esta estacionado.
 *     - CPasajero / CControladorJuego: usan getColor() y subirPasajero() para el
 *       ciclo de embarque, y el controlador lo marca RETIRADO cuando se llena.
 *
 * REGLAS DEL CONTRATO:
 *   - El vehiculo es abstracto: no se puede instanciar directamente, solo a traves
 *     de CCarro o CBus (ver getTipo()).
 *   - 'posicion' es siempre la celda de MENOR fila y columna del vehiculo.
 *     celdasOcupadas() devuelve esa celda y las 'largo - 1' siguientes: hacia la
 *     derecha si es horizontal (ESTE u OESTE) o hacia abajo si es vertical
 *     (NORTE o SUR), sin importar hacia cual de los dos lados mire.
 *   - Un vehiculo nuevo empieza EN_TABLERO.
 *   - subirPasajero() debe fallar (devolver false) si el vehiculo ya esta lleno.
 */
#ifndef _CVEHICULO_H_
#define _CVEHICULO_H_
#include <vector>
#include "CTipos.h"
#include "CPosicion.h"
using namespace std;

class CVehiculo
{
  protected:
    int id;                 ///< numero que escribe el jugador para moverlo
    Color color;            ///< solo suben pasajeros de este color
    Direccion direccion;    ///< borde por donde sale (no cambia)
    int largo;              ///< cuantas celdas ocupa
    int capacidadMaxima;    ///< cuantos pasajeros caben
    int pasajerosActuales;  ///< cuantos han subido
    CPosicion posicion;     ///< celda de menor fila y columna (ver contrato)
    EstadoVehiculo estado;  ///< en el tablero, parqueado o retirado

  public:
    /**
     * @brief Crea un vehiculo vacio y EN_TABLERO.
     * @param id Numero unico del vehiculo.
     * @param color Color del vehiculo.
     * @param direccion Borde por donde sale.
     * @param largo Cuantas celdas ocupa.
     * @param capacidadMaxima Cuantos pasajeros caben.
     * @param posicion Celda de menor fila y columna.
     */
    CVehiculo(int id, Color color, Direccion direccion, int largo, int capacidadMaxima, CPosicion posicion);
    virtual ~CVehiculo() = default;

    /// @return El tipo concreto (cada subclase da el suyo).
    virtual TipoVehiculo getTipo() const = 0;

    /// @return El id del vehiculo.
    int getId() const;
    /// @return El color del vehiculo.
    Color getColor() const;
    /// @return Hacia donde mira el vehiculo.
    Direccion getDireccion() const;
    /// @return true si mira al ESTE o al OESTE.
    bool esHorizontal() const;
    /// @return Cuantas celdas ocupa.
    int getLargo() const;
    /// @return Cuantos pasajeros caben.
    int getCapacidadMaxima() const;
    /// @return Cuantos pasajeros han subido.
    int getPasajerosActuales() const;
    /// @return true si ya no caben mas pasajeros.
    bool estaLleno() const;

    /// @return La celda de menor fila y columna.
    CPosicion getPosicion() const;
    /// @param nuevaPosicion Nueva celda de menor fila y columna.
    void setPosicion(const CPosicion& nuevaPosicion);

    /// @return Todas las celdas que ocupa, en orden (ver nota del contrato).
    vector<CPosicion> celdasOcupadas() const;

    /// @return Donde esta el vehiculo ahora.
    EstadoVehiculo getEstado() const;
    /// @param nuevoEstado Lo usan CTablero (PARQUEADO) y CControladorJuego (RETIRADO).
    void setEstado(EstadoVehiculo nuevoEstado);
    /// @return true si sigue en la grilla.
    bool estaEnTablero() const;
    /// @return true si esta en una zona de parqueo.
    bool estaEnParqueadero() const;

    /**
     * @brief Sube un pasajero si hay cupo.
     * @return false si el vehiculo ya estaba lleno (no cambia nada).
     */
    bool subirPasajero();
};

#endif
