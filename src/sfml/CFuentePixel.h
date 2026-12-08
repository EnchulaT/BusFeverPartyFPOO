/**
 * @file CFuentePixel.h
 * @brief Letras pixel art dibujadas con cuadritos (no necesita archivos de fuente).
 *
 * Estandar CRC:
 *   Clase: CFuentePixel
 *   Responsabilidades:
 *     - Dibujar texto en mayusculas con letras de 5x7 pixeles, para que el juego
 *       no dependa de un archivo .ttf y se vea igual en cualquier computador.
 *   Colaboradores:
 *     - CVistaSFML: escribe con ella todos los textos.
 *
 * Solo trae A-Z, 0-9 y algunos signos (! ? : . , - + / ( ) %). Las minusculas se
 * dibujan como mayusculas y lo desconocido como espacio. Sin tildes.
 */
#ifndef _CFUENTEPIXEL_H_
#define _CFUENTEPIXEL_H_
#include <string>
#include <SFML/Graphics.hpp>
using namespace std;

class CFuentePixel
{
  public:
    /**
     * @brief Dibuja un texto.
     * @param destino Ventana o imagen donde se dibuja.
     * @param texto Lo que se escribe.
     * @param x Borde izquierdo.
     * @param y Borde de arriba.
     * @param tamPixel Tamano de cada cuadrito (1 = letras de 5x7).
     * @param color Color de las letras.
     */
    static void dibujar(sf::RenderTarget& destino, const string& texto, float x, float y,
                        float tamPixel, sf::Color color);

    /// @return Cuanto mide de ancho el texto con ese tamano de cuadrito.
    static float ancho(const string& texto, float tamPixel);

    /// Igual que dibujar(), pero centrado en x.
    static void dibujarCentrado(sf::RenderTarget& destino, const string& texto, float centroX, float y,
                                float tamPixel, sf::Color color);
};

#endif
