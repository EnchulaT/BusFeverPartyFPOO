/**
 * @file CZonaParqueo.cpp
 * @brief Implementacion de una zona de parqueo de Bus Fever Party!
 *
 * @details
 * Una zona solo guarda un puntero al vehiculo que tiene estacionado (nullptr si
 * esta libre). No es duenia de ese vehiculo: el que lo crea y lo borra es
 * CTablero. Por eso liberar() solo pone el puntero en nullptr y no borra nada.
 * El contrato de la clase esta en CZonaParqueo.h.
 *
 * @author Equipo Bus Fever Party! FPOO-C++ Edition
 */
#include "CZonaParqueo.h"

/**
 * @details La zona empieza libre (sin vehiculo).
 * @param indice_ Numero de la zona (0 a 3).
 */
CZonaParqueo::CZonaParqueo(int indice_) : indice(indice_), vehiculoEstacionado(nullptr) {
}

/**
 * @return El numero de la zona que se le dio al construirla.
 */
int CZonaParqueo::getIndice() const {
    return indice;
}

/**
 * @return true si no hay ningun vehiculo estacionado en la zona.
 */
bool CZonaParqueo::estaLibre() const {
    return vehiculoEstacionado == nullptr;
}

/**
 * @return El vehiculo estacionado, o nullptr si la zona esta libre.
 */
CVehiculo* CZonaParqueo::getVehiculoEstacionado() const {
    return vehiculoEstacionado;
}

/**
 * @details Solo asigna si la zona estaba libre: nunca reemplaza a un vehiculo
 *          que ya este estacionado. Tampoco acepta nullptr, porque "asignar
 *          nada" dejaria la zona libre y el llamador creeria que parqueo.
 * @param vehiculo Vehiculo que se va a estacionar.
 * @return true si quedo estacionado; false si la zona ya estaba ocupada o si
 *         'vehiculo' es nullptr.
 */
bool CZonaParqueo::asignarVehiculo(CVehiculo* vehiculo) {
    if (vehiculo == nullptr) {
        return false;
    }
    if (!estaLibre()) {
        return false;
    }
    vehiculoEstacionado = vehiculo;
    return true;
}

/**
 * @details Deja la zona libre, haya o no un vehiculo. No borra el vehiculo
 *          (lo sigue guardando CTablero).
 */
void CZonaParqueo::liberar() {
    vehiculoEstacionado = nullptr;
}
