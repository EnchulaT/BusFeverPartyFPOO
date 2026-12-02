#include "minitest.h"
#include "modelo/CZonaParqueo.h"
#include "modelo/CCarro.h"
#include "modelo/CBus.h"

int main() {
    SECCION("CZonaParqueo - estado inicial");
    CZonaParqueo zona(0);
    CHECK_EQ(zona.getIndice(), 0);
    CHECK(zona.estaLibre());
    CHECK(zona.getVehiculoEstacionado() == nullptr);

    CZonaParqueo otraZona(3);
    CHECK_EQ(otraZona.getIndice(), 3);

    SECCION("asignarVehiculo() en una zona libre");
    CCarro carro(1, Color::VERDE, Orientacion::HORIZONTAL, 1, 2, CPosicion{0, 0});
    CHECK(zona.asignarVehiculo(&carro));
    CHECK(!zona.estaLibre());
    CHECK(zona.getVehiculoEstacionado() == &carro);

    SECCION("asignarVehiculo() en una zona ocupada no reemplaza al que estaba");
    CBus bus(2, Color::AZUL, Orientacion::VERTICAL, 2, 4, CPosicion{1, 1});
    CHECK(!zona.asignarVehiculo(&bus));
    CHECK(zona.getVehiculoEstacionado() == &carro);
    CHECK(!zona.asignarVehiculo(&carro));            // ni siquiera el mismo vehiculo otra vez

    SECCION("liberar() deja la zona libre otra vez");
    zona.liberar();
    CHECK(zona.estaLibre());
    CHECK(zona.getVehiculoEstacionado() == nullptr);
    CHECK_EQ(zona.getIndice(), 0);                    // el indice no cambia
    CHECK(zona.asignarVehiculo(&bus));                // ya se puede volver a usar
    CHECK(zona.getVehiculoEstacionado() == &bus);

    SECCION("liberar() en una zona que ya estaba libre");
    otraZona.liberar();
    CHECK(otraZona.estaLibre());

    SECCION("asignarVehiculo(nullptr) no ocupa la zona");
    CHECK(!otraZona.asignarVehiculo(nullptr));
    CHECK(otraZona.estaLibre());

    return RESUMEN();
}
