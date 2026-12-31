# Lecciones de siembra

Lo que se aprendió criando al positro-Nico, con el error que lo enseñó. Leer antes de sembrar, premiar o cruzar. Las velocidades están en largos
por segundo. Todo sale de la familia del positro-Nico, el 2026-12-29: lo que dice «sospecha» no está medido.

## Antes de empezar

- [ ] ¿El premio mide lo que se busca, o algo más fácil que se le parece?
- [ ] ¿El piso de lo que no se premia tiene margen?
- [ ] ¿Quién sale cuando entra uno nuevo, y qué se pierde con él?
- [ ] ¿Un gusano conocido da exactamente el mismo número en el programa nuevo?
- [ ] ¿La familia entera se guarda sola?

## El premio

| Qué se hizo | Qué pasó | Regla |
|---|---|---|
| Premiar nado × reversa | La reversa se plantó: 0,00922 en la tanda 84 y 0,00918 en la 99. Le alcanzaba con nadar más | El premio se va por el camino fácil |
| Premiar sólo el nado, con piso para la reversa | +0,00033 en 8 tandas; antes, +0,00027 en 21 | Un premio por vez avanza más rápido |
| Premiar sólo la huida con pared | En 5 vueltas la reversa propia cayó de 0,0094 a 0,0087 en uno, y de 0,0090 a 0,0077 en otro | Lo que no se premia ni se cuida, se pierde |
| Premiar músculo y pared juntos | Se recuperó el músculo y la pared siguió subiendo | Si importan las dos, las dos van en la nota |

## El piso

- **Un piso sin margen frena.** Al reiniciar, el piso de la reversa pasó sin querer de 0,009255 a 0,009270. Hubo 1 mejora en 25 tandas; con el piso
  en su lugar, 7 en 25.
- En 7 de 21 tandas había una copia más rápida que se tiraba por perder una pizca de reversa.
- El que todavía no llega al piso no puede bajar de lo suyo, pero sigue en juego.

## La diversidad

- **Los genes para una sola célula abrieron camino.** Al apagar las 211 neuronas de a una, 170 casi no cambiaban nada: los genes sólo les
  hablaban a grupos.
- **Los que ganan juntan lo aprendido.** Muchas mejoras aparecieron sólo al sumar varias copias.
- **Un gen vale según con quién está.** El que más había subido la reversa (célula 126) después desapareció, y la reversa siguió subiendo.
- **Una familia de iguales rescata al peor.** Un hijo que no nadaba nada llegó a jefe tres vueltas después, sin volver a nacer.
- **No echar al de peor nota: echar al que más se parece.** Con doce sillas y afuera el peor, en 20 camadas los genes distintos cayeron de 75 a 15
  y salieron los cuatro originales, con el músculo del padre. Con los originales fijos y afuera el más parecido, en la camada 5 siguen los 75, y el
  récord llegó en la 4.
- **«Se agotó» se demuestra con la cuenta.** Con 75 genes distintos hay 85.002.596.691.653.613.846.528 combinaciones y se habían probado unas 2.400.
  Lo agotado era la mesa, no el mazo.

- **Los genes atados rinden más que sueltos.** Idea de Nicolás: 3, 5 o 10 genes viajan juntos con fuerza propia, y los que ganan se guardan. En 30
  camadas ganaron lugar 21 de unas 1.100 crías con combos guardados, 12 de unas 1.300 con combos nuevos y 10 de 1.170 mezcladas gen por gen. Las
  tres coronas salieron de combos guardados: nota de 0,01476 a 0,01506. Es una sola corrida.

## El mundo

- **El toque era sólo una señal:** no había nada delante de la nariz. Con una pared que empuja lo justo para que no pase, los mismos gusanos huyen
  unas ocho veces más, medido desde el toque.
- **La pared regala una parte.** El mismo gusano sin sentir nada consigue cerca de la mitad, de puro rebote. Siempre medir también al ciego.
- **Si cambia el mundo, cambia la vara:** los números con pared y sin pared no se comparan.
- **Medir desde el instante del toque.** Medio segundo después, el empujón ya pasó.

## El oficio

- Al cambiar un programa, primero medir a un gusano conocido: tiene que dar el mismo número exacto.
- Comparar siempre en comienzos nuevos además de los 32 fijos; los que eligieron a uno no sirven para examinarlo.
- No correr dos siembras pesadas a la vez: la máquina se traba.
- Guardar la familia entera, no sólo al jefe. Dos hijos se perdieron por eso.
- Un tramo quieto no es un freno: dos veces se dio por frenado y saltó en el siguiente.

## Lo que falta comprobar

- Si los genes nuevos ayudan por sí solos: unas 3.500 copias no dejaron ninguno, pero con el piso mal puesto.
- Si alguna mezcla de los cuatro supera el músculo del padre (0,0093).
- El control en JavaScript, otras cantidades de parientas y los hilos cortados.
- Si atar 3, 5 o 10 genes para que viajen juntos, con fuerza propia, rinde más que mezclarlos sueltos. Idea de Nicolás. La mezcla gen por gen puede
  desarmar equipos que funcionan juntos; es una sospecha hasta comparar cuántas crías de cada clase ganan lugar.

## No perder a nadie

- **La silla de la jefa no se toca.** Entrar a la mesa echa a la más parecida, y en la camada 38 la más parecida era la jefa recién coronada: una
  hermana con mejor nota pero menos pared se sentó en su lugar. Ahora sólo la puede reemplazar quien le gane la corona.
- **Anotar los genes de todas las que entran, no sólo la foto de cada cinco camadas.** La jefa perdida no estaba en ninguna foto. Se recuperó porque la
  siembra es repetible: mismo comienzo, mismas camadas.
- **Los combos dados vuelta también sirven.** Dos combos de la biblioteca aplicados al revés dieron el mejor músculo de la familia, 0,00932.

## La placa

- **Comparar siempre contra el procesador, valor por valor.** El programa de la placa se armó sin quejas y daba mal dos veces; se encontró mirando
  661 variables en el mismo paso.
- **Mandar muchos nados juntos:** 2.560 tardan lo mismo que uno.
- **No agarrar la placa mucho tiempo seguido.** Con 3,6 segundos por tanda, Windows reinició el controlador de video siete veces en una hora. De a
  tramos de 0,27 segundos tarda lo mismo en total.
- **La placa puede volver con una tanda entera equivocada y sin avisar.** Pasó dos veces. Por eso cada tanda se controla con 16 nados al azar rehechos
  en el procesador, y se mira el registro de Windows (suceso 4101).
- **Leer lo ya anotado:** el límite de Windows estaba escrito en el LEEME de la placa desde la primera prueba, y se pasó por alto.

## La corona

- **La nota tiene que mirar lo mismo que la meta.** Se quería más músculo y más pared en promedio, y la nota premiaba ser pareja: subió de 16.037 a
  16.040 con una que hacía menos de las dos cosas. Lo vio Nicolás. Ahora la nota sale de los promedios y la corona no puede bajar en ninguno.
- **Una jefa tiene que dar lo mismo en otra corrida.** Al pasarla, releerla y comparar número por número antes de sembrar. Así apareció que los genes
  con letra heredados le hablaban también a un grupo ajeno. Y todo control tiene que mirar a los heredados, no sólo a los nuevos.
- **Mirar la mesa, no sólo la corona.** Desde la camada 52 la corona casi no se movió y pareció un techo. En la mesa había una con 2 % más de pared y
  0,4 % menos de músculo, y otra con 1,4 % más de pared y dos puntos menos de músculo sobre 9.567. Exigir que no baje nada, ni un punto, las dejó sin corona.
  Contar siempre las mejores en cada meta.
- **Que una letra esté, crezca o sea fuerte no prueba que trabaje.** Se sabe apagándola, en más de un gusano y con comienzos nuevos.
- **No se corona con el examen que ya estudiaron.** Elegir siempre con los mismos 32 comienzos premió a las que andan bien en ésos: la pared pareció
  subir de 28.209 a 28.939, y con 144 comienzos nuevos todas dan cerca de 25.400. Lo sospechó Nicolás. Los comienzos tienen que cambiar, y la reina rendir
  los mismos que las que la desafían.
- **Una suma deja que una sola cosa enorme tape a las demás.** En el cuerpo entero, el rebote contra la pared llegó a 0,091 sin saber nadar. Agrupar lo que
  se parece y que cada grupo valga lo que su peor mitad. Se vio por mirar la mesa, no la corona.

## El cuerpo entero

- **Si algo se mide y no se premia, se pierde.** "Las cuatro bien" se mostraba en cada parte y no contaba en la nota: bajó a cero. Al darle valor, llegó a 31 de 32 en
  cinco camadas. Lo vio Nicolás.
- **Dos familias no se cruzan por mitades.** Con 478 genes distintos, los hijos por mitades no nadan; con uno de cada 64, sí. Y hay que buscar la pareja
  afuera: sorteando entre pocas, la mesa se llenó de hermanas.
- **Apagar lo que uno mismo programó, no sólo los genes.** La palanca hacía casi toda la reversa y se festejó durante cien camadas como logro del
  gusano. Cada ayuda nueva se apaga el mismo día que se pone.
- **Una ayuda puede servir para aprender y después sobrar.** La pausa era imprescindible al principio y la familia ganadora la llevó a cero. Se pudo porque era un gen.

## El ecosistema

- **Cuanto más variado es el mundo, más pesa la suerte.** En agua mansa alcanzaban dos exámenes para coronar. Con barro y corrientes, la diferencia entre dos
  gusanas baila trece veces más, y la corona cayó tres veces en quien no era mejor. Hay que medir cuánto bailan los números y ganar por más que eso.
- **Un total que se sortea en cada camada no muestra avances.** Pasó de 24 a 29 y a 25 de 32 sin que nadie aprendiera. El avance se mide en un duelo: los mismos
  lugares para la nueva y para la de antes.
- **Que entren muchas crías no quiere decir que la mesa mejore.** Entraron 85 en 20 camadas y la nota media quedó igual. Antes de aflojar o apretar una puerta, hay que
  comparar las mesas en los mismos lugares.
- **Una corona se confirma con dos duelos en lugares nuevos.** La primera jefa con la regla firme ganó 143 a 130 y después 143 a 131. Las coronas de suerte
  se caían en el primero.
- **Criar aparte lo que cuesta.** En el río completo, 70 camadas dieron una jefa con 25 nados más de 432. Viviendo sólo en el barro, 29 camadas dieron una con 39
  más de 216, y no perdió ninguna de las cuatro bien en agua mansa. Idea de Nicolás.
