/**
 * @file CVistaSFML.h
 * @brief Vista grafica del juego con SFML 3 (punto extra). Se compila con "make sfml".
 *
 * Estandar CRC:
 *   Clase: CVistaSFML (implementa IVista)
 *   Responsabilidades:
 *     - Abrir la ventana y dibujar el tablero, la fila rotatoria (un anillo),
 *       las 4 zonas de parqueo y la fila estatica.
 *     - Leer el clic del jugador sobre un vehiculo.
 *     - Animar en orden los eventos de cada turno.
 *   Colaboradores:
 *     - CControladorJuego: la usa a traves de IVista, sin saber que es SFML.
 *     - CTablero, CFilaEstatica, CFilaRotatoria: los lee, nunca los cambia.
 *     - CConfigSprites y CConfigAnimaciones: dicen que PNG y que tiempos usar.
 *     - CFuentePixel: escribe los textos.
 *
 * COMO SE ANIMA:
 *   Cuando llegan los eventos del turno el modelo YA cambio. Por eso la vista
 *   guarda una "copia visual" (que hay en cada zona, en el anillo y cuantos
 *   esperan) y le aplica los eventos uno por uno, cada uno con su animacion.
 *   Cuando ya no quedan eventos, la copia se vuelve a tomar del modelo.
 */
#ifndef _CVISTASFML_H_
#define _CVISTASFML_H_
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "IVista.h"
#include "CConfigAnimaciones.h"
#include "CConfigSprites.h"
using namespace std;

class CVistaSFML : public IVista
{
  private:
    string carpetaAssets;            ///< donde estan los .txt y la carpeta sprites/
    CConfigAnimaciones animaciones;  ///< tiempos de assets/animaciones.txt
    CConfigSprites sprites;          ///< PNG de assets/sprites.txt
    sf::Texture texturas[2][8];      ///< [tipo][color] de cada vehiculo
    bool hayTextura[2][8];           ///< false si el PNG no cargo (se dibuja un rectangulo)

    sf::RenderWindow ventana;  ///< se abre la primera vez que se necesita
    bool ventanaCreada;        ///< para no volver a abrirla si el jugador la cerro
    sf::Clock reloj;           ///< mide el tiempo entre un cuadro y el siguiente

    const CTablero* tablero;              ///< modelo (solo lectura)
    const CFilaEstatica* filaEstatica;    ///< modelo (solo lectura)
    const CFilaRotatoria* filaRotatoria;  ///< modelo (solo lectura)

    vector<CEvento> pendientes;  ///< eventos que faltan por animar; el primero es el que se anima
    float tiempoEvento;          ///< segundos que lleva el primer evento pendiente
    vector<int> saliendo;        ///< ids que ya salieron en el modelo pero aun se ven en el tablero
    int idZona[CANTIDAD_ZONAS_PARQUEO];         ///< copia visual: vehiculo en cada zona (-1 libre)
    int pasajerosZona[CANTIDAD_ZONAS_PARQUEO];  ///< copia visual: pasajeros de cada zona
    vector<int> colorPuesto;     ///< copia visual del anillo: color de cada puesto (-1 vacio)
    int estaticaVisible;         ///< copia visual: cuantos esperan en la fila estatica

    string mensaje;           ///< aviso corto (por ejemplo "BLOQUEADO!")
    float tiempoMensaje;      ///< segundos que le quedan al aviso
    bool terminado;           ///< true cuando se llamo mostrarFinal()
    EstadoJuego estadoFinal;  ///< lo que llego a mostrarFinal()
    sf::Vector2f puntoMouse;  ///< donde esta el mouse
    float tiempoTotal;        ///< segundos desde que empezo (para el bamboleo)

    void abrirVentana();
    void dibujarCuadro();
    void sincronizar();
    float duracionDe(const CEvento& evento) const;
    void aplicarEvento(const CEvento& evento);
    bool animandoEvento(TipoEvento tipo) const;
    float progresoEvento() const;
    float escalaPop(bool apareciendo) const;

    float tamCelda() const;
    sf::Vector2f origenTablero() const;
    sf::Vector2f centroEnTablero(const CVehiculo& vehiculo) const;
    float distanciaHastaSalir(const CVehiculo& vehiculo) const;
    int vehiculoEn(sf::Vector2f punto) const;
    bool estaSaliendo(int idVehiculo) const;
    sf::Vector2f centroZona(int zona) const;
    sf::Vector2f centroPuesto(int puesto, float desplazamiento) const;
    int primerPuestoVacio() const;

    void dibujarVehiculo(sf::RenderTarget& destino, const CVehiculo& vehiculo, Direccion direccion,
                         sf::Vector2f centro, float tamCuadro, float escala, float inclinacion,
                         sf::Color tinte) const;
    void dibujarSector(sf::RenderTarget& destino, float anguloCentro, float ancho,
                       float radioAdentro, float radioAfuera, sf::Color color) const;
    void dibujarPasajero(sf::RenderTarget& destino, sf::Vector2f centro, float radio, sf::Color color) const;
    void dibujarTablero(sf::RenderTarget& destino) const;
    void dibujarAnillo(sf::RenderTarget& destino) const;
    void dibujarZonas(sf::RenderTarget& destino) const;
    void dibujarFilaEstatica(sf::RenderTarget& destino) const;
    void dibujarPasajeroViajando(sf::RenderTarget& destino) const;
    void dibujarAvisos(sf::RenderTarget& destino) const;

  public:
    /**
     * @brief Carga las configuraciones y los sprites. No abre la ventana todavia.
     * @param carpetaAssets Carpeta con animaciones.txt, sprites.txt y sprites/.
     *        Si algo falta avisa por consola y sigue con valores por defecto.
     */
    explicit CVistaSFML(const string& carpetaAssets);

    /// Guarda el modelo para dibujarlo. Si no hay animaciones pendientes, copia su estado.
    void mostrarEstado(const CTablero& tablero, const CFilaEstatica& filaEstatica,
                       const CFilaRotatoria& filaRotatoria) override;

    /// Dibuja cuadros hasta que el jugador haga clic en un vehiculo (devuelve su id) o cierre (-1).
    int leerAccion(const CTablero& tablero) override;

    /// Pone los eventos en la cola de animacion y un aviso si el vehiculo no se pudo mover.
    void reproducirEventos(ResultadoMovimiento resultado, const vector<CEvento>& eventos) override;

    /// Termina las animaciones y muestra GANASTE o PERDISTE hasta que se cierre la ventana.
    void mostrarFinal(EstadoJuego estado) override;

    /**
     * @brief Avanza las animaciones.
     * @param segundos Tiempo desde el cuadro anterior.
     */
    void actualizar(float segundos);

    /**
     * @brief Dibuja todo el juego. Es publico para poder dibujar en una imagen
     *        (sf::RenderTexture) y revisar la vista sin abrir ventana.
     * @param destino Ventana o imagen donde se dibuja.
     */
    void dibujar(sf::RenderTarget& destino) const;

    /// @param punto Nueva posicion del mouse (para resaltar el vehiculo de abajo).
    void moverMouse(sf::Vector2f punto);

    /// @return true si todavia quedan eventos por animar.
    bool estaAnimando() const;
};

#endif
