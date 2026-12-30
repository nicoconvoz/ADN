# Los genes con las letras de ADN

Idea de Nicolás: hasta acá un gen sólo sumaba un número. Que use todas las letras del lenguaje.

**Primero la genética, después el movimiento** (Nicolás). Las letras trabajan mientras se arma el cuerpo, una sola vez, y el nado queda como estaba.
Cada gen con letra toma dos cosas, hace lo suyo y cambia un rasgo: `[3.1 habla: dobla BO parte x20]` dice que, en las neuronas con la marca 3.1, a lo
que habla se le suma el 20 % de lo que siente al doblarse multiplicado por la parte del cuerpo donde está.

| Letras | Qué hacen |
|---|---|
| `BJ` `JB` `BO` `JO` `OJ` `RZ` | cuentas; una que tendría que dividir por cero se queda callada |
| `H<` `H>` `H==` `P` | comparan |
| `C` `NQ` `P` adelante | y, o, no |
| `S` | si lo primero pasa de cero, lo segundo |
| `Z` | copia: el rasgo se acerca a lo que mira |

Puede mirar un número fijo, los nueve rasgos de esa neurona, en qué parte del cuerpo está, si está en la nariz, de qué costado, y los nueve rasgos de su
parienta más cercana. Todas miran el cuerpo que dejaron las sumas, así que el orden no importa.

- `siembra_letras.adn` siembra con `FP`, sin programa aparte para la placa. Lee `casa.txt` y `libro.txt`. La mitad de cada camada trae una, tres, cinco o
  diez letras nuevas; la otra mitad mezcla como siempre.
- **Control:** 320 cuerpos con las 15 letras, nuevas y heredadas, armados también en JavaScript, dan iguales número por número (`ver_arma.js` y `ver.js`). La jefa,
  que no tiene letras, da lo mismo que en la siembra anterior.
- `en_la_neurona.adn` es el primer intento: las letras en la cuenta de cada neurona, en cada paso del nado. Las respuestas eran correctas, pero
  una tanda pasaba de unos 7 a 28 segundos. Se guarda por si un día hace falta un reflejo que dependa de lo que pasa al nadar.

## La corona no retrocede

La nota junta músculo y pared en cada uno de los 32 comienzos y después suma, así que premiaba a la más pareja. En la camada 60 ganó una con menos
músculo y menos pared que la jefa. «No me pintó la 60» (Nicolás). Se volvió a la jefa 33, y desde entonces:

- si hizo todo en los 32 comienzos, la nota sale de los promedios de músculo y pared, que son la meta;
- para ser jefa no se puede hacer menos que la anterior en ninguno de los dos.

`entraron.txt` guarda a todas las que ganaron una silla en las primeras 75 camadas con letras; `relevo.js` arma la casa y la biblioteca de la corrida siguiente.

## La letra que le hablaba al vecino

En las primeras 75 camadas, un gen con letra heredado les hablaba a sus neuronas y además a las del gen que venía detrás en la lista. El control de
entonces sólo miraba letras recién nacidas y no lo vio. Se notó porque la jefa 33 no dio lo mismo al pasarla a otra corrida: la lista era otra, y el
vecino también. Corregido, la 33 vuelve a dar 9489, 28209 y 30170 escribiéndole ese segundo grupo como un gen más: `C` en 13.1 y en 16.1.

Por eso, en `entraron.txt`, las crías con letras heredadas no repiten sus números. Las que no tienen letras, sí.

## 150 camadas desde la jefa 33, y las letras apagadas una por una

Entraron 244 crías a la mesa y hubo 12 coronas (`entraron2.txt`). `casa.txt` y `libro.txt` son el relevo de esa corrida.

| | Músculo | Pared | Nado |
|---|---|---|---|
| Jefa 33 | 9489 | 28209 | 30170 |
| Reina del final | 9567 | 28318 | 30001 |
| La de más pared, que no fue reina | 9530 | 28939 | 30045 |

Para saber qué hace cada letra se le saca una sola a la reina y a la de más pared, y se nada desde los 32 comienzos de siempre y 16 nuevos
(`apaga_arma.js` y `apaga_mira.js`). Los cambios son el promedio de los 48, con dos errores de margen:

| Letra | Sin ella, la reina | Sin ella, la de más pared |
|---|---|---|
| `[11.1 musculo: propia P toque x3]` | músculo −136 ± 65 | músculo −98 ± 44 |
| `[16.0 dobla: habla BJ costado x-1]` | pared −208 ± 100, nado +113 ± 6 | pared −237 ± 129, nado +124 ± 8 |
| `[16.1 musculo: parienta.toque C musculo x31]` | músculo −52 ± 53 | músculo −50 ± 46 |
| todas juntas | músculo −83 ± 56 | músculo −53 ± 49 |

La `P` da fuerza y la `BJ` cambia nado por pared, en las dos. La `C` parece ayudar, en el límite de lo que se puede medir. Las demás mueven poco o
nada: el `no` con fuerza 158 no hace nada útil, y dos `H==` de fuerza mayor a 100 no cambian ni un número. La fuerza de un gen no dice cuánto trabaja.

## El examen que nadie había visto

«Me cuestiono si la jefa actual es la más fuerte» (Nicolás). No lo es. La nota sale siempre de los mismos 32 comienzos, así que la siembra elige a las que
andan bien en ésos. Con 144 comienzos que ninguna conocía (`examen_arma.js` y `examen_mira.js`), la diferencia con la reina y dos errores de margen:

| | Con los 32 | Con los 144 | Músculo contra la reina | Pared contra la reina |
|---|---|---|---|---|
| Reina del final | 9567 / 28318 | 9477 / 25406 | | |
| Casi reina | 9565 / 28701 | 9549 / 25384 | +72 ± 44 | −22 ± 734 |
| Cría de la camada 104 | 9571 / 27790 | 9525 / 25257 | +48 ± 26 | −149 ± 627 |
| La de más pared | 9530 / 28939 | 9462 / 25487 | −15 ± 19 | +81 ± 387 |
| Jefa 33 | 9489 / 28209 | 9407 / 25330 | −70 ± 16 | −76 ± 150 |

- La reina ganó músculo de verdad desde la jefa 33, y hay dos más fuertes que ella.
- **La pared verdadera ronda 25.400, no 28.000, y ninguna mostró una mejora.** Lo ganado en pared era conocer el examen.
- La tabla de las letras apagadas usa 48 comienzos, 32 de ellos conocidos: lo que dice de la pared hay que volver a medirlo con comienzos nuevos.

## Un tercio del cuerpo va duro

«Sólo movía la cola, pero los gusanos que observo mueven la parte de adelante y la de atrás» (Nicolás). Se midió cuánto se dobla cada una de las 23
articulaciones mientras nada (`dobla_arma.js` y `dobla_mira.js`), desde un comienzo, en la más fuerte y en la jefa 33:

- **De la 1 a la 8 no hay ningún músculo** y casi no se doblan: menos de un grado. Los 81 músculos van de la 9 a la 23.
- La que más se dobla es la 14, unos 13 grados. No es sólo la cola: trabajan el medio y la parte de atrás.
- Ningún gen podía arreglarlo: los genes cambian cómo se habla con los músculos, no dónde están. Eso lo decide el embrión.
- Las 45 neuronas que sienten el toque están todas adelante, de la 1 a la 6. Atrás no siente nada.
