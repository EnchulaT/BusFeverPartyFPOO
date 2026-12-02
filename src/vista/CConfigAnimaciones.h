/**
 * @file CConfigAnimaciones.h
 * @brief Duracion y forma de cada animacion de la vista grafica (assets/animaciones.txt).
 *
 * Estandar CRC:
 *   Clase: CConfigAnimaciones
 *   Responsabilidades:
 *     - Guardar la duracion, la curva y el valor de cada animacion.
 *     - Leerlos de un .txt, para poder ajustarlos sin recompilar.
 *     - Convertir el avance de una animacion (de 0 a 1) segun su curva.
 *     - No usa SFML: por eso se puede probar con "make test".
 *   Colaboradores:
 *     - CVistaSFML: le pide los datos de cada animacion.
 *
 * Formato del archivo (# = comentario):
 *   ANIMACION <nombre> <duracion en segundos> <lineal|entrada|salida> <valor>
 *
 * REGLAS:
 *   - cargar() devuelve false y NO cambia nada si el archivo no existe o tiene
 *     una linea mal escrita. Las animaciones que el archivo no nombra conservan
 *     su valor por defecto.
 */
#ifndef _CCONFIGANIMACIONES_H_
#define _CCONFIGANIMACIONES_H_
#include <string>
#include <vector>
using namespace std;

/// Como avanza una animacion en el tiempo.
enum class Curva {
    LINEAL,  ///< velocidad constante
    ENTRADA, ///< arranca lento y acelera
    SALIDA   ///< arranca rapido y frena al final
};

/// Datos de una animacion.
struct CAnimacion {
    string nombre;   ///< por ejemplo "salida" o "pop"
    float duracion;  ///< en segundos
    Curva curva;     ///< forma del movimiento
    float valor;     ///< depende de la animacion: distancia en celdas, escala maxima...
};

class CConfigAnimaciones
{
  private:
    vector<CAnimacion> animaciones;  ///< una por nombre

    /// Agrega la animacion, o reemplaza la que tenga el mismo nombre.
    void poner(const CAnimacion& animacion);

  public:
    /// Empieza con los valores por defecto (los mismos de assets/animaciones.txt).
    CConfigAnimaciones();

    /**
     * @brief Lee el archivo de animaciones.
     * @param rutaArchivo Ruta del .txt.
     * @return false si no existe o tiene una linea mala (no cambia nada).
     */
    bool cargar(const string& rutaArchivo);

    /**
     * @param nombre Nombre de la animacion.
     * @return Sus datos. Si no existe: 0.2 segundos, lineal y valor 0.
     */
    CAnimacion obtener(const string& nombre) const;

    /// @return Cuantas animaciones hay guardadas.
    int cantidad() const;

    /**
     * @brief Cambia el avance de una animacion segun su curva.
     * @param curva Forma del movimiento.
     * @param t Avance en el tiempo, de 0 a 1 (se recorta si se sale).
     * @return Avance del movimiento, de 0 a 1.
     */
    static float aplicarCurva(Curva curva, float t);
};

#endif
