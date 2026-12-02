/**
 * @file CTablero.cpp
 * @brief Implementacion del tablero (grid) de Bus Fever Party!
 *
 * @details
 * El contrato de la clase esta en CTablero.h. Decisiones del equipo que el
 * contrato pide documentar aqui:
 *
 * - **Hacia donde avanza un vehiculo.** 'posicion' es la celda de atras y
 *   celdasOcupadas() crece hacia adelante (ver CVehiculo.h). Por eso un vehiculo
 *   HORIZONTAL avanza hacia la derecha (columna + 1) y uno VERTICAL hacia abajo
 *   (fila + 1). Sale del tablero por el borde derecho o por el de abajo.
 *
 * - **Movimiento "todo o nada".** moverVehiculo() revisa TODO el camino desde
 *   el frente del vehiculo hasta el borde. Si hay otro vehiculo en cualquier
 *   celda del camino, no se mueve nada (BLOQUEADO). Si el camino esta libre
 *   pero no hay zona de parqueo, tampoco se mueve (SIN_ZONA_PARQUEO_LIBRE). Solo
 *   si las dos cosas se cumplen sale y parquea (OK). Asi el vehiculo nunca queda
 *   a mitad de camino (eso complicaria las pruebas y podria dejar un nivel sin
 *   solucion).
 *
 * - **Un vehiculo que sale queda fuera del grid.** Al parquear, su posicion
 *   pasa a la celda justo despues del borde por el que salio. Con eso el
 *   tablero sabe que ya no esta en el grid aunque despues el controlador le
 *   quite la marca de parqueado (cuando se llena y deja la zona). Un vehiculo
 *   fuera del grid no choca con nadie y no se puede volver a mover.
 *
 * - **Memoria.** El tablero guarda los vehiculos en unique_ptr: es su duenio y
 *   los borra solo cuando el tablero se destruye. Hacia afuera entrega punteros
 *   normales (CVehiculo*) que solo sirven para consultar o modificar, nunca
 *   para borrar.
 *
 * @author Equipo Bus Fever Party! FPOO-C++ Edition
 */
#include <utility>
#include "CTablero.h"

// -----------------------------------------------------------------------------
// Funciones auxiliares. Son "static": solo existen dentro de este archivo y no
// forman parte del contrato publico de CTablero.
// -----------------------------------------------------------------------------

/**
 * @brief Dice si una celda esta dentro de un tablero de filas x columnas.
 * @param celda Celda a revisar.
 * @param filas Cantidad de filas del tablero.
 * @param columnas Cantidad de columnas del tablero.
 * @return true si 0 <= fila < filas y 0 <= columna < columnas.
 */
static bool celdaDentro(const CPosicion& celda, int filas, int columnas) {
    return celda.fila >= 0 && celda.fila < filas &&
           celda.columna >= 0 && celda.columna < columnas;
}

/**
 * @brief Dice si un vehiculo sigue en el grid (no ha salido hacia una zona).
 * @details Un vehiculo que salio tiene su posicion fuera del tablero (ver la
 *          decision "Un vehiculo que sale queda fuera del grid" arriba).
 * @param vehiculo Vehiculo a revisar.
 * @param filas Cantidad de filas del tablero.
 * @param columnas Cantidad de columnas del tablero.
 * @return true si el vehiculo todavia esta en el grid.
 */
static bool sigueEnElGrid(const CVehiculo& vehiculo, int filas, int columnas) {
    if (vehiculo.estaEnParqueadero()) {
        return false;
    }
    return celdaDentro(vehiculo.getPosicion(), filas, columnas);
}

// -----------------------------------------------------------------------------
// Metodos de CTablero
// -----------------------------------------------------------------------------

/**
 * @details Crea las 4 zonas de parqueo vacias, numeradas de 0 a 3.
 * @param filas_ Cantidad de filas del grid.
 * @param columnas_ Cantidad de columnas del grid.
 */
CTablero::CTablero(int filas_, int columnas_)
    : filas(filas_), columnas(columnas_),
      zonasParqueo{ CZonaParqueo(0), CZonaParqueo(1), CZonaParqueo(2), CZonaParqueo(3) } {
}

/**
 * @return La cantidad de filas del grid.
 */
int CTablero::getFilas() const {
    return filas;
}

/**
 * @return La cantidad de columnas del grid.
 */
int CTablero::getColumnas() const {
    return columnas;
}

/**
 * @details Antes de guardarlo revisa que:
 *          - el vehiculo exista (no sea nullptr),
 *          - no haya otro vehiculo con el mismo id,
 *          - ocupe al menos una celda (largo mayor que 0),
 *          - todas sus celdas esten dentro del grid y libres.
 *          Si algo falla no lo guarda; el unique_ptr lo borra solo al terminar
 *          esta funcion.
 * @param vehiculo Vehiculo nuevo. El tablero pasa a ser su duenio.
 * @return Puntero para consultarlo, o nullptr si no se pudo agregar.
 */
CVehiculo* CTablero::agregarVehiculo(unique_ptr<CVehiculo> vehiculo) {
    if (vehiculo == nullptr) {
        return nullptr;
    }
    if (obtenerVehiculoPorId(vehiculo->getId()) != nullptr) {
        return nullptr; // id repetido
    }

    vector<CPosicion> celdas = vehiculo->celdasOcupadas();
    if (celdas.size() == 0) {
        return nullptr; // largo 0 o negativo
    }
    if (hayColision(*vehiculo, celdas)) {
        return nullptr; // se sale del grid o pisa a otro vehiculo
    }

    CVehiculo* puntero = vehiculo.get();
    vehiculos.push_back(std::move(vehiculo)); // move: el vector pasa a ser el duenio
    return puntero;
}

/**
 * @details Busca en todos los vehiculos, tambien en los que ya salieron del
 *          grid (el controlador los necesita para el ciclo de embarque).
 * @param id Id del vehiculo.
 * @return El vehiculo con ese id, o nullptr si no existe.
 */
CVehiculo* CTablero::obtenerVehiculoPorId(int id) const {
    int cantidad = vehiculos.size();
    for (int i = 0; i < cantidad; i++) {
        if (vehiculos[i]->getId() == id) {
            return vehiculos[i].get();
        }
    }
    return nullptr;
}

/**
 * @return Todos los vehiculos, en el orden en que se agregaron (incluye los
 *         que ya salieron del grid).
 */
const vector<unique_ptr<CVehiculo>>& CTablero::getVehiculos() const {
    return vehiculos;
}

/**
 * @details Para cada celda destino revisa primero que este dentro del grid y
 *          despues que no la ocupe otro vehiculo que siga en el grid. Las
 *          celdas del propio 'vehiculo' no cuentan como choque.
 * @param vehiculo Vehiculo que se quiere ubicar o mover.
 * @param posicionesDestino Celdas a revisar.
 * @return true si alguna celda esta fuera del grid u ocupada por otro vehiculo.
 */
bool CTablero::hayColision(const CVehiculo& vehiculo, const vector<CPosicion>& posicionesDestino) const {
    int cantidadDestinos = posicionesDestino.size();
    int cantidadVehiculos = vehiculos.size();

    for (int d = 0; d < cantidadDestinos; d++) {
        if (!celdaDentro(posicionesDestino[d], filas, columnas)) {
            return true;
        }

        for (int i = 0; i < cantidadVehiculos; i++) {
            const CVehiculo* otro = vehiculos[i].get();
            if (otro == &vehiculo) {
                continue; // es el mismo vehiculo
            }
            if (!sigueEnElGrid(*otro, filas, columnas)) {
                continue; // ya salio, no estorba
            }
            vector<CPosicion> celdasOtro = otro->celdasOcupadas();
            int cantidadCeldas = celdasOtro.size();
            for (int c = 0; c < cantidadCeldas; c++) {
                if (celdasOtro[c] == posicionesDestino[d]) {
                    return true;
                }
            }
        }
    }
    return false;
}

/**
 * @details Movimiento "todo o nada" (ver la explicacion al inicio del archivo):
 *          1. Si no existe el id, o el vehiculo ya salio del grid: ID_INVALIDO.
 *          2. Arma el camino: las celdas desde la que esta delante del frente
 *             del vehiculo hasta el borde. Si alguna esta ocupada: BLOQUEADO.
 *          3. Si no hay zona de parqueo libre: SIN_ZONA_PARQUEO_LIBRE.
 *          4. Si todo esta bien, lo estaciona en la PRIMERA zona libre (0, 1,
 *             2 o 3), lo marca como parqueado, lo saca del grid y devuelve OK.
 *          En los casos 1, 2 y 3 el vehiculo no cambia en nada.
 * @param idVehiculo Id del vehiculo que eligio el jugador.
 * @return El resultado del intento (ver ResultadoMovimiento en CTipos.h).
 */
ResultadoMovimiento CTablero::moverVehiculo(int idVehiculo) {
    CVehiculo* vehiculo = obtenerVehiculoPorId(idVehiculo);
    if (vehiculo == nullptr || !sigueEnElGrid(*vehiculo, filas, columnas)) {
        return ResultadoMovimiento::ID_INVALIDO;
    }

    // El frente es la ultima celda que ocupa el vehiculo.
    vector<CPosicion> celdas = vehiculo->celdasOcupadas();
    CPosicion frente = celdas[celdas.size() - 1];

    // Camino: de la celda siguiente al frente hasta el borde (puede quedar vacio
    // si el vehiculo ya esta pegado al borde).
    vector<CPosicion> camino;
    if (vehiculo->getOrientacion() == Orientacion::HORIZONTAL) {
        for (int c = frente.columna + 1; c < columnas; c++) {
            camino.push_back(CPosicion{frente.fila, c});
        }
    } else {
        for (int f = frente.fila + 1; f < filas; f++) {
            camino.push_back(CPosicion{f, frente.columna});
        }
    }

    if (hayColision(*vehiculo, camino)) {
        return ResultadoMovimiento::BLOQUEADO;
    }

    // Buscar la primera zona libre.
    int zonaLibre = -1;
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        if (zonasParqueo[i].estaLibre()) {
            zonaLibre = i;
            break;
        }
    }
    if (zonaLibre == -1) {
        return ResultadoMovimiento::SIN_ZONA_PARQUEO_LIBRE;
    }

    zonasParqueo[zonaLibre].asignarVehiculo(vehiculo);
    vehiculo->setEnParqueadero(true);

    // Sale del grid: su celda de atras queda justo despues del borde.
    CPosicion afuera = vehiculo->getPosicion();
    if (vehiculo->getOrientacion() == Orientacion::HORIZONTAL) {
        afuera.columna = columnas;
    } else {
        afuera.fila = filas;
    }
    vehiculo->setPosicion(afuera);

    return ResultadoMovimiento::OK;
}

/**
 * @return Las 4 zonas de parqueo (se pueden modificar, por ejemplo liberar).
 */
array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO>& CTablero::getZonasParqueo() {
    return zonasParqueo;
}

/**
 * @return Las 4 zonas de parqueo, solo para consultar.
 */
const array<CZonaParqueo, CANTIDAD_ZONAS_PARQUEO>& CTablero::getZonasParqueo() const {
    return zonasParqueo;
}

/**
 * @return true si ninguna de las 4 zonas esta libre.
 */
bool CTablero::todasLasZonasOcupadas() const {
    for (int i = 0; i < CANTIDAD_ZONAS_PARQUEO; i++) {
        if (zonasParqueo[i].estaLibre()) {
            return false;
        }
    }
    return true;
}
