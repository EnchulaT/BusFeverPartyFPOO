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
    int id;
    Color color;
    Direccion direccion;
    int largo;              // cuantas celdas ocupa
    int capacidadMaxima;
    int pasajerosActuales;
    CPosicion posicion;      // celda de menor fila y columna (ver contrato)
    EstadoVehiculo estado;

  public:
    CVehiculo(int id, Color color, Direccion direccion, int largo, int capacidadMaxima, CPosicion posicion);
    virtual ~CVehiculo() = default;

    // Cada subclase indica que tipo de vehiculo es.
    virtual TipoVehiculo getTipo() const = 0;

    int getId() const;
    Color getColor() const;
    Direccion getDireccion() const;
    bool esHorizontal() const;
    int getLargo() const;
    int getCapacidadMaxima() const;
    int getPasajerosActuales() const;
    bool estaLleno() const;

    CPosicion getPosicion() const;
    void setPosicion(const CPosicion& nuevaPosicion);

    // Todas las celdas que ocupa el vehiculo en el tablero (ver nota del contrato).
    vector<CPosicion> celdasOcupadas() const;

    EstadoVehiculo getEstado() const;
    void setEstado(EstadoVehiculo nuevoEstado);
    bool estaEnTablero() const;
    bool estaEnParqueadero() const;

    // Sube un pasajero si hay cupo. Devuelve false si el vehiculo ya estaba lleno.
    bool subirPasajero();
};

#endif
