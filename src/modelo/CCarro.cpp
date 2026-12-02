#include "CCarro.h"

CCarro::CCarro(int id, Color color, Direccion direccion, int largo, int capacidadMaxima, CPosicion posicion)
    : CVehiculo(id, color, direccion, largo, capacidadMaxima, posicion) {
}

TipoVehiculo CCarro::getTipo() const {
    return TipoVehiculo::CARRO;
}
