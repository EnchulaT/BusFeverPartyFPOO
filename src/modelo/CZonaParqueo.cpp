#include "CZonaParqueo.h"

CZonaParqueo::CZonaParqueo(int indice_) : indice(indice_), vehiculoEstacionado(nullptr) {
}

int CZonaParqueo::getIndice() const {
    return indice;
}

bool CZonaParqueo::estaLibre() const {
    return vehiculoEstacionado == nullptr;
}

CVehiculo* CZonaParqueo::getVehiculoEstacionado() const {
    return vehiculoEstacionado;
}

bool CZonaParqueo::asignarVehiculo(CVehiculo* vehiculo) {
    if (vehiculo == nullptr || !estaLibre()) {
        return false;
    }
    vehiculoEstacionado = vehiculo;
    return true;
}

void CZonaParqueo::liberar() {
    vehiculoEstacionado = nullptr;
}
