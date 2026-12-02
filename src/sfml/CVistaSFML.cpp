#include <cmath>
#include <iostream>
#include <optional>
#include "CVistaSFML.h"
#include "CFuentePixel.h"

const float PI = 3.14159265f;

// Medidas de la ventana (en pixeles).
const unsigned ANCHO_VENTANA = 1000;
const unsigned ALTO_VENTANA = 680;
const float TABLERO_X = 40;
const float TABLERO_Y = 110;
const float TABLERO_LADO = 480;
const float ANILLO_X = 770;
const float ANILLO_Y = 255;
const float RADIO_AFUERA = 120;
const float RADIO_ADENTRO = 58;
const float ZONAS_X = 565;
const float ZONAS_Y = 430;
const float ZONA_ANCHO = 95;
const float ZONA_ALTO = 200;
const float ZONA_PASO = 105;
const float SIGUIENTE_X = 432;
const float SIGUIENTE_Y = 629;
const float CUADRO_EN_ZONA = 48;

// Paleta.
const sf::Color FONDO(24, 20, 48);
const sf::Color PANEL(38, 34, 72);
const sf::Color CELDA_A(52, 48, 92);
const sf::Color CELDA_B(45, 41, 82);
const sf::Color BORDE(96, 88, 160);
const sf::Color TEXTO(240, 236, 255);
const sf::Color TEXTO_SUAVE(150, 144, 196);
const sf::Color VACIO(78, 74, 110);
const sf::Color ACENTO(255, 204, 64);
const sf::Color ALERTA(255, 96, 96);

static sf::Color colorDe(Color color) {
    if (color == Color::ROJO)     return sf::Color(232, 66, 63);
    if (color == Color::AZUL)     return sf::Color(59, 125, 216);
    if (color == Color::AMARILLO) return sf::Color(242, 193, 46);
    if (color == Color::VERDE)    return sf::Color(75, 184, 75);
    if (color == Color::MORADO)   return sf::Color(154, 91, 214);
    if (color == Color::NARANJA)  return sf::Color(242, 140, 40);
    if (color == Color::ROSA)     return sf::Color(240, 108, 176);
    return sf::Color(53, 201, 214);
}

static string nombreTipo(int tipo) {
    if (tipo == 0) return "CARRO";
    return "BUS";
}

static sf::Color oscurecer(sf::Color color, float cuanto) {
    return sf::Color(color.r * (1 - cuanto), color.g * (1 - cuanto), color.b * (1 - cuanto), color.a);
}

static sf::Color aclarar(sf::Color color, float cuanto) {
    return sf::Color(color.r + (255 - color.r) * cuanto, color.g + (255 - color.g) * cuanto,
                     color.b + (255 - color.b) * cuanto, color.a);
}

static sf::Vector2f mezclar(sf::Vector2f desde, sf::Vector2f hasta, float t) {
    return desde + (hasta - desde) * t;
}

// ---------------------------------------------------------------- construccion

CVistaSFML::CVistaSFML(const string& carpetaAssets_)
    : carpetaAssets(carpetaAssets_),
      ventanaCreada(false),
      tablero(nullptr),
      filaEstatica(nullptr),
      filaRotatoria(nullptr),
      tiempoEvento(0),
      estaticaVisible(0),
      tiempoMensaje(0),
      terminado(false),
      estadoFinal(EstadoJuego::EN_CURSO),
      puntoMouse(-100, -100),
      tiempoTotal(0) {
    if (!animaciones.cargar(carpetaAssets + "/animaciones.txt")) {
        cerr << "Aviso: no se pudo leer " << carpetaAssets << "/animaciones.txt; se usan los tiempos por defecto." << endl;
    }
    if (!sprites.cargar(carpetaAssets + "/sprites.txt")) {
        cerr << "Aviso: no se pudo leer " << carpetaAssets << "/sprites.txt; se dibujan rectangulos." << endl;
    }
    for (int tipo = 0; tipo < 2; tipo++) {
        for (int color = 0; color < 8; color++) {
            hayTextura[tipo][color] = false;
            string archivo = sprites.archivoDe(static_cast<TipoVehiculo>(tipo), static_cast<Color>(color));
            if (archivo.empty()) {
                continue;
            }
            if (texturas[tipo][color].loadFromFile(carpetaAssets + "/sprites/" + archivo)) {
                // Sin suavizado para que el pixel art se vea nitido al agrandarlo.
                texturas[tipo][color].setSmooth(false);
                hayTextura[tipo][color] = true;
            } else {
                cerr << "Aviso: falta el sprite " << archivo << " (" << nombreTipo(tipo)
                     << "); se dibuja un rectangulo." << endl;
            }
        }
    }
    for (int zona = 0; zona < CANTIDAD_ZONAS_PARQUEO; zona++) {
        idZona[zona] = -1;
        pasajerosZona[zona] = 0;
    }
}

// ---------------------------------------------------------------- IVista

void CVistaSFML::mostrarEstado(const CTablero& tablero_, const CFilaEstatica& filaEstatica_,
                               const CFilaRotatoria& filaRotatoria_) {
    tablero = &tablero_;
    filaEstatica = &filaEstatica_;
    filaRotatoria = &filaRotatoria_;
    if (pendientes.empty()) {
        sincronizar();
    }
}

int CVistaSFML::leerAccion(const CTablero& tablero_) {
    tablero = &tablero_;
    abrirVentana();
    while (ventana.isOpen()) {
        while (true) {
            optional<sf::Event> evento = ventana.pollEvent();
            if (!evento.has_value()) {
                break;
            }
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
                return -1;
            }
            const sf::Event::KeyPressed* tecla = evento->getIf<sf::Event::KeyPressed>();
            if (tecla != nullptr && tecla->code == sf::Keyboard::Key::Escape) {
                ventana.close();
                return -1;
            }
            const sf::Event::MouseMoved* movimiento = evento->getIf<sf::Event::MouseMoved>();
            if (movimiento != nullptr) {
                moverMouse(ventana.mapPixelToCoords(movimiento->position));
            }
            const sf::Event::MouseButtonPressed* clic = evento->getIf<sf::Event::MouseButtonPressed>();
            if (clic != nullptr && clic->button == sf::Mouse::Button::Left) {
                // Se puede jugar aunque haya animaciones: se pregunta al modelo, no a lo dibujado.
                int idVehiculo = vehiculoEn(ventana.mapPixelToCoords(clic->position));
                if (idVehiculo != -1) {
                    return idVehiculo;
                }
            }
        }
        dibujarCuadro();
    }
    return -1;
}

void CVistaSFML::reproducirEventos(ResultadoMovimiento resultado, const vector<CEvento>& eventos) {
    int cantidadEventos = eventos.size();
    for (int i = 0; i < cantidadEventos; i++) {
        pendientes.push_back(eventos[i]);
        if (eventos[i].tipo == TipoEvento::BUS_SALE) {
            saliendo.push_back(eventos[i].idVehiculo);
        }
    }
    if (resultado == ResultadoMovimiento::BLOQUEADO) {
        mensaje = "BLOQUEADO!";
        tiempoMensaje = 1.4f;
    } else if (resultado == ResultadoMovimiento::SIN_ZONA_PARQUEO_LIBRE) {
        mensaje = "SIN ZONA LIBRE!";
        tiempoMensaje = 1.4f;
    }
}

void CVistaSFML::mostrarFinal(EstadoJuego estado) {
    terminado = true;
    estadoFinal = estado;
    if (estado == EstadoJuego::EN_CURSO) {
        if (ventana.isOpen()) {
            ventana.close();
        }
        return;
    }
    abrirVentana();
    while (ventana.isOpen()) {
        while (true) {
            optional<sf::Event> evento = ventana.pollEvent();
            if (!evento.has_value()) {
                break;
            }
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
                return;
            }
            const sf::Event::KeyPressed* tecla = evento->getIf<sf::Event::KeyPressed>();
            if (tecla != nullptr && (tecla->code == sf::Keyboard::Key::Escape ||
                                     (tecla->code == sf::Keyboard::Key::Enter && !estaAnimando()))) {
                ventana.close();
                return;
            }
            const sf::Event::MouseMoved* movimiento = evento->getIf<sf::Event::MouseMoved>();
            if (movimiento != nullptr) {
                moverMouse(ventana.mapPixelToCoords(movimiento->position));
            }
        }
        dibujarCuadro();
    }
}

// ---------------------------------------------------------------- animacion

void CVistaSFML::abrirVentana() {
    if (ventanaCreada) {
        return;
    }
    ventanaCreada = true;
    ventana.create(sf::VideoMode({ANCHO_VENTANA, ALTO_VENTANA}), "Bus Fever Party! FPOO-C++ Edition",
                   sf::Style::Titlebar | sf::Style::Close);
    ventana.setFramerateLimit(60);
    reloj.restart();
}

void CVistaSFML::dibujarCuadro() {
    float segundos = reloj.restart().asSeconds();
    // Si la ventana estuvo quieta mucho rato, no se salta la animacion de golpe.
    if (segundos > 0.1f) {
        segundos = 0.1f;
    }
    actualizar(segundos);
    dibujar(ventana);
    ventana.display();
}

void CVistaSFML::actualizar(float segundos) {
    tiempoTotal += segundos;
    if (tiempoMensaje > 0) {
        tiempoMensaje -= segundos;
    }
    if (pendientes.empty()) {
        tiempoEvento = 0;
        return;
    }

    // Si se acumulan muchos eventos (jugadas rapidas), se animan al doble de velocidad.
    float velocidad = 1;
    if (pendientes.size() > 6) {
        velocidad = 2;
    }
    tiempoEvento += segundos * velocidad;

    while (!pendientes.empty() && tiempoEvento >= duracionDe(pendientes[0])) {
        tiempoEvento -= duracionDe(pendientes[0]);
        aplicarEvento(pendientes[0]);
        pendientes.erase(pendientes.begin());
    }
    if (pendientes.empty()) {
        tiempoEvento = 0;
        sincronizar();
    }
}

void CVistaSFML::sincronizar() {
    if (tablero == nullptr || filaEstatica == nullptr || filaRotatoria == nullptr) {
        return;
    }
    saliendo.clear();
    for (int zona = 0; zona < CANTIDAD_ZONAS_PARQUEO; zona++) {
        const CVehiculo* vehiculo = tablero->getZonasParqueo()[zona].getVehiculoEstacionado();
        if (vehiculo == nullptr) {
            idZona[zona] = -1;
            pasajerosZona[zona] = 0;
        } else {
            idZona[zona] = vehiculo->getId();
            pasajerosZona[zona] = vehiculo->getPasajerosActuales();
        }
    }
    colorPuesto.clear();
    for (int i = 0; i < filaRotatoria->getCapacidad(); i++) {
        const CPasajero* pasajero = filaRotatoria->verPasajeroEn(i);
        if (pasajero == nullptr) {
            colorPuesto.push_back(-1);
        } else {
            colorPuesto.push_back(static_cast<int>(pasajero->getColor()));
        }
    }
    estaticaVisible = filaEstatica->cantidadRestante();
}

float CVistaSFML::duracionDe(const CEvento& evento) const {
    switch (evento.tipo) {
        case TipoEvento::BUS_SALE:
            return animaciones.obtener("retroceso").duracion + animaciones.obtener("salida").duracion;
        case TipoEvento::BUS_CHOCA:
            return animaciones.obtener("choque").duracion;
        case TipoEvento::BUS_PARQUEA:
        case TipoEvento::BUS_LLENO:
            return animaciones.obtener("pop").duracion;
        case TipoEvento::PASAJERO_ABORDA:
            return animaciones.obtener("abordar").duracion;
        case TipoEvento::FILA_RELLENA:
            return animaciones.obtener("llegada").duracion;
        case TipoEvento::FILA_GIRA:
            return animaciones.obtener("giro").duracion;
    }
    return 0.2f;
}

// Cambia la copia visual como lo hizo el modelo en ese paso.
void CVistaSFML::aplicarEvento(const CEvento& evento) {
    if (evento.tipo == TipoEvento::BUS_SALE) {
        int cantidadSaliendo = saliendo.size();
        for (int i = 0; i < cantidadSaliendo; i++) {
            if (saliendo[i] == evento.idVehiculo) {
                saliendo.erase(saliendo.begin() + i);
                break;
            }
        }
    } else if (evento.tipo == TipoEvento::BUS_PARQUEA) {
        idZona[evento.zona] = evento.idVehiculo;
        pasajerosZona[evento.zona] = 0;
    } else if (evento.tipo == TipoEvento::PASAJERO_ABORDA) {
        pasajerosZona[evento.zona]++;
        if (!colorPuesto.empty()) {
            colorPuesto[0] = -1;
        }
    } else if (evento.tipo == TipoEvento::FILA_RELLENA) {
        int puesto = primerPuestoVacio();
        if (puesto != -1) {
            colorPuesto[puesto] = static_cast<int>(evento.color);
        }
        estaticaVisible--;
    } else if (evento.tipo == TipoEvento::FILA_GIRA) {
        // Igual que CFilaRotatoria::girar(): todos avanzan un puesto hacia el embarque.
        int cantidadPuestos = colorPuesto.size();
        if (cantidadPuestos > 0) {
            int enEmbarque = colorPuesto[0];
            for (int i = 0; i < cantidadPuestos - 1; i++) {
                colorPuesto[i] = colorPuesto[i + 1];
            }
            colorPuesto[cantidadPuestos - 1] = enEmbarque;
        }
    } else if (evento.tipo == TipoEvento::BUS_LLENO) {
        idZona[evento.zona] = -1;
        pasajerosZona[evento.zona] = 0;
    }
}

bool CVistaSFML::animandoEvento(TipoEvento tipo) const {
    return !pendientes.empty() && pendientes[0].tipo == tipo;
}

float CVistaSFML::progresoEvento() const {
    if (pendientes.empty()) {
        return 0;
    }
    float progreso = tiempoEvento / duracionDe(pendientes[0]);
    if (progreso > 1) {
        progreso = 1;
    }
    return progreso;
}

// "Pop": al aparecer crece de 0 hasta pasarse un poco y vuelve a 1; al irse se infla y desaparece.
float CVistaSFML::escalaPop(bool apareciendo) const {
    CAnimacion pop = animaciones.obtener("pop");
    float t = CConfigAnimaciones::aplicarCurva(pop.curva, progresoEvento());
    if (apareciendo) {
        if (t < 0.6f) {
            return pop.valor * CConfigAnimaciones::aplicarCurva(Curva::SALIDA, t / 0.6f);
        }
        return pop.valor + (1 - pop.valor) * (t - 0.6f) / 0.4f;
    }
    if (t < 0.35f) {
        return 1 + (pop.valor - 1) * t / 0.35f;
    }
    return pop.valor * (1 - CConfigAnimaciones::aplicarCurva(Curva::ENTRADA, (t - 0.35f) / 0.65f));
}

void CVistaSFML::moverMouse(sf::Vector2f punto) {
    puntoMouse = punto;
}

bool CVistaSFML::estaAnimando() const {
    return !pendientes.empty();
}

// ---------------------------------------------------------------- medidas

// Celdas de 16 pixeles por un numero entero, para que los sprites no se deformen.
float CVistaSFML::tamCelda() const {
    int lado = tablero->getFilas();
    if (tablero->getColumnas() > lado) {
        lado = tablero->getColumnas();
    }
    int escala = TABLERO_LADO / (16 * lado);
    if (escala < 1) {
        escala = 1;
    }
    return 16 * escala;
}

sf::Vector2f CVistaSFML::origenTablero() const {
    float celda = tamCelda();
    return sf::Vector2f(TABLERO_X + (TABLERO_LADO - tablero->getColumnas() * celda) / 2,
                        TABLERO_Y + (TABLERO_LADO - tablero->getFilas() * celda) / 2);
}

sf::Vector2f CVistaSFML::centroEnTablero(const CVehiculo& vehiculo) const {
    float celda = tamCelda();
    sf::Vector2f origen = origenTablero();
    CPosicion posicion = vehiculo.getPosicion();
    float largo = vehiculo.getLargo();
    if (vehiculo.esHorizontal()) {
        return sf::Vector2f(origen.x + (posicion.columna + largo / 2) * celda,
                            origen.y + (posicion.fila + 0.5f) * celda);
    }
    return sf::Vector2f(origen.x + (posicion.columna + 0.5f) * celda,
                        origen.y + (posicion.fila + largo / 2) * celda);
}

// Cuanto tiene que avanzar para quedar completo por fuera del tablero.
float CVistaSFML::distanciaHastaSalir(const CVehiculo& vehiculo) const {
    CPosicion posicion = vehiculo.getPosicion();
    int largo = vehiculo.getLargo();
    int celdas = 0;
    if (vehiculo.getDireccion() == Direccion::ESTE)  celdas = tablero->getColumnas() - posicion.columna;
    if (vehiculo.getDireccion() == Direccion::OESTE) celdas = posicion.columna + largo;
    if (vehiculo.getDireccion() == Direccion::NORTE) celdas = posicion.fila + largo;
    if (vehiculo.getDireccion() == Direccion::SUR)   celdas = tablero->getFilas() - posicion.fila;
    return celdas * tamCelda();
}

int CVistaSFML::vehiculoEn(sf::Vector2f punto) const {
    if (tablero == nullptr) {
        return -1;
    }
    float celda = tamCelda();
    sf::Vector2f origen = origenTablero();
    const vector<unique_ptr<CVehiculo>>& vehiculos = tablero->getVehiculos();
    int cantidadVehiculos = vehiculos.size();
    for (int i = 0; i < cantidadVehiculos; i++) {
        const CVehiculo& vehiculo = *vehiculos[i];
        if (!vehiculo.estaEnTablero()) {
            continue;
        }
        CPosicion posicion = vehiculo.getPosicion();
        float ancho = celda;
        float alto = celda;
        if (vehiculo.esHorizontal()) {
            ancho = vehiculo.getLargo() * celda;
        } else {
            alto = vehiculo.getLargo() * celda;
        }
        float x = origen.x + posicion.columna * celda;
        float y = origen.y + posicion.fila * celda;
        if (punto.x >= x && punto.x < x + ancho && punto.y >= y && punto.y < y + alto) {
            return vehiculo.getId();
        }
    }
    return -1;
}

bool CVistaSFML::estaSaliendo(int idVehiculo) const {
    int cantidadSaliendo = saliendo.size();
    for (int i = 0; i < cantidadSaliendo; i++) {
        if (saliendo[i] == idVehiculo) {
            return true;
        }
    }
    return false;
}

sf::Vector2f CVistaSFML::centroZona(int zona) const {
    return sf::Vector2f(ZONAS_X + zona * ZONA_PASO + ZONA_ANCHO / 2, ZONAS_Y + 100);
}

// El puesto 0 (embarque) queda abajo; desplazamiento va de 0 a 1 mientras el anillo gira un puesto.
sf::Vector2f CVistaSFML::centroPuesto(int puesto, float desplazamiento) const {
    float paso = 360.0f / colorPuesto.size();
    float angulo = (90 + (puesto - desplazamiento) * paso) * PI / 180;
    float radio = (RADIO_ADENTRO + RADIO_AFUERA) / 2;
    return sf::Vector2f(ANILLO_X + radio * cos(angulo), ANILLO_Y + radio * sin(angulo));
}

int CVistaSFML::primerPuestoVacio() const {
    int cantidadPuestos = colorPuesto.size();
    for (int i = 0; i < cantidadPuestos; i++) {
        if (colorPuesto[i] == -1) {
            return i;
        }
    }
    return -1;
}

// ---------------------------------------------------------------- dibujo

void CVistaSFML::dibujar(sf::RenderTarget& destino) const {
    destino.clear(FONDO);
    CFuentePixel::dibujar(destino, "BUS FEVER PARTY!", 44, 32, 5, oscurecer(ACENTO, 0.6f));
    CFuentePixel::dibujar(destino, "BUS FEVER PARTY!", 40, 28, 5, ACENTO);
    CFuentePixel::dibujar(destino, "FPOO-C++ EDITION", 40, 72, 2, TEXTO_SUAVE);
    if (tablero == nullptr || filaEstatica == nullptr || filaRotatoria == nullptr) {
        return;
    }
    dibujarTablero(destino);
    dibujarAnillo(destino);
    dibujarZonas(destino);
    dibujarFilaEstatica(destino);
    dibujarPasajeroViajando(destino);
    dibujarAvisos(destino);
}

void CVistaSFML::dibujarVehiculo(sf::RenderTarget& destino, const CVehiculo& vehiculo, Direccion direccion,
                                 sf::Vector2f centro, float tamCuadro, float escala, float inclinacion,
                                 sf::Color tinte) const {
    // Los sprites miran al ESTE: se mueven al centro, se inclinan, se agrandan y se giran segun la direccion.
    sf::Transform transformacion;
    transformacion.translate(centro);
    transformacion.rotate(sf::degrees(inclinacion));
    transformacion.scale({escala, escala});
    if (direccion == Direccion::SUR) {
        transformacion.rotate(sf::degrees(90));
    } else if (direccion == Direccion::NORTE) {
        transformacion.rotate(sf::degrees(-90));
    } else if (direccion == Direccion::OESTE) {
        transformacion.scale({-1, 1});  // espejo
    }
    sf::RenderStates estados;
    estados.transform = transformacion;

    int largo = vehiculo.getLargo();
    int tipo = static_cast<int>(vehiculo.getTipo());
    int color = static_cast<int>(vehiculo.getColor());

    // Si falta el PNG se dibuja un rectangulo de reserva con su color.
    if (!hayTextura[tipo][color]) {
        sf::RectangleShape cuerpo({largo * tamCuadro - 6, tamCuadro - 10});
        cuerpo.setOrigin(cuerpo.getSize() / 2.0f);
        cuerpo.setFillColor(colorDe(vehiculo.getColor()) * tinte);
        cuerpo.setOutlineThickness(3);
        cuerpo.setOutlineColor(oscurecer(colorDe(vehiculo.getColor()), 0.6f) * tinte);
        destino.draw(cuerpo, estados);
        sf::RectangleShape frente({tamCuadro / 6, tamCuadro - 18});
        frente.setOrigin(frente.getSize() / 2.0f);
        frente.setPosition({largo * tamCuadro / 2 - tamCuadro / 4, 0});
        frente.setFillColor(sf::Color(255, 236, 140) * tinte);
        destino.draw(frente, estados);
    }

    for (int i = 0; i < largo && hayTextura[tipo][color]; i++) {
        // Cuadros del PNG: 0 completo, 1 cola, 2 medio, 3 frente.
        int cuadro = 2;
        if (largo == 1) {
            cuadro = 0;
        } else if (i == 0) {
            cuadro = 1;
        } else if (i == largo - 1) {
            cuadro = 3;
        }
        sf::Sprite pedazo(texturas[tipo][color], sf::IntRect({cuadro * 16, 0}, {16, 16}));
        pedazo.setOrigin({8, 8});
        pedazo.setScale({tamCuadro / 16, tamCuadro / 16});
        pedazo.setPosition({(i - largo / 2.0f + 0.5f) * tamCuadro, 0});
        pedazo.setColor(tinte);
        destino.draw(pedazo, estados);
    }

    // Flecha en el techo hacia donde sale (sin girar, apunta al ESTE como el sprite).
    float punta = tamCuadro * 0.2f;
    sf::ConvexShape flecha(3);
    flecha.setPoint(0, {punta, 0});
    flecha.setPoint(1, {-punta * 0.6f, -punta});
    flecha.setPoint(2, {-punta * 0.6f, punta});
    flecha.setFillColor(sf::Color(255, 255, 255, 220) * tinte);
    flecha.setOutlineThickness(2);
    flecha.setOutlineColor(sf::Color(20, 16, 40, 170));
    destino.draw(flecha, estados);
}

void CVistaSFML::dibujarTablero(sf::RenderTarget& destino) const {
    float celda = tamCelda();
    sf::Vector2f origen = origenTablero();
    float ancho = tablero->getColumnas() * celda;
    float alto = tablero->getFilas() * celda;

    sf::RectangleShape marco({ancho + 16, alto + 16});
    marco.setPosition({origen.x - 8, origen.y - 8});
    marco.setFillColor(PANEL);
    marco.setOutlineThickness(3);
    marco.setOutlineColor(BORDE);
    destino.draw(marco);

    for (int fila = 0; fila < tablero->getFilas(); fila++) {
        for (int columna = 0; columna < tablero->getColumnas(); columna++) {
            sf::RectangleShape casilla({celda, celda});
            casilla.setPosition({origen.x + columna * celda, origen.y + fila * celda});
            if ((fila + columna) % 2 == 0) {
                casilla.setFillColor(CELDA_A);
            } else {
                casilla.setFillColor(CELDA_B);
            }
            destino.draw(casilla);
        }
    }

    // Recorte: lo que sale del tablero desaparece en el borde en vez de pasar por encima del resto.
    sf::Vector2f tamDestino(destino.getSize());
    sf::View vistaRecortada = destino.getDefaultView();
    vistaRecortada.setScissor(sf::FloatRect({(origen.x - 8) / tamDestino.x, (origen.y - 8) / tamDestino.y},
                                            {(ancho + 16) / tamDestino.x, (alto + 16) / tamDestino.y}));
    destino.setView(vistaRecortada);

    int idBajoMouse = vehiculoEn(puntoMouse);
    const CVehiculo* resaltado = nullptr;
    const vector<unique_ptr<CVehiculo>>& vehiculos = tablero->getVehiculos();
    int cantidadVehiculos = vehiculos.size();
    for (int i = 0; i < cantidadVehiculos; i++) {
        const CVehiculo& vehiculo = *vehiculos[i];
        if (!vehiculo.estaEnTablero() && !estaSaliendo(vehiculo.getId())) {
            continue;
        }
        if (vehiculo.getId() == idBajoMouse) {
            resaltado = &vehiculo;  // se dibuja de ultimo, encima de los demas
            continue;
        }

        // avance = pixeles que se mueve hacia donde apunta (negativo = hacia atras).
        float avance = 0;
        sf::Color tinte = sf::Color::White;
        bool esDeEsteVehiculo = !pendientes.empty() && pendientes[0].idVehiculo == vehiculo.getId();
        if (esDeEsteVehiculo && animandoEvento(TipoEvento::BUS_SALE)) {
            CAnimacion atras = animaciones.obtener("retroceso");
            CAnimacion sale = animaciones.obtener("salida");
            float retroceso = atras.valor * celda;
            if (tiempoEvento < atras.duracion) {
                avance = -retroceso * CConfigAnimaciones::aplicarCurva(atras.curva, tiempoEvento / atras.duracion);
            } else {
                float t = (tiempoEvento - atras.duracion) / sale.duracion;
                avance = -retroceso + (distanciaHastaSalir(vehiculo) + retroceso) *
                                          CConfigAnimaciones::aplicarCurva(sale.curva, t);
            }
        } else if (esDeEsteVehiculo && animandoEvento(TipoEvento::BUS_CHOCA)) {
            // Tiembla hacia adelante y hacia atras, cada vez menos.
            CAnimacion choque = animaciones.obtener("choque");
            float t = progresoEvento();
            avance = choque.valor * celda * sin(t * PI * 3) * (1 - t);
            tinte = sf::Color(255, 150, 150);
        }

        sf::Vector2f centro = centroEnTablero(vehiculo);
        if (vehiculo.getDireccion() == Direccion::ESTE)  centro.x += avance;
        if (vehiculo.getDireccion() == Direccion::OESTE) centro.x -= avance;
        if (vehiculo.getDireccion() == Direccion::SUR)   centro.y += avance;
        if (vehiculo.getDireccion() == Direccion::NORTE) centro.y -= avance;
        dibujarVehiculo(destino, vehiculo, vehiculo.getDireccion(), centro, celda, 1, 0, tinte);
    }

    if (resaltado != nullptr) {
        // Bajo el mouse: un poco mas grande y bamboleandose.
        float inclinacion = 3 * sin(tiempoTotal * 8);
        dibujarVehiculo(destino, *resaltado, resaltado->getDireccion(), centroEnTablero(*resaltado), celda,
                        1.08f, inclinacion, sf::Color::White);
    }
    destino.setView(destino.getDefaultView());
}

void CVistaSFML::dibujarSector(sf::RenderTarget& destino, float anguloCentro, float ancho,
                               float radioAdentro, float radioAfuera, sf::Color color) const {
    sf::VertexArray franja(sf::PrimitiveType::TriangleStrip);
    int pasos = 16;
    for (int k = 0; k <= pasos; k++) {
        float angulo = (anguloCentro - ancho / 2 + ancho * k / pasos) * PI / 180;
        franja.append(sf::Vertex{{ANILLO_X + radioAfuera * cos(angulo), ANILLO_Y + radioAfuera * sin(angulo)}, color});
        franja.append(sf::Vertex{{ANILLO_X + radioAdentro * cos(angulo), ANILLO_Y + radioAdentro * sin(angulo)}, color});
    }
    destino.draw(franja);
}

void CVistaSFML::dibujarPasajero(sf::RenderTarget& destino, sf::Vector2f centro, float radio, sf::Color color) const {
    sf::CircleShape cuerpo(radio);
    cuerpo.setOrigin({radio, radio});
    cuerpo.setPosition(centro);
    cuerpo.setFillColor(color);
    cuerpo.setOutlineThickness(3);
    cuerpo.setOutlineColor(oscurecer(color, 0.6f));
    destino.draw(cuerpo);
    sf::CircleShape brillo(radio / 3);
    brillo.setOrigin({radio / 3, radio / 3});
    brillo.setPosition({centro.x - radio / 3, centro.y - radio / 3});
    brillo.setFillColor(aclarar(color, 0.5f));
    destino.draw(brillo);
}

void CVistaSFML::dibujarAnillo(sf::RenderTarget& destino) const {
    CFuentePixel::dibujarCentrado(destino, "FILA ROTATORIA", ANILLO_X, 105, 2, TEXTO_SUAVE);
    int cantidadPuestos = colorPuesto.size();
    if (cantidadPuestos == 0) {
        return;
    }
    float paso = 360.0f / cantidadPuestos;
    float desplazamiento = 0;
    if (animandoEvento(TipoEvento::FILA_GIRA)) {
        desplazamiento = CConfigAnimaciones::aplicarCurva(animaciones.obtener("giro").curva, progresoEvento());
    }

    // Si el mouse esta sobre un vehiculo, se resaltan los pasajeros de su color.
    int colorResaltado = -1;
    int primeroResaltado = -1;
    int idBajoMouse = vehiculoEn(puntoMouse);
    if (idBajoMouse != -1) {
        colorResaltado = static_cast<int>(tablero->obtenerVehiculoPorId(idBajoMouse)->getColor());
        for (int i = 0; i < cantidadPuestos; i++) {
            if (colorPuesto[i] == colorResaltado) {
                primeroResaltado = i;
                break;
            }
        }
    }

    int puestoLlegando = -1;
    if (animandoEvento(TipoEvento::FILA_RELLENA)) {
        puestoLlegando = primerPuestoVacio();
    }

    for (int i = 0; i < cantidadPuestos; i++) {
        float angulo = 90 + (i - desplazamiento) * paso;
        int color = colorPuesto[i];
        // El que esta abordando o llegando se dibuja aparte, viajando.
        if ((i == 0 && animandoEvento(TipoEvento::PASAJERO_ABORDA)) || i == puestoLlegando) {
            color = -1;
        }
        if (color != -1 && color == colorResaltado) {
            float pulso = 2 * sin(tiempoTotal * 6);
            if (i == primeroResaltado) {
                dibujarSector(destino, angulo, paso, RADIO_ADENTRO - 6, RADIO_AFUERA + 14 + pulso, ACENTO);
            } else {
                dibujarSector(destino, angulo, paso - 2, RADIO_ADENTRO - 3, RADIO_AFUERA + 6, TEXTO);
            }
        }
        if (color == -1) {
            dibujarSector(destino, angulo, paso - 4, RADIO_ADENTRO, RADIO_AFUERA, VACIO);
        } else {
            sf::Color base = colorDe(static_cast<Color>(color));
            dibujarSector(destino, angulo, paso - 4, RADIO_ADENTRO, RADIO_AFUERA, oscurecer(base, 0.35f));
            dibujarSector(destino, angulo, paso - 4, RADIO_ADENTRO + 6, RADIO_AFUERA, base);
            dibujarSector(destino, angulo, paso - 4, RADIO_AFUERA - 8, RADIO_AFUERA, aclarar(base, 0.35f));
        }
    }

    // Muesca fija que marca el embarque (puesto 0, abajo).
    sf::ConvexShape muesca(3);
    muesca.setPoint(0, {ANILLO_X, ANILLO_Y + RADIO_AFUERA + 4});
    muesca.setPoint(1, {ANILLO_X - 11, ANILLO_Y + RADIO_AFUERA + 20});
    muesca.setPoint(2, {ANILLO_X + 11, ANILLO_Y + RADIO_AFUERA + 20});
    muesca.setFillColor(ACENTO);
    destino.draw(muesca);
    CFuentePixel::dibujarCentrado(destino, "EMBARQUE", ANILLO_X, ANILLO_Y + RADIO_AFUERA + 26, 2, ACENTO);

    int faltan = estaticaVisible;
    for (int i = 0; i < cantidadPuestos; i++) {
        if (colorPuesto[i] != -1) {
            faltan++;
        }
    }
    CFuentePixel::dibujarCentrado(destino, "FALTAN", ANILLO_X, ANILLO_Y - 26, 2, TEXTO_SUAVE);
    CFuentePixel::dibujarCentrado(destino, to_string(faltan), ANILLO_X, ANILLO_Y - 6, 5, TEXTO);
}

void CVistaSFML::dibujarZonas(sf::RenderTarget& destino) const {
    for (int zona = 0; zona < CANTIDAD_ZONAS_PARQUEO; zona++) {
        float x = ZONAS_X + zona * ZONA_PASO;
        sf::RectangleShape puesto({ZONA_ANCHO, ZONA_ALTO});
        puesto.setPosition({x, ZONAS_Y});
        puesto.setFillColor(PANEL);
        puesto.setOutlineThickness(3);
        puesto.setOutlineColor(BORDE);
        destino.draw(puesto);
        CFuentePixel::dibujarCentrado(destino, "ZONA " + to_string(zona + 1), x + ZONA_ANCHO / 2, ZONAS_Y + 10, 2,
                                      TEXTO_SUAVE);

        int idVehiculo = idZona[zona];
        int pasajeros = pasajerosZona[zona];
        float escala = 1;
        bool eventoDeEstaZona = !pendientes.empty() && pendientes[0].zona == zona;
        if (eventoDeEstaZona && animandoEvento(TipoEvento::BUS_PARQUEA)) {
            idVehiculo = pendientes[0].idVehiculo;
            pasajeros = 0;
            escala = escalaPop(true);
        } else if (eventoDeEstaZona && animandoEvento(TipoEvento::BUS_LLENO)) {
            escala = escalaPop(false);
        }

        const CVehiculo* vehiculo = nullptr;
        if (idVehiculo != -1) {
            vehiculo = tablero->obtenerVehiculoPorId(idVehiculo);
        }
        if (vehiculo == nullptr) {
            CFuentePixel::dibujarCentrado(destino, "LIBRE", x + ZONA_ANCHO / 2, ZONAS_Y + 94, 2, VACIO);
            continue;
        }
        // En la zona siempre mira al NORTE.
        dibujarVehiculo(destino, *vehiculo, Direccion::NORTE, centroZona(zona), CUADRO_EN_ZONA, escala, 0,
                        sf::Color::White);

        // Barra de asientos: un segmento por asiento, del color del vehiculo si ya esta ocupado.
        int capacidad = vehiculo->getCapacidadMaxima();
        float anchoBarra = ZONA_ANCHO - 16;
        float anchoSegmento = (anchoBarra - (capacidad - 1) * 3) / capacidad;
        for (int asiento = 0; asiento < capacidad; asiento++) {
            sf::RectangleShape segmento({anchoSegmento, 10});
            segmento.setPosition({x + 8 + asiento * (anchoSegmento + 3), ZONAS_Y + ZONA_ALTO - 22});
            if (asiento < pasajeros) {
                segmento.setFillColor(colorDe(vehiculo->getColor()));
            } else {
                segmento.setFillColor(VACIO);
            }
            destino.draw(segmento);
        }
    }
}

void CVistaSFML::dibujarFilaEstatica(sf::RenderTarget& destino) const {
    CFuentePixel::dibujar(destino, "EN ESPERA: " + to_string(estaticaVisible), 40, 618, 3, TEXTO);
    if (estaticaVisible == 0) {
        return;
    }
    CFuentePixel::dibujar(destino, "SIGUIENTE", 296, 622, 2, TEXTO_SUAVE);
    // Mientras se anima no se sabe cual sigue (el modelo ya va adelante): se muestra gris.
    sf::Color color = VACIO;
    if (pendientes.empty() && filaEstatica->verPrimero() != nullptr) {
        color = colorDe(filaEstatica->verPrimero()->getColor());
    }
    dibujarPasajero(destino, {SIGUIENTE_X, SIGUIENTE_Y}, 11, color);
}

void CVistaSFML::dibujarPasajeroViajando(sf::RenderTarget& destino) const {
    if (animandoEvento(TipoEvento::PASAJERO_ABORDA)) {
        float t = CConfigAnimaciones::aplicarCurva(animaciones.obtener("abordar").curva, progresoEvento());
        sf::Vector2f desde = centroPuesto(0, 0);
        sf::Vector2f hasta = centroZona(pendientes[0].zona);
        dibujarPasajero(destino, mezclar(desde, hasta, t), 12 * (1 - 0.4f * t), colorDe(pendientes[0].color));
    } else if (animandoEvento(TipoEvento::FILA_RELLENA)) {
        int puesto = primerPuestoVacio();
        if (puesto == -1) {
            return;
        }
        CAnimacion llegada = animaciones.obtener("llegada");
        float t = CConfigAnimaciones::aplicarCurva(llegada.curva, progresoEvento());
        sf::Vector2f desde(SIGUIENTE_X, SIGUIENTE_Y);
        float radio = 11 * (1 + (llegada.valor - 1) * sin(t * PI));
        dibujarPasajero(destino, mezclar(desde, centroPuesto(puesto, 0), t), radio, colorDe(pendientes[0].color));
    }
}

void CVistaSFML::dibujarAvisos(sf::RenderTarget& destino) const {
    CFuentePixel::dibujar(destino, "CLIC: SACAR VEHICULO   ESC: SALIR", ZONAS_X, 650, 2, TEXTO_SUAVE);

    if (tiempoMensaje > 0) {
        float opacidad = 1;
        if (tiempoMensaje < 0.3f) {
            opacidad = tiempoMensaje / 0.3f;
        }
        float ancho = CFuentePixel::ancho(mensaje, 4) + 40;
        sf::RectangleShape caja({ancho, 60});
        caja.setOrigin({ancho / 2, 30});
        caja.setPosition({TABLERO_X + TABLERO_LADO / 2, TABLERO_Y + TABLERO_LADO / 2});
        caja.setFillColor(sf::Color(20, 16, 40, 230 * opacidad));
        caja.setOutlineThickness(3);
        caja.setOutlineColor(sf::Color(ALERTA.r, ALERTA.g, ALERTA.b, 255 * opacidad));
        destino.draw(caja);
        CFuentePixel::dibujarCentrado(destino, mensaje, TABLERO_X + TABLERO_LADO / 2, TABLERO_Y + TABLERO_LADO / 2 - 14,
                                      4, sf::Color(ALERTA.r, ALERTA.g, ALERTA.b, 255 * opacidad));
    }

    // El cartel final sale cuando terminan las animaciones del ultimo turno.
    if (terminado && estadoFinal != EstadoJuego::EN_CURSO && pendientes.empty()) {
        sf::RectangleShape velo({(float)ANCHO_VENTANA, (float)ALTO_VENTANA});
        velo.setFillColor(sf::Color(12, 10, 28, 200));
        destino.draw(velo);
        string titulo = "GANASTE!";
        sf::Color color = ACENTO;
        if (estadoFinal == EstadoJuego::PERDIDO) {
            titulo = "PERDISTE";
            color = ALERTA;
        }
        float salto = -fabs(sin(tiempoTotal * 3)) * 12;
        CFuentePixel::dibujarCentrado(destino, titulo, ANCHO_VENTANA / 2 + 6, 236 + salto + 6, 10, oscurecer(color, 0.6f));
        CFuentePixel::dibujarCentrado(destino, titulo, ANCHO_VENTANA / 2, 236 + salto, 10, color);
        CFuentePixel::dibujarCentrado(destino, "ENTER O ESC PARA SALIR", ANCHO_VENTANA / 2, 360, 3, TEXTO);
    }
}
