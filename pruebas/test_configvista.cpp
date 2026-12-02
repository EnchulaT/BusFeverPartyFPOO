#include <fstream>
#include <string>
#include "minitest.h"
#include "CConfigAnimaciones.h"
#include "CConfigSprites.h"
using namespace std;

// Las rutas son relativas a la raiz del repo: estas pruebas se corren con "make test".

string crearArchivo(const string& contenido) {
    string ruta = "build/config_prueba.txt";
    ofstream archivo(ruta);
    archivo << contenido;
    archivo.close();
    return ruta;
}

bool cerca(float a, float b) {
    return a - b < 0.0001f && b - a < 0.0001f;
}

int main() {
    SECCION("CConfigAnimaciones - valores por defecto");
    CConfigAnimaciones animaciones;
    CHECK_EQ(animaciones.cantidad(), 7);
    CHECK(cerca(animaciones.obtener("salida").duracion, 0.35f));
    CHECK(animaciones.obtener("salida").curva == Curva::ENTRADA);
    CHECK(cerca(animaciones.obtener("pop").valor, 1.35f));

    SECCION("CConfigAnimaciones - obtener() de un nombre que no existe");
    CAnimacion rara = animaciones.obtener("volar");
    CHECK_EQ(rara.nombre, string("volar"));
    CHECK(cerca(rara.duracion, 0.2f));
    CHECK(rara.curva == Curva::LINEAL);

    SECCION("CConfigAnimaciones - cargar() reemplaza y agrega");
    CHECK(animaciones.cargar(crearArchivo(
        "# comentario\n"
        "\n"
        "ANIMACION salida 1.5 lineal 0\n"
        "ANIMACION brillo 0.4 salida 2\n")));
    CHECK(cerca(animaciones.obtener("salida").duracion, 1.5f));
    CHECK(animaciones.obtener("salida").curva == Curva::LINEAL);
    CHECK(cerca(animaciones.obtener("brillo").valor, 2.0f));
    CHECK(cerca(animaciones.obtener("pop").valor, 1.35f));
    CHECK_EQ(animaciones.cantidad(), 8);

    SECCION("CConfigAnimaciones - cargar() rechaza archivos malos sin cambiar nada");
    CHECK(!animaciones.cargar("build/no_existe.txt"));
    CHECK(!animaciones.cargar(crearArchivo("ANIMACION salida 9 lineal 0\nANIMACION pop 0.3 volando 1\n")));
    CHECK(!animaciones.cargar(crearArchivo("ANIMACION salida -1 lineal 0\n")));
    CHECK(!animaciones.cargar(crearArchivo("ANIMACION salida 0.3 lineal\n")));
    CHECK(!animaciones.cargar(crearArchivo("ANIMACION salida 0.3 lineal 0 sobra\n")));
    CHECK(!animaciones.cargar(crearArchivo("SALIDA 0.3 lineal 0\n")));
    CHECK(cerca(animaciones.obtener("salida").duracion, 1.5f));

    SECCION("CConfigAnimaciones - el archivo real del juego");
    CConfigAnimaciones reales;
    CHECK(reales.cargar("assets/animaciones.txt"));
    CHECK_EQ(reales.cantidad(), 7);
    CHECK(cerca(reales.obtener("retroceso").valor, 0.25f));

    SECCION("CConfigAnimaciones::aplicarCurva()");
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::LINEAL, 0.5f), 0.5f));
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::ENTRADA, 0.5f), 0.25f));
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::SALIDA, 0.5f), 0.75f));
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::SALIDA, 1.0f), 1.0f));
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::ENTRADA, 0.0f), 0.0f));
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::LINEAL, 3.0f), 1.0f));
    CHECK(cerca(CConfigAnimaciones::aplicarCurva(Curva::LINEAL, -2.0f), 0.0f));

    SECCION("CConfigSprites - empieza vacio");
    CConfigSprites sprites;
    CHECK_EQ(sprites.cantidad(), 0);
    CHECK_EQ(sprites.archivoDe(TipoVehiculo::BUS, Color::ROJO), string(""));

    SECCION("CConfigSprites - cargar() y archivoDe()");
    CHECK(sprites.cargar(crearArchivo(
        "# comentario\n"
        "SPRITE CARRO ROJO carro_rojo.png\n"
        "SPRITE BUS CYAN bus_cyan.png\n"
        "SPRITE CARRO ROJO otro_rojo.png\n")));
    CHECK_EQ(sprites.cantidad(), 2);
    CHECK_EQ(sprites.archivoDe(TipoVehiculo::CARRO, Color::ROJO), string("otro_rojo.png"));
    CHECK_EQ(sprites.archivoDe(TipoVehiculo::BUS, Color::CYAN), string("bus_cyan.png"));
    CHECK_EQ(sprites.archivoDe(TipoVehiculo::BUS, Color::ROJO), string(""));

    SECCION("CConfigSprites - cargar() rechaza archivos malos sin cambiar nada");
    CHECK(!sprites.cargar("build/no_existe.txt"));
    CHECK(!sprites.cargar(crearArchivo("SPRITE MOTO ROJO moto.png\n")));
    CHECK(!sprites.cargar(crearArchivo("SPRITE CARRO GRIS carro.png\n")));
    CHECK(!sprites.cargar(crearArchivo("SPRITE CARRO ROJO\n")));
    CHECK(!sprites.cargar(crearArchivo("SPRITE BUS ROJO a.png b.png\n")));
    CHECK(!sprites.cargar(crearArchivo("SPRITE BUS AZUL bus.png\nIMAGEN BUS ROJO x.png\n")));
    CHECK_EQ(sprites.cantidad(), 2);
    CHECK_EQ(sprites.archivoDe(TipoVehiculo::BUS, Color::AZUL), string(""));

    SECCION("CConfigSprites - el archivo real del juego");
    CConfigSprites reales2;
    CHECK(reales2.cargar("assets/sprites.txt"));
    CHECK_EQ(reales2.cantidad(), 16);
    CHECK_EQ(reales2.archivoDe(TipoVehiculo::BUS, Color::MORADO), string("bus_morado.png"));

    return RESUMEN();
}
