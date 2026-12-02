# Informe técnico: POO y principios SOLID

**Proyecto:** Bus Fever Party! FPOO-C++ Edition
**Curso:** Fundamentos de Programación Orientada a Objetos, Universidad del Valle
**Integrantes:** Alan Fernando García Rodríguez, Maximiliano Díaz Zapata, Cristhian Felipe
Morales Tovar, Juan Camilo Oliveros Fernández, Juan Manuel Arboleda Benavidez

Este informe explica cómo el código aplica los conceptos de la programación orientada a
objetos y los principios SOLID. Cada punto señala la clase o el archivo donde se puede ver.
El diagrama de clases está en `docs/DiagramaClasesUML.puml` y las tarjetas CRC en
`docs/TarjetasCRC.md`.

## 1. Arquitectura MVC

El código está separado en tres carpetas:

| Capa | Carpeta | Clases | Qué hace |
|---|---|---|---|
| Modelo | `src/modelo/` | CVehiculo, CCarro, CBus, CTablero, CZonaParqueo, CFilaEstatica, CFilaRotatoria, CCargadorNivel, CNivel | Guarda el estado del juego y lee los niveles. |
| Controlador | `src/controlador/` | CControladorJuego | Aplica las reglas: mover, embarcar, ganar y perder. |
| Vista | `src/vista/` | CVistaConsola | Muestra todo y lee lo que escribe el jugador. |

Reglas que se cumplen en todo el código:

- El modelo y el controlador nunca usan `cin` ni `cout`.
- La vista nunca decide nada del juego. Recibe los objetos por referencia constante
  (`const CTablero&`), así que solo puede llamar métodos de consulta.
- `main.cpp` solo arma las piezas y corre el ciclo de turnos.
- El controlador no le dice a la vista qué imprimir. Deja una lista de eventos del turno
  (`CEvento`) y la vista decide cómo mostrarla. Con esa misma lista se puede hacer una
  vista gráfica sin tocar el modelo.

## 2. Conceptos de POO

### Abstracción

- `CVehiculo` es una clase abstracta: tiene el método virtual puro `getTipo()` y no se
  puede crear un objeto de ella directamente.
- `CTablero` esconde cómo se guarda la grilla. Desde afuera solo se pide "mueve el
  vehículo 3" y se recibe un `ResultadoMovimiento`, sin saber cómo se calcula el camino.
- `CFilaRotatoria` se usa con `girar()`, `intentarRellenar()` y
  `sacarPasajeroEnEmbarque()`, sin saber que por dentro es un
  `vector<optional<CPasajero>>`.

### Encapsulamiento

- Todos los atributos son privados (o protegidos en `CVehiculo`, para sus hijas) y se
  consultan con getters `const`.
- Las clases cuidan sus propias reglas:
  - `subirPasajero()` nunca pasa de la capacidad;
  - `asignarVehiculo()` no reemplaza a un vehículo que ya está en la zona;
  - `CCargadorNivel::cargar()` solo cambia el nivel si todo el archivo es válido.
- `CTablero` es el único dueño de la memoria de los vehículos (`unique_ptr`). Los demás
  reciben punteros solo para consultar.

### Herencia

- `CCarro` y `CBus` heredan de `CVehiculo`. Heredan la posición, el color, la dirección,
  la capacidad, el cálculo de celdas y el conteo de pasajeros. Cada una solo define su
  `getTipo()`.

### Polimorfismo

- `CTablero` guarda `vector<unique_ptr<CVehiculo>>`: carros y buses en la misma lista,
  tratados igual.
- La vista llama `getTipo()` sobre un `CVehiculo*` y obtiene CARRO o BUS según el objeto
  real (enlace dinámico).
- `CVehiculo` tiene destructor virtual, para que se libere bien un carro o un bus
  borrado desde un puntero a la clase base.
- Hay una prueba que lo verifica: `pruebas/test_vehiculo.cpp` usa los dos tipos a
  través de un puntero a `CVehiculo`.

### Relaciones entre clases

| Relación | Ejemplo |
|---|---|
| Composición | `CTablero` contiene sus 4 `CZonaParqueo` y es dueño de los vehículos. |
| Agregación | `CZonaParqueo` apunta a un vehículo, pero no es su dueña. |
| Asociación | `CControladorJuego` trabaja con el tablero y las filas que le pasa `main`. |
| Dependencia | `CVistaConsola` solo lee el tablero y las filas para imprimirlos. |

## 3. Principios SOLID

### S - Responsabilidad única

Cada clase tiene un solo motivo para cambiar:

| Clase | Su única responsabilidad |
|---|---|
| CCargadorNivel | Leer el formato del archivo de nivel. |
| CTablero | Movimiento y choques en la grilla. |
| CZonaParqueo | Una zona de parqueo. |
| CFilaEstatica / CFilaRotatoria | Una fila de pasajeros cada una. |
| CControladorJuego | Las reglas del turno, del embarque y del final de la partida. |
| CVistaConsola | Lo que se ve en consola. |

Por ejemplo, `CVehiculo` no decide si se puede mover: eso lo decide `CTablero`, que es el
que conoce a todos los vehículos. Si cambia la regla de movimiento, solo se toca
`CTablero`.

### O - Abierto/Cerrado

- Para agregar un tipo de vehículo nuevo (por ejemplo una moto) basta crear una clase
  hija de `CVehiculo`. `CTablero`, `CZonaParqueo` y `CControladorJuego` no cambian,
  porque trabajan con `CVehiculo`. Solo hay que agregar la palabra nueva en el lector de
  niveles y en `crearVehiculo` de `main.cpp`, que es el único lugar que crea objetos
  concretos.
- Para mostrar el juego de otra forma (por ejemplo con SFML) se escribe una vista nueva
  que lea los mismos eventos, sin modificar el modelo ni el controlador.

### L - Sustitución de Liskov

- Un `CCarro` o un `CBus` se puede usar en cualquier lugar donde se espera un
  `CVehiculo`.
- Las hijas no cambian ninguna regla de la base: reciben los mismos datos, ocupan celdas
  igual y suben pasajeros igual. Solo responden distinto a `getTipo()`.
- El tablero, las zonas y el controlador funcionan con cualquiera de las dos sin
  preguntar cuál es.

### I - Segregación de interfaces

- Las clases tienen interfaces públicas pequeñas, con solo lo que usan sus
  colaboradores. Por ejemplo, `CFilaEstatica` solo deja ver y sacar al primero.
- Se separan las operaciones de consulta (métodos `const`) de las que modifican.
  `CTablero::getZonasParqueo()` tiene dos versiones:
  - la `const`, que usa la vista, solo deja mirar;
  - la otra, que usa el controlador, deja liberar zonas.
- Así cada cliente ve solo la parte que le corresponde.

### D - Inversión de dependencias

- Las clases de más alto nivel dependen de la abstracción `CVehiculo` y no de `CCarro`
  o `CBus`: `CTablero`, `CZonaParqueo`, `CControladorJuego` y `CVistaConsola` nunca
  nombran a las clases concretas.
- Solo `main.cpp` conoce las clases concretas, porque es el que arma el juego.
- `CControladorJuego` no crea sus dependencias: recibe el tablero y las filas en el
  constructor (inyección de dependencias). Eso permite probarlo con tableros pequeños
  armados en las pruebas.

## 4. Persistencia

- Los niveles se cargan desde archivos `.txt` en `niveles/`. El formato está en el
  `README.md`.
- `CCargadorNivel` lee el archivo y llena un `CNivel`, una estructura de datos simple.
- Con ese `CNivel`, `main.cpp` arma el tablero y las filas.
- Si el archivo tiene cualquier error, `cargar()` devuelve `false` y no deja datos a
  medias. Errores que se detectan:
  - colores o tipos desconocidos;
  - números negativos;
  - texto de más;
  - líneas repetidas;
  - vehículos que no caben en el tablero.
- Hay tres niveles de dificultad creciente. Para medir la dificultad se jugaron por
  computador todas las partidas posibles de cada nivel con las clases del juego. La
  última columna es la probabilidad de ganar si se escoge cada vehículo al azar:

| Nivel | Tablero | Vehículos | Fila rotatoria | Pasajeros | Gana al azar |
|---|---|---|---|---|---|
| `nivel1.txt` (fácil) | 6 x 6 | 4 | 6 | 10 | 100 % |
| `nivel2.txt` (medio) | 8 x 8 | 10 | 5 | 26 | 64 % |
| `nivel3.txt` (difícil) | 10 x 10 | 12 | 4 | 36 | 7,5 % |

  Los tres usan las cuatro direcciones. En ninguno los vehículos quedan bloqueados en
  círculo: siempre existe una forma de ganar.

## 5. Pruebas unitarias

- Cada clase tiene su archivo `pruebas/test_<modulo>.cpp`, escrito con `minitest.h`
  (`CHECK`, `CHECK_EQ`, `CHECK_CONTIENE`).
- Se prueban todos los métodos públicos, incluidos los de la vista. Los 4 métodos
  privados del controlador (`buscarZonaParaColor`, `alguienPuedeAbordar`, `zonaDe` y
  `anotarEvento`) se prueban a través de `jugarTurno` y `ejecutarCicloEmbarque`. A la vista se le
  cambia `cout` y `cin` por textos para revisar lo que imprime y lo que lee.
- Comandos:
  - `make test` corre todo;
  - `make run-<modulo>` corre un solo módulo.

## 6. Decisiones de diseño

- **Movimiento todo o nada.** El vehículo solo sale si todo el camino hasta el borde está
  libre y hay una zona libre. Si no, no se mueve. Así no quedan vehículos a medio camino
  y es fácil de probar.
- **Dirección fija.** Cada vehículo mira hacia el norte, sur, este u oeste y sale por
  ese borde.
- **Embarque en el puesto 0.** La fila rotatoria gira llevando el puesto 1 al embarque.
  El ciclo de embarque sigue mientras algún pasajero de la fila pueda subir.
- **Eventos del turno.** El controlador anota lo que pasa en orden. La vista lo cuenta
  en consola, y una vista gráfica podría animarlo.

## 7. Limitaciones y mejoras posibles

- **Pasajeros.** Se representan con una sola clase (`CPasajero`). Las reglas del juego no
  piden pasajeros con comportamientos distintos, así que no se creó una jerarquía.
- **Interfaz de vista.** `CControladorJuego` depende de las clases concretas `CTablero`
  y de las filas. Para la versión gráfica se piensa agregar una interfaz `IVista`
  (clase abstracta) para que `main` pueda escoger entre consola y SFML.
