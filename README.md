# Bus Fever Party! FPOO-C++ Edition

Proyecto de curso de Fundamentos de Programacion Orientada a Objetos (Univalle).
Implementa el juego "Bus Fever Party!" en C++ con arquitectura MVC y principios SOLID.

Enunciado completo: ver el PDF del proyecto que subio el profesor.

## Integrantes

- Alan Fernando Garcia Rodriguez
- Maximiliano Díaz Zapata
- Cristhian Felipe Morales Tovar
- Juan Camilo Oliveros Fernandez
- Juan Manuel Arboleda Benavidez

Repositorio del proyecto: https://github.com/EnchulaT/BusFeverPartyFPOO

## Como esta organizado

Mismo esquema de "contratos" que usamos en el Taller 5 (Drogueria con GitHub), pero
aqui con un solo equipo: cada quien puede tomar uno o varios modulos y trabajar en
paralelo sin bloquear a los demas, porque todos programan contra un header (.h) que
ya define que recibe y que devuelve cada metodo, y un .cpp con un STUB que ya compila.

- Un header `.h` = el CONTRATO del modulo: dice que metodos tiene la clase, que
  recibe, que devuelve y que reglas debe cumplir (comentario al inicio del archivo,
  formato CRC: Clase - Responsabilidad - Colaboracion).
- El `.cpp` de cada modulo trae un STUB (compila, pero los metodos no hacen nada
  util todavia, o devuelven un valor por defecto): hay que reemplazarlo por la
  implementacion real.
- `pruebas/test_<modulo>.cpp`: pruebas iniciales + comentarios TODO con ideas de
  casos para agregar. Usan el mismo `minitest.h` del Taller 5.

## Estructura del repositorio

```
src/
  CTipos.h            enums compartidos (Color, Direccion, EstadoVehiculo, EstadoJuego...)
  CPosicion.h         struct (fila, columna) - ya implementado
  CEvento.h           lo que paso en un turno (para mostrarlo o animarlo) (CONTRATO)
  CPasajero.*          clase simple (color) - ya implementada
  main.cpp             arma el juego, escoge la vista y se la pasa al controlador
  modelo/
    CVehiculo.*         clase base abstracta (CONTRATO)
    CCarro.* CBus.*     subclases de CVehiculo (CONTRATO)
    CZonaParqueo.*      una de las 4 zonas de parqueo (CONTRATO)
    CFilaEstatica.*     cola completa de pasajeros (CONTRATO)
    CFilaRotatoria.*    cola circular de embarque (CONTRATO)
    CNivel.h             DTO con los datos de un nivel ya leido - ya implementado
    CCargadorNivel.*    lee el archivo .txt de un nivel (CONTRATO, persistencia)
    CTablero.*          grid, vehiculos y zonas de parqueo (CONTRATO)
  controlador/
    CControladorJuego.* logica de negocio: mover, ciclo de embarque, victoria/derrota (CONTRATO)
  vista/
    IVista.h            lo que toda vista sabe hacer: consola o SFML (CONTRATO)
    CVistaConsola.*     interfaz de consola (CONTRATO)
    CConfigAnimaciones.* CConfigSprites.*  leen assets/*.txt (sin SFML, con pruebas)
  sfml/                 version grafica, solo se compila con 'make sfml'
    CVistaSFML.*        ventana, tablero, anillo, zonas y animaciones
    CFuentePixel.*      letras pixel art (no necesita archivo de fuente)
assets/                 sprites PNG, sprites.txt, animaciones.txt y generar_sprites.py
pruebas/                minitest.h + un test_<modulo>.cpp por modulo
niveles/                archivos .txt de nivel (nivel1, nivel2, nivel3: dificultad creciente)
docs/                   diagrama de clases UML, tarjetas CRC e informe tecnico (POO y SOLID)
```

## Compilar y correr

```bash
mkdir -p build
make              # compila el programa completo (ejecutable: busfeverparty)
make test         # corre las pruebas de todos los modulos
make run-tablero  # corre solo pruebas/test_tablero.cpp (cambie 'tablero' por su modulo)
./busfeverparty niveles/nivel1.txt
```

Requieren `g++` (C++17) y `make`.

### Version grafica (SFML 3, opcional)

```bash
make sfml                                   # ejecutable: busfeverparty_sfml
./busfeverparty_sfml niveles/nivel2.txt     # correr desde la raiz (usa la carpeta assets/)
```

- Se juega con el mouse: clic en un vehiculo para sacarlo. Al pasar el mouse por encima
  se resaltan en el anillo los pasajeros de su color. `Esc` sale.
- `make` y `make test` NO necesitan SFML; solo `make sfml`.
- Instalar SFML 3:
  - macOS: `brew install sfml` (el Makefile la encuentra solo).
  - Linux: el paquete de SFML 3 de su distribucion (por ejemplo `libsfml-dev` si ya es 3.x).
  - Windows (MSYS2/MinGW): `pacman -S mingw-w64-ucrt-x86_64-sfml` (revisen que sea 3.x), o descargar SFML 3 y
    compilar con `make sfml SFML_DIR=C:/ruta/a/SFML` (y copiar las .dll junto al .exe).
- Los tiempos de las animaciones estan en `assets/animaciones.txt` y los dibujos de los
  vehiculos en `assets/sprites/` (un PNG de 64x16 por tipo y color: 4 cuadros de 16x16
  mirando al este). Se pueden cambiar sin recompilar. `python3 assets/generar_sprites.py`
  vuelve a crear los PNG originales.

Para generar la documentacion Doxygen (si tienen `doxygen` instalado): `doxygen` en la
raiz del repositorio. Queda en `docs/doxygen/html/index.html`.

## Formato del archivo de nivel (.txt)

```
# las lineas que empiezan con # son comentarios
TABLERO <filas> <columnas>
FILA_ROTATORIA <capacidad>
VEHICULO <CARRO|BUS> <COLOR> <fila> <columna> <N|S|E|O> <largo> <capacidad>
... (una linea VEHICULO por cada vehiculo)
PASAJEROS <COLOR> <cantidad> <COLOR> <cantidad> ...
```

Colores validos: ROJO, AZUL, AMARILLO, VERDE, MORADO, NARANJA, ROSA, CYAN (ver `CTipos.h`).
Direccion: `N` (norte), `S` (sur), `E` (este) u `O` (oeste). Es hacia donde mira el
vehiculo y el borde por donde sale. `E`/`O` son horizontales y `N`/`S` verticales.
`<fila> <columna>` es siempre la celda de arriba a la izquierda del vehiculo: desde ahi
ocupa `<largo>` celdas hacia la derecha (si es horizontal) o hacia abajo (si es vertical).

`FILA_ROTATORIA` es cuantos puestos tiene la fila rotatoria en ese nivel. `TABLERO`,
`FILA_ROTATORIA`, al menos un `VEHICULO` y al menos un `PASAJEROS` son obligatorios.

Regla de movimiento (todo o nada): al escoger un vehiculo, solo sale si TODO el camino
hasta el borde esta libre y hay una zona de parqueo libre. Si no, no se mueve.
Ver `niveles/nivel1.txt`, `nivel2.txt` y `nivel3.txt` como ejemplos.

## Quien hace que

Esto es trabajo nuestro, no esta repartido por el profesor como en el Taller 5: nos
toca repartirnos los modulos entre nosotros. 

| Area                       | Clases                                            |
|-----------------------------|----------------------------------------------------|
| Vehiculos y colisiones      | CVehiculo, CCarro, CBus                            |
| Tablero y zonas de parqueo  | CTablero, CZonaParqueo                             |
| Pasajeros y filas           | CFilaEstatica, CFilaRotatoria                      |
| Persistencia (niveles)      | CCargadorNivel, CNivel                             |
| Logica de negocio           | CControladorJuego                                  |
| Interfaz de consola         | CVistaConsola                                      |

Vean `REGLAS.md` para la forma de trabajo con Git/GitHub.
