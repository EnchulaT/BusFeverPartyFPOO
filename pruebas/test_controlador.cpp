#include <memory>
#include <vector>
#include "minitest.h"
#include "CTablero.h"
#include "CCarro.h"
#include "CBus.h"
#include "CFilaEstatica.h"
#include "CFilaRotatoria.h"
#include "CControladorJuego.h"
using namespace std;

void llenar(CFilaRotatoria& rotatoria, CFilaEstatica& estatica) {
    while (rotatoria.intentarRellenar(estatica)) {
    }
}

bool esColor(const CPasajero* pasajero, Color color) {
    return pasajero != nullptr && pasajero->getColor() == color;
}

int main() {
    SECCION("CControladorJuego - estado inicial EN_CURSO");
    CTablero tablero(6, 6);
    CFilaEstatica filaEstatica{vector<CPasajero>()};
    CFilaRotatoria filaRotatoria(4);
    CControladorJuego controlador(tablero, filaEstatica, filaRotatoria);
    CHECK(controlador.getEstado() == EstadoJuego::EN_CURSO);

    SECCION("verificarVictoria() con todas las filas vacias");
    CHECK(controlador.verificarVictoria());
    CHECK(!controlador.verificarDerrota());

    SECCION("jugarTurno() con un id que no existe");
    CHECK(controlador.jugarTurno(99) == ResultadoMovimiento::ID_INVALIDO);

    SECCION("ejecutarCicloEmbarque() - aborda, rellena, gira y libera la zona");
    CTablero t1(6, 6);
    CVehiculo* rojo = t1.agregarVehiculo(make_unique<CBus>(1, Color::ROJO, Direccion::ESTE, 2, 2, CPosicion{0, 0}));
    CFilaEstatica e1(vector<CPasajero>{ CPasajero(Color::ROJO), CPasajero(Color::AZUL),
                                        CPasajero(Color::ROJO), CPasajero(Color::VERDE) });
    CFilaRotatoria r1(3);
    llenar(r1, e1);
    CControladorJuego c1(t1, e1, r1);
    CHECK(c1.jugarTurno(1) == ResultadoMovimiento::OK);
    CHECK_EQ(rojo->getPasajerosActuales(), 2);
    CHECK(rojo->getEstado() == EstadoVehiculo::RETIRADO);
    CHECK(t1.getZonasParqueo()[0].estaLibre());
    CHECK(e1.estaVacia());
    CHECK(r1.verPasajeroEnEmbarque() == nullptr);
    CHECK(esColor(r1.verPasajeroEn(1), Color::VERDE));
    CHECK(esColor(r1.verPasajeroEn(2), Color::AZUL));
    CHECK(c1.getEstado() == EstadoJuego::EN_CURSO);

    SECCION("jugarTurno() bloqueado no toca las filas");
    CTablero t2(4, 4);
    t2.agregarVehiculo(make_unique<CCarro>(1, Color::ROJO, Direccion::ESTE, 1, 2, CPosicion{0, 0}));
    t2.agregarVehiculo(make_unique<CCarro>(2, Color::AZUL, Direccion::ESTE, 1, 2, CPosicion{0, 3}));
    CFilaEstatica e2(vector<CPasajero>{ CPasajero(Color::ROJO), CPasajero(Color::ROJO) });
    CFilaRotatoria r2(2);
    llenar(r2, e2);
    CControladorJuego c2(t2, e2, r2);
    CHECK(c2.jugarTurno(1) == ResultadoMovimiento::BLOQUEADO);
    CHECK(esColor(r2.verPasajeroEn(0), Color::ROJO));
    CHECK(esColor(r2.verPasajeroEn(1), Color::ROJO));
    CHECK(c2.getEstado() == EstadoJuego::EN_CURSO);

    SECCION("jugarTurno() - victoria");
    CHECK(c2.jugarTurno(2) == ResultadoMovimiento::OK);
    CHECK(c2.jugarTurno(1) == ResultadoMovimiento::OK);
    CHECK(c2.verificarVictoria());
    CHECK(!c2.verificarDerrota());
    CHECK(c2.getEstado() == EstadoJuego::GANADO);
    CHECK(c2.jugarTurno(2) == ResultadoMovimiento::ID_INVALIDO);

    SECCION("verificarDerrota() - 4 zonas ocupadas y el embarque vacio");
    CTablero t3(4, 4);
    Color colores[4] = { Color::AZUL, Color::VERDE, Color::MORADO, Color::NARANJA };
    for (int i = 0; i < 4; i++) {
        t3.agregarVehiculo(make_unique<CCarro>(i + 1, colores[i], Direccion::ESTE, 1, 2, CPosicion{i, 3}));
    }
    CFilaEstatica e3(vector<CPasajero>{ CPasajero(Color::ROJO) });
    CFilaRotatoria r3(3);
    llenar(r3, e3);
    r3.girar();
    r3.girar();
    CControladorJuego c3(t3, e3, r3);
    CHECK(c3.jugarTurno(1) == ResultadoMovimiento::OK);
    CHECK(c3.jugarTurno(2) == ResultadoMovimiento::OK);
    CHECK(c3.jugarTurno(3) == ResultadoMovimiento::OK);
    CHECK(c3.getEstado() == EstadoJuego::EN_CURSO);
    CHECK(c3.jugarTurno(4) == ResultadoMovimiento::OK);
    CHECK(r3.verPasajeroEnEmbarque() == nullptr);
    CHECK(c3.verificarDerrota());
    CHECK(c3.getEstado() == EstadoJuego::PERDIDO);
    CHECK(c3.jugarTurno(1) == ResultadoMovimiento::ID_INVALIDO);

    return RESUMEN();
}
