#include <fstream>
#include <string>
#include "minitest.h"
#include "CCargadorNivel.h"
using namespace std;

// Las rutas son relativas a la raiz del repo: estas pruebas se corren con "make test".

string crearArchivo(const string& contenido) {
    string ruta = "build/nivel_prueba.txt";
    ofstream archivo(ruta);
    archivo << contenido;
    archivo.close();
    return ruta;
}

bool rechaza(const string& contenido) {
    CCargadorNivel cargador;
    CNivel nivel;
    nivel.filas = 99;
    bool cargo = cargador.cargar(crearArchivo(contenido), nivel);
    return !cargo && nivel.filas == 99 && nivel.columnas == 0 && nivel.capacidadFilaRotatoria == 0 &&
           nivel.vehiculos.size() == 0 && nivel.secuenciaPasajeros.size() == 0;
}

const string FILA_OK      = "FILA_ROTATORIA 4\n";
const string TABLERO_OK   = "TABLERO 6 6\n";
const string VEHICULO_OK  = "VEHICULO CARRO ROJO 0 0 E 1 2\n";
const string PASAJEROS_OK = "PASAJEROS ROJO 2\n";

int main() {
    CCargadorNivel cargador;

    SECCION("cargar() - archivo inexistente");
    CNivel nivel;
    CHECK(!cargador.cargar("niveles/no_existe.txt", nivel));
    CHECK_EQ(nivel.filas, 0);

    SECCION("cargar() - el nivel minimo de estas pruebas es valido");
    CNivel minimo;
    CHECK(cargador.cargar(crearArchivo(FILA_OK + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK), minimo));
    CHECK_EQ(minimo.capacidadFilaRotatoria, 4);

    SECCION("cargar() - nivel1.txt valido");
    CNivel n1;
    CHECK(cargador.cargar("niveles/nivel1.txt", n1));
    CHECK_EQ(n1.filas, 6);
    CHECK_EQ(n1.columnas, 6);
    CHECK_EQ(n1.capacidadFilaRotatoria, 6);
    CHECK_EQ((int)n1.vehiculos.size(), 4);
    CHECK_EQ((int)n1.secuenciaPasajeros.size(), 10);
    if (n1.vehiculos.size() == 4 && n1.secuenciaPasajeros.size() == 10) {
        CHECK(n1.vehiculos[0].tipo == TipoVehiculo::CARRO);
        CHECK(n1.vehiculos[0].color == Color::ROJO);
        CHECK(n1.vehiculos[0].posicion == (CPosicion{0, 0}));
        CHECK(n1.vehiculos[0].direccion == Direccion::ESTE);
        CHECK_EQ(n1.vehiculos[0].largo, 1);
        CHECK_EQ(n1.vehiculos[0].capacidad, 2);
        CHECK(n1.vehiculos[2].tipo == TipoVehiculo::BUS);
        CHECK(n1.vehiculos[2].color == Color::VERDE);
        CHECK(n1.vehiculos[2].posicion == (CPosicion{2, 1}));
        CHECK(n1.vehiculos[2].direccion == Direccion::NORTE);
        CHECK_EQ(n1.vehiculos[2].largo, 2);
        CHECK_EQ(n1.vehiculos[2].capacidad, 4);
        CHECK(n1.secuenciaPasajeros[0] == Color::ROJO);
        CHECK(n1.secuenciaPasajeros[1] == Color::ROJO);
        CHECK(n1.secuenciaPasajeros[2] == Color::AZUL);
        CHECK(n1.secuenciaPasajeros[3] == Color::AZUL);
        CHECK(n1.secuenciaPasajeros[4] == Color::VERDE);
        CHECK(n1.secuenciaPasajeros[7] == Color::VERDE);
        CHECK(n1.secuenciaPasajeros[9] == Color::AMARILLO);
        CHECK(n1.vehiculos[3].direccion == Direccion::OESTE);
    }

    SECCION("cargar() - nivel2.txt y nivel3.txt validos");
    CNivel n2;
    CHECK(cargador.cargar("niveles/nivel2.txt", n2));
    CHECK_EQ(n2.filas, 8);
    CHECK_EQ(n2.capacidadFilaRotatoria, 5);
    CHECK_EQ((int)n2.vehiculos.size(), 10);
    CHECK_EQ((int)n2.secuenciaPasajeros.size(), 26);
    CNivel n3;
    CHECK(cargador.cargar("niveles/nivel3.txt", n3));
    CHECK_EQ(n3.columnas, 10);
    CHECK_EQ(n3.capacidadFilaRotatoria, 4);
    CHECK_EQ((int)n3.vehiculos.size(), 12);
    CHECK_EQ((int)n3.secuenciaPasajeros.size(), 36);
    if (n3.vehiculos.size() == 12) {
        CHECK(n3.vehiculos[8].color == Color::CYAN);
        CHECK(n3.vehiculos[8].direccion == Direccion::OESTE);
    }

    SECCION("cargar() - comentarios, lineas vacias, espacios y finales de linea de Windows");
    CNivel flexible;
    CHECK(cargador.cargar(crearArchivo(
        "# comentario al inicio\n"
        "\n"
        "   TABLERO   4    5  \r\n"
        "FILA_ROTATORIA 3\r\n"
        "\t# comentario con sangria\r\n"
        "VEHICULO BUS AZUL 1 0 S 3 4\r\n"
        "   \n"
        "PASAJEROS AZUL 3\r\n"
        "PASAJEROS AZUL 1\n"), flexible));
    CHECK_EQ(flexible.filas, 4);
    CHECK_EQ(flexible.columnas, 5);
    CHECK_EQ(flexible.capacidadFilaRotatoria, 3);
    CHECK_EQ((int)flexible.vehiculos.size(), 1);
    CHECK_EQ((int)flexible.secuenciaPasajeros.size(), 4);

    SECCION("cargar() - una carga buena reemplaza todo lo que habia en el nivel");
    CNivel reutilizado;
    CHECK(cargador.cargar("niveles/nivel3.txt", reutilizado));
    CHECK(cargador.cargar("niveles/nivel1.txt", reutilizado));
    CHECK_EQ((int)reutilizado.vehiculos.size(), 4);
    CHECK_EQ((int)reutilizado.secuenciaPasajeros.size(), 10);

    SECCION("cargar() - las cuatro direcciones");
    CNivel direcciones;
    CHECK(cargador.cargar(crearArchivo(FILA_OK + TABLERO_OK +
        "VEHICULO CARRO ROJO 0 0 N 1 2\n"
        "VEHICULO CARRO ROJO 1 0 S 1 2\n"
        "VEHICULO CARRO ROJO 2 0 E 1 2\n"
        "VEHICULO CARRO ROJO 3 0 O 1 2\n" + PASAJEROS_OK), direcciones));
    CHECK_EQ((int)direcciones.vehiculos.size(), 4);
    if (direcciones.vehiculos.size() == 4) {
        CHECK(direcciones.vehiculos[0].direccion == Direccion::NORTE);
        CHECK(direcciones.vehiculos[1].direccion == Direccion::SUR);
        CHECK(direcciones.vehiculos[2].direccion == Direccion::ESTE);
        CHECK(direcciones.vehiculos[3].direccion == Direccion::OESTE);
    }

    SECCION("cargar() - mal formado: linea FILA_ROTATORIA");
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("FILA_ROTATORIA 0\n" + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("FILA_ROTATORIA -3\n" + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("FILA_ROTATORIA\n" + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("FILA_ROTATORIA 4 4\n" + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + FILA_OK + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));

    SECCION("cargar() - mal formado: linea TABLERO");
    CHECK(rechaza(FILA_OK + "TABLERO 0 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + "TABLERO 6 -2\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + "TABLERO 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + "TABLERO 6 6 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + "TABLERO seis 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK));

    SECCION("cargar() - mal formado: linea VEHICULO");
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO MOTO ROJO 0 0 E 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO GRIS 0 0 E 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO rojo 0 0 E 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 0 0 X 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 0 0 H 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO BUS ROJO 0 5 O 2 4\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO BUS ROJO 5 0 N 2 4\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 0 0 E 1\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 0 0 E 1 2 9\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO a 0 E 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO -1 0 E 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 0 0 E 0 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 0 0 E 1 0\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO BUS ROJO 0 5 E 2 4\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO BUS ROJO 4 0 S 3 4\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + "VEHICULO CARRO ROJO 6 0 E 1 2\n" + PASAJEROS_OK));
    CHECK(rechaza(FILA_OK + TABLERO_OK + PASAJEROS_OK));

    SECCION("cargar() - mal formado: linea PASAJEROS");
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK + "PASAJEROS GRIS 2\n"));
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK + "PASAJEROS ROJO 0\n"));
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK + "PASAJEROS ROJO 2 AZUL\n"));
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK + "PASAJEROS ROJO dos\n"));
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK + "PASAJEROS\n"));
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK));

    SECCION("cargar() - mal formado: otros casos");
    CHECK(rechaza(FILA_OK + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK + "CAMION 1 2\n"));
    CHECK(rechaza(""));
    CHECK(rechaza("# solo comentarios\n\n"));

    return RESUMEN();
}
