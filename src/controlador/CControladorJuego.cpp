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
    eventos.clear();
    if (estado != EstadoJuego::EN_CURSO) {
        return ResultadoMovimiento::ID_INVALIDO;
    }

    ResultadoMovimiento resultado = tablero.moverVehiculo(idVehiculo);
    if (resultado == ResultadoMovimiento::ID_INVALIDO) {
        return resultado;
    }

    Color color = tablero.obtenerVehiculoPorId(idVehiculo)->getColor();

    if (resultado != ResultadoMovimiento::OK) {
        anotarEvento(TipoEvento::BUS_CHOCA, idVehiculo, -1, color);
        return resultado;
    }

    anotarEvento(TipoEvento::BUS_SALE, idVehiculo, -1, color);
    anotarEvento(TipoEvento::BUS_PARQUEA, idVehiculo, zonaDe(idVehiculo), color);
    ejecutarCicloEmbarque();

    if (verificarVictoria()) {
        estado = EstadoJuego::GANADO;
    } else if (verificarDerrota()) {
        estado = EstadoJuego::PERDIDO;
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
            // El color se guarda antes de sacar al pasajero (despues el puntero ya no sirve).
            Color colorPasajero = pasajero->getColor();

            vehiculo->subirPasajero();
            filaRotatoria.sacarPasajeroEnEmbarque();
            anotarEvento(TipoEvento::PASAJERO_ABORDA, vehiculo->getId(), zona, colorPasajero);

            const CPasajero* siguiente = filaEstatica.verPrimero();
            if (siguiente != nullptr) {
                Color colorSiguiente = siguiente->getColor();
                if (filaRotatoria.intentarRellenar(filaEstatica)) {
                    anotarEvento(TipoEvento::FILA_RELLENA, -1, -1, colorSiguiente);
                }
            }

            if (vehiculo->estaLleno()) {
                zonaParqueo.liberar();
                vehiculo->setEstado(EstadoVehiculo::RETIRADO);
                anotarEvento(TipoEvento::BUS_LLENO, vehiculo->getId(), zona, vehiculo->getColor());
            }
        } else if (alguienPuedeAbordar()) {
            filaRotatoria.girar();
            anotarEvento(TipoEvento::FILA_GIRA, -1, -1, Color::ROJO);
        } else {
            seguir = false;
        }
    }
}

void CControladorJuego::jugar(IVista& vista) {
    while (estado == EstadoJuego::EN_CURSO) {
        vista.mostrarEstado(tablero, filaEstatica, filaRotatoria);
        int idVehiculo = vista.leerAccion(tablero);
        if (idVehiculo == -1) {
            break;
        }
        ResultadoMovimiento resultado = jugarTurno(idVehiculo);
        vista.reproducirEventos(resultado, eventos);
    }
    vista.mostrarEstado(tablero, filaEstatica, filaRotatoria);
    vista.mostrarFinal(estado);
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

const vector<CEvento>& CControladorJuego::getEventosUltimoTurno() const {
    return eventos;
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

int CControladorJuego::zonaDe(int idVehiculo) const {
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        const CVehiculo* vehiculo = tablero.getZonasParqueo()[i].getVehiculoEstacionado();
        if (vehiculo != nullptr && vehiculo->getId() == idVehiculo) {
            return i;
        }
    }
    return -1;
}

void CControladorJuego::anotarEvento(TipoEvento tipo, int idVehiculo, int zona, Color color) {
    CEvento evento;
    evento.tipo = tipo;
    evento.idVehiculo = idVehiculo;
    evento.zona = zona;
    evento.color = color;
    eventos.push_back(evento);
}
