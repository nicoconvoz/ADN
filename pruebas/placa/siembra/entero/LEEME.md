# El positro-Nico de cuerpo entero

Tres ideas de Nicolás, mirando gusanos de verdad: que se mueva adelante y atrás, que tenga una nariz en cada punta, y que las dos mitades tiren para
lados opuestos para no enroscarse.

- **Los músculos.** Antes no había ninguno en las primeras 8 de las 23 articulaciones. Los mismos 81 se reparten parejos de la cabeza a la cola, en su
  orden, y cada uno se muda con su cable puesto. Cada neurona siente el doblez del lugar adonde fueron los músculos que tenía cerca.
- **La S.** La mitad de adelante tira para el otro lado. Sin esto, con los genes de antes, casi todas las articulaciones doblaban a fondo para el mismo
  lado y el cuerpo quedaba duro.
- **Dos narices.** Las 45 neuronas que sentían el toque adelante se ordenan por parentesco, y una de cada dos teje su cable hasta la cola. Si le tocan
  la cola tiene que escapar hacia adelante. Por ahora ese toque es en el agua, sin pared atrás.

Con los genes que manejaban el cuerpo viejo, sin criar nada (un comienzo, el más fuerte):

| Cuerpo | Avanza | |
|---|---|---|
| El viejo | 30588 | no mueve la cabeza |
| Músculos repartidos, cables nuevos | cerca de 0 | se enrosca |
| Músculos repartidos, con su cable | 0 | se enrosca |
| Con su cable, y la S | −112 | quieto |
| Con su cable, sintiendo donde tira, y la S | 2442 | se mueve entero |

## El examen

- Cada camada es un examen nuevo, y lo rinde toda la mesa junto con las crías.
- La nota suma dos pares, y cada par vale lo que su peor mitad: adelante, suelto o si le tocan la cola; atrás, si le tocan la nariz en el agua o contra
  la pared.
- Primero sumaba las cuatro. En 20 camadas la mesa se llenó de los que se enroscan y rebotan en la pared: uno retrocedía 91105 contra la pared y suelto
  avanzaba 123. Con los pares, el rebote sin nado no vale nada.
- Para ser jefa hay que ganarle a la jefa en dos exámenes seguidos, sin hacer menos, sumados, ni hacia adelante ni hacia atrás.

## Las marchas

Idea de Nicolás: impulso moviendo la cola con la cabeza quieta, reversa moviendo la cabeza con la cola quieta, y crucero en S. `marchas.js` mueve el mismo
cuerpo en la misma agua, sin neuronas, con una onda de hasta 20 grados por articulación. Velocidad en largos por ciclo y gasto contra el agua:

| Onda de un largo | Velocidad | Gasto |
|---|---|---|
| Sola la cola, onda hacia atrás | 0,037 | 5,2 |
| Sola la cabeza, onda hacia adelante | −0,038 | 5,2 |
| Cuerpo entero, onda hacia atrás | 0,086 | 5,2 |
| Cuerpo entero, onda hacia adelante | −0,086 | 5,2 |

- **La reversa es el espejo:** retrocede tan rápido como avanza. Lo que la decide es para dónde corre la onda, no qué mitad se mueve.
- **El cuerpo entero es más rápido** en las cuatro ondas probadas, entre 1,2 y 2,8 veces, y avanza más por lo que gasta. La mitad quieta también arrastra
  agua. Este modelo no tiene envión, como corresponde a algo tan chico; en un animal grande la cuenta puede ser otra.
- **La mejor onda mide un largo de cuerpo:** las dos mitades doblan opuestas. Es la S.

## La palanca

«Teje también la marcha inversa con la inversa de la marcha delantera, y acordate de que una se queda quieta y luego se da impulso» (Nicolás).

- **La reversa usa las mismas neuronas y los mismos músculos**, con cada cable cruzado a la otra punta: lo que valía en la articulación 3 vale en la 21, y
  escuchar adelante pasa a ser escuchar atrás. No hace falta un segundo motor.
- **La nariz de adelante es la palanca.** Si la tocan, entra la reversa.
- **Al cambiar de marcha, la cola se queda quieta un rato** y sólo empuja la mitad de adelante; después entra todo el cuerpo.

Con la palanca puesta y sin criar nada, la mejor nadadora de la camada 20 retrocede en el agua, según cuánto se queda quieta la cola:

| Quieta (cincuentavos de segundo) | 0 | 10 | 25 | 40 | 75 | 125 |
|---|---|---|---|---|---|---|
| Retrocede en el agua | −3064 | −3211 | −3169 | −1973 | **5760** | −652 |

A otras dos les convino menos, así que la pausa es un gen que cambia de a poco o mucho. Si le tocan la cola no hay cambio de marcha, y frenar la
cabeza le quitaba velocidad (de 16560 a 3029 con 75): ahí no hay pausa.

La siembra sin palanca se detuvo en la camada 30: la jefa avanzaba 17978, tocada atrás 17420, y retrocedía 4319 en el agua y 13802 contra la pared.

## La siembra con palanca

| Camada | Avanza | Le tocan la cola | Retrocede en el agua | Contra la pared | Las cuatro bien |
|---|---|---|---|---|---|
| 0 | 17846 | 17181 | 6486 | 15619 | 6 de 32 |
| 30 | 21787 | 21090 | 12940 | 25870 | 0 de 32 |
| 60 | 22861 | 23120 | 14931 | 34131 | 4 de 32 |
| 70 | 26722 | 25571 | 16231 | 33773 | 4 de 32 |
| 100 | 27407 | 27460 | 18131 | 37611 | 6 de 32 |
| 125 | 27893 | 28121 | 18647 | 39415 | 3 de 32 |

El gusano viejo hacía cerca de 30100 suelto, 9500 en el agua y 25400 contra la pared. Se detuvo en la camada 125, con 51 coronas y ninguna en las
últimas diez.

## El juez de las cuatro bien

«¿Por qué no te concentrás en el juez de las cuatro bien?» (Nicolás).

Un nado tiene las cuatro bien si avanza suelto, si el toque en la cola lo acelera, si retrocede en el agua y si retrocede contra la pared. En 32
comienzos nuevos la jefa de la camada 115 cumplió siempre tres. Sólo falló la cola: 5 de 32. El toque la frenaba entre 1 y 4 %.

Ahora **un nado con las cuatro bien vale doble**, tanto al elegir crías como en el examen, y la corona tampoco puede bajar en esa cuenta. La velocidad
sigue pesando: un gusano lento que acelera no le gana a uno rápido sólo por eso. Que valga doble es criterio, no medición.

En cinco camadas, con 32 comienzos nuevos:

| | Suelto | Le tocan la cola | El toque en la cola | Retrocede en el agua | Contra la pared | Las cuatro bien |
|---|---|---|---|---|---|---|
| La mejor de la camada 125 | 27743 | 27448 | −2,1 % | 19754 | 38706 | 3 de 32 |
| La mejor nota con el juez | 26184 | 26888 | +2,0 % | 17656 | 34889 | **31 de 32** |
| La nueva jefa, que ya estaba en la mesa | 19715 | 20145 | +0,9 % | 22468 | 31849 | 27 de 32 |

## El cruce de las dos familias

Con el juez nuevo quedaron dos familias fuertes, y casi nunca se habían cruzado: los padres se sorteaban entre 30 sillas y sólo 4 eran de ellas. Se
separan en 478 genes. «Cruzá las dos familias» (Nicolás).

El primer intento buscaba pareja entre cuatro sorteadas. En cinco camadas, 28 de las 30 sillas eran hermanas de la familia de la reversa, casi sin genes de
la veloz. Los mestizos morían en el primer examen. `mestizo.js` crió 45 a mano, con seis comienzos nuevos cada uno. Suma lo peor de adelante más lo peor de atrás:

| Hijo | Suma |
|---|---|
| La madre de la reversa | 50792 |
| La madre veloz | 45610 |
| Uno de cada 64 genes de la veloz (dos hijos) | 50852 y 47477 |
| Uno de cada 32 (dos hijos) | 45908 y 41738 |
| Uno de cada 16 (dos hijos) | 37362 y 32652 |
| Mitad y mitad, por gen o por grupo de neuronas (doce hijos) | de −266 a 13545 |

Mezclar por mitades junta media máquina con otra media. En dosis chicas el hijo sigue nadando. Ahora cada una cruza con la que menos se le parece de toda la
mesa, en los dos sentidos, y toma de uno de cada 8 a uno de cada 128 genes, sueltos, por grupo de neuronas o de un solo rasgo.

## La ganadora

Se detuvo en la camada 55 del cruce por dosis, por decisión de Nicolás. En 512 comienzos que no se usaron para criarla avanza 29250, escapa con la cola
tocada a 29487, retrocede 30562 en el agua y 49036 contra la pared, con las cuatro bien en 507. Está en `ganadora/`, y el estudio completo en
[el informe para Yui](../../../../documentacion/informe-yui-positro-nico.md).

La reversa la ordena la palanca. Con las narices apagadas retrocede 29208; sin palanca, si la tocan adelante, sigue para adelante a 30106.
