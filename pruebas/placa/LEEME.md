# ADN en la placa de video

Idea de Nicolás: que ADN mismo le hable a la placa. Antes de tocar el compilador se midió si conviene.

`neuronas.adn` y `neuronas.cl` hacen la misma cuenta con enteros exactos: 211 neuronas que escuchan a otras cinco. `placa.asm` abre la placa desde
FASM, con el OpenCL que ya trae Windows con el controlador.

| 2026-12-29 | Pasos de gusano por segundo | Contra ADN |
|---|---|---|
| ADN, Pentium G5420, cuatro remeros | 94.000 | 1 |
| Radeon RX 550, 2.560 gusanos a la vez, avisando si un número se pasa | 1.970.000 | 21 veces |
| Radeon RX 550, 10.240 gusanos a la vez, avisando si un número se pasa | 2.480.000 | 26 veces |
| Lo mismo, sin avisar | 3.040.000 | 32 veces |

- **El resultado es idéntico:** la huella de 256 gusanos y 775 pasos es −290282182 en los dos.
- **Pocos trabajos no la llenan:** 640 tardan lo mismo que 2.560.
- **Preparar la cuenta tarda** entre 2 y 8 segundos cada vez; falta probar guardarla armada.
- **Windows corta una ráfaga de más de dos segundos:** hay que partir los trabajos largos.
- **Falta medir** el cuerpo y el agua del gusano, que usan números de más de 64 bits.

Armar: `INCLUDE=<fasm>/INCLUDE fasm placa.asm placa.exe`.

## El gusano entero

En [gusano](gusano/) hay un borrador de traductor. Lee las funciones del positro-Nico como están escritas en ADN, las corre con números sin límite
para saber qué tamaño pide cada cuenta, y escribe el programa de la placa. Cada cuenta usa 32, 64 o 192 bits, según lo que necesita.

| 2026-12-29 | Nados por segundo | Contra la siembra |
|---|---|---|
| Siembra en el procesador, cuatro remeros | 50 | 1 |
| Placa, 2.560 nados a la vez (3,75 s) | 680 | 13 veces |

- **Idéntico:** los 32 nados de la jefa coinciden uno por uno, y los promedios de los 16 gusanos son los de la siembra.
- De 483 cuentas, 96 pasan de 62 bits; la más grande pide 146.
- Un nado solo tarda lo mismo que 2.560: conviene mandar todo junto.
- **Dos cuidados con el compilador de la placa:** los números anchos van en vectores y no en estructuras, y todas las listas de una función van en
  una sola tira. De la otra manera daba resultados equivocados sin avisar.
- **Falta:** pasar el traductor al compilador, en FASM, con la fila `FP`.

Repetirlo: `node escribe.js 512`, `copy nado.cl nado_limpio.cl`, `node tira.js`, armar `corre.asm`, correrlo y `node lee.js`.
