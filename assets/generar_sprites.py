"""Genera los sprites pixel art de los vehiculos en assets/sprites/.

Cada PNG mide 64x16: 4 cuadros de 16x16 vistos desde arriba y mirando al ESTE.
  cuadro 0 = vehiculo completo (largo 1), 1 = cola, 2 = medio, 3 = frente.
El juego arma los vehiculos largos con cola + medios + frente, los rota para
NORTE y SUR y los espeja para OESTE.

Uso, desde la raiz del repo:  python3 assets/generar_sprites.py
Solo da un punto de partida: los PNG se pueden editar a mano despues.
"""
import os
import struct
import zlib

COLORES = {
    'ROJO': (232, 66, 63), 'AZUL': (59, 125, 216), 'AMARILLO': (242, 193, 46),
    'VERDE': (75, 184, 75), 'MORADO': (154, 91, 214), 'NARANJA': (242, 140, 40),
    'ROSA': (240, 108, 176), 'CYAN': (53, 201, 214),
}
LLANTA = (30, 30, 36, 255)
VIDRIO = (40, 56, 84, 255)
BRILLO = (170, 220, 255, 255)
FARO = (255, 236, 140, 255)
STOP = (255, 90, 90, 255)
NADA = (0, 0, 0, 0)


def mezclar(color, otro, cuanto):
    return tuple(int(color[i] + (otro[i] - color[i]) * cuanto) for i in range(3)) + (255,)


class Lienzo:
    def __init__(self, ancho, alto):
        self.ancho, self.alto = ancho, alto
        self.pixeles = [[NADA] * ancho for _ in range(alto)]

    def punto(self, x, y, color):
        if 0 <= x < self.ancho and 0 <= y < self.alto:
            self.pixeles[y][x] = color

    def rect(self, x, y, ancho, alto, color):
        for j in range(y, y + alto):
            for i in range(x, x + ancho):
                self.punto(i, j, color)

    def guardar(self, ruta):
        crudo = b''.join(b'\x00' + b''.join(struct.pack('4B', *p) for p in fila) for fila in self.pixeles)

        def bloque(tipo, datos):
            return struct.pack('>I', len(datos)) + tipo + datos + struct.pack('>I', zlib.crc32(tipo + datos))

        with open(ruta, 'wb') as archivo:
            archivo.write(b'\x89PNG\r\n\x1a\n')
            archivo.write(bloque(b'IHDR', struct.pack('>IIBBBBB', self.ancho, self.alto, 8, 6, 0, 0, 0)))
            archivo.write(bloque(b'IDAT', zlib.compress(crudo, 9)))
            archivo.write(bloque(b'IEND', b''))


def carroceria(l, ox, x0, x1, y0, y1, base, izquierda_redonda, derecha_redonda):
    """Cuerpo con borde oscuro, brillo arriba y sombra abajo, de la columna x0 a x1."""
    borde = mezclar(base, (0, 0, 0), 0.65)
    claro = mezclar(base, (255, 255, 255), 0.35)
    oscuro = mezclar(base, (0, 0, 0), 0.30)
    l.rect(ox + x0, y0, x1 - x0 + 1, y1 - y0 + 1, borde)
    ini = x0 + 1 if izquierda_redonda or x0 > 0 else x0
    fin = x1 - 1 if derecha_redonda or x1 < 15 else x1
    l.rect(ox + ini, y0 + 1, fin - ini + 1, y1 - y0 - 1, base + (255,))
    l.rect(ox + ini, y0 + 1, fin - ini + 1, 1, claro)
    l.rect(ox + ini, y1 - 1, fin - ini + 1, 1, oscuro)
    if izquierda_redonda:
        l.punto(ox + x0, y0, NADA)
        l.punto(ox + x0, y1, NADA)
    if derecha_redonda:
        l.punto(ox + x1, y0, NADA)
        l.punto(ox + x1, y1, NADA)
    return claro, oscuro


def carro(base):
    l = Lienzo(64, 16)
    # 0: completo
    for x in (3, 10):
        l.rect(x, 1, 3, 1, LLANTA)
        l.rect(x, 14, 3, 1, LLANTA)
    claro, _ = carroceria(l, 0, 1, 14, 2, 13, base, True, True)
    l.rect(5, 5, 5, 6, claro)
    l.rect(10, 4, 2, 8, VIDRIO)
    l.punto(10, 5, BRILLO)
    l.rect(4, 5, 1, 6, VIDRIO)
    l.punto(13, 4, FARO); l.punto(13, 11, FARO)
    l.punto(2, 4, STOP); l.punto(2, 11, STOP)
    # 1: cola
    ox = 16
    l.rect(ox + 4, 1, 3, 1, LLANTA); l.rect(ox + 4, 14, 3, 1, LLANTA)
    claro, _ = carroceria(l, ox, 1, 15, 2, 13, base, True, False)
    l.rect(ox + 5, 5, 1, 6, VIDRIO)
    l.rect(ox + 6, 5, 10, 6, claro)
    l.punto(ox + 2, 4, STOP); l.punto(ox + 2, 11, STOP)
    # 2: medio
    ox = 32
    claro, _ = carroceria(l, ox, 0, 15, 2, 13, base, False, False)
    l.rect(ox, 5, 16, 6, claro)
    # 3: frente
    ox = 48
    l.rect(ox + 9, 1, 3, 1, LLANTA); l.rect(ox + 9, 14, 3, 1, LLANTA)
    claro, _ = carroceria(l, ox, 0, 14, 2, 13, base, False, True)
    l.rect(ox, 5, 8, 6, claro)
    l.rect(ox + 8, 4, 2, 8, VIDRIO)
    l.punto(ox + 8, 5, BRILLO)
    l.punto(ox + 13, 4, FARO); l.punto(ox + 13, 11, FARO)
    return l


def ventanas_bus(l, ox, desde, hasta):
    for x in range(desde, hasta):
        if x % 4 != 3:
            l.punto(ox + x, 3, VIDRIO)
            l.punto(ox + x, 12, VIDRIO)


def bus(base):
    l = Lienzo(64, 16)
    # 0: completo
    l.rect(3, 0, 3, 1, LLANTA); l.rect(10, 0, 3, 1, LLANTA)
    l.rect(3, 15, 3, 1, LLANTA); l.rect(10, 15, 3, 1, LLANTA)
    claro, oscuro = carroceria(l, 0, 1, 14, 1, 14, base, True, True)
    ventanas_bus(l, 0, 3, 11)
    l.rect(4, 5, 7, 6, claro)
    l.rect(6, 6, 3, 4, oscuro)
    l.rect(12, 3, 1, 10, VIDRIO); l.punto(12, 4, BRILLO)
    l.punto(13, 2, FARO); l.punto(13, 13, FARO)
    l.punto(2, 3, STOP); l.punto(2, 12, STOP)
    # 1: cola
    ox = 16
    l.rect(ox + 5, 0, 3, 1, LLANTA); l.rect(ox + 5, 15, 3, 1, LLANTA)
    claro, _ = carroceria(l, ox, 1, 15, 1, 14, base, True, False)
    l.rect(ox + 2, 4, 1, 8, VIDRIO)
    ventanas_bus(l, ox, 4, 16)
    l.rect(ox + 4, 5, 12, 6, claro)
    l.punto(ox + 2, 2, STOP); l.punto(ox + 2, 13, STOP)
    # 2: medio
    ox = 32
    claro, oscuro = carroceria(l, ox, 0, 15, 1, 14, base, False, False)
    ventanas_bus(l, ox, 0, 16)
    l.rect(ox, 5, 16, 6, claro)
    l.rect(ox + 5, 6, 6, 4, oscuro)
    l.rect(ox + 6, 7, 4, 1, claro)
    # 3: frente
    ox = 48
    l.rect(ox + 8, 0, 3, 1, LLANTA); l.rect(ox + 8, 15, 3, 1, LLANTA)
    claro, _ = carroceria(l, ox, 0, 14, 1, 14, base, False, True)
    ventanas_bus(l, ox, 0, 11)
    l.rect(ox, 5, 11, 6, claro)
    l.rect(ox + 12, 3, 1, 10, VIDRIO); l.punto(ox + 12, 4, BRILLO)
    l.punto(ox + 13, 2, FARO); l.punto(ox + 13, 13, FARO)
    return l


if __name__ == '__main__':
    carpeta = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'sprites')
    os.makedirs(carpeta, exist_ok=True)
    for nombre, base in COLORES.items():
        carro(base).guardar(os.path.join(carpeta, 'carro_' + nombre.lower() + '.png'))
        bus(base).guardar(os.path.join(carpeta, 'bus_' + nombre.lower() + '.png'))
    print('Listo: 16 sprites en', carpeta)
