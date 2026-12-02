#include <fstream>
#include <string>
#include "minitest.h"
#include "CCargadorNivel.h"
using namespace std;

// Las pruebas se corren desde la raiz del repo (make test), por eso las rutas
// empiezan en "niveles/" y los archivos temporales van a "build/" (ignorada por git).

// Escribe 'contenido' en build/nivel_prueba.txt y devuelve esa ruta.
string crearArchivo(const string& contenido) {
    string ruta = "build/nivel_prueba.txt";
    ofstream archivo(ruta);
    archivo << contenido;
    archivo.close();
    return ruta;
}

// true si cargar() rechaza el texto Y deja el nivel sin tocar (como pide el contrato).
bool rechaza(const string& contenido) {
    CCargadorNivel cargador;
    CNivel nivel;
    nivel.filas = 99;                          // marca para ver si lo modifico
    bool cargo = cargador.cargar(crearArchivo(contenido), nivel);
    return !cargo && nivel.filas == 99 && nivel.columnas == 0 &&
           nivel.vehiculos.size() == 0 && nivel.secuenciaPasajeros.size() == 0;
}

// Un nivel minimo valido. Las pruebas de errores le cambian una sola cosa.
const string TABLERO_OK   = "TABLERO 6 6\n";
const string VEHICULO_OK  = "VEHICULO CARRO ROJO 0 0 H 1 2\n";
const string PASAJEROS_OK = "PASAJEROS ROJO 2\n";

int main() {
    CCargadorNivel cargador;

    SECCION("cargar() - archivo inexistente");
    CNivel nivel;
    CHECK(!cargador.cargar("niveles/no_existe.txt", nivel));
    CHECK_EQ(nivel.filas, 0);

    SECCION("cargar() - el nivel minimo de estas pruebas es valido");
    CNivel minimo;
    CHECK(cargador.cargar(crearArchivo(TABLERO_OK + VEHICULO_OK + PASAJEROS_OK), minimo));

    SECCION("cargar() - nivel1.txt valido");
    CNivel n1;
    CHECK(cargador.cargar("niveles/nivel1.txt", n1));
    CHECK_EQ(n1.filas, 6);
    CHECK_EQ(n1.columnas, 6);
    CHECK_EQ((int)n1.vehiculos.size(), 3);
    CHECK_EQ((int)n1.secuenciaPasajeros.size(), 8);
    if (n1.vehiculos.size() == 3 && n1.secuenciaPasajeros.size() == 8) {
        // VEHICULO CARRO ROJO 0 0 H 1 2
        CHECK(n1.vehiculos[0].tipo == TipoVehiculo::CARRO);
        CHECK(n1.vehiculos[0].color == Color::ROJO);
        CHECK(n1.vehiculos[0].posicion == (CPosicion{0, 0}));
        CHECK(n1.vehiculos[0].orientacion == Orientacion::HORIZONTAL);
        CHECK_EQ(n1.vehiculos[0].largo, 1);
        CHECK_EQ(n1.vehiculos[0].capacidad, 2);
        // VEHICULO BUS VERDE 3 1 V 2 4
        CHECK(n1.vehiculos[2].tipo == TipoVehiculo::BUS);
        CHECK(n1.vehiculos[2].color == Color::VERDE);
        CHECK(n1.vehiculos[2].posicion == (CPosicion{3, 1}));
        CHECK(n1.vehiculos[2].orientacion == Orientacion::VERTICAL);
        CHECK_EQ(n1.vehiculos[2].largo, 2);
        CHECK_EQ(n1.vehiculos[2].capacidad, 4);
        // PASAJEROS ROJO 2 AZUL 2 VERDE 4  -> en ese orden exacto
        CHECK(n1.secuenciaPasajeros[0] == Color::ROJO);
        CHECK(n1.secuenciaPasajeros[1] == Color::ROJO);
        CHECK(n1.secuenciaPasajeros[2] == Color::AZUL);
        CHECK(n1.secuenciaPasajeros[3] == Color::AZUL);
        CHECK(n1.secuenciaPasajeros[4] == Color::VERDE);
        CHECK(n1.secuenciaPasajeros[7] == Color::VERDE);
    }

    SECCION("cargar() - nivel2.txt y nivel3.txt validos");
    CNivel n2;
    CHECK(cargador.cargar("niveles/nivel2.txt", n2));
    CHECK_EQ(n2.filas, 8);
    CHECK_EQ((int)n2.vehiculos.size(), 6);
    CHECK_EQ((int)n2.secuenciaPasajeros.size(), 16);
    CNivel n3;
    CHECK(cargador.cargar("niveles/nivel3.txt", n3));
    CHECK_EQ(n3.columnas, 10);
    CHECK_EQ((int)n3.vehiculos.size(), 9);
    CHECK_EQ((int)n3.secuenciaPasajeros.size(), 30);
    if (n3.vehiculos.size() == 9) {
        CHECK(n3.vehiculos[8].color == Color::CYAN);  // el ultimo color de la lista
    }

    SECCION("cargar() - comentarios, lineas vacias, espacios y finales de linea de Windows");
    CNivel flexible;
    CHECK(cargador.cargar(crearArchivo(
        "# comentario al inicio\n"
        "\n"
        "   TABLERO   4    5  \r\n"
        "\t# comentario con sangria\r\n"
        "VEHICULO BUS AZUL 1 0 V 3 4\r\n"
        "   \n"
        "PASAJEROS AZUL 3\r\n"
        "PASAJEROS AZUL 1\n"), flexible));
    CHECK_EQ(flexible.filas, 4);
    CHECK_EQ(flexible.columnas, 5);
    CHECK_EQ((int)flexible.vehiculos.size(), 1);
    CHECK_EQ((int)flexible.secuenciaPasajeros.size(), 4);  // las dos lineas PASAJEROS se suman

    SECCION("cargar() - una carga buena reemplaza todo lo que habia en el nivel");
    CNivel reutilizado;
    CHECK(cargador.cargar("niveles/nivel3.txt", reutilizado));
    CHECK(cargador.cargar("niveles/nivel1.txt", reutilizado));
    CHECK_EQ((int)reutilizado.vehiculos.size(), 3);        // no quedan los 9 del nivel 3
    CHECK_EQ((int)reutilizado.secuenciaPasajeros.size(), 8);

    SECCION("cargar() - mal formado: linea TABLERO");
    CHECK(rechaza("TABLERO 0 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("TABLERO 6 -2\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("TABLERO 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("TABLERO 6 6 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza("TABLERO seis 6\n" + VEHICULO_OK + PASAJEROS_OK));
    CHECK(rechaza(VEHICULO_OK + PASAJEROS_OK));                         // sin TABLERO
    CHECK(rechaza(TABLERO_OK + TABLERO_OK + VEHICULO_OK + PASAJEROS_OK)); // TABLERO repetido

    SECCION("cargar() - mal formado: linea VEHICULO");
    CHECK(rechaza(TABLERO_OK + "VEHICULO MOTO ROJO 0 0 H 1 2\n" + PASAJEROS_OK));   // tipo desconocido
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO GRIS 0 0 H 1 2\n" + PASAJEROS_OK));  // color desconocido
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO rojo 0 0 H 1 2\n" + PASAJEROS_OK));  // minusculas
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO 0 0 X 1 2\n" + PASAJEROS_OK));  // orientacion
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO 0 0 H 1\n" + PASAJEROS_OK));    // falta capacidad
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO 0 0 H 1 2 9\n" + PASAJEROS_OK)); // sobra un dato
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO a 0 H 1 2\n" + PASAJEROS_OK));  // texto en vez de numero
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO -1 0 H 1 2\n" + PASAJEROS_OK)); // fila negativa
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO 0 0 H 0 2\n" + PASAJEROS_OK));  // largo 0
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO 0 0 H 1 0\n" + PASAJEROS_OK));  // capacidad 0
    CHECK(rechaza(TABLERO_OK + "VEHICULO BUS ROJO 0 5 H 2 4\n" + PASAJEROS_OK));    // no cabe a lo ancho
    CHECK(rechaza(TABLERO_OK + "VEHICULO BUS ROJO 4 0 V 3 4\n" + PASAJEROS_OK));    // no cabe a lo alto
    CHECK(rechaza(TABLERO_OK + "VEHICULO CARRO ROJO 6 0 H 1 2\n" + PASAJEROS_OK));  // fila fuera
    CHECK(rechaza(TABLERO_OK + PASAJEROS_OK));                                       // sin vehiculos

    SECCION("cargar() - mal formado: linea PASAJEROS");
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + "PASAJEROS GRIS 2\n"));       // color desconocido
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + "PASAJEROS ROJO 0\n"));       // cantidad 0
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + "PASAJEROS ROJO 2 AZUL\n"));  // color sin cantidad
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + "PASAJEROS ROJO dos\n"));     // cantidad no numerica
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + "PASAJEROS\n"));              // linea vacia
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK));                              // sin pasajeros

    SECCION("cargar() - mal formado: otros casos");
    CHECK(rechaza(TABLERO_OK + VEHICULO_OK + PASAJEROS_OK + "CAMION 1 2\n")); // palabra desconocida
    CHECK(rechaza(""));                                                         // archivo vacio
    CHECK(rechaza("# solo comentarios\n\n"));

    return RESUMEN();
}
