#include "CControladorJuego.h"

CControladorJuego::CControladorJuego(
    CTablero& tablero_,
    CFilaEstatica& filaEstatica_,
    CFilaRotatoria& filaRotatoria_)
    : tablero(tablero_),
      filaEstatica(filaEstatica_),
      filaRotatoria(filaRotatoria_),
      estado(EstadoJuego::EN_CURSO) {
}

ResultadoMovimiento CControladorJuego::jugarTurno(int idVehiculo) {
    if (estado != EstadoJuego::EN_CURSO) {
        return ResultadoMovimiento::ID_INVALIDO;
    }

    ResultadoMovimiento resultado = tablero.moverVehiculo(idVehiculo);

    if (resultado == ResultadoMovimiento::OK) {
        ejecutarCicloEmbarque();

        if (verificarVictoria()) {
            estado = EstadoJuego::GANADO;
        } else if (verificarDerrota()) {
            estado = EstadoJuego::PERDIDO;
        }
    }

    return resultado;
}

void CControladorJuego::ejecutarCicloEmbarque() {
    bool seguir = true;

    while (seguir) {
        const CPasajero* pasajero = filaRotatoria.verPasajeroEnEmbarque();
        int zona = -1;
        if (pasajero != nullptr) {
            zona = buscarZonaParaColor(pasajero->getColor());
        }

        if (zona != -1) {
            CZonaParqueo& zonaParqueo = tablero.getZonasParqueo()[zona];
            CVehiculo* vehiculo = zonaParqueo.getVehiculoEstacionado();

            vehiculo->subirPasajero();
            filaRotatoria.sacarPasajeroEnEmbarque();
            filaRotatoria.intentarRellenar(filaEstatica);

            if (vehiculo->estaLleno()) {
                zonaParqueo.liberar();
                vehiculo->setEstado(EstadoVehiculo::RETIRADO);
            }
        } else if (alguienPuedeAbordar()) {
            filaRotatoria.girar();
        } else {
            seguir = false;
        }
    }
}

EstadoJuego CControladorJuego::getEstado() const {
    return estado;
}

bool CControladorJuego::verificarVictoria() const {
    return filaEstatica.estaVacia() && filaRotatoria.estaVacia();
}

bool CControladorJuego::verificarDerrota() const {
    return tablero.todasLasZonasOcupadas() && !verificarVictoria() && !alguienPuedeAbordar();
}

int CControladorJuego::buscarZonaParaColor(Color color) const {
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        const CVehiculo* vehiculo = tablero.getZonasParqueo()[i].getVehiculoEstacionado();
        if (vehiculo != nullptr && !vehiculo->estaLleno() && vehiculo->getColor() == color) {
            return i;
        }
    }
    return -1;
}

bool CControladorJuego::alguienPuedeAbordar() const {
    for (int i = 0; i < filaRotatoria.getCapacidad(); i++) {
        const CPasajero* pasajero = filaRotatoria.verPasajeroEn(i);
        if (pasajero != nullptr && buscarZonaParaColor(pasajero->getColor()) != -1) {
            return true;
        }
    }
    return false;
}
