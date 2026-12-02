# Tarjetas CRC - Bus Fever Party! FPOO-C++ Edition

Cada tarjeta tiene la clase, lo que le toca hacer (responsabilidades) y con quién
trabaja para lograrlo (colaboradores). Las mismas tarjetas están en el comentario
inicial de cada `.h`.

## Modelo

### CVehiculo (abstracta)

| Responsabilidades | Colaboradores |
|---|---|
| Guardar id, color, dirección, largo, capacidad, posición y estado del vehículo. | CTablero |
| Calcular qué celdas ocupa según su posición, dirección y largo. | CZonaParqueo |
| Contar los pasajeros que suben sin pasar de su capacidad. | CControladorJuego |
| Decir qué tipo concreto es (`getTipo`, virtual pura). | CCarro, CBus |

### CCarro (hereda de CVehiculo)

| Responsabilidades | Colaboradores |
|---|---|
| Representar un vehículo pequeño. | CVehiculo |
| Responder `TipoVehiculo::CARRO` en `getTipo`. | |

### CBus (hereda de CVehiculo)

| Responsabilidades | Colaboradores |
|---|---|
| Representar un vehículo grande. | CVehiculo |
| Responder `TipoVehiculo::BUS` en `getTipo`. | |

### CZonaParqueo

| Responsabilidades | Colaboradores |
|---|---|
| Saber si está libre y qué vehículo tiene estacionado. | CVehiculo |
| Aceptar un vehículo solo si está libre. | CTablero |
| Quedar libre cuando el vehículo se va. | CControladorJuego |

### CTablero

| Responsabilidades | Colaboradores |
|---|---|
| Ser dueño de la grilla, de todos los vehículos y de las 4 zonas. | CVehiculo, CCarro, CBus |
| Detectar choques entre vehículos y con los bordes. | CZonaParqueo |
| Sacar un vehículo por el borde al que mira, todo o nada, y parquearlo. | CControladorJuego |

### CPasajero

| Responsabilidades | Colaboradores |
|---|---|
| Representar a un pasajero y su color. | CFilaEstatica, CFilaRotatoria |

### CFilaEstatica

| Responsabilidades | Colaboradores |
|---|---|
| Guardar en orden los pasajeros que aún no llegan a la fila rotatoria. | CPasajero |
| Dejar salir solo al primero. | CFilaRotatoria |

### CFilaRotatoria

| Responsabilidades | Colaboradores |
|---|---|
| Guardar los pasajeros listos para abordar, con capacidad fija. | CPasajero |
| Girar una posición (el embarque es el puesto 0). | CFilaEstatica |
| Rellenar un puesto vacío desde la fila estática. | CControladorJuego |

### CNivel y CVehiculoDatos (datos)

| Responsabilidades | Colaboradores |
|---|---|
| Llevar los datos de un nivel ya leído: tablero, fila rotatoria, vehículos y pasajeros. | CCargadorNivel |
| | main (arma el juego con ellos) |

### CCargadorNivel (persistencia)

| Responsabilidades | Colaboradores |
|---|---|
| Leer un archivo `.txt` de nivel y llenar un CNivel. | CNivel |
| Rechazar archivos mal formados sin cambiar el resultado. | |

### CEvento (datos)

| Responsabilidades | Colaboradores |
|---|---|
| Describir una cosa que pasó en el turno (sale, parquea, aborda, llega un pasajero a la fila rotatoria, gira, se llena, choca). | CControladorJuego, CVistaConsola, CVistaSFML |

## Controlador

### CControladorJuego

| Responsabilidades | Colaboradores |
|---|---|
| Procesar la jugada: pedir al tablero que mueva el vehículo. | CTablero |
| Correr el ciclo de embarque hasta que nadie más pueda subir. | CFilaEstatica, CFilaRotatoria |
| Retirar los vehículos llenos y liberar su zona. | CVehiculo, CZonaParqueo |
| Calcular si se ganó o se perdió. | |
| Anotar los eventos del turno. | CEvento |
| Coordinar la partida (`jugar`): mostrar, leer la jugada, contar lo que pasó y mostrar el final. | IVista |

## Vista

### IVista (interfaz)

| Responsabilidades | Colaboradores |
|---|---|
| Definir lo que el controlador le pide a cualquier vista: mostrar el estado, leer la jugada, contar los eventos y mostrar el final. | CControladorJuego |
| Permitir cambiar de vista sin tocar el controlador. | CVistaConsola, CVistaSFML |

### CVistaConsola (implementa IVista)

| Responsabilidades | Colaboradores |
|---|---|
| Mostrar tablero, zonas, filas, eventos y resultado final. | CTablero, CFilaEstatica, CFilaRotatoria |
| Pedir al usuario el id del vehículo a mover. | CEvento |
| No calcular nada del juego: solo leer getters e imprimir. | |

### CVistaSFML (implementa IVista, versión gráfica)

| Responsabilidades | Colaboradores |
|---|---|
| Abrir la ventana y dibujar el tablero, el anillo de la fila rotatoria, las zonas y la fila estática. | CTablero, CFilaEstatica, CFilaRotatoria |
| Leer el clic del jugador sobre un vehículo. | CTablero |
| Animar en orden los eventos del turno con una copia visual del estado. | CEvento, CConfigAnimaciones |
| Dibujar cada vehículo con su sprite, girado según su dirección. | CConfigSprites |
| Escribir los textos. | CFuentePixel |

### CConfigAnimaciones

| Responsabilidades | Colaboradores |
|---|---|
| Leer de `assets/animaciones.txt` la duración, la curva y el valor de cada animación. | CAnimacion |
| Dar valores por defecto si el archivo falta o está mal. | |
| Calcular las curvas (lineal, entrada, salida). | CVistaSFML |

### CConfigSprites

| Responsabilidades | Colaboradores |
|---|---|
| Leer de `assets/sprites.txt` qué PNG usa cada tipo y color de vehículo. | CSpriteDatos |
| Decir el nombre del PNG de un vehículo. | CVistaSFML |

### CFuentePixel

| Responsabilidades | Colaboradores |
|---|---|
| Dibujar texto con letras pixel art de 5x7, sin archivos de fuente. | CVistaSFML |
