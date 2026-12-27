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

## Lo que cuida

- Una función sólo llama a otras definidas antes: no hay recursión.
- Si nada adentro de un `G` escribe una variable de su condición, ni sale con `TAG` o `TGA`, no compila. Esto ataja
  los olvidos, pero **no garantiza que todo bucle termine**.
- Una variable creada adentro de un bloque no existe afuera.
- División por cero, números que no entran en 64 bits y entradas inválidas frenan el programa y dicen la línea.

## Diseñado, todavía sin construir

El compilador reconoce estas palabras y avisa que faltan.

- Listas y matrices: `F` más un número romano (`FI`, `FII`, `FIII`, `FX`), con memoria que sólo ocupa lo usado.
  `LF` lee, `FZ` cambia, `FB` agrega, `FJ` saca el último, `FH` mide.
- Fichas: `FW` define el molde.
- `DEC`, decimal exacto en base diez, y `LOGAR`, el logaritmo.
- Unir textos, archivos y el ADN madre, la semilla que hace crecer el programa.

## Cómo trabaja el compilador

Lee el programa una vez para revisar las palabras y contar las funciones, y otra para escribir el código de máquina.
Como no hay recursión, cada variable tiene un lugar fijo y el tamaño de la pila se calcula exacto. El `.exe` se arma
con la base (`base.asm`: pantalla, teclado, errores), el código generado, los textos y el espacio de las variables.
