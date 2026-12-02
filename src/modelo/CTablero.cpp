#include <utility>
#include "CTablero.h"

static bool celdaDentro(const CPosicion& celda, int filas, int columnas) {
    return celda.fila >= 0 && celda.fila < filas &&
           celda.columna >= 0 && celda.columna < columnas;
}

static bool sigueEnElGrid(const CVehiculo& vehiculo, int filas, int columnas) {
    if (vehiculo.estaEnParqueadero()) {
        return false;
    }
    return celdaDentro(vehiculo.getPosicion(), filas, columnas);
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
            if (otro == &vehiculo || !sigueEnElGrid(*otro, filas, columnas)) {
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
// Horizontal avanza a la derecha y vertical hacia abajo.
ResultadoMovimiento CTablero::moverVehiculo(int idVehiculo) {
    CVehiculo* vehiculo = obtenerVehiculoPorId(idVehiculo);
    if (vehiculo == nullptr || !sigueEnElGrid(*vehiculo, filas, columnas)) {
        return ResultadoMovimiento::ID_INVALIDO;
    }

    vector<CPosicion> celdas = vehiculo->celdasOcupadas();
    CPosicion frente = celdas[celdas.size() - 1];

    vector<CPosicion> camino;
    if (vehiculo->getOrientacion() == Orientacion::HORIZONTAL) {
        for (int c = frente.columna + 1; c < columnas; c++) {
            camino.push_back(CPosicion{frente.fila, c});
        }
    } else {
        for (int f = frente.fila + 1; f < filas; f++) {
            camino.push_back(CPosicion{f, frente.columna});
        }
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
    vehiculo->setEnParqueadero(true);

    // Queda fuera del grid: asi no estorba ni se puede volver a mover,
    // aunque el controlador le quite la marca de parqueado cuando se llena.
    CPosicion afuera = vehiculo->getPosicion();
    if (vehiculo->getOrientacion() == Orientacion::HORIZONTAL) {
        afuera.columna = columnas;
    } else {
        afuera.fila = filas;
    }
    vehiculo->setPosicion(afuera);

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
