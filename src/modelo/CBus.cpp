#include "CBus.h"

CBus::CBus(int id, Color color, Direccion direccion, int largo, int capacidadMaxima, CPosicion posicion)
    : CVehiculo(id, color, direccion, largo, capacidadMaxima, posicion) {
}

TipoVehiculo CBus::getTipo() const {
    return TipoVehiculo::BUS;
}
