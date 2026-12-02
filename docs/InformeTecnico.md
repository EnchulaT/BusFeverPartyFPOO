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
| Vista | `src/vista/` y `src/sfml/` | IVista, CVistaConsola, CVistaSFML, CConfigAnimaciones, CConfigSprites, CFuentePixel | Muestra todo y lee la jugada, en consola o en una ventana con SFML. |

Solo `src/sfml/` usa SFML. El resto del código (y todas las pruebas) se compila sin tenerla
instalada.

Reglas que se cumplen en todo el código:

- El modelo y el controlador nunca usan `cin` ni `cout`.
- La vista nunca decide nada del juego. Recibe los objetos por referencia constante
  (`const CTablero&`), así que solo puede llamar métodos de consulta.
- `main.cpp` solo arma las piezas, escoge la vista y se la pasa al controlador
  (`controlador.jugar(vista)`).
- El controlador no le dice a la vista qué imprimir. Deja una lista de eventos del turno
  (`CEvento`) y la vista decide cómo mostrarla: la consola la cuenta en texto y la vista
  SFML la anima. Las dos usan la misma lista.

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
- `IVista` es una clase abstracta con 4 métodos virtuales puros. `CControladorJuego::jugar()`
  llama `vista.leerAccion()` sin saber si la vista es `CVistaConsola` o `CVistaSFML`.
  En `pruebas/test_controlador.cpp` se le pasa una tercera vista falsa (`CVistaFalsa`) con
  jugadas escritas de antemano.

### Relaciones entre clases

| Relación | Ejemplo |
|---|---|
| Composición | `CTablero` contiene sus 4 `CZonaParqueo` y es dueño de los vehículos. |
| Agregación | `CZonaParqueo` apunta a un vehículo, pero no es su dueña. |
| Asociación | `CControladorJuego` trabaja con el tablero y las filas que le pasa `main`. |
| Dependencia | `CVistaConsola` solo lee el tablero y las filas para imprimirlos. |
| Realización | `CVistaConsola` y `CVistaSFML` implementan la interfaz `IVista`. |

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
| CVistaSFML | Dibujar y animar el juego en una ventana. |
| CConfigAnimaciones / CConfigSprites | Leer los archivos de configuración de la vista gráfica. |
| CFuentePixel | Dibujar letras pixel art. |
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
- Así se agregó la versión gráfica: `CVistaSFML` implementa `IVista` y lee los mismos
  eventos. El modelo y el controlador no cambiaron; solo `main.cpp` escoge cuál vista crear.
- Los tiempos de las animaciones y los dibujos de los vehículos están en archivos
  (`assets/animaciones.txt`, `assets/sprites.txt` y los PNG). Se pueden cambiar sin
  recompilar.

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
- `IVista` solo tiene los 4 métodos que el controlador necesita. Los métodos propios de
  cada vista (por ejemplo `mostrarMensaje()` de la consola o `dibujar()` de SFML) no están
  en la interfaz.

### D - Inversión de dependencias

- Las clases de más alto nivel dependen de la abstracción `CVehiculo` y no de `CCarro`
  o `CBus`: `CTablero`, `CZonaParqueo`, `CControladorJuego` y `CVistaConsola` nunca
  nombran a las clases concretas.
- Solo `main.cpp` conoce las clases concretas, porque es el que arma el juego.
- `CControladorJuego` no crea sus dependencias: recibe el tablero y las filas en el
  constructor (inyección de dependencias). Eso permite probarlo con tableros pequeños
  armados en las pruebas.
- `CControladorJuego::jugar(IVista& vista)` depende de la abstracción `IVista`, no de una
  vista concreta. `main.cpp` crea `CVistaConsola` o `CVistaSFML` (según se compile con
  `make` o con `make sfml`) y se la pasa.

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
- La vista gráfica lee dos archivos más con la misma regla (si hay un error devuelven
  `false` y no cambian nada):
  - `assets/animaciones.txt`: `ANIMACION <nombre> <duracion> <lineal|entrada|salida> <valor>`;
  - `assets/sprites.txt`: `SPRITE <CARRO|BUS> <COLOR> <archivo.png>`.

## 5. Pruebas unitarias

- Cada clase tiene su archivo `pruebas/test_<modulo>.cpp`, escrito con `minitest.h`
  (`CHECK`, `CHECK_EQ`, `CHECK_CONTIENE`).
- Se prueban todos los métodos públicos, incluidos los de la vista. Los 4 métodos
  privados del controlador (`buscarZonaParaColor`, `alguienPuedeAbordar`, `zonaDe` y
  `anotarEvento`) se prueban a través de `jugarTurno` y `ejecutarCicloEmbarque`. A la vista se le
  cambia `cout` y `cin` por textos para revisar lo que imprime y lo que lee.
- `CConfigAnimaciones` y `CConfigSprites` no usan SFML, así que también tienen pruebas
  (`pruebas/test_configvista.cpp`). `CVistaSFML` no tiene pruebas en `make test`, para que
  las pruebas no exijan SFML; se revisó dibujando cuadros en imágenes y jugando.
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
- **Eventos del turno.** El controlador anota lo que pasa en orden. La consola lo cuenta
  y la vista SFML lo anima.
- **Copia visual en SFML.** Cuando llegan los eventos el modelo ya cambió. La vista
  gráfica guarda una copia de lo que se ve (zonas, anillo, fila estática) y le aplica los
  eventos uno por uno, cada uno con su animación. Al terminar vuelve a copiar el modelo.
  El clic se revisa contra el modelo, así que no se puede escoger un vehículo que ya salió.
- **Versión gráfica aparte.** Se compila con `make sfml`. Los vehículos son PNG de 16x16
  por cuadro, dibujados mirando al este y girados por código. Las letras se dibujan con
  cuadritos (`CFuentePixel`), así no se necesita un archivo de fuente.

## 7. Limitaciones y mejoras posibles

- **Pasajeros.** Se representan con una sola clase (`CPasajero`). Las reglas del juego no
  piden pasajeros con comportamientos distintos, así que no se creó una jerarquía.
- **Modelo concreto.** `CControladorJuego` depende de las clases concretas `CTablero` y
  de las filas (no de interfaces). Para este tamaño de proyecto no hace falta más.
- **Versión gráfica.** No tiene pruebas automáticas y el nivel se escoge por la línea de
  comandos (no hay menú).
