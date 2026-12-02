#include "minitest.h"
#include "CPosicion.h"
#include "CPasajero.h"
#include "CEvento.h"
#include "CNivel.h"
using namespace std;

int main() {
    SECCION("CPasajero - constructor y getColor()");
    CPasajero rojo(Color::ROJO);
    CPasajero cyan(Color::CYAN);
    CHECK(rojo.getColor() == Color::ROJO);
    CHECK(cyan.getColor() == Color::CYAN);

    SECCION("CPasajero - se puede copiar");
    CPasajero copia = rojo;
    CHECK(copia.getColor() == Color::ROJO);

    SECCION("CPosicion - operator==");
    CPosicion a{2, 3};
    CPosicion b{2, 3};
    CPosicion c{3, 2};
    CHECK(a == b);
    CHECK(!(a == c));

    SECCION("CPosicion - operator!=");
    CHECK(a != c);
    CPosicion d{2, 4};
    CHECK(a != d);
    CHECK(!(a != b));

    SECCION("CEvento - campos sin usar quedan en -1");
    CEvento evento;
    evento.tipo = TipoEvento::FILA_GIRA;
    CHECK_EQ(evento.idVehiculo, -1);
    CHECK_EQ(evento.zona, -1);

    SECCION("CNivel - empieza vacio (ceros = todavia no se leyo)");
    CNivel nivel;
    CHECK_EQ(nivel.filas, 0);
    CHECK_EQ(nivel.columnas, 0);
    CHECK_EQ(nivel.capacidadFilaRotatoria, 0);
    CHECK_EQ((int)nivel.vehiculos.size(), 0);
    CHECK_EQ((int)nivel.secuenciaPasajeros.size(), 0);

    return RESUMEN();
}
