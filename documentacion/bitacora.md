# Bitácora

## Pendiente

- Publicar la versión con el mapa, y entonces poner la página al día.
- Datos sueltos en los objetos (la edad de ana), y recorrer un mapa sin saber de antes cuántos pasos hay.
- Una relación ocupa unos 660 bytes: ver si se puede achicar sin perder velocidad.
- `DEC`, `LOGAR`, unir textos, archivos y el ADN madre.

## Objetos en un mapa conceptual (2026-12-27)

- **La idea es de Nicolás:** nada de fichas planas; objetos unidos por relaciones, y cada tipo de relación es una dimensión.
  Toda relación se lee de los dos lados.
- **Las banderas son suyas.** La primera propuesta obligaba a cada palabra a ser objeto o relación para siempre. Con una bandera
  para cada cosa puede ser ambas. Se guardan como cuentas, así se apagan solas.
- Cada relación cuelga de ocho cadenas, una por cada forma de dejar palabras afuera. Es una sola regla para preguntar y cortar.
- `azar_mapa.js` compara contra un modelo aparte. De 15 roturas a propósito, las pruebas notan 13; las otras dos no
  cambian ningún resultado.

## 1.1.0: cuentas de matrices, y formas sin tope (2026-12-27)

- **Sumar, restar, multiplicar y mostrar matrices enteras** (`matrices.inc`). Contra Go, el producto de 400 × 400 tarda 24 ms
  contra 262, y 51 con Go escrito a mano.
- **La forma no tiene tope** (Nicolás: «dijimos sin límites»). Una prueba con 100^10 lugares frenaba porque no entraban en 64
  bits. Ahora la posición crece como cualquier `INT`, y las matrices comunes no se volvieron más lentas (164 y 168 ms).
- **El orden cuenta.** El factor común y la mitad espejada suponían que `a BO b` es `b BO a`. Con matrices no lo es: ahora
  lo saben.
- **Una frenada propia, encontrada en la carrera.** El total escondido de la tabla espejada empezaba en `t JB t` para servir
  también con matrices, y la puerta dejó de saber que ahí hay un cero: 60 ms en vez de 39. Ahora empieza en el cero de su
  propio tipo. Alinear el bucle, la primera sospecha, no cambiaba nada.
- **Las primeras pruebas al azar eran flojas.** Pasaban todas, pero de 19 roturas hechas a propósito dejaban vivas 12. Faltaban
  números al borde, copias de matrices inmensas y productos sin paréntesis. De ahí salieron `azar_inmensas.js`,
  `memoria.ps1` y los barridos 96 y 97. Quedan vivas sólo las que no cambian el resultado.

## Auditoría de Yui a la 1.0.0 (2026-12-27)

- **La mitad se dejaba engañar.** La simetría se decidía con dos valores de prueba fijos. Yui armó dos números que los
  engañaban, y la tabla daba un total mal. Ahora se demuestra, con su idea de darle un número propio a cada operación. Su
  arreglo dejaba de reconocer `i BJ j` y otras tablas simples; se le sumó el orden de sumas y productos, y los signos.
- **El compilador se caía** con un no (`P`) dentro de una tabla. Salió al revisar el arreglo: ninguna prueba al azar lo usaba.
- **De 3 a -3 hay siete números** (Nicolás): un tope escrito `JB 3` no entraba en los bucles de una línea y apagaba los atajos.
- Las pruebas al azar arman ahora cuentas casi simétricas, signos, noes y topes de las dos formas.
