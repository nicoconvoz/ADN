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
| `U valor X 1 … X 2, 3 … DE … TAA` | elige según el valor |
| `BJ` `JB` `BO` `JO` `OJ` | suma, resta, producto, división, resto |
| `H==` `H<` `H>` `H<=` `H>=` `P` | comparaciones; `P` entre dos valores es "distinto" |
| `C` `NQ` `P` adelante | y, o, no. `C` y `NQ` no miran el segundo valor si no hace falta |

Prioridad, de mayor a menor: signo (`JB x`), `BO JO OJ`, `BJ JB`, comparación, `P`, `C`, `NQ`. Los paréntesis agrupan.

**Tipos:** `INT` (entero de 64 bits), `TX` (texto UTF-8), `LOG` (`si` o `no`). El primer valor fija el tipo de la
variable. La división de enteros corta hacia cero, y el resto lleva el signo del dividendo.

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
| `Z b a A` | copia: después, cambiar una no toca la otra |

Una función recibe y devuelve listas y matrices (`L x FI INT A`). Lo que entra por `L` se presta para leer; para
cambiarlo se copia con `Z`. `V` muestra listas, todavía no matrices. Salirse de los límites frena el programa y dice la
línea.

**Memoria.** Sólo se ocupa lo usado, con las reglas de Janax. Una lista nace vacía, duplica su lugar cuando se llena y
devuelve la mitad cuando usa un cuarto. Una matriz hecha con tamaño guarda sólo lo que difiere de su valor inicial, y pasa
a guardarse entera cuando su tabla ocuparía lo mismo. Medido: una `FX` de diez mil millones de lugares con un millón
escritos ocupa 33 MB (51 MB mientras crece); una `FII` llena de 1000 × 1000, 8 MB.

## Lo que cuida

- Una función sólo llama a otras definidas antes: no hay recursión.
- Si nada adentro de un `G` escribe una variable de su condición, ni sale con `TAG` o `TGA`, no compila. Esto ataja
  los olvidos, pero **no garantiza que todo bucle termine**.
- Una variable creada adentro de un bloque no existe afuera.
- División por cero, números que no entran en 64 bits y entradas inválidas frenan el programa y dicen la línea.

## Diseñado, todavía sin construir

El compilador reconoce estas palabras y avisa que faltan.

- Sumar o multiplicar matrices enteras con `BJ`, `JB` y `BO`, y mostrarlas con `V`.
- Fichas: `FW` define el molde.
- `DEC`, decimal exacto en base diez, y `LOGAR`, el logaritmo.
- Unir textos, archivos y el ADN madre, la semilla que hace crecer el programa.

## Cómo trabaja el compilador

Lee el programa una vez para revisar las palabras y contar las funciones. Después pasa dos veces por cada función: en la
primera aprende y en la segunda escribe el código de máquina.
Como no hay recursión, cada variable tiene un lugar fijo y el tamaño de la pila se calcula exacto. El `.exe` se arma
con la base (`base.asm`: pantalla, teclado, errores), el código generado, los textos y el espacio de las variables.

### Espejo y registros

Vienen de la Edición Espejo de Janax, con idea y arquitectura de Nicolás Astorga.

- **Espejo:** una cuenta ya hecha no se repite, ni al derecho (`a BO b`) ni dada vuelta (`b BO a`). Vale para la suma y
  el producto; la resta y la división dadas vuelta son otra cuenta. Todo se olvida donde se juntan dos caminos o empieza
  un bucle.
- **Registros:** las seis variables o cuentas más usadas viven en el procesador. Un uso pesa el doble por cada bucle que
  lo rodea.
- **Camino derecho:** el aviso de desborde queda al final de la función, así la cuenta que sale bien no salta.

Medianas de siete corridas en un Pentium G5420, contra la versión anterior del compilador:

| Programa | Antes | Ahora |
|---|---|---|
| Sumar de 1 a 300 millones | 525 ms | 286 ms |
| Bucle doble, 81 millones de vueltas | 969 ms | 360 ms |
| Cuentas repetidas y dadas vuelta, 30 millones de vueltas | 1463 ms | 689 ms |

Go sigue adelante: 91 ms en el primero y 118 ms en el segundo, sin controlar desbordes.
