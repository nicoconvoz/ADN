# Un mundo que le contesta

Hasta [acá](vuelo.md) la mosca volaba en el vacío. Ahora lo que siente depende de para dónde va. Los cinco desafíos (pared, luz, viento, oscuridad y sorpresa) llegaron en un mensaje que
trajo Nicolás. Los pelos son de él: «¿no tiene pelos?».

## Los pelos

Una mosca está cubierta de pelos, y cada uno tiene una neurona que avisa cuando se dobla. El mapa no dice cuáles son. Se tomaron todas las puertas de patas, alas, panza, balancines y
antenas: 504 del lado izquierdo y 505 del derecho. Entre ellas hay también otros sensores.

Cuánto se multiplica el empuje de cada ala al tocarlas suave durante 50 pasos, en cuatro sorteos de frenos:

| Se toca | Ala izquierda | Ala derecha | Dobla hacia |
|---|---|---|---|
| Una antena sola (11 o 26 neuronas), más fuerte | 1,0 a 1,1 | 1,0 a 1,1 | no dobla |
| Pelos izquierdos | 5,3 a 12,6 | 2,2 a 3,1 | la derecha, 4 de 4 |
| Pelos derechos | 1,7 a 4,1 | 6,2 a 9,5 | la izquierda, 4 de 4 |
| Pelos, cables mezclados (un sorteo) | 1,1 | 1,1 | no dobla |

Parte de la diferencia con la antena es que se tocan muchas más neuronas.

## El mundo

- Se usa fuerza 1,5 en lugar de 2. Con 2 el cerebro queda encendido solo y apagarle la luz casi no cambia nada.
- Tranquila avanza la quinta parte de su largo por paso. Cada ala se compara con lo que empujaba tranquila, y dobla hasta 7,2 grados por paso. Estos números son criterio, no medición.
- **Ojos:** cuánta luz le llega a cada uno. No ven formas: el mapa no dice hacia dónde mira cada neurona.
- **Pelos:** el viento, en el costado donde pega, y lo que tenga a menos de un largo.
- El cuarto mide 30 largos de lado. Cada vuelo dura 300 pasos.

Se repite con los sentidos **cruzados** (izquierda por derecha), **sin sentir** y con los cables **mezclados**. Son ocho sorteos de frenos y cuatro mezclados. Uno de los ocho, el 44, queda
afuera: tranquilo no mueve las alas y no hay contra qué medirlo.

## Qué pasó

| Desafío | Resultado | Número |
|---|---|---|
| Pared | **No la evita.** Acelera y queda apretada contra ella | pegada 211 de 300 pasos; sin sentir, 122 |
| Luz | **No se vio que la busque ni que la evite** | mira hacia ella −0,11 ± 0,20; cruzada, 0,12 ± 0,25 (1 es de frente, −1 de espaldas) |
| Viento | **Se pone de cola y se va con él** en 4 de 7 | mira a favor 0,97 a 1,00 en esas cuatro |
| Oscuridad | **Vuela menos** en 6 de 7: tres casi se paran y tres siguen más despacio | recorre 6 a 52 largos; con luz y sin sentir nada, 60 a 91 |
| Sorpresa | **No se pudo saber si esquiva los palos** | 1,6 choques y pegada 236 pasos; sin sentir, 2,7 y 134 |

- **El viento es lo más claro.** Las mismas cuatro, con los sentidos cruzados, quedan de frente al viento (−0,97 a −1,00). O sea que lo que siente decide para dónde mira. No compensa la
  perturbación: escapa a favor. De las otras tres, dos giran en círculos: son las que tienen un ala que tranquila empuja nueve veces o más que la otra. La tercera cruza el viento de costado. Con los
  cables mezclados, ninguna de las cuatro queda clavada a favor, y cruzarlas no las pone de frente.
- **La pared le juega en contra** con este cuerpo; con patas que agarran [se posa](pared.md). Los pelos avisan a menos de un largo, las alas tardan en responder y el susto la hace ir más rápido. Gira, pero no se despega.
- **En la oscuridad** era esperable: tranquila, la luz es lo único que la mueve, y con los cables mezclados también se para. La séptima llegó a la pared y ahí aceleró, así que recorrió 758.
- **La sorpresa quedó poco probada:** pasó la mayor parte del tiempo contra las paredes, lejos de los palos.
- Un ensayo de 100 pasos con una sola mosca parecía mostrar que iba hacia la luz. Con siete no se sostiene.

## Cómo se sabe que la cuenta está bien

`testigo_mundo.js` hace el mismo mundo escrito aparte. Da idéntico en los 13 renglones del sorteo 41, con los 300 pasos.

## Lo que no dice

- Una mosca de verdad evita la pared porque la ve venir. A ésta le falta eso.
- Los frenos son sorteados. Con los suyos podría portarse distinto.
- No puede frenar ni posarse: el cuerpo sólo empuja para adelante y dobla.

## Para repetirlo

```
node --max-old-space-size=3000 lados.js antena
adn.exe mundo.adn
mundo.exe
node leemundo.js avance.txt
```

Cada vuelo se anota en `avance.txt` apenas termina. `mundo.txt` trae un sorteo, menos de cinco minutos en un Pentium G5420 con otros dos corriendo a la vez. Los doce medidos están en `mundo_barrido.txt`. `lados.js` sin `antena` arma las puertas de
[vuelo.md](vuelo.md).
