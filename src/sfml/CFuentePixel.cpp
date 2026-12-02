#include "CFuentePixel.h"

struct CLetra {
    char letra;
    const char* filas[7];
};

static const CLetra LETRAS[] = {
    {'A', {" ### ", "#   #", "#   #", "#####", "#   #", "#   #", "#   #"}},
    {'B', {"#### ", "#   #", "#   #", "#### ", "#   #", "#   #", "#### "}},
    {'C', {" ### ", "#   #", "#    ", "#    ", "#    ", "#   #", " ### "}},
    {'D', {"#### ", "#   #", "#   #", "#   #", "#   #", "#   #", "#### "}},
    {'E', {"#####", "#    ", "#    ", "#### ", "#    ", "#    ", "#####"}},
    {'F', {"#####", "#    ", "#    ", "#### ", "#    ", "#    ", "#    "}},
    {'G', {" ### ", "#   #", "#    ", "# ###", "#   #", "#   #", " ####"}},
    {'H', {"#   #", "#   #", "#   #", "#####", "#   #", "#   #", "#   #"}},
    {'I', {" ### ", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", " ### "}},
    {'J', {"  ###", "   # ", "   # ", "   # ", "   # ", "#  # ", " ##  "}},
    {'K', {"#   #", "#  # ", "# #  ", "##   ", "# #  ", "#  # ", "#   #"}},
    {'L', {"#    ", "#    ", "#    ", "#    ", "#    ", "#    ", "#####"}},
    {'M', {"#   #", "## ##", "# # #", "# # #", "#   #", "#   #", "#   #"}},
    {'N', {"#   #", "##  #", "# # #", "#  ##", "#   #", "#   #", "#   #"}},
    {'O', {" ### ", "#   #", "#   #", "#   #", "#   #", "#   #", " ### "}},
    {'P', {"#### ", "#   #", "#   #", "#### ", "#    ", "#    ", "#    "}},
    {'Q', {" ### ", "#   #", "#   #", "#   #", "# # #", "#  # ", " ## #"}},
    {'R', {"#### ", "#   #", "#   #", "#### ", "# #  ", "#  # ", "#   #"}},
    {'S', {" ####", "#    ", "#    ", " ### ", "    #", "    #", "#### "}},
    {'T', {"#####", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "  #  "}},
    {'U', {"#   #", "#   #", "#   #", "#   #", "#   #", "#   #", " ### "}},
    {'V', {"#   #", "#   #", "#   #", "#   #", "#   #", " # # ", "  #  "}},
    {'W', {"#   #", "#   #", "#   #", "# # #", "# # #", "# # #", " # # "}},
    {'X', {"#   #", "#   #", " # # ", "  #  ", " # # ", "#   #", "#   #"}},
    {'Y', {"#   #", "#   #", " # # ", "  #  ", "  #  ", "  #  ", "  #  "}},
    {'Z', {"#####", "    #", "   # ", "  #  ", " #   ", "#    ", "#####"}},
    {'0', {" ### ", "#   #", "#  ##", "# # #", "##  #", "#   #", " ### "}},
    {'1', {"  #  ", " ##  ", "  #  ", "  #  ", "  #  ", "  #  ", " ### "}},
    {'2', {" ### ", "#   #", "    #", "   # ", "  #  ", " #   ", "#####"}},
    {'3', {"#### ", "    #", "    #", " ### ", "    #", "    #", "#### "}},
    {'4', {"   # ", "  ## ", " # # ", "#  # ", "#####", "   # ", "   # "}},
    {'5', {"#####", "#    ", "#### ", "    #", "    #", "#   #", " ### "}},
    {'6', {" ### ", "#    ", "#    ", "#### ", "#   #", "#   #", " ### "}},
    {'7', {"#####", "    #", "   # ", "  #  ", " #   ", " #   ", " #   "}},
    {'8', {" ### ", "#   #", "#   #", " ### ", "#   #", "#   #", " ### "}},
    {'9', {" ### ", "#   #", "#   #", " ####", "    #", "    #", " ### "}},
    {'!', {"  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "     ", "  #  "}},
    {'?', {" ### ", "#   #", "    #", "   # ", "  #  ", "     ", "  #  "}},
    {':', {"     ", "  #  ", "     ", "     ", "     ", "  #  ", "     "}},
    {'.', {"     ", "     ", "     ", "     ", "     ", "     ", "  #  "}},
    {',', {"     ", "     ", "     ", "     ", "     ", "  #  ", " #   "}},
    {'-', {"     ", "     ", "     ", "#####", "     ", "     ", "     "}},
    {'+', {"     ", "  #  ", "  #  ", "#####", "  #  ", "  #  ", "     "}},
    {'/', {"    #", "    #", "   # ", "  #  ", " #   ", "#    ", "#    "}},
    {'(', {"   # ", "  #  ", " #   ", " #   ", " #   ", "  #  ", "   # "}},
    {')', {" #   ", "  #  ", "   # ", "   # ", "   # ", "  #  ", " #   "}},
    {'%', {"##  #", "##  #", "   # ", "  #  ", " #   ", "#  ##", "#  ##"}},
};

// Cada letra ocupa 5 cuadritos de ancho mas 1 de separacion.
const int ANCHO_LETRA = 6;

static const CLetra* buscarLetra(char letra) {
    if (letra >= 'a' && letra <= 'z') {
        letra = letra - 'a' + 'A';
    }
    int cantidadLetras = sizeof(LETRAS) / sizeof(LETRAS[0]);
    for (int i = 0; i < cantidadLetras; i++) {
        if (LETRAS[i].letra == letra) {
            return &LETRAS[i];
        }
    }
    return nullptr;
}

void CFuentePixel::dibujar(sf::RenderTarget& destino, const string& texto, float x, float y,
                           float tamPixel, sf::Color color) {
    // Todos los cuadritos van en una sola lista de triangulos: se dibujan de una vez.
    sf::VertexArray cuadritos(sf::PrimitiveType::Triangles);
    int cantidadLetras = texto.size();
    for (int i = 0; i < cantidadLetras; i++) {
        const CLetra* letra = buscarLetra(texto[i]);
        if (letra == nullptr) {
            continue;
        }
        float izquierda = x + i * ANCHO_LETRA * tamPixel;
        for (int fila = 0; fila < 7; fila++) {
            for (int columna = 0; columna < 5; columna++) {
                if (letra->filas[fila][columna] != '#') {
                    continue;
                }
                float x0 = izquierda + columna * tamPixel;
                float y0 = y + fila * tamPixel;
                float x1 = x0 + tamPixel;
                float y1 = y0 + tamPixel;
                cuadritos.append(sf::Vertex{{x0, y0}, color});
                cuadritos.append(sf::Vertex{{x1, y0}, color});
                cuadritos.append(sf::Vertex{{x1, y1}, color});
                cuadritos.append(sf::Vertex{{x0, y0}, color});
                cuadritos.append(sf::Vertex{{x1, y1}, color});
                cuadritos.append(sf::Vertex{{x0, y1}, color});
            }
        }
    }
    destino.draw(cuadritos);
}

float CFuentePixel::ancho(const string& texto, float tamPixel) {
    if (texto.empty()) {
        return 0;
    }
    return (texto.size() * ANCHO_LETRA - 1) * tamPixel;
}

void CFuentePixel::dibujarCentrado(sf::RenderTarget& destino, const string& texto, float centroX, float y,
                                   float tamPixel, sf::Color color) {
    dibujar(destino, texto, centroX - ancho(texto, tamPixel) / 2, y, tamPixel, color);
}
