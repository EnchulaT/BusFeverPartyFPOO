#include "minitest.h"
#include "CTablero.h"
#include "CCarro.h"
#include "CBus.h"
#include <memory>
#include <vector>
using namespace std;

unique_ptr<CVehiculo> carro(int id, Color color, Orientacion orientacion, int fila, int columna) {
    return make_unique<CCarro>(id, color, orientacion, 1, 2, CPosicion{fila, columna});
}

unique_ptr<CVehiculo> bus(int id, Color color, Orientacion orientacion, int largo, int fila, int columna) {
    return make_unique<CBus>(id, color, orientacion, largo, 4, CPosicion{fila, columna});
}

int main() {
    SECCION("CTablero - dimensiones y zonas al inicio");
    CTablero tablero(6, 6);
    CHECK_EQ(tablero.getFilas(), 6);
    CHECK_EQ(tablero.getColumnas(), 6);
    CHECK_EQ((int)tablero.getVehiculos().size(), 0);
    CHECK(!tablero.todasLasZonasOcupadas());
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        CHECK_EQ(tablero.getZonasParqueo()[i].getIndice(), i);
        CHECK(tablero.getZonasParqueo()[i].estaLibre());
    }
    const CTablero& tableroConst = tablero;
    CHECK_EQ((int)tableroConst.getZonasParqueo().size(), CANTIDAD_ZONAS_PARQUEO);

    CTablero tableroRectangular(3, 8);
    CHECK_EQ(tableroRectangular.getFilas(), 3);
    CHECK_EQ(tableroRectangular.getColumnas(), 8);

    SECCION("agregarVehiculo() - posicion valida");
    CVehiculo* ptr1 = tablero.agregarVehiculo(carro(1, Color::ROJO, Orientacion::HORIZONTAL, 0, 0));
    CHECK(ptr1 != nullptr);
    CHECK_EQ(ptr1->getId(), 1);
    CHECK_EQ((int)tablero.getVehiculos().size(), 1);
    CHECK(tablero.agregarVehiculo(carro(2, Color::AZUL, Orientacion::HORIZONTAL, 0, 1)) != nullptr);

    SECCION("agregarVehiculo() - choques con otro vehiculo");
    CHECK(tablero.agregarVehiculo(carro(3, Color::VERDE, Orientacion::HORIZONTAL, 0, 0)) == nullptr);
    CHECK(tablero.agregarVehiculo(carro(3, Color::VERDE, Orientacion::HORIZONTAL, 2, 3)) != nullptr);
    CHECK(tablero.agregarVehiculo(bus(4, Color::AZUL, Orientacion::HORIZONTAL, 3, 2, 1)) == nullptr);
    CHECK(tablero.agregarVehiculo(bus(4, Color::AZUL, Orientacion::VERTICAL, 2, 1, 3)) == nullptr);
    CHECK_EQ((int)tablero.getVehiculos().size(), 3);

    SECCION("agregarVehiculo() - fuera del tablero");
    CHECK(tablero.agregarVehiculo(carro(5, Color::ROJO, Orientacion::HORIZONTAL, 0, 100)) == nullptr);
    CHECK(tablero.agregarVehiculo(carro(5, Color::ROJO, Orientacion::HORIZONTAL, -1, 0)) == nullptr);
    CHECK(tablero.agregarVehiculo(carro(5, Color::ROJO, Orientacion::HORIZONTAL, 6, 0)) == nullptr);
    CHECK(tablero.agregarVehiculo(bus(5, Color::ROJO, Orientacion::HORIZONTAL, 2, 4, 5)) == nullptr);
    CHECK(tablero.agregarVehiculo(bus(5, Color::ROJO, Orientacion::VERTICAL, 3, 4, 0)) == nullptr);

    SECCION("agregarVehiculo() - id repetido, largo 0 y nullptr");
    CHECK(tablero.agregarVehiculo(carro(1, Color::ROJO, Orientacion::HORIZONTAL, 5, 5)) == nullptr);
    CHECK(tablero.agregarVehiculo(bus(6, Color::ROJO, Orientacion::HORIZONTAL, 0, 5, 5)) == nullptr);
    CHECK(tablero.agregarVehiculo(nullptr) == nullptr);
    CHECK_EQ((int)tablero.getVehiculos().size(), 3);

    SECCION("obtenerVehiculoPorId()");
    CHECK(tablero.obtenerVehiculoPorId(1) == ptr1);
    CHECK(tablero.obtenerVehiculoPorId(3) != nullptr);
    CHECK_EQ(tablero.obtenerVehiculoPorId(3)->getId(), 3);
    CHECK(tablero.obtenerVehiculoPorId(99) == nullptr);
    CHECK(tablero.obtenerVehiculoPorId(4) == nullptr);

    SECCION("getVehiculos() conserva el orden en que se agregaron");
    CHECK_EQ(tablero.getVehiculos()[0]->getId(), 1);
    CHECK_EQ(tablero.getVehiculos()[1]->getId(), 2);
    CHECK_EQ(tablero.getVehiculos()[2]->getId(), 3);

    SECCION("hayColision()");
    CTablero t2(6, 6);
    CVehiculo* busH = t2.agregarVehiculo(bus(1, Color::AZUL, Orientacion::HORIZONTAL, 2, 2, 2));
    CVehiculo* carroSolo = t2.agregarVehiculo(carro(2, Color::ROJO, Orientacion::VERTICAL, 4, 4));
    CHECK(!t2.hayColision(*busH, vector<CPosicion>{ {2, 2}, {2, 3} }));
    CHECK(t2.hayColision(*busH, vector<CPosicion>{ {4, 4} }));
    CHECK(t2.hayColision(*carroSolo, vector<CPosicion>{ {2, 3} }));
    CHECK(!t2.hayColision(*carroSolo, vector<CPosicion>{ {0, 0}, {5, 5} }));
    CHECK(t2.hayColision(*carroSolo, vector<CPosicion>{ {0, 6} }));
    CHECK(t2.hayColision(*carroSolo, vector<CPosicion>{ {6, 0} }));
    CHECK(t2.hayColision(*carroSolo, vector<CPosicion>{ {-1, 0} }));
    CHECK(t2.hayColision(*carroSolo, vector<CPosicion>{ {0, -1} }));
    CHECK(!t2.hayColision(*carroSolo, vector<CPosicion>()));

    SECCION("moverVehiculo() - id que no existe");
    CTablero t3(6, 6);
    CVehiculo* rojo = t3.agregarVehiculo(carro(1, Color::ROJO, Orientacion::HORIZONTAL, 0, 0));
    CVehiculo* azul = t3.agregarVehiculo(carro(2, Color::AZUL, Orientacion::HORIZONTAL, 0, 4));
    CVehiculo* verde = t3.agregarVehiculo(bus(3, Color::VERDE, Orientacion::VERTICAL, 2, 3, 1));
    CVehiculo* pegado = t3.agregarVehiculo(carro(4, Color::AMARILLO, Orientacion::HORIZONTAL, 5, 5));
    CVehiculo* sobrante = t3.agregarVehiculo(carro(5, Color::MORADO, Orientacion::HORIZONTAL, 2, 0));
    CHECK(t3.moverVehiculo(99) == ResultadoMovimiento::ID_INVALIDO);

    SECCION("moverVehiculo() - bloqueado no avanza ni una celda");
    CHECK(t3.moverVehiculo(1) == ResultadoMovimiento::BLOQUEADO);
    CHECK(rojo->getPosicion() == (CPosicion{0, 0}));
    CHECK(!rojo->estaEnParqueadero());
    CHECK(t3.getZonasParqueo()[0].estaLibre());

    SECCION("moverVehiculo() - horizontal sale por la derecha y parquea");
    CHECK(t3.moverVehiculo(2) == ResultadoMovimiento::OK);
    CHECK(azul->estaEnParqueadero());
    CHECK(t3.getZonasParqueo()[0].getVehiculoEstacionado() == azul);
    CHECK(azul->getPosicion() == (CPosicion{0, 6}));
    CHECK(t3.moverVehiculo(2) == ResultadoMovimiento::ID_INVALIDO);

    SECCION("moverVehiculo() - el que salio ya no estorba");
    CHECK(t3.moverVehiculo(1) == ResultadoMovimiento::OK);
    CHECK(t3.getZonasParqueo()[1].getVehiculoEstacionado() == rojo);

    SECCION("moverVehiculo() - vertical sale por abajo");
    CHECK(t3.moverVehiculo(3) == ResultadoMovimiento::OK);
    CHECK(verde->getPosicion() == (CPosicion{6, 1}));
    CHECK(t3.getZonasParqueo()[2].getVehiculoEstacionado() == verde);

    SECCION("moverVehiculo() - vehiculo pegado al borde sale de una vez");
    CHECK(t3.moverVehiculo(4) == ResultadoMovimiento::OK);
    CHECK(pegado->estaEnParqueadero());
    CHECK(t3.todasLasZonasOcupadas());

    SECCION("moverVehiculo() - sin zona de parqueo libre");
    CHECK(t3.moverVehiculo(5) == ResultadoMovimiento::SIN_ZONA_PARQUEO_LIBRE);
    CHECK(sobrante->getPosicion() == (CPosicion{2, 0}));
    CHECK(!sobrante->estaEnParqueadero());

    SECCION("moverVehiculo() - cuando el controlador libera la zona de un vehiculo lleno");
    t3.getZonasParqueo()[1].liberar();
    rojo->setEnParqueadero(false);
    CHECK(!t3.todasLasZonasOcupadas());
    CHECK(t3.moverVehiculo(1) == ResultadoMovimiento::ID_INVALIDO);
    CHECK(!t3.hayColision(*sobrante, vector<CPosicion>{ {0, 0} }));
    CHECK(t3.moverVehiculo(5) == ResultadoMovimiento::OK);
    CHECK(t3.getZonasParqueo()[1].getVehiculoEstacionado() == sobrante);

    SECCION("obtenerVehiculoPorId() tambien encuentra a los que salieron");
    CHECK(t3.obtenerVehiculoPorId(2) == azul);

    return RESUMEN();
}
