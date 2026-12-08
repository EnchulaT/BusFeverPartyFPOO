#include <vector>
#include "minitest.h"
#include "modelo/CCarro.h"
#include "modelo/CBus.h"
using namespace std;

int main() {
    SECCION("CCarro / CBus - construccion y getters");
    CCarro carro(1, Color::ROJO, Direccion::ESTE, 1, 2, CPosicion{0, 0});
    CHECK(carro.getTipo() == TipoVehiculo::CARRO);
    CHECK_EQ(carro.getId(), 1);
    CHECK(carro.getColor() == Color::ROJO);
    CHECK(carro.getDireccion() == Direccion::ESTE);
    CHECK_EQ(carro.getLargo(), 1);
    CHECK_EQ(carro.getCapacidadMaxima(), 2);
    CHECK_EQ(carro.getPasajerosActuales(), 0);
    CHECK(carro.getPosicion() == (CPosicion{0, 0}));

    CBus bus(2, Color::AZUL, Direccion::SUR, 2, 4, CPosicion{1, 1});
    CHECK(bus.getTipo() == TipoVehiculo::BUS);
    CHECK(bus.getDireccion() == Direccion::SUR);

    SECCION("getTipo() por medio de un puntero a la clase base");
    CVehiculo* vehiculo = &bus;
    CHECK(vehiculo->getTipo() == TipoVehiculo::BUS);
    vehiculo = &carro;
    CHECK(vehiculo->getTipo() == TipoVehiculo::CARRO);

    SECCION("esHorizontal()");
    CHECK(carro.esHorizontal());
    CHECK(!bus.esHorizontal());
    CHECK(CCarro(3, Color::ROJO, Direccion::OESTE, 1, 2, CPosicion{0, 0}).esHorizontal());
    CHECK(!CCarro(3, Color::ROJO, Direccion::NORTE, 1, 2, CPosicion{0, 0}).esHorizontal());

    SECCION("celdasOcupadas() - horizontal crece a la derecha, mire al ESTE o al OESTE");
    CBus busEste(3, Color::VERDE, Direccion::ESTE, 3, 4, CPosicion{2, 1});
    CBus busOeste(4, Color::VERDE, Direccion::OESTE, 3, 4, CPosicion{2, 1});
    vector<CPosicion> celdasEste = busEste.celdasOcupadas();
    vector<CPosicion> celdasOeste = busOeste.celdasOcupadas();
    CHECK_EQ((int)celdasEste.size(), 3);
    CHECK_EQ((int)celdasOeste.size(), 3);
    for (int i = 0; i < 3 && i < (int)celdasEste.size() && i < (int)celdasOeste.size(); i++) {
        CHECK(celdasEste[i] == (CPosicion{2, 1 + i}));
        CHECK(celdasOeste[i] == (CPosicion{2, 1 + i}));
    }

    SECCION("celdasOcupadas() - vertical crece hacia abajo, mire al NORTE o al SUR");
    CBus busNorte(5, Color::MORADO, Direccion::NORTE, 2, 4, CPosicion{1, 4});
    vector<CPosicion> celdasNorte = busNorte.celdasOcupadas();
    vector<CPosicion> celdasSur = bus.celdasOcupadas();
    CHECK_EQ((int)celdasNorte.size(), 2);
    CHECK_EQ((int)celdasSur.size(), 2);
    if (celdasNorte.size() == 2 && celdasSur.size() == 2) {
        CHECK(celdasNorte[0] == (CPosicion{1, 4}));
        CHECK(celdasNorte[1] == (CPosicion{2, 4}));
        CHECK(celdasSur[0] == (CPosicion{1, 1}));
        CHECK(celdasSur[1] == (CPosicion{2, 1}));
    }

    SECCION("setPosicion() mueve todas las celdas");
    carro.setPosicion(CPosicion{3, 3});
    CHECK(carro.getPosicion() == (CPosicion{3, 3}));
    CHECK(carro.celdasOcupadas()[0] == (CPosicion{3, 3}));

    SECCION("estado del vehiculo");
    CHECK(carro.getEstado() == EstadoVehiculo::EN_TABLERO);
    CHECK(carro.estaEnTablero());
    CHECK(!carro.estaEnParqueadero());
    carro.setEstado(EstadoVehiculo::PARQUEADO);
    CHECK(!carro.estaEnTablero());
    CHECK(carro.estaEnParqueadero());
    carro.setEstado(EstadoVehiculo::RETIRADO);
    CHECK(carro.getEstado() == EstadoVehiculo::RETIRADO);
    CHECK(!carro.estaEnTablero());
    CHECK(!carro.estaEnParqueadero());

    SECCION("subirPasajero() y estaLleno()");
    CHECK(!bus.estaLleno());
    CHECK(bus.subirPasajero());
    CHECK(bus.subirPasajero());
    CHECK(bus.subirPasajero());
    CHECK(!bus.estaLleno());
    CHECK(bus.subirPasajero());
    CHECK_EQ(bus.getPasajerosActuales(), 4);
    CHECK(bus.estaLleno());
    CHECK(!bus.subirPasajero());
    CHECK_EQ(bus.getPasajerosActuales(), 4);

    return RESUMEN();
}
