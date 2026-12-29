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
- **Preparar la cuenta tarda** entre 2 y 8 segundos cada vez. `FP` ya la guarda armada al lado del programa.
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
- **Hecho el primer paso:** el compilador traduce solo las funciones de cuentas de una fila `FP`. También las listas y los números de hasta 512
  bits, así que **el nado entero corre con `FP`, sin este borrador**: 2.560 nados iguales a los del procesador, 43 s la primera vez y 7 s las
  siguientes. El borrador sigue siendo más rápido, 3,75 s, porque se ajustó a mano para el gusano.

### Qué frenaba a `FP` en el nado

Un nado solo tardaba lo mismo que 2.560: el freno era la fila de pasos de cada trabajo, no el tránsito de datos.

| Prueba, sólo cuentas | Segundos |
|---|---|
| Cada cuenta como función aparte (647 llamadas) | 12,3 |
| Las cuentas en línea, y las divisiones por un número fijo pasan solas a multiplicaciones | 6,0 |
| Números de 32 bits donde alcanzan | no cambió |
| Pausar sólo en el bucle de afuera | 6 % menos; se dejó de lado, y con llamadas la placa daba avisos falsos |
| Anotar el desborde sin desvíos | no cambió |
| Sin controlar anchos ni lugares, sólo para saber cuánto cuestan | 3,3 |

Los controles se quedan: son los que aseguran que la respuesta es la misma. Lo que más pesaba era preparar la primera
tanda, unos 32 s entre explorar y armar. Ahora lo armado queda en un archivo al lado del programa: al abrirlo otra vez, la tanda baja de 42,9 a
10,7 s, y traer el programa del disco lleva 16 ms.

Repetirlo: `node escribe.js 512`, `copy nado.cl nado_limpio.cl`, `node tira.js`, armar `corre.asm`, correrlo y `node lee.js`.

## La siembra en la placa

En [siembra](siembra/). `siembra_placa.adn` cruza y juzga; `puente.asm` le pasa los nados a la placa. El programa dicta por la pantalla y duerme con
el centinela hasta que cambia `nados.txt`: nadie da vueltas esperando, y si el puente se cierra, el programa se cierra con él.

- Cada camada tiene 1.280 crías; en el procesador eran 121. Nadan todas desde dos comienzos y 53 van a la final, con 48.
- **La aduana:** en cada tanda ADN rehace 16 nados al azar en el procesador y frena si difiere un número. También rehace los que avisan que se
  pasaron del tamaño.
- **La revancha:** la de mejor nota rinde en cada camada el examen de la corona junto al jefe, desde los mismos comienzos nuevos.
- 1.280 y 53 llenan justo una tanda de 2.560 nados. El reparto por tercios entre genes sueltos, combos nuevos y biblioteca es criterio.

Correrlo: compilar `siembra_placa.adn` como `siembra.exe`, armar `puente.asm` como `placa.exe`, y abrir `placa.exe` en esta carpeta. Los `b0.bin` a
`b5.bin` son los cables del gusano; los escribe `escribe.js`.

### Por tramos, para no trabar la pantalla

La primera versión agarraba la placa 3,6 segundos por tanda. Windows reinició el controlador de video siete veces en una hora (suceso 4101 del
sistema), y en dos corridas una tanda entera volvió equivocada **sin ningún aviso de la placa**. La encontró la aduana.

Ahora el nado va de a 50 pasos (`tramos.js`): la placa guarda dónde quedó cada uno y suelta el turno. El tramo más largo midió 0,27 segundos; Windows
espera 2 de fábrica. La tanda tarda lo mismo que antes, 3,9 segundos los 2.560, porque el cuerpo de los 64 de un grupo se guarda intercalado.
