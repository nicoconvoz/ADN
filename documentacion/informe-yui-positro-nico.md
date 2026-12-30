# Informe para Yui: la ganadora de cuerpo entero

30 de diciembre de 2026. Preparado por Doc por pedido de Nicolás. La siembra está detenida.

## En breve

El positro-Nico es un gusano propio, criado por selección en ADN y en la placa de video. No copia al *C. elegans*. La ganadora nada con todo el cuerpo,
escapa hacia adelante si le tocan la cola y retrocede si le tocan la cabeza.

| Medida, en millonésimas de su largo por segundo | Resultado | Error |
|---|---|---|
| Avanza suelta | 29250 | ± 41 |
| Escapa con la cola tocada | 29487 | ± 14 |
| Retrocede en el agua, nariz de adelante tocada | 30562 | ± 46 |
| Retrocede con una pared adelante | 49036 | ± 533 |
| Nados con las cuatro cosas bien | 507 de 512 | |

Son dos exámenes de 256 comienzos que no se usaron para criarla: el primero dio 256 de 256 y el segundo 251. En los 5 que fallan, el toque en la cola no la acelera;
las otras tres cosas salieron bien en los 512.

**Lo más importante para leer bien estos números:** la orden de retroceder la da una palanca programada, no una decisión de las neuronas. Está medido
más abajo.

## El cuerpo

- 211 neuronas, 81 músculos, 24 varas y 23 articulaciones que doblan hasta 20 grados. Cada segundo son 50 pasos.
- El agua frena 14 de costado y 10 de punta. No hay envión: si deja de moverse, se detiene.
- 692 genes, 313 de ellos con letras de ADN. Cada neurona escucha a sus 5 parientas más cercanas.
- Tiene una nariz en cada punta. La de atrás está tejida con la mitad de las neuronas de la de adelante.

## Las ideas de Nicolás, en orden

1. **Mover adelante y atrás.** El gusano anterior no tenía músculos en las primeras 8 articulaciones.
2. **Las mitades tiran a lados opuestos,** para no enroscarse. Es la S.
3. **Dos narices,** reusando las neuronas que ya estaban.
4. **La palanca.** La reversa es la marcha de adelante tejida al revés: mismas neuronas y músculos, con cada cable cruzado a la otra punta.
5. **Una mitad se queda quieta y después entra el impulso.** Al principio, sin esa pausa no había reversa: −3064 contra 5760. Quedó como gen y la familia
   ganadora la llevó a cero: la usó para aprender y la dejó.
6. **El juez de las cuatro bien.** Fallaba una sola, la cola: 5 de 32. Ahora un nado con las cuatro vale doble.
7. **Cruzar las dos familias** que quedaron arriba, la veloz y la de la reversa.

## Cómo subió

Cada fila es la jefa en un solo examen de 32 comienzos. Los comienzos cambian en cada camada.

| Siembra | Camadas | Avanza | Cola tocada | Agua | Pared | Las cuatro bien |
|---|---|---|---|---|---|---|
| Sin palanca | 30 | 17978 | 17420 | 4319 | 13802 | 9 de 32 |
| Con palanca | 125 | 27893 | 28121 | 18647 | 39415 | 3 de 32 |
| Con el juez de las cuatro bien | 35 | 23827 | 24321 | 25786 | 39579 | 32 de 32 |
| Primer cruce | 15 | 24710 | 25025 | 27559 | 41294 | 32 de 32 |
| Cruce por dosis | 55 | 29210 | 29497 | 30565 | 48465 | 32 de 32 |

El juez cambió de jefa: la nueva era más lenta y retrocedía mucho mejor. Las siembras siguientes recuperaron la velocidad.

En esas 260 camadas hubo cerca de 1,27 millones de nados. Contando también la siembra anterior, 8902 se rehicieron en el procesador y ninguno dio distinto que en la placa.

## Apagar una cosa por vez

La ganadora con 64 comienzos nuevos, los mismos en todas las filas:

| Qué se apaga | Avanza | Cola tocada | Agua | Pared |
|---|---|---|---|---|
| Nada | 29216 | 29516 | 30555 | 49596 |
| Las dos narices | 29216 | 29256 | 29208 | 48337 |
| La palanca | 29216 | 29516 | **−30106** | 15784 |
| Los 9 genes de la familia veloz | 28734 | 29080 | 30050 | 48188 |
| Los 313 genes con letras | 3088 | 2773 | 769 | 4044 |

- **La palanca manda la reversa.** Con las narices apagadas retrocede casi igual. Sin palanca, si la tocan adelante sigue para adelante.
- **Lo que hacen las neuronas de la nariz** es dar fuerza: cerca de 5 % más en la reversa y casi 1 % más al escapar por la cola. Esa aceleración desaparece entera al
  apagarlas.
- **Lo criado es el motor.** Un solo tejido aprendió una marcha que anda en los dos sentidos.
- **La sangre veloz aporta** cerca de 1,7 % de velocidad con 9 genes. En la pared no se distingue del error.
- **Las letras sostienen el cuerpo.** Se apagaron todas juntas, así que esto no dice cuáles importan.

## El cruce

Las dos familias se separaban en 478 genes. De 12 hijos por mitades, el mejor sumó 13545 contra 50792 de la madre. Con uno de cada 64 genes prestados, dos hijos sumaron
50852 y 47477. Los genes trabajan en conjunto, y por eso el cruce toma dosis chicas de la menos parecida.

## Contra el gusano anterior

El anterior hacía cerca de 30100 suelto, 9500 retrocediendo en el agua y 25400 con pared.

- **En velocidad todavía gana el anterior,** por cerca de 3 %.
- **En reversa la ganadora da 3,2 veces más,** y con pared 1,9 veces. No es una comparación pareja: el anterior no tenía palanca y tenía que dar vuelta la
  marcha con sus propias neuronas.

## Lo que no está probado

- Que las neuronas puedan decidir la reversa solas en este cuerpo.
- Que nade igual si cambian el agua, el largo del cuerpo o el momento del toque. Siempre se la probó en las mismas condiciones.
- Que escape de una pared atrás: el toque en la cola se probó sólo en el agua.
- Que éste sea el techo. La última corona fue en la última camada.
- Que "vale doble" sea el mejor peso para el juez. Es criterio, no medición.
- Que el resultado se repita desde otra semilla. Es una sola línea de crianza.

## Una hermana casi igual

Quedó en la mesa una hermana con 5 genes distintos. En 256 comienzos avanza 273 ± 42 más y escapa 196 ± 20 más; en agua y pared no se distinguen. Cumplió 255 de
256 contra 256 de la jefa en el mismo examen. Se eligió a la jefa porque tenía la corona y ese examen perfecto, pero la hermana es una candidata seria.

## Para repetirlo

Todo está en `pruebas/placa/siembra/entero/`:

- `ganadora/casa.txt`: los genes de la ganadora. `ganadora/hermana.txt`: los de la hermana.
- `ganadora/examen.adn`: el segundo examen, sin placa. En un Pentium G5420 tarda 12 segundos.
- `siembra_entero.adn`, `casa.txt` y `libro.txt`: la siembra, la mesa final de 30 y los combos.
- `armado/`: los programas que fueron armando cada siembra. Son de taller: apuntan a carpetas de trabajo y se guardan como registro.
- `LEEME.md`: el detalle de cada paso.

Desde la carpeta `ganadora`, con ADN 1.21.1:

```
adn.exe examen.adn
examen.exe > salida.txt
node lee.js ganadora=salida.txt
```

Tiene que dar 29254, 29462, 30560, 48896 y 251 bien.

## Qué convendría que revises

1. Si la palanca está bien contada, o si hay otra ayuda del programa que no estemos viendo.
2. Qué prueba haría falta para decir que el gusano *decide* retroceder.
3. Si el examen tiene algún atajo que se pueda aprovechar sin nadar bien. Ya apareció uno: enroscarse y rebotar en la pared.
