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
