#include "CVehiculo.h"

CVehiculo::CVehiculo(int id_, Color color_, Direccion direccion_, int largo_, int capacidadMaxima_, CPosicion posicion_)
    : id(id_), color(color_), direccion(direccion_), largo(largo_),
      capacidadMaxima(capacidadMaxima_), pasajerosActuales(0), posicion(posicion_),
      estado(EstadoVehiculo::EN_TABLERO) {
}

int CVehiculo::getId() const {
    return id;
}

Color CVehiculo::getColor() const {
    return color;
}

Direccion CVehiculo::getDireccion() const {
    return direccion;
}

bool CVehiculo::esHorizontal() const {
    return direccion == Direccion::ESTE || direccion == Direccion::OESTE;
}

int CVehiculo::getLargo() const {
    return largo;
}

int CVehiculo::getCapacidadMaxima() const {
    return capacidadMaxima;
}

int CVehiculo::getPasajerosActuales() const {
    return pasajerosActuales;
}

bool CVehiculo::estaLleno() const {
    if (pasajerosActuales == capacidadMaxima) {
        return true;
    }
    else {
        return false;
    }

}

CPosicion CVehiculo::getPosicion() const {
    return posicion;
}

void CVehiculo::setPosicion(const CPosicion& nuevaPosicion) {
    this->posicion = nuevaPosicion;
}

vector<CPosicion> CVehiculo::celdasOcupadas() const {
    vector<CPosicion> celdas;

    if (esHorizontal()){
        for (int i {}; i < largo; i++) {
     celdas.push_back(CPosicion {posicion.fila, posicion.columna+i});
    }
    }

    else {
       for (int i {}; i < largo; i++) {
     celdas.push_back(CPosicion {posicion.fila+i, posicion.columna});
    }
    }
    return celdas;
}

EstadoVehiculo CVehiculo::getEstado() const {
    return estado;
}

void CVehiculo::setEstado(EstadoVehiculo nuevoEstado) {
    estado = nuevoEstado;
}

bool CVehiculo::estaEnTablero() const {
    return estado == EstadoVehiculo::EN_TABLERO;
}

bool CVehiculo::estaEnParqueadero() const {
    return estado == EstadoVehiculo::PARQUEADO;
}

bool CVehiculo::subirPasajero() {
    if (estaLleno() == true) {
    return false;
    }
    else {
        pasajerosActuales = pasajerosActuales + 1;
        return true;
    }
}
