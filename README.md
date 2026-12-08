# Bus Fever Party!

Juego de tablero en C++17 para el curso de Fundamentos de Programacion Orientada a
Objetos de la Universidad del Valle. Tiene una version de consola y una version
grafica hecha con SFML 3.

## Integrantes

- Alan Fernando Garcia Rodriguez
- Maximiliano Díaz Zapata
- Cristhian Felipe Morales Tovar
- Juan Camilo Oliveros Fernandez
- Juan Manuel Arboleda Benavidez

Repositorio: https://github.com/EnchulaT/BusFeverPartyFPOO

## Como se juega

El tablero es una grilla con carros y buses. Cada vehiculo mira hacia el norte, sur,
este u oeste, y solo puede salir por ese borde si el camino esta despejado y hay una
zona de parqueo libre. Cuando sale, queda estacionado en una de las cuatro zonas y
empieza el embarque: los pasajeros de su color que estan en la fila rotatoria suben
si hay cupo. Si el vehiculo se llena, la zona queda libre otra vez.

Ganas cuando no queda ningun pasajero en las filas. Pierdes si las cuatro zonas
estan ocupadas y ningun vehiculo parqueado puede recibir al pasajero que esta en la
posicion de embarque.

## Compilar y correr

```bash
mkdir -p build
make
./busfeverparty niveles/nivel1.txt
```

`make test` corre las pruebas de todos los modulos. `make run-tablero` corre solo
las del tablero; cambia `tablero` por el nombre de otro modulo.

Requiere `g++` con C++17 y `make`.

Para generar la documentacion con Doxygen, ejecuta `doxygen` en la raiz del
repositorio; el HTML queda en `docs/doxygen/html/index.html`.

### Version grafica

```bash
make sfml
./busfeverparty_sfml niveles/nivel2.txt
```

Necesita SFML 3.x. El Makefile la busca en el sistema; si esta en otra carpeta se
pasa `SFML_DIR`. Hay que correr desde la raiz del repositorio porque carga los
sprites de `assets/`.

## Controles

En consola, el juego muestra el tablero y pide el numero del vehiculo que quieres
mover.

En la version grafica, haz clic sobre un vehiculo para sacarlo. Al pasar el mouse
por encima se resaltan en la fila rotatoria los pasajeros de su color. `Esc` cierra
la ventana.

## Formato de los niveles

```
# las lineas que empiezan con # son comentarios
TABLERO <filas> <columnas>
FILA_ROTATORIA <capacidad>
VEHICULO <CARRO|BUS> <COLOR> <fila> <columna> <N|S|E|O> <largo> <capacidad>
... (una linea VEHICULO por cada vehiculo)
PASAJEROS <COLOR> <cantidad> <COLOR> <cantidad> ...
```

Colores validos: ROJO, AZUL, AMARILLO, VERDE, MORADO, NARANJA, ROSA, CYAN (ver
`CTipos.h`). `N`, `S`, `E` y `O` indican hacia donde mira el vehiculo y por que
borde sale; `E` y `O` son horizontales, `N` y `S` verticales.

`<fila> <columna>` es siempre la celda de arriba a la izquierda del vehiculo: desde
ahi ocupa `<largo>` celdas hacia la derecha si es horizontal, o hacia abajo si es
vertical. `TABLERO`, `FILA_ROTATORIA`, al menos un `VEHICULO` y al menos un
`PASAJEROS` son obligatorios.

Al escoger un vehiculo, solo sale si todo el camino hasta el borde esta libre y hay
una zona de parqueo libre. Si no, se queda donde esta. Los tres archivos de
`niveles/` sirven como ejemplo.

## Estructura del codigo

- `src/modelo/`: vehiculos, tablero, zonas de parqueo, filas de pasajeros y lector
  de niveles.
- `src/controlador/`: `CControladorJuego`, con las reglas del turno y del embarque.
- `src/vista/`: `IVista` y la vista de consola.
- `src/sfml/`: la vista grafica, que solo se compila con `make sfml`.
- `pruebas/`: `minitest.h` y un archivo de pruebas por modulo.
- `niveles/`: los tres niveles.
- `docs/`: diagrama de clases UML.

## Limitaciones conocidas

- La vista de consola no avisa cuando el numero de vehiculo no existe o el vehiculo
  esta bloqueado; simplemente vuelve a pedir la jugada.
- Hay que crear la carpeta `build/` a mano antes de compilar.
- La version grafica necesita SFML 3.x y la carpeta `assets/` en el directorio desde
  el que se ejecuta.
- No tiene sonido.
- Solo hay tres niveles.

## Creditos

Proyecto del curso de Fundamentos de Programacion Orientada a Objetos (Univalle).
El enunciado original es el PDF que subio el profesor.
