# Bitácora

## Pendiente

- **Cuentas de matrices** (anotado el 2026-12-27): sumar y restar matrices enteras con `BJ` y `JB`, multiplicarlas con
  `BO`, y mostrarlas con `V`. Antes, revisar la suma.

## Auditoría de Yui a la 1.0.0 (2026-12-27)

- **La mitad se dejaba engañar.** La simetría se decidía con dos valores de prueba fijos. Yui armó dos números que los
  engañaban, y la tabla daba un total mal. Ahora se demuestra, con su idea de darle un número propio a cada operación. Su
  arreglo dejaba de reconocer `i BJ j` y otras tablas simples; se le sumó el orden de sumas y productos, y los signos.
- **El compilador se caía** con un no (`P`) dentro de una tabla. Salió al revisar el arreglo: ninguna prueba al azar lo usaba.
- **De 3 a -3 hay siete números** (Nicolás): un tope escrito `JB 3` no entraba en los bucles de una línea y apagaba los atajos.
- Las pruebas al azar arman ahora cuentas casi simétricas, signos, noes y topes de las dos formas.
