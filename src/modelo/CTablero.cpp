#include <utility>
#include "CTablero.h"

static bool celdaDentro(const CPosicion& celda, int filas, int columnas) {
    return celda.fila >= 0 && celda.fila < filas &&
           celda.columna >= 0 && celda.columna < columnas;
}

CTablero::CTablero(int filas_, int columnas_)
    : filas(filas_), columnas(columnas_),
      zonasParqueo{ CZonaParqueo(0), CZonaParqueo(1), CZonaParqueo(2), CZonaParqueo(3) } {
}

int CTablero::getFilas() const {
    return filas;
}

int CTablero::getColumnas() const {
    return columnas;
}

CVehiculo* CTablero::agregarVehiculo(unique_ptr<CVehiculo> vehiculo) {
    if (vehiculo == nullptr || obtenerVehiculoPorId(vehiculo->getId()) != nullptr) {
        return nullptr;
    }

    vector<CPosicion> celdas = vehiculo->celdasOcupadas();
    if (celdas.size() == 0 || hayColision(*vehiculo, celdas)) {
        return nullptr;
    }

    CVehiculo* puntero = vehiculo.get();
    vehiculos.push_back(std::move(vehiculo));
    return puntero;
}

CVehiculo* CTablero::obtenerVehiculoPorId(int id) const {
    int cantidad = vehiculos.size();
    for (int i = 0; i < cantidad; i++) {
        if (vehiculos[i]->getId() == id) {
            return vehiculos[i].get();
        }
    }
    return nullptr;
}

const vector<unique_ptr<CVehiculo>>& CTablero::getVehiculos() const {
    return vehiculos;
}

bool CTablero::hayColision(const CVehiculo& vehiculo, const vector<CPosicion>& posicionesDestino) const {
    int cantidadDestinos = posicionesDestino.size();
    int cantidadVehiculos = vehiculos.size();

    for (int d = 0; d < cantidadDestinos; d++) {
        if (!celdaDentro(posicionesDestino[d], filas, columnas)) {
            return true;
        }

        for (int i = 0; i < cantidadVehiculos; i++) {
            const CVehiculo* otro = vehiculos[i].get();
            if (otro == &vehiculo || !otro->estaEnTablero()) {
                continue;
            }
            vector<CPosicion> celdasOtro = otro->celdasOcupadas();
            int cantidadCeldas = celdasOtro.size();
            for (int c = 0; c < cantidadCeldas; c++) {
                if (celdasOtro[c] == posicionesDestino[d]) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Todo o nada: solo sale si TODO el camino hasta el borde esta libre y hay zona.
ResultadoMovimiento CTablero::moverVehiculo(int idVehiculo) {
    CVehiculo* vehiculo = obtenerVehiculoPorId(idVehiculo);
    if (vehiculo == nullptr || !vehiculo->estaEnTablero()) {
        return ResultadoMovimiento::ID_INVALIDO;
    }

    Direccion direccion = vehiculo->getDireccion();
    int pasoFila = 0;
    int pasoColumna = 0;
    if (direccion == Direccion::NORTE) pasoFila = -1;
    if (direccion == Direccion::SUR)   pasoFila = 1;
    if (direccion == Direccion::ESTE)  pasoColumna = 1;
    if (direccion == Direccion::OESTE) pasoColumna = -1;

    // El frente es la primera celda si mira al NORTE u OESTE, y la ultima si no.
    vector<CPosicion> celdas = vehiculo->celdasOcupadas();
    CPosicion frente = celdas[celdas.size() - 1];
    if (direccion == Direccion::NORTE || direccion == Direccion::OESTE) {
        frente = celdas[0];
    }

    vector<CPosicion> camino;
    CPosicion siguiente{frente.fila + pasoFila, frente.columna + pasoColumna};
    while (celdaDentro(siguiente, filas, columnas)) {
        camino.push_back(siguiente);
        siguiente.fila += pasoFila;
        siguiente.columna += pasoColumna;
    }

    if (hayColision(*vehiculo, camino)) {
        return ResultadoMovimiento::BLOQUEADO;
    }

    int zonaLibre = -1;
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        if (zonasParqueo[i].estaLibre()) {
            zonaLibre = i;
            break;
        }
    }
    if (zonaLibre == -1) {
        return ResultadoMovimiento::SIN_ZONA_PARQUEO_LIBRE;
    }

    zonasParqueo[zonaLibre].asignarVehiculo(vehiculo);
    vehiculo->setEstado(EstadoVehiculo::PARQUEADO);
    return ResultadoMovimiento::OK;
}

array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO>& CTablero::getZonasParqueo() {
    return zonasParqueo;
}

const array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO>& CTablero::getZonasParqueo() const {
    return zonasParqueo;
}

bool CTablero::todasLasZonasOcupadas() const {
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        if (zonasParqueo[i].estaLibre()) {
            return false;
        }
    }
    return true;
}
