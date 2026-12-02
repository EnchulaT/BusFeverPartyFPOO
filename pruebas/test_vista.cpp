#include <memory>
#include <sstream>
#include <vector>
#include "minitest.h"
#include "CTablero.h"
#include "CCarro.h"
#include "CBus.h"
#include "CFilaEstatica.h"
#include "CFilaRotatoria.h"
#include "CVistaConsola.h"
using namespace std;

// La vista escribe en cout: durante cada prueba se manda a 'salida' para poder revisarla.
// Hay que terminar la captura ANTES de cada CHECK, porque CHECK tambien escribe en cout.
ostringstream salida;
streambuf* coutOriginal = nullptr;

void empezarCaptura() {
    salida.str("");
    coutOriginal = cout.rdbuf(salida.rdbuf());
}

void terminarCaptura() {
    cout.rdbuf(coutOriginal);
}

// Corre pedirVehiculoAMover() como si el usuario hubiera escrito 'texto'.
int pedirCon(const CVistaConsola& vista, const CTablero& tablero, const string& texto) {
    istringstream entrada(texto);
    streambuf* cinOriginal = cin.rdbuf(entrada.rdbuf());
    empezarCaptura();
    int id = vista.pedirVehiculoAMover(tablero);
    terminarCaptura();
    cin.rdbuf(cinOriginal);
    cin.clear();
    return id;
}

int main() {
    CVistaConsola vista;
    CTablero tablero(3, 4);
    tablero.agregarVehiculo(make_unique<CCarro>(1, Color::ROJO, Direccion::ESTE, 2, 2, CPosicion{0, 0}));
    tablero.agregarVehiculo(make_unique<CBus>(2, Color::AZUL, Direccion::SUR, 2, 4, CPosicion{1, 3}));

    SECCION("mostrarTablero() - celdas con id, color y flecha");
    empezarCaptura();
    vista.mostrarTablero(tablero);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "1RO>");
    CHECK_CONTIENE(salida.str(), "2AZv");
    CHECK_CONTIENE(salida.str(), "1 - CARRO ROJO (sale por el este), pasajeros 0/2");
    CHECK_CONTIENE(salida.str(), "2 - BUS AZUL (sale por el sur), pasajeros 0/4");

    SECCION("mostrarZonasParqueo() - las 4 libres");
    empezarCaptura();
    vista.mostrarZonasParqueo(tablero);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "Zona 1: [libre]");
    CHECK_CONTIENE(salida.str(), "Zona 4: [libre]");

    SECCION("mostrarTablero() y mostrarZonasParqueo() despues de parquear");
    CHECK(tablero.moverVehiculo(1) == ResultadoMovimiento::OK);
    empezarCaptura();
    vista.mostrarTablero(tablero);
    terminarCaptura();
    CHECK(salida.str().find("1RO>") == string::npos);
    CHECK(salida.str().find("1 - CARRO") == string::npos);
    empezarCaptura();
    vista.mostrarZonasParqueo(tablero);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "Zona 1: [1 - CARRO ROJO");
    CHECK_CONTIENE(salida.str(), "Zona 2: [libre]");

    SECCION("mostrarFilaRotatoria() - embarque entre corchetes y puestos vacios");
    CFilaEstatica estatica(vector<CPasajero>{ CPasajero(Color::VERDE), CPasajero(Color::ROSA),
                                              CPasajero(Color::AMARILLO) });
    CFilaRotatoria rotatoria(3);
    rotatoria.intentarRellenar(estatica);
    rotatoria.intentarRellenar(estatica);
    empezarCaptura();
    vista.mostrarFilaRotatoria(rotatoria);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "[VERDE] ROSA -");

    SECCION("mostrarFilaEstatica() - con pasajeros y vacia");
    empezarCaptura();
    vista.mostrarFilaEstatica(estatica);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "1 pasajeros esperando (siguiente: AMARILLO)");
    CFilaEstatica vacia{vector<CPasajero>()};
    empezarCaptura();
    vista.mostrarFilaEstatica(vacia);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "Fila estatica: vacia");

    SECCION("pedirVehiculoAMover() - lee un numero");
    CHECK_EQ(pedirCon(vista, tablero, "2\n"), 2);
    CHECK_CONTIENE(salida.str(), "Seleccione un vehiculo (id):");

    SECCION("pedirVehiculoAMover() - repite si no es un numero");
    CHECK_EQ(pedirCon(vista, tablero, "hola\n7\n"), 7);
    CHECK_CONTIENE(salida.str(), "Entrada no valida");

    SECCION("pedirVehiculoAMover() - -1 si se acaba la entrada");
    CHECK_EQ(pedirCon(vista, tablero, ""), -1);
    CHECK_EQ(pedirCon(vista, tablero, "nada"), -1);

    SECCION("mostrarMensaje()");
    empezarCaptura();
    vista.mostrarMensaje("Hola equipo");
    terminarCaptura();
    CHECK_EQ(salida.str(), string("Hola equipo\n"));

    SECCION("mostrarResultadoMovimiento() - un mensaje por cada caso");
    empezarCaptura();
    vista.mostrarResultadoMovimiento(ResultadoMovimiento::OK);
    terminarCaptura();
    CHECK_EQ(salida.str(), string(""));
    empezarCaptura();
    vista.mostrarResultadoMovimiento(ResultadoMovimiento::ID_INVALIDO);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "Ese id no es");
    empezarCaptura();
    vista.mostrarResultadoMovimiento(ResultadoMovimiento::BLOQUEADO);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "otro vehiculo en el camino");
    empezarCaptura();
    vista.mostrarResultadoMovimiento(ResultadoMovimiento::SIN_ZONA_PARQUEO_LIBRE);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "no hay zona de parqueo libre");

    SECCION("mostrarEventos() - una linea por evento, zonas desde 1");
    vector<CEvento> eventos(3);
    eventos[0].tipo = TipoEvento::BUS_PARQUEA;
    eventos[0].idVehiculo = 4;
    eventos[0].zona = 2;
    eventos[1].tipo = TipoEvento::PASAJERO_ABORDA;
    eventos[1].idVehiculo = 4;
    eventos[1].color = Color::NARANJA;
    eventos[2].tipo = TipoEvento::FILA_GIRA;
    eventos.push_back(CEvento());
    eventos[3].tipo = TipoEvento::FILA_RELLENA;
    eventos[3].color = Color::CYAN;
    empezarCaptura();
    vista.mostrarEventos(eventos);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "El vehiculo 4 se parquea en la zona 3.");
    CHECK_CONTIENE(salida.str(), "Un pasajero NARANJA sube al vehiculo 4.");
    CHECK_CONTIENE(salida.str(), "La fila rotatoria gira.");
    CHECK_CONTIENE(salida.str(), "Llega un pasajero CYAN a la fila rotatoria.");
    empezarCaptura();
    vista.mostrarEventos(vector<CEvento>());
    terminarCaptura();
    CHECK_EQ(salida.str(), string(""));

    SECCION("mostrarResultadoFinal() - gano, perdio o sigue");
    empezarCaptura();
    vista.mostrarResultadoFinal(EstadoJuego::GANADO);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "GANASTE");
    empezarCaptura();
    vista.mostrarResultadoFinal(EstadoJuego::PERDIDO);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "PERDISTE");
    empezarCaptura();
    vista.mostrarResultadoFinal(EstadoJuego::EN_CURSO);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "sigue en curso");

    SECCION("IVista - mostrarEstado() imprime tablero, zonas y filas");
    IVista& comoInterfaz = vista;
    empezarCaptura();
    comoInterfaz.mostrarEstado(tablero, estatica, rotatoria);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "2AZv");
    CHECK_CONTIENE(salida.str(), "Zona 1: [1 - CARRO ROJO");
    CHECK_CONTIENE(salida.str(), "[VERDE] ROSA -");
    CHECK_CONTIENE(salida.str(), "siguiente: AMARILLO");

    SECCION("IVista - leerAccion() lee igual que pedirVehiculoAMover()");
    istringstream entrada("x\n3\n");
    streambuf* cinOriginal = cin.rdbuf(entrada.rdbuf());
    empezarCaptura();
    int leido = comoInterfaz.leerAccion(tablero);
    terminarCaptura();
    cin.rdbuf(cinOriginal);
    cin.clear();
    CHECK_EQ(leido, 3);

    SECCION("IVista - reproducirEventos() imprime eventos y el motivo");
    vector<CEvento> choque(1);
    choque[0].tipo = TipoEvento::BUS_CHOCA;
    choque[0].idVehiculo = 2;
    empezarCaptura();
    comoInterfaz.reproducirEventos(ResultadoMovimiento::BLOQUEADO, choque);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "El vehiculo 2 choca");
    CHECK_CONTIENE(salida.str(), "otro vehiculo en el camino");

    SECCION("IVista - mostrarFinal()");
    empezarCaptura();
    comoInterfaz.mostrarFinal(EstadoJuego::GANADO);
    terminarCaptura();
    CHECK_CONTIENE(salida.str(), "GANASTE");

    return RESUMEN();
}
