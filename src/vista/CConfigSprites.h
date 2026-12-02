/**
 * @file CConfigSprites.h
 * @brief Que imagen PNG usa cada tipo y color de vehiculo (assets/sprites.txt).
 *
 * Estandar CRC:
 *   Clase: CConfigSprites
 *   Responsabilidades:
 *     - Leer de un .txt que archivo PNG le toca a cada tipo y color de vehiculo,
 *       para poder cambiar el arte sin recompilar.
 *     - No usa SFML (solo guarda nombres de archivo): se prueba con "make test".
 *   Colaboradores:
 *     - CVistaSFML: carga las imagenes que le indica.
 *
 * Formato del archivo (# = comentario):
 *   SPRITE <CARRO|BUS> <COLOR> <archivo.png>
 *
 * REGLAS:
 *   - cargar() devuelve false y NO cambia nada si el archivo no existe o tiene
 *     una linea mal escrita.
 *   - Si un tipo y color aparecen dos veces, vale la ultima linea.
 */
#ifndef _CCONFIGSPRITES_H_
#define _CCONFIGSPRITES_H_
#include <string>
#include <vector>
#include "CTipos.h"
using namespace std;

/// Una linea SPRITE del archivo.
struct CSpriteDatos {
    TipoVehiculo tipo; ///< CARRO o BUS
    Color color;       ///< color del vehiculo
    string archivo;    ///< nombre del PNG dentro de la carpeta de sprites
};

class CConfigSprites
{
  private:
    vector<CSpriteDatos> sprites;  ///< uno por tipo y color

  public:
    /**
     * @brief Lee el archivo de sprites.
     * @param rutaArchivo Ruta del .txt.
     * @return false si no existe o tiene una linea mala (no cambia nada).
     */
    bool cargar(const string& rutaArchivo);

    /**
     * @param tipo Tipo de vehiculo.
     * @param color Color del vehiculo.
     * @return El nombre del PNG, o "" si el archivo no lo nombra.
     */
    string archivoDe(TipoVehiculo tipo, Color color) const;

    /// @return Cuantos sprites hay guardados.
    int cantidad() const;
};

#endif
