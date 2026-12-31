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

Con la regla firme entraron 4 crías en 20 camadas; con la anterior, 85. Antes de aflojarla se pusieron en los mismos lugares, en tres sorteos de 32
comienzos, la mesa del principio y las dos mesas de la camada 20:

| Mesa | Entraron | Nota media | Las 5 mejores |
|---|---|---|---|
| Al comienzo | — | 79530 | 109224 |
| Puerta anterior | 85 | 79487 | 113374 |
| Puerta firme | 4 | 80180 | 112599 |

La ganadora vieja saca 124327 en esos mismos sorteos. Las 85 entradas no mejoraron la media de la mesa: era recambio, no avance. Con la puerta firme tampoco hay
avance probado. La regla queda como está. `correrm.sh` arma y corre un sorteo, y `leemesas.js` los junta.

## La primera jefa que ganó de verdad

En la camada 29 hubo una corona con la regla firme. En dos duelos con la ganadora vieja, en 432 nados que ninguna había visto y con los mismos cazadores:

| Lugar | Vieja, las cuatro bien | Nueva | A la vieja la alcanzan | A la nueva |
|---|---|---|---|---|
| Agua mansa y gel | 96 de 96 | 96 de 96 | 0 | 0 |
| Espesos parejos | 39 de 96 | 51 de 96 | 32 | 20 |
| Franjas espesas | 62 de 144 | 73 de 144 | 33 | 47 |
| Corrientes | 64 de 96 | 66 de 96 | 31 | 30 |
| Total | 261 | 286 | 96 | 97 |

De los nados que cumplió una sola de las dos, 51 fueron de la nueva y 26 de la vieja: 2,8 veces lo que baila ese conteo por azar. La mejora está en lo espeso. No es
gratis: en las franjas la alcanzan más, y en agua mansa retrocede un 1,7 % más lento (30087 contra 30610), aunque ahí conserva las cuatro bien en todos los nados.

Tiene 687 genes contra 692: perdió 6, sumó 1 y cambió la dosis de 13. Sus genes están en `jefa_camada29.txt`. `pares8.js` cuenta los nados que cumplió una sola.

## La mesa en la camada 60

Las tres mesas en los mismos lugares, dos sorteos de 32 comienzos:

| Mesa | Nota media | Las 5 mejores |
|---|---|---|
| Al comienzo | 81511 | 109355 |
| Camada 30 | 81877 | 110631 |
| Camada 60 | 82881 | 113890 |

Sube, pero apenas: 1,7 % en 60 camadas. Entraron 20 crías y sólo 6 de las que hoy están en la mesa son distintas de las del comienzo, sin contar a la jefa. La mejor
de esas 6 saca 127334, casi lo mismo que la jefa de la camada 29 (126544). `correrr.sh` y `leemesasr.js` repiten la medición.

## Una sólo del barro

«Armá una sola del barro y después cruzala con la mejor del agua mansa» (Nicolás).

La siembra del río se paró en la camada 70, con la jefa de la 29 todavía en la corona. Su mesa está en `casa_camada70.txt` y es la fundadora de ésta.

`barro.js` arma `siembra_barro.adn`: 16 comienzos en un líquido parejo de una a cuatro veces más espeso que el agua y 16 en franjas espesas. Conserva los cazadores,
las cuatro bien y la corona firme, pero acá nadie cuida el agua mansa: de eso se ocupa la ganadora vieja, que se cruza después. En el primer examen de puro barro la
jefa cumplió 17 de 32.

### La del barro

Nació en la camada 29, sin haberse coronado todavía. Se la encontró comparando la mesa con la fundadora en dos sorteos y se la confirmó en un duelo con lugares nuevos,
216 nados:

| Barro | Fundadora, las cuatro bien | La del barro |
|---|---|---|
| Parejo, de 1,5 a 4 veces más espeso | 65 de 108 | 89 de 108 |
| Franjas, hasta 1, 2, 3 y 6 veces más espesas que el agua por encima | 53 de 108 | 68 de 108 |
| Total | 118 | 157 |

A las dos las alcanzan 53 veces. De los nados que cumplió una sola, 63 fueron de la nueva y 24 de la fundadora: 4,2 veces lo que baila ese conteo por azar.

Contra la ganadora de agua mansa, fuera del barro, en 192 nados: cumplió 157 contra 169. En agua mansa conserva 32 de 32, con un 5 % menos de retroceso (29059 contra
30675). Donde pierde es en el líquido más fino que el agua: 20 de 32 contra 32 de 32, y ahí la alcanzan 12 veces.

Las dos se diferencian en 40 genes: 9 que sólo tiene la del barro, 12 que sólo tiene la de agua mansa y 19 con otra dosis.

### El cruce

`mestiza.js` arma la siembra del río completo con una mesa de sólo dos: `la_de_agua_mansa.txt` y `la_del_barro.txt`. Las demás sillas las llenan sus crías.
`duelo.sh` pone a dos gusanas cualesquiera en los mismos lugares.

### La primera mestiza coronada

Se coronó en la camada 10 del cruce. Dos duelos en los mismos 192 comienzos nuevos. En cada uno los cazadores nadan como la madre que se compara, por eso la mestiza no da el
mismo número en los dos:

| Las cuatro bien | De agua mansa | Mestiza | Del barro | Mestiza |
|---|---|---|---|---|
| Agua mansa y líquido fino | 44 de 48 | 48 de 48 | 41 de 48 | 48 de 48 |
| Corrientes | 31 de 48 | 33 de 48 | 36 de 48 | 35 de 48 |
| Espeso parejo | 21 de 48 | 34 de 48 | 35 de 48 | 31 de 48 |
| Franjas | 22 de 48 | 24 de 48 | 23 de 48 | 23 de 48 |
| Total | 118 | 139 | 135 | 137 |

A la de agua mansa le gana: de los nados que cumplió una sola, 36 a 15, 2,9 veces lo que baila por azar. Con la del barro empata en el total (17 a 15), y recupera lo que
ella había perdido en agua clara: retrocede a 30647 contra 29215, y en el líquido fino cumple 24 de 24 contra 17. En el barro no la supera.

De los 40 genes en que se diferencian las madres, 35 están como en la del barro y 1 como en la de agua mansa. Otros 7 son propios de la mestiza. Sus genes están en
`mestiza_camada10.txt`.

### La segunda mestiza coronada

Nació en la camada 21 y se coronó en la 22. Los mismos 192 comienzos nuevos para los dos duelos (`rio.sh`):

| Las cuatro bien | Mestiza anterior | Nueva | Del barro | Nueva |
|---|---|---|---|---|
| Agua mansa y líquido fino | 48 de 48 | 48 de 48 | 45 de 48 | 48 de 48 |
| Corrientes | 37 de 48 | 37 de 48 | 37 de 48 | 38 de 48 |
| Espeso parejo | 24 de 48 | 29 de 48 | 37 de 48 | 29 de 48 |
| Franjas | 27 de 48 | 29 de 48 | 28 de 48 | 29 de 48 |
| Total | 136 | 143 | 147 | 144 |

A la mestiza anterior la mejora un poco: 8 nados contra 1 de los que cumplió una sola. Con la del barro sigue empatando en el total (14 a 17). Nada más rápido que ella en
agua clara (en agua mansa 5 % adelante y 6 % atrás), pero en el espeso parejo la del barro todavía cumple más. Sus genes están en `mestiza_camada22.txt`.

### La campeona

La siembra se paró en la camada 35 del cruce, con la segunda mestiza en la corona. Medida en comienzos que nadie había visto:

- **Agua mansa, 512 comienzos:** avanza 30144, escapa 30591, retrocede 30666, con pared 47429, y cumple las cuatro bien en 511. La ganadora vieja, en los mismos, 507.
- **El río, 64 comienzos en cada uno de 8 lugares,** con los cazadores a la medida de la ganadora vieja: 383 de 512. La vieja cumple 315 y la del barro 373.

`campeona/` tiene sus genes y los dos exámenes, que corren sin placa. `casa_mestizas35.txt` y `libro.txt` son la mesa y los combos para seguir desde acá.
[El informe para Yui](../../../../documentacion/informe-yui-positro-nico.md) lo cuenta entero.
