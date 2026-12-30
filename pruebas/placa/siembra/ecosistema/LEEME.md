# El ecosistema

«Aplicale cambios en su ecosistema: cazadores de gusanos rápidos, movimiento en el agua, lugares espesos y otros líquidos, y dejá que evolucione como
quiera, pero recordá los 32 de 32: no quiero que lo soltemos» (Nicolás).

Arranca con [la ganadora de cuerpo entero](../entero/LEEME.md) y su mesa.

## Los mundos

- **Otros líquidos.** Cambian dos cosas: cuánto frena de costado por cada 10 de punta (de 12 a 40; el agua es 14) y cuánto tarda el cuerpo en doblarse
  (de la mitad a cuatro veces lo del agua).
- **Lugares espesos.** Franjas que van y vienen cada largo de gusano y frenan hasta nueve veces más. Cada segmento siente la suya.
- **Movimiento en el agua.** Corrientes que van para un lado y para el otro, de 5000 a 40000 millonésimas de largo por segundo.
- **Cazadores.** Uno atrás y otro adelante. Nadan al 80 % de lo que nada la jefa en ese mismo lugar. Al que alcanzan no le vale esa mitad. Si a la jefa
  no la alcanza ninguno en los 64 encuentros de un examen, aprenden y van uno por ciento más rápido.

## Que no se suelte el 32 de 32

- De los 32 comienzos, 8 son siempre en agua mansa. Los otros 24 se reparten entre líquidos, espesos y corrientes.
- Un nado tiene las cuatro bien si además no lo come nadie, y vale doble.
- Para ser jefa no se puede bajar en las cuatro bien del examen entero ni en las de agua mansa.
- Cada mitad se compara con lo que hizo el resto en ese mismo comienzo. Sin esto, un gel donde se nada seis veces más rápido taparía a todos los demás.

## Que la física esté bien

- En agua mansa da lo mismo que el nado de siempre, número por número, en 32 de 32.
- Un barro parejo da igual que un líquido el doble de espeso, en 12 de 12.
- Una corriente pareja de 10000 la mueve 9967 como mucho.

## La ganadora antes de criarla acá

Con 16 comienzos en cada lugar, sin cazadores:

| Lugar | Avanza | Retrocede en el agua | Las cuatro bien |
|---|---|---|---|
| Agua mansa | 29633 | 30777 | 16 de 16 |
| Gel que frena 40 de costado | 171992 | 181380 | 16 de 16 |
| Dos veces más espeso | 15768 | 14316 | 11 de 16 |
| Cuatro veces más espeso | 5826 | 5231 | 4 de 16 |
| Franjas hasta cuatro veces más espesas | 8965 | 8910 | 6 de 16 |
| Corriente de 40000 | 30534 | 28877 | 14 de 16 |

Los rangos, el largo de las franjas y el 80 % de los cazadores son criterio, elegido mirando esta tabla: difíciles, pero no imposibles.

## La primera corrida coronó a la de suerte

En 20 camadas hubo 3 coronas y la jefa llegó a mostrar 29 de 32. En un duelo con la ganadora vieja, los mismos 216 nados y los mismos cazadores, la vieja
cumplió 136 y la nueva 128, y a la nueva la alcanzaron 69 veces contra 52. No había aprendido nada.

De un comienzo a otro, la diferencia entre dos gusanas baila unos 6000 puntos en agua mansa y hasta 78000 en las franjas espesas. Con dos exámenes
alcanzaba con tener suerte. Ahora:

- **La corona** suma todos los exámenes que la rival rindió junto a la jefa, buenos y malos, comparando comienzo por comienzo. Tiene que ganar por tres veces
  lo que bailan los números. Con 29 rivales, exigir dos veces daría una corona de suerte en dos de cada tres exámenes.
- **Una cría** entra a la mesa si le gana a su parienta por dos veces lo que bailan.
- La siembra volvió a empezar con la ganadora vieja como jefa. Los combos aprendidos se conservan.

`duelo8.sh` pone a la jefa de una camada contra la ganadora vieja en los mismos lugares.

## La puerta de la mesa no era el problema

Con la regla firme entraron 4 crías en 20 camadas; con la anterior, 113. Antes de aflojarla se pusieron en los mismos lugares, en tres sorteos de 32
comienzos, la mesa del principio y las dos mesas de la camada 20:

| Mesa | Entraron | Nota media | Las 5 mejores |
|---|---|---|---|
| Al comienzo | — | 79530 | 109224 |
| Puerta anterior | 113 | 79487 | 113374 |
| Puerta firme | 4 | 80180 | 112599 |

La ganadora vieja saca 124327 en esos mismos sorteos. Las 113 entradas no mejoraron la media de la mesa: era recambio, no avance. Con la puerta firme tampoco hay
avance probado. La regla queda como está. `correrm.sh` arma y corre un sorteo, y `leemesas.js` los junta.
