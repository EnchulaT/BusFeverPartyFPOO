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

bool esEvento(const CEvento& evento, TipoEvento tipo, int idVehiculo, int zona) {
    return evento.tipo == tipo && evento.idVehiculo == idVehiculo && evento.zona == zona;
}

// Vista falsa para probar jugar(): entrega jugadas ya escritas y cuenta lo que le piden.
class CVistaFalsa : public IVista {
  public:
    vector<int> jugadas;
    int usadas = 0;
    int vecesEstado = 0;
    vector<ResultadoMovimiento> resultados;
    bool llamoFinal = false;
    EstadoJuego estadoFinal = EstadoJuego::EN_CURSO;

    void mostrarEstado(const CTablero&, const CFilaEstatica&, const CFilaRotatoria&) override {
        vecesEstado++;
    }
    int leerAccion(const CTablero&) override {
        if (usadas == (int)jugadas.size()) {
            return -1;
        }
        usadas++;
        return jugadas[usadas - 1];
    }
    void reproducirEventos(ResultadoMovimiento resultado, const vector<CEvento>&) override {
        resultados.push_back(resultado);
    }
    void mostrarFinal(EstadoJuego estado) override {
        llamoFinal = true;
        estadoFinal = estado;
    }
};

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
    CHECK_EQ((int)controlador.getEventosUltimoTurno().size(), 0);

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

    SECCION("getEventosUltimoTurno() - sale, parquea, aborda, rellena, gira y se llena");
    const vector<CEvento>& ev1 = c1.getEventosUltimoTurno();
    CHECK_EQ((int)ev1.size(), 8);
    CHECK(esEvento(ev1[0], TipoEvento::BUS_SALE, 1, -1));
    CHECK(esEvento(ev1[1], TipoEvento::BUS_PARQUEA, 1, 0));
    CHECK(ev1[1].color == Color::ROJO);
    CHECK(esEvento(ev1[2], TipoEvento::PASAJERO_ABORDA, 1, 0));
    CHECK(ev1[2].color == Color::ROJO);
    CHECK(ev1[3].tipo == TipoEvento::FILA_RELLENA);
    CHECK(ev1[3].color == Color::VERDE);
    CHECK(ev1[4].tipo == TipoEvento::FILA_GIRA);
    CHECK(ev1[5].tipo == TipoEvento::FILA_GIRA);
    CHECK(esEvento(ev1[6], TipoEvento::PASAJERO_ABORDA, 1, 0));
    CHECK(esEvento(ev1[7], TipoEvento::BUS_LLENO, 1, 0));

    SECCION("ejecutarCicloEmbarque() llamado directo, con un vehiculo ya parqueado");
    CTablero t4(3, 3);
    CVehiculo* verde = t4.agregarVehiculo(make_unique<CCarro>(1, Color::VERDE, Direccion::ESTE, 1, 3, CPosicion{0, 0}));
    t4.getZonasParqueo()[2].asignarVehiculo(verde);
    verde->setEstado(EstadoVehiculo::PARQUEADO);
    CFilaEstatica e4(vector<CPasajero>{ CPasajero(Color::VERDE), CPasajero(Color::AZUL), CPasajero(Color::VERDE) });
    CFilaRotatoria r4(2);
    llenar(r4, e4);
    CControladorJuego c4(t4, e4, r4);
    c4.ejecutarCicloEmbarque();
    CHECK_EQ(verde->getPasajerosActuales(), 2);
    CHECK(verde->getEstado() == EstadoVehiculo::PARQUEADO);
    CHECK(r4.verPasajeroEnEmbarque() == nullptr);
    CHECK(esColor(r4.verPasajeroEn(1), Color::AZUL));
    CHECK(e4.estaVacia());
    CHECK_EQ((int)c4.getEventosUltimoTurno().size(), 3);
    CHECK(c4.getEventosUltimoTurno()[1].tipo == TipoEvento::FILA_RELLENA);
    CHECK(c4.getEventosUltimoTurno()[1].color == Color::VERDE);
    CHECK(esEvento(c4.getEventosUltimoTurno()[2], TipoEvento::PASAJERO_ABORDA, 1, 2));
    CHECK(c4.getEstado() == EstadoJuego::EN_CURSO);

    SECCION("jugarTurno() bloqueado no toca las filas");
    CTablero t2(4, 4);
    t2.agregarVehiculo(make_unique<CCarro>(1, Color::ROJO, Direccion::ESTE, 1, 2, CPosicion{0, 0}));
    t2.agregarVehiculo(make_unique<CCarro>(2, Color::AZUL, Direccion::ESTE, 1, 2, CPosicion{0, 3}));
    CFilaEstatica e2(vector<CPasajero>{ CPasajero(Color::ROJO), CPasajero(Color::ROJO) });
    CFilaRotatoria r2(2);
    llenar(r2, e2);
    CControladorJuego c2(t2, e2, r2);
    CHECK(c2.jugarTurno(1) == ResultadoMovimiento::BLOQUEADO);
    CHECK_EQ((int)c2.getEventosUltimoTurno().size(), 1);
    CHECK(esEvento(c2.getEventosUltimoTurno()[0], TipoEvento::BUS_CHOCA, 1, -1));
    CHECK(c2.getEventosUltimoTurno()[0].color == Color::ROJO);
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
    CHECK_EQ((int)c2.getEventosUltimoTurno().size(), 0);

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
    CHECK_EQ((int)c3.getEventosUltimoTurno().size(), 2);
    CHECK(esEvento(c3.getEventosUltimoTurno()[1], TipoEvento::BUS_PARQUEA, 4, 3));
    CHECK(r3.verPasajeroEnEmbarque() == nullptr);
    CHECK(c3.verificarDerrota());
    CHECK(c3.getEstado() == EstadoJuego::PERDIDO);
    CHECK(c3.jugarTurno(1) == ResultadoMovimiento::ID_INVALIDO);

    SECCION("jugar() - partida completa con una vista falsa, hasta ganar");
    CTablero t5(4, 4);
    t5.agregarVehiculo(make_unique<CCarro>(1, Color::ROJO, Direccion::ESTE, 1, 2, CPosicion{0, 0}));
    t5.agregarVehiculo(make_unique<CCarro>(2, Color::AZUL, Direccion::ESTE, 1, 2, CPosicion{0, 3}));
    CFilaEstatica e5(vector<CPasajero>{ CPasajero(Color::ROJO), CPasajero(Color::ROJO) });
    CFilaRotatoria r5(2);
    llenar(r5, e5);
    CControladorJuego c5(t5, e5, r5);
    CVistaFalsa falsa;
    falsa.jugadas = {1, 2, 1, 2};
    c5.jugar(falsa);
    CHECK(c5.getEstado() == EstadoJuego::GANADO);
    CHECK_EQ(falsa.usadas, 3);
    CHECK_EQ((int)falsa.resultados.size(), 3);
    CHECK(falsa.resultados[0] == ResultadoMovimiento::BLOQUEADO);
    CHECK(falsa.resultados[2] == ResultadoMovimiento::OK);
    CHECK_EQ(falsa.vecesEstado, 4);
    CHECK(falsa.llamoFinal);
    CHECK(falsa.estadoFinal == EstadoJuego::GANADO);

    SECCION("jugar() - el jugador sale antes (la vista devuelve -1)");
    CTablero t6(4, 4);
    t6.agregarVehiculo(make_unique<CCarro>(1, Color::ROJO, Direccion::ESTE, 1, 2, CPosicion{0, 0}));
    CFilaEstatica e6(vector<CPasajero>{ CPasajero(Color::ROJO) });
    CFilaRotatoria r6(2);
    llenar(r6, e6);
    CControladorJuego c6(t6, e6, r6);
    CVistaFalsa sinJugadas;
    c6.jugar(sinJugadas);
    CHECK(c6.getEstado() == EstadoJuego::EN_CURSO);
    CHECK_EQ((int)sinJugadas.resultados.size(), 0);
    CHECK_EQ(sinJugadas.vecesEstado, 2);
    CHECK(sinJugadas.estadoFinal == EstadoJuego::EN_CURSO);

    return RESUMEN();
}
