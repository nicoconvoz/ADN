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
