# El lenguaje ADN, versión 1

Las palabras del lenguaje van en MAYÚSCULA; los nombres, en minúscula. Toda sentencia termina en `A`, salvo las que
abren o cierran bloques. `#` empieza un comentario.

## Lo que funciona

| Se escribe | Qué hace |
|---|---|
| `M nombre` | empieza una función; el último `M` es el programa principal |
| `L n INT, t TX A` | entrada: parámetros de la función. En el principal, se piden por teclado |
| `TAG valor A` / `TAG A` | devuelve un valor, o vuelve sin valor |
| `TGA` | termina el programa |
| `MI nombre (valores)` | llama a una función ya definida |
| `Z x valor A` | guarda; la primera vez crea la variable |
| `W x valor A` | constante |
| `I x INT A` | variable interna que empieza en 0, `""` o `no` |
| `V valor, valor A` | muestra, separados por un espacio |
| `S cond T … Y … TAA` | si, entonces, si no |
| `S cond T … KR cond T … DE … TAA` | varias condiciones; con `KR`, `DE` es obligatorio |
| `G cond … TAA` | repite mientras se cumpla |
| `G i … TAA` | con un entero, repite mientras no sea cero |
| `G i, j H<= 5 … TAA` | un bucle adentro de otro, en una línea |
| `G i KR cond, j … TAA` | con `KR`, la llave que abre ese bucle |
| `U valor X 1 … X 2, 3 … DE … TAA` | elige según el valor |
| `BJ` `JB` `BO` `JO` `OJ` | suma, resta, producto, división, resto |
| `H==` `H<` `H>` `H<=` `H>=` `P` | comparaciones; `P` entre dos valores es "distinto" |
| `C` `NQ` `P` adelante | y, o, no. `C` y `NQ` no miran el segundo valor si no hace falta |

Prioridad, de mayor a menor: signo (`JB x`), `BO JO OJ`, `BJ JB`, `OB`, comparación, `P`, `C`, `NQ`. Los paréntesis agrupan.

**Tipos:** `INT` (entero sin tope), `DEC` (decimal exacto), `TX` (texto UTF-8), `LOG` (`si` o `no`). El primer valor fija el tipo de la
variable. La división de enteros corta hacia cero, y el resto lleva el signo del dividendo.

## Decimales exactos: `DEC`

Un `DEC` guarda su numerador y su denominador, así que no se pierde ninguna cifra: `0.1 BJ 0.2`
es `0.3`, y un tercio por 3 es 1. Hay un ejemplo en [decimales.adn](../ejemplos/decimales.adn).

| Se escribe | Qué hace |
|---|---|
| `Z x 3.14 A` | con punto es `DEC`; `7.0` también. La coma separa valores |
| `0.(3)` | lo que va entre paréntesis se repite sin fin: es un tercio |
| `x JO 2` | si uno de los dos es `DEC`, la división es exacta. Entre dos `INT` corta, como siempre: `7 JO 2` es 3 y `7.0 JO 2`, 3.5 |
| `x OJ 2` | lo que sobra después de sacar 2 una cantidad entera de veces: `7.5 OJ 2` es 1.5 |
| `INT x` | la parte entera, cortada hacia cero |
| `DEC n` | el mismo entero, para dividirlo exacto: `DEC 1 JO 3` |

- **Mostrar:** si las cifras terminan, salen todas. Si no, lo que se repite va entre paréntesis: `0.1(6)`. Con más de 40 cifras
  después del punto sale como fracción: `1/1000003`. Ese 40 es criterio, no medición.
- **Leer:** `L x DEC` acepta lo mismo que se muestra (`0.5`, `0.(3)`, `1/3`), y también la coma.
- **Mezclar:** un `INT` sirve donde va un `DEC`. Al revés no: hay que cortar con `INT`.
- Va en variables, funciones, listas, matrices, mapas, uniones y `U`. También en las cuentas de matrices enteras.
- La fracción siempre está reducida y con el denominador positivo, así que cada número tiene una sola forma.
- **Lo exacto ocupa.** Sumar decimales comunes no agranda nada; sumar fracciones muy distintas sí, porque el denominador las tiene
  que contener a todas. `1 + 1/2 + … + 1/3000` termina con más de mil cifras, y son todas ciertas.
- Una raíz casi nunca es una fracción: se guarda sin resolver, como cuenta la parte que sigue. Los logaritmos faltan.

Medido contra las fracciones de Go (`big.Rat`), con el mismo resultado: ADN gasta entre 78 % y 97 % menos cómputo en sumas de
décimos, interés compuesto y sumas de inversos. Con fracciones de más de unas 12.000 letras gana Go: ahí conviene trabajar
desde la raíz. Los números están en la
[bitácora](bitacora.md). Los decimales del procesador son más rápidos que los dos, pero ahí `0.1 + 0.2` no es `0.3`.

## Raíces exactas: `RZ`

`RZ 2` no se calcula: se guarda como `√2`, se trabaja desde ella, y las cifras salen sólo cuando
alguien las pide. Hay un ejemplo en [raices.adn](../ejemplos/raices.adn).

| Se escribe | Qué hace |
|---|---|
| `Z x RZ 2 A` | raíz cuadrada, exacta. Es un `DEC` |
| `RZ (2, 3)` | raíz cúbica, `2^(1/3)`. El índice es cualquier entero o fracción mayor que cero |
| `V x` | muestra `√2` |
| `x BO x` | 2, justo |
| `RZ 8 BJ x` | `3√2`: los cuadrados salen de adentro y las raíces iguales se juntan |
| `RZ (2, 3) BO x` | `2^(5/6)`: multiplicar suma los exponentes |
| `1 JO (1 BJ x)` | `-1+√2`: al dividir, las raíces no quedan abajo |
| `DEC (x, 20)` | con 20 cifras después del punto, cortadas hacia cero: `1.4142135623730950488` |
| `INT x` | la parte entera, 1 |

- Las raíces cuadradas se muestran con `√`, y las demás como la base con su exponente: `3*2^(1/3)`, `5^(2/3)/2`.
- Va en todos los lugares donde va un `DEC`. `RZ` toma sólo el valor que sigue: `RZ (a BJ b)` lleva paréntesis.
- **Comparar es exacto.** Dos números son iguales si su diferencia no deja ningún pedazo. El orden de dos pedazos sale de sus
  cuadrados; con más, se sacan las cifras que hagan falta para saberlo.
- `DEC (x, n)` también corta un decimal común: `DEC (2 JO 3.0, 2)` es `0.66`.
- La raíz de índice par de un número negativo frena el programa y dice la línea; la de índice impar es negativa: `RZ (JB 8, 3)` es
  `-2`. La raíz de una raíz también es exacta, `RZ RZ 2` es `2^(1/4)`, y la de una suma de raíces todavía no está.
- Un índice muy grande pide números muy largos: `DEC (RZ (2, 1000), 5)` trabaja con más de 5.000 cifras.
- **Lo que cuesta:** `√2 BJ √3` no se junta, son dos pedazos. Multiplicar muchas raíces distintas los multiplica.
- Un cuadrado escondido detrás de un divisor de más de 65.536 puede quedar adentro, porque buscarlo tardaría demasiado. El valor
  es el mismo, y al sumar, restar o comparar se reconoce igual.
- `L x DEC` no lee raíces desde el teclado.

## Listas y matrices

El número romano pegado a la `F` dice cuántas dimensiones hay: `F` o `FI` es una lista, `FII` una matriz, `FIII` un
cubo, `FX` diez dimensiones. Los lugares se cuentan desde 1. Hay un ejemplo en [matriz.adn](../ejemplos/matriz.adn).

| Se escribe | Qué hace |
|---|---|
| `FI x INT A` | lista vacía |
| `FI x 8 10 6 A` | lista con esos valores |
| `FII m (1 2 3) (4 5 6) A` | matriz de dos filas y tres columnas |
| `FII m (1000, 1000) Z 0 A` | matriz de ese tamaño, con 0 en todos los lugares |
| `LF x 2` / `LF m (2, 3)` | lee un lugar. En listas, una cuenta va entre paréntesis: `LF x (i BJ 1)` |
| `FZ x 2 valor A` / `FZ m (2, 3) valor A` | cambia un lugar |
| `FB x valor A` / `FJ x A` | agrega al final; saca el último |
| `FH x` / `FH (m, 2)` | largo; tamaño de esa dimensión |
| `Z letras LF t A` | si `t` es un texto guardado, la lista de sus letras |
| `Z b a A` | copia: después, cambiar una no toca la otra |

Una función recibe y devuelve listas y matrices (`L x FI INT A`). Lo que entra por `L` se presta para leer; para
cambiarlo se copia con `Z`. Salirse de los límites frena el programa y dice la línea.

### Cuentas con matrices enteras

| Se escribe | Qué hace |
|---|---|
| `a BJ b` / `a JB b` | suma o resta lugar por lugar, con la misma forma |
| `a BO b` | producto de matrices: las columnas de `a` tienen que ser las filas de `b` |
| `a BO 3`, `3 BO a`, `JB a` | cada lugar por ese número, o con el signo cambiado |
| `a JO 3` / `a OJ 3` | cada lugar dividido por ese número, o su resto |
| `V a A` | cada fila en su renglón; con más dimensiones, un renglón vacío entre matrices |

Salvo el producto de dos matrices, vale para listas y para cualquier cantidad de dimensiones, de `INT` o de `DEC`. Si las formas
no coinciden, el programa frena y dice la línea. Se mezclan en una sola cuenta: `Z c a BO b BJ a BO 2 A`. Para pasarle el
resultado a una función, primero se guarda con `Z`.

Un entero ya es un decimal, también adentro de una matriz, así que se mezclan: `INT` con `DEC` da `DEC`. `a JO 2` corta hacia cero si todo es entero, y es exacto si hay un decimal.
Una matriz de decimales se crea con `FII a (n, n) Z DEC 0 A`, y hay un ejemplo en
[matriz_decimales.adn](../ejemplos/matriz_decimales.adn). Por dentro, sus lugares guardan numeradores
y la matriz entera comparte un solo denominador, así que sus cuentas son las de enteros. Si el denominador común no entra en el
procesador, se hace lugar por lugar, con el mismo resultado.

Con raíces, la matriz se abre en capas: una para las fracciones y otra para lo que acompaña a cada raíz. Si hay una sola raíz, la
matriz entera se enlaza a ella. Nada de eso se ve desde afuera, y hay un ejemplo en
[matriz_raices.adn](../ejemplos/matriz_raices.adn).

- El orden de un producto de matrices cuenta, y los atajos del compilador lo respetan.
- Antes de multiplicar se averigua una sola vez qué tan grande puede ser un total. Si entra en el procesador, no se controla
  nada más; si no, los números crecen como siempre.
- Si una matriz guarda sólo lo escrito, se recorre sólo lo escrito.
- Lo que nadie guarda se devuelve en el momento. Medido: 200.000 vueltas ocupan lo mismo que 40.000, unos 680 KB.

**Memoria.** Sólo se ocupa lo usado, con las reglas de Janax. Una lista nace vacía, duplica su lugar cuando se llena y
devuelve la mitad cuando usa un cuarto. Una matriz hecha con tamaño guarda sólo lo que difiere de su valor inicial, y pasa
a guardarse entera cuando su tabla ocuparía lo mismo. Medido: una `FX` de diez mil millones de lugares con un millón
escritos ocupa 33 MB (51 MB mientras crece); una `FII` llena de 1000 × 1000, 8 MB.

## Objetos y relaciones

Un mapa une objetos con relaciones que tienen nombre. Cada relación se escribe una sola vez y se lee de los dos lados. En la
pregunta, **lo que se deja afuera es la respuesta**. Hay un ejemplo en [mapa.adn](../ejemplos/mapa.adn).

| Se escribe | Qué hace |
|---|---|
| `FW casa A` | un mapa vacío |
| `FB casa (ana madre luis) A` | ana es madre de luis; escribirlo dos veces es lo mismo que una |
| `LF casa (ana madre)` | de quién es madre |
| `LF casa (madre luis)` | quién es la madre |
| `LF casa (ana luis)` | qué los une, sin importar el orden |
| `LF casa (ana madre vive)` | encadena: dónde viven sus hijos. También al revés: `(madre vive mendoza)` |
| `LF casa (ana madre luis)` | `luis` si se llega a él, y si no, nada |
| `FJ casa (ana madre luis) A` | corta esa relación |
| `FJ casa (ana madre) A` | corta todas las que contestarían esa pregunta |
| `FJ casa (ana) A` | saca a ana con todas sus relaciones |
| `FH casa` / `V casa A` | cuántas relaciones hay; las muestra, una por renglón |

- La respuesta es una lista de `TX`, sin repetidos y en el orden en que se escribió. Si no hay ninguna, viene vacía.
- Adentro del paréntesis, una palabra es ella misma. Una de varias palabras va entre comillas: `"Buenos Aires"`. El valor de una
  variable va entre paréntesis: `LF casa ((quien) madre)`. Si una palabra suelta también es una variable, no compila y lo avisa.
- **Las banderas** (Nicolás): cada palabra lleva marcado si es objeto, relación o ambas cosas. Se prenden al usarla y se apagan
  solas cuando se corta la última relación que la usaba así. Con eso se sabe cómo leer cada pregunta.
- Si una palabra es ambas cosas, primero se la lee como relación. Con una coma, `(ana, madre)`, son dos objetos y se pregunta
  qué los une.
- Un mapa se copia con `Z`, entra en una función con `L casa FW` y se devuelve con `TAG`.

**El mapa no sabe con qué se relaciona algo hasta que se lo preguntan** (Nicolás). Al escribir una relación sólo se la anota. Al
preguntar se mira a un paso de distancia y sólo hacia ese lado; encadenar es dar otro paso desde ahí. Si a un objeto con muchas
relaciones distintas se le pregunta una y otra vez, se ordenan las suyas, y sólo las de ese lado.

Medido con 20.000 relaciones: una pregunta tarda entre 0,2 y 0,5 millonésimos de segundo, y cada relación ocupa entre 170 y 345
bytes con sus palabras, según cuántas se repitan.

### Datos sueltos en los objetos

Un dato es una relación más, que termina en un valor: un número, un texto, `si` o `no`. Por eso también se lee de los dos lados.
Hay un ejemplo en [datos.adn](../ejemplos/datos.adn).

| Se escribe | Qué hace |
|---|---|
| `FZ casa (ana edad) 52 A` | la edad de ana es 52, y reemplaza a la que tenía |
| `LF casa (ana edad INT)` | la edad como número, para hacer cuentas |
| `LF casa (ana edad)` | la edad como lista de textos, igual que cualquier pregunta |
| `LF casa (edad 52)` | quiénes tienen 52 |
| `LF casa (ana madre edad)` | las edades de sus hijos |
| `FJ casa (ana edad) A` | borra el dato |

- `FZ` reemplaza y `FB` agrega: con `FB`, ana puede tener dos edades.
- **Un tipo al final de la pregunta** (`INT`, `DEC`, `TX` o `LOG`) pide un solo valor de ese tipo. Si no hay ninguno, si hay más de uno o si
  es de otro tipo, el programa frena y dice la línea. Para saber antes si hay respuesta, se guarda la lista y se mide con `FH`.
- Las respuestas no se repiten: si dos hijos tienen 20, `LF casa (ana madre edad)` contesta un solo `20`. Para contar hijos se
  pregunta por ellos, no por sus edades.
- El número `52` y el texto `"52"` son dos palabras distintas; también `si` y `"si"`. En la 1.2.0, `si` suelto era un texto.
- Los números no tienen tope, como los demás.

Medido: cambiar un dato tarda entre 0,2 y 0,4 millonésimos de segundo, y alrededor de 1 si el objeto tiene 20.000 relaciones.

## Unir cualquier cosa: `OB`

`OB` pone los bits de un valor detrás de los de otro: números, textos, `si` o `no`, y otras uniones. Cada pedazo recuerda dónde
termina y qué era. Hay un ejemplo en [union.adn](../ejemplos/union.adn).

| Se escribe | Qué hace |
|---|---|
| `Z saludo "Hola, " OB nombre A` | une; `V saludo A` muestra los pedazos pegados, cada uno en su forma |
| `OB tira A` | una unión vacía |
| `FB tira 52 A` | agrega al final |
| `LF tira (2 INT)` | el segundo pedazo, que tiene que ser un número; también con `DEC`, `TX` y `LOG` |
| `FH tira` | cuántos pedazos tiene |
| `a H== b` / `a P b` | si dos uniones son iguales, pedazo por pedazo, o distintas |

- `OB` va después de las sumas y antes de las comparaciones: `"total: " OB 2 BJ 3` muestra `total: 5`.
- Los pedazos no se cambian ni se sacan. Una unión se copia con `Z`, entra en una función con `L t OB` y se devuelve con `TAG`.
- Donde se pide un `TX`, una unión es el texto que muestra: `u H== "Nico52"`, `MI saludar ("Hola, " OB nombre)`, una lista de `TX`, un
  mapa, `U`, `W` o una variable que ya es `TX`. Entre dos uniones, en cambio, se comparan los pedazos: `1 OB 2` y `12 OB ""` muestran
  lo mismo y son distintas.
- Para agregar muchas veces conviene `FB t x A`; `Z t t OB x A` copia todo cada vez.

**Cómo vuelve cada uno a su forma** (Nicolás). Los números no tienen un largo fijo: 5 y 3 pegados dan los mismos bits que 2 y 7.
Entonces se guarda antes el largo, con cada bit al lado de su inverso. Un bit y su inverso nunca son iguales, así que el primer
par igual es la costura donde termina el largo. La costura `00` anuncia un número y la `11`, un texto o un `si`/`no`. El 5 ocupa 9
bits, y un texto de 1.000 letras simples, 28 más que sus letras.

Medido: agregar un número o una palabra tarda unos 30 ns; armar `"Hola, " OB nombre OB 7` y compararlo con un texto, 167; leer los pedazos en orden, unos 30 por pedazo. Leer salteado hay que buscarlo
desde el último leído o desde el comienzo: 3.600 ns de promedio entre 1.000 pedazos.

## La ventana: `FV` y `FL`

Una matriz de enteros es una imagen: cada lugar, un color. Viene de la pantalla de Janax SO, también de Nicolás.

```
FII p (120, 200) Z 0 A      # 120 filas por 200 columnas, en negro
FI s INT A                  # acá queda anotado lo que pasa
FZ p (3, 5) 16711680 A      # un punto rojo
FV p A                      # muestra la matriz
FL s A                      # duerme hasta que pase algo
FL s 33 A                   # igual, pero a los 33 milésimos de segundo sigue
```

- **El color** es rojo × 65536 + verde × 256 + azul, cada uno de 0 a 255. Lo que pase de 16777215 no se ve y queda para el programa:
  si cada casilla guarda capa × 16777216 + color, pintar sólo cuando el número es mayor deja adelante lo que está adelante.
- **`FL`** deja cuatro números en la lista: qué pasó, fila, columna y detalle. La fila y la columna son 0 fuera del dibujo.

| Qué | Pasó | Detalle |
|---:|---|---|
| 0 | el tiempo pedido | 0 |
| 1 | el mouse cambió de casilla o de botones | botones apretados: 1 izquierdo, 2 derecho, 3 los dos |
| 2, 3 | un botón bajó, o subió | 1 izquierdo, 2 derecho |
| 4 | una tecla | su número en Windows: 37 a 40 son las flechas |
| 5 | se cerró la ventana | 0 |
| 6 | cambió de tamaño | 0; la fila y la columna traen el alto y el ancho en puntos de pantalla |
| 7 | un carácter | su número en Unicode |
| 8 | empezó o dejó de estar en uso | 1 o 0 |

- **El tiempo va por latidos:** cada uno se cuenta desde el anterior, así lo que el programa tarda en dibujar no se suma.
- **Dormir no gasta**, y mostrar lo mismo otra vez tampoco dibuja.
- **Al cerrarla**, `FL` avisa una sola vez; si el programa vuelve a escuchar, termina. Un programa que nunca escucha deja su dibujo
  hasta que se cierre la ventana.
- `FV` y `FL` son también los números romanos 5 y 50: con un nombre nuevo declaran una matriz de esas dimensiones.

**Protección de brillo.** Lo que se muestra es una meta, y la ventana va hacia ella: cada casilla avanza un cuarto del camino en cada
paso, como una estela, y ninguna hace más de tres destellos por segundo, tampoco en rojo puro, aunque el programa lo intente. Es el
máximo de la norma WCAG 2.3.1. Un cambio de blanco a negro tarda así algo más de medio segundo en completarse. Cuida a las personas,
pero no es un certificado: quien sea fotosensible debe tener cuidado igual.

Hay dos ejemplos: `pizarron.adn`, para dibujar con el mouse, y `cubo.adn`, un cubo que gira hecho sólo con enteros. Con la variable
de entorno `ADN_SIN_VENTANA` puesta, el programa corre sin abrir ninguna.

## Archivos: una etiqueta es un archivo

Vienen de Janax SO, también de Nicolás. Un archivo se usa con las mismas palabras que una lista; donde iría el nombre va su
etiqueta, que es un texto: `"notas.txt"`. Si sale de una variable o de una cuenta, va entre paréntesis: `(carpeta OB "/a.txt")`.
Hay un ejemplo en [notas.adn](../ejemplos/notas.adn).

| Se escribe | Qué hace |
|---|---|
| `FZ "notas.txt" valor A` | el archivo pasa a decir eso |
| `FB "notas.txt" valor A` | lo agrega al final, en otro renglón; si no existía, lo crea |
| `LF "notas.txt"` | todo lo que dice, como un `TX` |
| `LF "notas.txt" (TX)` | una lista con sus renglones |
| `LF "notas.txt" (INT)` | una lista con sus números, separados por espacios o renglones; también `DEC` y `LOG` |
| `LF "notas.txt" (100, 20)` | 20 bytes desde el 100, o los que haya, sin leer el resto |
| `FH "notas.txt"` | cuántos bytes tiene; -1 si no existe |
| `FJ "notas.txt" A` | borra el archivo |
| `FL "notas.txt" A` | duerme hasta que alguien más lo cambie |

- **Se escribe lo mismo que mostraría `V`**, y lo que se escribe se vuelve a leer igual. Una lista de `TX` va un texto por renglón.
- **Para muchos renglones**, juntarlos en una lista y agregarla de un tirón: abrir el archivo es lo que más cuesta.
- **Nadie se estorba:** cada sentencia abre y cierra, y mientras tanto otros programas pueden leer, escribir y borrar.
- Leer uno que no existe frena el programa, que dice la línea y el nombre. `FH` lo pregunta antes.

**El centinela, `FL`.** No da vueltas mirando: Windows lo llama, y dormido no gasta nada. Avisa cuando el archivo lleva 68 milésimos
quieto, para no leer uno a medio escribir. Si cambió después de la última vez que el programa lo leyó o lo escribió, sigue
enseguida: ese aviso no se pierde. También avisa cuando nace o se borra. Un programa que escribe y no cierra avisa recién cuando
Windows anota el cambio, que puede ser al cerrar.

## Remeros: funciones que corren a la vez

Vienen de Janax SO, también de Nicolás. Cada trabajo corre en su propio camarote, con sus propias variables, y lo lleva un
remero; hay tantos remeros despiertos como procesadores. Hay un ejemplo en [remeros.adn](../ejemplos/remeros.adn).

| Se escribe | Qué hace |
|---|---|
| `FR partes INT A` | declara una fila de trabajos que responden un `INT`; sin tipo, no responden nada |
| `FB partes MI cuenta (1, 100) A` | agrega un trabajo, y el programa sigue sin esperarlo |
| `LF partes 1` | la respuesta del primero; si todavía no está, duerme hasta que esté |
| `FH partes` | cuántos trabajos se agregaron |
| `FL partes A` | duerme hasta que terminen todos |

- **Las respuestas van en el orden en que se pidieron**, no en el que terminan. Lo que cada uno muestra con `V` sale por renglones
  enteros, en el orden en que ocurre.
- **Nada se comparte:** un trabajo recibe copias. Así ninguno puede cambiarle algo a otro por la mitad, y no hacen falta candados.
- **El programa termina cuando terminan todos.** Si un trabajo falla, el programa entero frena y dice la línea; lo que los otros
  estaban haciendo se corta ahí.
- **Los trabajos chicos viajan de a varios.** Un remero se lleva tantos como se hacen mientras otro se despierta, así que
  repartir en un bucle y leer la respuesta cuesta cerca de 0,25 microsegundos por trabajo. No hay nada que ajustar.
- **Los trabajos grandes se parten solos** cuando hay remeros desocupados, si la función que se le dio al remero tiene un bucle que
  sólo suma: `G i H< n … Z t t BJ algo A … Z i i BJ 1 A TAA`. El resultado es el mismo que sin partir. Para que se pueda:
  - el número avanza siempre lo mismo, una vez por vuelta, hasta un fin que no cambia (un número o una variable);
  - lo único que cambia afuera del bucle son totales `INT`, con `Z t t BJ …` o `Z t t JB …`, y adentro nadie los lee;
  - no muestra, no pregunta, no usa archivos, no saluda ni sale por la mitad con `TAG`, tampoco en las funciones que llama.

  Si no se cumple, lo hace un solo remero, como está escrito. Si dos vueltas distintas fallan, el error que se ve puede ser el de
  cualquiera de las dos.
- La ventana conviene manejarla desde un solo camarote.

### FP: la fila de la placa de video

`FP partes INT A` declara una fila igual a la de `FR`, pero sus trabajos los hace la placa de video, miles a la vez. `FB`, `LF`,
`FH` y `FL` se escriben igual. Quien programa decide a dónde va cada fila; el compilador no lo cambia por su cuenta.
Hay un ejemplo en [placa.adn](../ejemplos/placa.adn).

- **La placa hace los trabajos hechos de cuentas, de listas y de matrices:** reciben `INT`, `LOG`, listas (`FI`) o matrices de ellos, responden `INT` o `LOG`, y
  usan `Z`, `W`, `I`, `S`, `G`, `TAG`, las cinco operaciones, comparaciones, `C`, `NQ`, `P` y otras funciones iguales a ésas que no se
  llamen a sí mismas. Con listas: `FI`, `LF`, `FZ`, `FB`, `FJ`, `FH` y la copia con `Z`. Con matrices, de hasta 16 dimensiones: leer,
  escribir, `FH (m, 2)`, copiar, y las cuentas enteras, como `Z c a BO b BJ a BO 2 A`.
- **Un producto de matrices tiene su puerta** (Nicolás): se mira una vez qué tan grande puede ser un total y, si entra en 64 bits, adentro no se
  controla nada. También va por tramos, así que uno grande no traba la pantalla.
- **El lugar para las listas se ajusta solo:** cada trabajo empieza con poco, y si no le alcanza vuelve a empezar con el doble. Una lista
  prestada viaja una sola vez aunque la usen miles de trabajos seguidos.
- **El tamaño de los números también se ajusta solo.** Empiezan con 64 bits. Si a un trabajo no le alcanza, sale primero una exploración: el
  mismo programa, que sólo anota qué tan grande se hace cada cuenta. Después se arma a medida, con 32, 64, 128, 256 o 512 bits por
  número, y lo ancho va sólo donde hace falta. Cada cuenta controla que entró; si algo no se vio al explorar, se ensancha y sigue.
- **Lo demás lo hacen los remeros, sin avisar y con la misma respuesta:** textos, decimales, una lista o una matriz como respuesta, `V`, números que
  pasan de 512 bits o una computadora sin placa. Un error, como dividir por cero, se dice igual y con su línea.
- **Los trabajos se juntan** y salen todos cuando se pide la primera respuesta, con `FL`, o cuando termina quien los pidió.
- **La pantalla no se traba:** un trabajo largo va por tramos, y entre uno y otro la placa atiende a los demás programas.
- **Conviene con miles de trabajos largos.** La primera vez hay que preparar la placa, cerca de un segundo. Medido en una Radeon RX 550
  contra un Pentium G5420 de 2 núcleos, con las dos respuestas iguales:

  | Trabajo | `FR` | `FP` |
  |---|---|---|
  | 10.240 partes, 6.960 millones de vueltas | 12,1 s | 5,1 s |
  | 5.120 partes, 284 millones de vueltas | 0,5 s | 1,1 s |
  | 2.560 redes de 300 neuronas con listas, 200 pasos | 10,8 s | 2,2 a 2,5 s |
  | las mismas redes, 20 pasos | 0,9 s | 0,9 s |
  | 2.560 nados del gusano entero, con cuentas de hasta 146 bits, la primera vez | 44 s | 43 s |
  | otros 2.560 nados en el mismo programa | 42 s | 7 s |
  | los primeros 2.560, al abrir el programa otra vez | 44 s | 11 s |
  | 2.560 juegos de la vida de 24 × 24, 600 vueltas, lugar por lugar | 18,9 s | 2,6 s |
  | 2.560 matrices de 24 × 24, 1.000 veces `Z r (r BO 3 BJ m BO i JB r JO 7) OJ 1000003 A` | 16,4 s | 5,3 s |
  | 2.560 matrices de 24 × 24, 800 productos cada una | 8,0 s | 7,6 s |

  Los productos enteros empatan, porque en el procesador ya va por instrucciones de a varios.
  La primera vez de los nados incluye explorar y armar el programa a medida, unos 32 s. Los 42 s son los 44 sin el arranque del programa.

  Si otro programa usa la placa a la vez, se reparte: con otro trabajando, el primero tardó 20 s.
- **Lo armado queda guardado** en un archivo al lado del programa: `nado.exe` deja `nado.exe.placa`, y la próxima vez no se explora ni se
  arma de nuevo. El del nado pesa 1,6 MB. Sólo se usa si es de esta placa, de este controlador y de esa misma función; al recompilar se
  vuelve a armar lo que cambió. Se puede borrar cuando se quiera: si falta, está dañado o no hay permiso para escribirlo, el programa
  tarda más y responde lo mismo.
- `ADN_PLACA=0` en el entorno la apaga, y `ADN_PLACA_DICE=1` muestra por el canal de errores cuántos trabajos hizo, cuántas exploraciones, cuánto
  tardó y cuántos programas armados trajo del disco.

### Saludos

Una caja de saludos lleva valores de un camarote a otro.

| Se escribe | Qué hace |
|---|---|
| `FS avisos TX A` | declara una caja de saludos con textos |
| `L avisos FS TX A` | así la pide una función |
| `FB avisos valor A` | saluda, y sigue sin esperar |
| `LF avisos` | toma el saludo más viejo; si no hay, duerme hasta que llegue |
| `FH avisos` | cuántos hay; si no hay, duerme hasta que llegue uno, y da 0 cuando ya nadie puede mandar otro |

`G FH avisos V LF avisos A TAA` atiende todos los saludos y termina solo. Un saludo no se pierde ni llega dos veces, y dormido no
gasta nada. Cuando todos duermen y ya nadie puede saludar, se avisa primero a quien nadie más podría despertar, así una cadena
termina desde su comienzo. Un `LF` que se queda sin quien le salude frena el programa y dice la línea.

## Dos listas como dos círculos

Es el Venn de Janax SO. Las palabras de las condiciones, entre listas de una dimensión, dicen de cada elemento en cuál tiene que
estar. Hay un ejemplo en [venn.adn](../ejemplos/venn.adn).

| Se escribe | Da |
|---|---|
| `a C b` | lo que tienen las dos |
| `a C P b` | lo que sólo tiene `a` |
| `P a C b` | lo que sólo tiene `b` |
| `a NQ b` | todo: primero lo de `a`, después lo que agrega `b` |
| `H< a` | `a` en orden, de menor a mayor |
| `H> a` | de mayor a menor |
| `LF a (3, 10)` | diez elementos desde el tercero, o los que haya |

- El resultado es una lista nueva: se guarda con `Z` o se muestra con `V`. Se combinan: `Z c H< (a NQ b) A`.
- Con `C` y `NQ` cada elemento sale una sola vez, en el orden de la primera lista. `a NQ a` quita los repetidos.
- `H<` y `H>` conservan los repetidos. Los textos van por sus bytes: las mayúsculas antes que las minúsculas, y la ñ y las
  letras con tilde después de la z.

## El ADN madre: un programa que nace distinto cada vez

Idea de Nicolás Astorga. Se escriben dos secuencias, y de una célula madre crece un programa entero. Hay ejemplos en
[celula.adn](../ejemplos/celula.adn), [asocia.adn](../ejemplos/asocia.adn) y [madre.adn](../ejemplos/madre.adn).

```
BJ JB BO A
producto pan leche queso miel A
precio 1200 1850 9400 5200 A
cantidad 40 25 6 10 A
```

- **La forma** va primero: las letras de las cuentas con que se puede armar. No dice qué va a ser. **Cada letra es una división**: con
  más letras, crece más. Repetir una letra le da más oportunidades.
- **Los parámetros** son listas. Los textos ponen los nombres de las filas y no hace falta escribirles comillas, salvo que lleven
  espacios o estén todos en MAYÚSCULA. Un número puede ser una cuenta entre paréntesis: `(30 BJ 5)`.

| Letra | Genes |
|---|---|
| `BJ` | suma vecinos, las puntas, acumula, el total, o suma dos listas |
| `JB` | resta vecinos o las puntas, cuánto le falta a cada uno para el mayor, o resta dos listas |
| `BO` | multiplica dos listas, o una por sí misma |
| `JO` | divide dos listas, cuántas veces el anterior es cada uno, qué porcentaje del total, o el promedio |
| `OJ` | lo que sobra de dividir dos listas, cada uno por el anterior, o de a dos |

**Aprende sola.** No hay que decirle qué es cada lista. Antes de crecer prueba todas las cuentas con todas las listas, y después con lo
que salió, hasta que una lista resulta ser la cuenta de otras, o algo da siempre lo mismo:

| Si la semilla tiene | Dice |
|---|---|
| precio, cantidad e importe | `importe es precio por cantidad` |
| `lado 3 5 8 11 A` y `area 9 25 64 121 A` | `area es lado por sí mismo` |
| `nacio 1982 1987 1992 1997 2002 A` | `cuánto cambia nacio: siempre 5` |

- **Para no confundir una casualidad con un hallazgo**, la coincidencia tiene que ser más difícil que todo lo que probó hasta ahí. Por eso
  con dos o tres números chicos suele callar. Y lo que da siempre lo mismo no vale si a sus mellizos, que tienen números de la suerte,
  también les pasa.
- **De ahí sale qué se puede sumar.** Cada lista es una cosa, y sólo se suman o restan cosas iguales: precio con precio, no precio con
  cantidad. Dos listas son lo mismo si sus nombres empiezan con la misma palabra, `precio_lunes` y `precio_martes`, o si lo aprendió
  de los números. Multiplicar junta dos cosas distintas, y dividir las separa.
- Un gen que podría dividir por cero queda callado, y también el que volvería a hacer una lista que ya está.
**Dibuja y escribe.** Dos letras más en la forma, y se ve en [dibuja.adn](../ejemplos/dibuja.adn):

| Letra | Genes que pide |
|---|---|
| `FV` | hace con una lista un camino, una flor, anillos, un telar, lazos o una ciudad; y con un dibujo, lo repite en ronda, le agrega su espejo, lo mete adentro de sí mismo, lo abre en tres ramas o lo pone encima de otro |
| `V` | escribe una frase cierta sobre una lista: quién gana, quién es el más chico, cómo sube y baja, si uno solo pasa a los demás, si dos listas van para el mismo lado, y qué nombre nacería al cruzar dos |

- **Un dibujo también es una célula,** hecha de trazos, así que crece como las cuentas. Cada célula lee sólo los genes de su tipo: si el
  que le toca no es para ella, lee el que sigue.
- **Los números mandan:** el valor da el tamaño y el color, del azul al rojo, y en un camino dice cuántos grados dobla.
- Los dibujos se muestran de a uno y crecen trazo por trazo, con una frase y su nombre abajo, escritos a mano. Un clic o una tecla de
  letra pasa al que sigue. Las frases salen también por la consola.
- Si las copias fueran a tapar más de la mitad del cuadro, el dibujo pierde trazos antes de copiarse. La mitad es un criterio.
- Van con la protección de brillo de la ventana, y cuando el dibujo termina de crecer el programa duerme.

**Un genoma de verdad.** Los datos pueden ser genes de un ser vivo, pegados como se publican, en mayúsculas y en los renglones que haga
falta. Los 12 de un gusano están en [gusano.adn](../ejemplos/gusano.adn):

```
FV FV V A
nd6 ATAGTAAAAGTGTTTTTTGTTTTAGCTGTTTTAAGTAGGATT
    ATTAGATATATTAATATTGACCCTATAAAAAGAAGTTTTTTT TAA A
nd4l ATTATATTTTTATTTGTGTCTTTGTTTATATTTATTTTTAAA TAG A
```

- **Se lee como en una célula:** de a tres letras, desde la primera hasta el primer final. Cada trío dice uno de los 20 aminoácidos, y
  juntos son una proteína.
- **La proteína es la secuencia de esa célula.** Cada aminoácido pide un gen de la madre, y sus hijas siguen leyendo la misma proteína.
- **Los números de la célula** son cuántas veces usa cada aminoácido: 20 filas, con su nombre.
- **No hay suerte:** del mismo genoma y la misma forma nace siempre el mismo. Las letras de la forma dicen qué genes puede pedir y cuántas
  veces se divide.
- **Qué aminoácido va con qué gen es un acuerdo nuestro,** no de la naturaleza: los dos en su orden. Con `FV` y `V` los genes también son
  20. Si hay más, los tríos que dicen lo mismo se los reparten.
- Conoce dos códigos: el común y el de las mitocondrias de gusanos e insectos. Usa el segundo si algún gen tiene un `TGA` antes del
  final, porque en el común ahí se cortaría.
- Se pega sólo la parte que se traduce, no el genoma corrido: no busca dónde empieza cada gen. Un renglón que sea sólo `A` termina la lista.
- El hijo de un genoma puede ser padre: se copia al lado del `.exe` de otra semilla, con el nombre de esa familia y sus mismos 16 signos.

**De las cuentas:**

- Con un gen de `JO` las cuentas son exactas. Al mostrarlas, lo que no entra en 9 cifras después del punto se corta en 2.
- Aprende de números de hasta 64 bits. Las listas con números más grandes, o con cuentas de `DEC` o `RZ`, se usan igual, pero no se
  dividen ni enseñan nada.

**Cómo crece.** Cada lista de números es una célula. Todas llevan la secuencia entera, y cada una lee dos genes en otro lugar: así se
divide en dos hijas, que hacen algo con lo que ella dejó. Un gen que necesita otra lista toma la de otra célula con las mismas filas.
Si no la encuentra, o si repite lo que ya está, queda callado.

**Siempre termina.** Cada gen termina y cada división gasta una letra de la forma. Un cuerpo de más de 8 MB no se escribe, y se avisa.

**La herencia.** El hijo queda escrito al lado del `.exe`, en ADN, con el hash de su propio texto como nombre:
`ventas_6c71a7df866f1d2b.adn`. Arriba dice su secuencia y quiénes son sus padres.

- Los hijos que siguen ahí son los padres del próximo: la suerte elige dos, cruza sus secuencias en un punto y cambia hasta un gen por
  cada padre. El primero nace sólo de la suerte.
- **Elegir es borrar.** El hijo que se borra no deja descendencia. Para empezar de nuevo, se borran todos.
- El que gusta se compila solo y vuelve a ser el mismo.
- Nadie nace dos veces mientras su archivo siga ahí. Si en mil intentos no aparece nadie nuevo, vuelve uno y lo avisa. Nunca se pisa
  un archivo.

**La suerte sale de los remeros.** Corren todos, cada uno cuenta sus vueltas, y el primero que llega le cierra la compuerta a los
demás. Lo que remaron se suma y pasa por el hash del mapa conceptual. No se mira ningún reloj.

- El programa muestra las últimas células, y cada título dice de dónde viene: `total de (precio por cantidad)`. Las del medio están en
  el archivo del hijo.
- Si hay textos, todas las listas llevan la misma cantidad. Sin textos, las filas se llaman `1`, `2`, `3`.
- La madre hace cuentas correctas, pero no sabe si sirven. Eso lo decide quien la mira.

Los genes son funciones escritas en ADN, en [madre.adn](../compilador/madre.adn).

## Bucles en una línea

```
G f H<= 3 KR hallado, c
    Z hallado LF m (f, c) H== 60 A
TAA
```

El primero es el bucle de afuera. Con coma o con llave, cada número se mueve solo, de a uno, y para su lado: con `H<` o
`H<=` sube; con `H>`, `H>=` o sin comparación (hasta cero), baja. En cada vuelta del de afuera, los de adentro vuelven
a donde empezaron. El tope es un número (también `JB 3`), una variable o una cuenta entre paréntesis, que se hace una vez al entrar.

- **La llave**, `KR`, es una condición, o varias unidas con `C` y `NQ`. Se prueba al final de cada vuelta de más adentro.
  Abre su bucle y todos los que tiene adentro, y los números quedan donde estaban. Si se cumplen varias, vale la de más
  afuera.
- Adentro no se pueden cambiar esos números ni sus topes: no compila. Por eso estos bucles siempre terminan, salvo que
  adentro haya otro `G` común que no termine.
- Para otro paso, o para moverlos a mano, está el `G` común, con una sola condición.

Hay un ejemplo en [llave.adn](../ejemplos/llave.adn).

## Números sin tope

Un `INT` crece solo hasta donde alcance la memoria; no hay que declarar nada. Hay un ejemplo en
[factorial.adn](../ejemplos/factorial.adn). Mientras el número entra en 62 bits vive en el procesador. Cuando una cuenta
no entra, el programa la hace en memoria, y si después el resultado vuelve a ser chico, regresa solo.

La memoria se devuelve sin recolector: cada función entrega lo que tomó al terminar, y cada bucle, en cada vuelta. Un texto
guardado en varios lugares está una sola vez y cuenta cuántos lo tienen: cuando el último lo suelta, se devuelve.
Medido: 300.000 vueltas con números de hasta 77 cifras, más el factorial de 5000, ocupan 620 KB en total.

La división y el resto se ajustan solos al tamaño de los números: hasta 4 bits la respuesta ya está escrita en una tabla, hasta 32
se usa la división corta del procesador, hasta 53 la de sus decimales, que ahí es exacta, y después la de 64.

El producto y la división usan el método de lápiz y papel, con cifras de 64 bits: el doble de cifras cuesta cuatro veces más.
La forma de una matriz tampoco tiene tope: `FII m (1000000000000000000000000000000, 3) Z 0 A` ocupa sólo lo que se escriba en
ella. Mientras los lugares se pueden contar en el procesador, la posición es un número común; si no, es un `INT` como los demás.
(Hasta la 1.0.1 los lugares tenían que entrar en 64 bits.)

## Lo que cuida

- Una función sólo llama a otras definidas antes: no hay recursión.
- Si nada adentro de un `G` escribe una variable de su condición, ni sale con `TAG` o `TGA`, no compila. Esto ataja
  los olvidos, pero **no garantiza que todo bucle termine**.
- Una variable creada adentro de un bloque no existe afuera.
- División por cero, falta de memoria y entradas inválidas frenan el programa y dicen la línea.

## Diseñado, todavía sin construir

El compilador reconoce la palabra `LOGAR` y avisa que falta.

- `LOGAR`, el logaritmo.

## Cómo trabaja el compilador

Lee el programa una vez para revisar las palabras y contar las funciones. Después pasa tres veces por cada función: en la
primera revisa y busca relaciones, en la segunda aprende qué se usa más y en la tercera escribe el código de máquina.
Como no hay recursión, cada variable tiene un lugar fijo y el tamaño de la pila se calcula exacto. El `.exe` se arma
con la base (`base.asm`: pantalla, teclado, errores), el código generado, los textos y el espacio de las variables.

### Espejo y registros

Vienen de la Edición Espejo de Janax, con idea y arquitectura de Nicolás Astorga.

- **Espejo:** una cuenta ya hecha no se repite, ni al derecho (`a BO b`) ni dada vuelta (`b BO a`). Vale para la suma y
  el producto; la resta y la división dadas vuelta son otra cuenta. Todo se olvida donde se juntan dos caminos o empieza
  un bucle.
- **Registros:** las seis variables o cuentas más usadas viven en el procesador. Un uso pesa el doble por cada bucle que
  lo rodea.
- **Relación:** `3 BO 1 BJ 3 BO 2 BJ 3 BO 3` se hace como `3 BO (1 BJ 2 BJ 3)`: un producto en vez de tres. En un bucle,
  `Z t t BJ k BO i A` junta los `i` y multiplica una sola vez al terminar, si `k` no cambia y nada más en el bucle usa
  `t`. El factor puede ir adelante o atrás.
- **La puerta:** un bucle que no tiene otro adentro se escribe dos veces. Al llegar, una sola pregunta por variable decide
  si alguna cuenta podría dejar de ser chica en todas las vueltas. Si es seguro que no, corre la copia que no controla
  nada; si no, la de siempre. El resultado es el mismo. No se arma si el bucle llama a una función, usa listas o
  acumula sin que se sepa cuántas vueltas da.
- **Contadores con comas:** un bucle que sólo busca divisores, como `G d BO d H<= n C es S n OJ d H== 0 T ... TAA Z d d BJ 2 A TAA`,
  prueba varios `d` con una misma división: cuatro si los números son de menos de 2^24, dos hasta 2^52. Mientras ninguno divide
  avanzan juntos, y la vuelta que encuentra algo la hace el bucle como está escrito. Hace falta que, cuando `d` no divide, la
  vuelta sólo le sume un número a `d`. La pregunta puede ir en un `S` o en la condición, como `C n OJ d P 0`. En los
  primos tarda entre 4 y 5 veces menos que Go con `uint32`. Con muchos divisores muy juntos puede tardar hasta un 25 % más.
- **El resto que camina:** 53 son siete sietes y sobran 4. En un bucle con la puerta abierta, `(i BJ j) OJ 7` no se calcula en
  cada vuelta: a lo que sobra se le suma el paso y, si llega a 7, se le saca un 7. Vale cuando lo de adentro suma, resta o
  multiplica números, variables que el bucle no cambia y el contador, y se calcula en todas las vueltas. Prepararlo cuesta:
  en bucles de adentro de 2 vueltas tardó hasta un 33 % más; con 4 empata y desde 8 gana.
- **La mitad:** `3 BO 5` es `5 BO 3`, así que una tabla puede ser su propio espejo. Si en `G i, j` los dos números recorren lo
  mismo y adentro sólo se suma a totales algo que no cambia al dar vuelta `i` y `j`, se recorre la mitad, se duplica y se
  agrega la diagonal. Vale para bucles de dos números en una línea, sin llaves, con topes que sean un número o una variable
  y desde 32 de lado, medido: en tablas más chicas puede costar más de lo que ahorra. Si algo no se cumple, va entera. La
  simetría se demuestra: cada operación distinta sobre valores distintos lleva su propio número, y la cuenta con `i` y `j`
  cambiados tiene que dar el mismo. El orden de lo que se suma o se multiplica no importa, y los signos se sacan afuera. Lo
  que no se puede demostrar va entero, aunque sea simétrico. En la 1.0.0 se decidía con valores de prueba, y Yui encontró
  números que los engañaban.
- **La última vuelta:** si cada vuelta de un `G` pisa lo que hizo la anterior, sólo importa la última. El contador va directo ahí. Vale
  cuando adentro sólo hay `Z` que no leen nada de la vuelta anterior, salvo el contador, y sólo se divide por números escritos.
- **El total por las puntas:** 1 + 2 + … + 100 son 50 parejas de 101: la primera con la última, la segunda con la anteúltima.
  Si un `G` sólo suma a totales algo que avanza parejo con el contador, hace la primera vuelta y la última, y multiplica por
  la mitad de las vueltas. Vale desde 48 vueltas, medido, sin `S` adentro y con el contador sin multiplicarse por sí mismo ni
  dividirse. En bucles más cortos corre como siempre, y averiguarlo cuesta unos 5 a 7 milmillonésimos de segundo por bucle.
- **Dividir sin dividir:** `JO` y `OJ` por un número escrito en el programa se hacen con un producto.
- **Camino derecho:** lo que se hace con números grandes queda al final de la función, así la cuenta chica no salta.

Medianas de siete corridas en un Pentium G5420, contra la primera versión del compilador:

| Programa | Antes | Ahora |
|---|---|---|
| Sumar de 1 a 300 millones | 471 ms | 5 ms |
| Bucle doble, 81 millones de vueltas | 881 ms | 38 ms |
| Cuentas repetidas y dadas vuelta, 30 millones de vueltas | 1309 ms | 396 ms |

### ADN y Go

Los programas están en [carrera](../carrera), escritos igual en los dos lenguajes. `correr.js` compara primero los resultados:
si no son iguales, no hay tiempos. Medianas de 11 corridas, con Go 1.27.4, contando el arranque del programa.

ADN aplica solo sus atajos (la relación, el resto que camina, la mitad, la última vuelta y el total por las puntas), y Go no.
Por eso hay una tercera columna: Go con ese mismo truco escrito a mano, para que los dos hagan el mismo trabajo. ADN gana en
los doce. Donde el truco deja una sola cuenta, los dos tardan casi lo mismo que en arrancar, y esa diferencia no dice nada del
lenguaje.

El resultado depende de la PC. Yui corrió la carrera en otra, con Linux y una capa que hace de Windows: ahí Go común ganó en los
múltiplos de 7 (184 contra 240 ms) y quedó casi igual en los cuatro productos sumados (46 contra 42).

| Programa | Resultado | ADN | Go | Go a mano |
|---|---|---|---|---|
| Sumar de 1 a 300 millones | 45000000150000000 | **4 ms** | 91 ms | 7 ms |
| Lo mismo bajando, con `G i` | 45000000150000000 | **4 ms** | 90 ms | 7 ms |
| Sumar `3 BO i`, 100 millones de vueltas | 15000000150000000 | **4 ms** | 35 ms | 7 ms |
| Lo mismo con un factor de 39 cifras, 3 millones de vueltas | 51 cifras | **5 ms** | 97 ms | 7 ms |
| Sumar los múltiplos de 7 hasta 300 millones | 6428571321428571 | **269 ms** | 337 ms | 305 ms |
| Bucle doble sumando `i BO j`, 400 millones de vueltas | 40004000100000000 | **60 ms** | 172 ms | 63 ms |
| Bucle doble con resto y condición, 81 millones de vueltas | 234373526043429 | **40 ms** | 119 ms | 52 ms |
| Factorial de 5000 y 300.000 vueltas con números grandes | 16.365 letras | **58 ms** | 121 ms | |
| Cuatro productos y un resto, 50 millones de vueltas; sólo vale la última | 998221 | **5 ms** | 70 ms | 7 ms |
| Lo mismo, sumando el resto de todas las vueltas | 24999977131106 | **46 ms** | 83 ms | 50 ms |
| Producto de dos matrices de 400 × 400 | 205572000000 | **24 ms** | 262 ms | 51 ms |
| Cien sumas de matrices de 1000 × 1000 | cuatro lugares | **62 ms** | 154 ms | 121 ms |

En las matrices, «a mano» es Go recorriendo por filas, que aprovecha mejor la memoria. ADN además usa las instrucciones del
procesador que hacen dos cuentas a la vez.

Los múltiplos de 7 varían entre 254 y 273 ms según dónde caiga el bucle en la memoria.

Una llave cuesta: en el bucle doble con resto, el tiempo llegó a duplicarse (de 158 a 311 ms, medido antes de que el resto
caminara).

Con `int64`, Go no avisa cuando una cuenta se pasa de 64 bits. En estos programas ninguna se pasa; los de números grandes
usan `math/big`.

## El embrión

[embrion.adn](../ejemplos/embrion.adn) hace crecer un gusano, *C. elegans*, desde su primera célula, hasta que nada. Nadie le dice a ninguna
célula dónde ir, ni al gusano cómo moverse. Un clic le toca la nariz y se echa atrás; la barra
espaciadora lo frena.

| Qué | De dónde sale |
|---|---|
| Quién se parte, hacia dónde y qué será | 263 reglas del árbol real: 671 células nacen, 113 mueren y quedan 558 |
| Cuándo | 43 horas: la familia de la célula y cuántas divisiones lleva |
| En qué lugar | de partirse y empujar; siete genes que encontró la suerte entre 1.249 embriones |
| Los nervios | un solo gen: cada neurona se ata a sus 16 parientas más cercanas. Los 1.978 hilos que se ven son los que la hacen nadar |
| Qué es cada neurona | 15 genes: cada división de su camino le deja algo, como sentir el doblez del cuerpo o mover músculos |

El parentesco es una cuenta corta. Cada célula guarda su camino en un número: al partirse, una hija lleva el doble y la otra, el doble más 1.
Entre dos células, el número más grande se parte a la mitad hasta que son iguales; los pasos que tardó son el parentesco.

**Cómo nada.** Las neuronas sienten cuánto se dobla el cuerpo y mueven los músculos, y los músculos lo doblan: el círculo se cierra solo. El
agua frena más de costado que de punta, y para algo tan chico no hay envión: un aleteo parejo no lo mueve. La suerte encontró una onda que va
de la mitad a la cola, algo más de una por segundo.

**Cuánto se parece al gusano real:**

- **Las células:** ninguna falta y ninguna sobra. A lo largo, el lugar se parece 0,84 en la parte con que se eligió y 0,65 en la que quedó
  tapada (1 es idéntico). El lado, izquierda o derecha, sale bien en 86 de cada 100.
- **Los nervios:** existen de verdad 18 de cada 100 hilos, y 25 de cada 100 si se miran sólo las tres parientas más cercanas. Por suerte
  serían 12.
- **Los músculos:** quedaron casi todos en la mitad de atrás. En el real llegan a la cabeza.
- **El nado:** es de nuestro gusano, no del real. La fuerza y los tiempos de los músculos son criterio. Avanza un largo de su cuerpo en unos
  150 segundos. Tocado en 90 momentos, se echó atrás las 90 veces, y sin tocarlo, ninguna.

### Gusanos libres

Con el mismo cuerpo y la misma agua, y sin juez:

- **[nacer.adn](../ejemplos/nacer.adn)** hace nacer cien mil gusanos con genes al azar; tarda unos diez minutos con dos núcleos. Los que viajan
  quedan en `viajeros.txt`. Si se corre otra vez, nacen otros y se suman.
- **[cruzar.adn](../ejemplos/cruzar.adn)** lee ese archivo. Cuanto más lejos llegó uno, más veces es padre; la cría lleva el principio de un
  padre y el final del otro. No se inventan genes. La última camada queda en `camada.txt`.

De cien mil viajaron 564. A la novena generación nadaban los 500, todos marcha atrás, y llegaron a 0,0132 largos por segundo de promedio, el
doble que el gusano de la ventana. Ninguna neurona le habla a otra: cada una siente el doblez, mueve su músculo, y la onda viaja por el cuerpo.
Por eso nada igual aunque cambien los hilos. No siente el toque.

**[sembrar.adn](../ejemplos/sembrar.adn)** es el otro camino: ahí sí hay una nota, por nadar y por huir. Las 24 mejores quedan en `tierra.txt`
y la próxima siembra arranca de ellas.
