# Bitácora

Antes de sembrar, premiar o cruzar: [lecciones de siembra](lecciones-de-siembra.md).

## El cerebro de la mosca, en ADN (2027-01-01)

- **153.962 neuronas y 3 millones de cables** de una mosca de verdad, con la neurona del positro-Nico simplificada (Nicolás: «¿no lo podemos escribir en ADN a ver qué pasa?»).
- **Al tocarle la nariz se encienden la nariz y la memoria; al tocarle las patas, las patas.** Casi no comparten neuronas. Con los cables mezclados eso desaparece.
- **El mapa no dice quién frena.** Se sortearon los frenos y se barrieron 12 combinaciones: sin ninguno y con fuerza, se prende casi todo.
- **Con alas, se escapa del toque** (Nicolás: «¿la podemos dejar volar?»). Tocada de un lado tira para el otro: 8 de 8 sorteos, contra 3 de 8 con los cables mezclados.
- **En un mundo que le contesta** siente con los pelos («¿no tiene pelos?», Nicolás). Con viento se pone de cola en 4 de 7, a oscuras vuela menos, no se vio que busque la luz, y no evita la pared.
- **Se posa en la pared, 8 de 8,** con la regla de Nicolás: si todos los pelos de la panza tocan a la vez, se afirmó y no se asusta. Sin ella rebota sin parar. Tocada de un costado, sale.
- **No hace falta el cable exacto.** Mezclando los cables sólo dentro de cada zona y lado, escapa igual en 8 de 8 y la nariz llega igual a la memoria. Mezclar todo era un control demasiado fácil de ganar.
- **Informe para Yui** en `documentacion/informe-yui-mosca.md`: qué le dejó el gusano, qué es de la mosca y qué es del cuerpo.
- Está en `pruebas/mosca/`. Los datos no van en el repo.

## El ecosistema del positro-Nico (2026-12-30)

- **Salió de la pileta** (Nicolás): otros líquidos, lugares espesos, corrientes y cazadores, sin soltar las cuatro bien en agua mansa.
- **La suerte coronaba.** Las primeras tres jefas del río no eran mejores que la de antes. Desde entonces hay que ganar por más de lo que bailan los números, y cada
  corona se prueba en un duelo con lugares nuevos.
- **La del barro** (Nicolás: «armá una sola del barro y después cruzala con la mejor del agua mansa»). En 29 camadas le ganó a su fundadora 157 a 118.
- **La mestiza** cumple 511 de 512 en agua mansa, contra 507 de la ganadora anterior, y 383 de 512 en el río, contra 315.
- **Corrección:** se había anotado que con la puerta floja entraron 113 crías en 20 camadas. Eran 85; las 113 son hasta la 24.
- El detalle está en `pruebas/placa/siembra/ecosistema/` y en `informe-yui-positro-nico.md`.

## El positro-Nico de cuerpo entero (2026-12-30)

- **Las ideas son de Nicolás:** músculos de punta a punta, la S, dos narices, la palanca de marchas con su pausa, el juez de las cuatro bien y el cruce de las
  dos familias.
- **La ganadora** cumple las cuatro en 507 de 512 comienzos nuevos. Avanza 29250, 3 % menos que el gusano anterior, y retrocede 30562.
- **La reversa la ordena la palanca, no las neuronas.** Se vio recién al final, apagando la nariz. Hasta ahí se la comparaba con el gusano anterior como si
  los dos la decidieran.

La siembra queda detenida acá. Los números están en el [informe para Yui](informe-yui-positro-nico.md).

## El positro-Nico con letras: dónde quedó (2026-12-29)

- **Los genes usan las letras de ADN** mientras se arma el cuerpo, antes de nadar (idea de Nicolás). Apagándolas una por una, una `P` en el músculo
  da fuerza en los dos gusanos probados; la mayoría no hace nada medible.
- **La más fuerte** es la que tiene 9565 de músculo y 28701 de pared con los 32 comienzos de siempre: con 144 nuevos da 9549 y 25384. Está en
  `pruebas/placa/siembra/letras/casa.txt`.
- **La pared no mejoró.** La siembra elegía siempre con los mismos 32 comienzos y las crías los aprendieron. Lo destapó una duda de Nicolás.
- **Si se retoma:** comienzos nuevos en cada camada, los mismos para la reina y sus rivales. Con la pared real cerca de 25400, la meta de 30000 está más
  lejos de lo que parecía.

La siembra queda detenida acá, por decisión de Nicolás, para tomar otro rumbo. El detalle está en `pruebas/placa/siembra/letras/LEEME.md`.

## 1.21.1: la lista del vecino (2026-12-29)

**La 1.21.0 podía contestar mal con `FP`, sin aviso.** Si dos trabajos seguidos recibían listas distintas del mismo largo, de menos de 256 números,
el segundo calculaba con la lista del primero. Con listas más largas, lo mismo podía pasar si sólo cambiaba el final. `FR` no tenía el error.

Para no mandar dos veces una lista igual, se la compara con la del trabajo anterior. Una instrucción pisaba el largo, y se comparaban menos números de
los que había. Las pruebas no lo veían porque prestaban siempre la misma lista.

Lo encontró la siembra del positro-Nico, que rehace algunos nados en el procesador: de 256, diferían 94. Con el arreglo, ninguno. La prueba nueva,
`151_placa_prestadas.adn`, presta listas iguales salvo en un número.

## 1.21.0: ADN en la placa de video (2026-12-29)

«¿Por qué no podemos compensar con memoria lo que usamos con procesador, o con GPU?» y «hacé ADN para la placa, con letras propias» (Nicolás).
De ahí salió `FP`, hermana de `FR`: la misma función, en otra máquina, y decide quien programa. Los detalles están en la
[referencia](lenguaje.md#fp-la-fila-de-la-placa-de-video) y las pruebas previas en [placa](../pruebas/placa/).

1. **Las cuentas, con pausa.** Una ráfaga larga hizo que Windows reiniciara el controlador siete veces en una hora, y dos tandas volvieron
   equivocadas sin aviso. Desde entonces cada trabajo va por tramos y cada respuesta trae una marca que tiene que coincidir.
2. **Las listas.** Cada trabajo empieza con poco lugar y vuelve a empezar con el doble si no le alcanza.
3. **Los números, a medida.** Sale una exploración que sólo anota qué tan grande se hace cada cuenta, y el programa se arma con esos anchos.
4. **La velocidad.** No faltaban registros ni sobraban datos: la placa saltaba a una función en cada cuenta. Puestas en el lugar, el nado bajó
   de 13 a 7 segundos.
5. **Lo armado se guarda** al lado del programa. Abrirlo otra vez bajó de 43 a 11 segundos.
6. **Las matrices.** El producto perdía contra el procesador, 13,1 s contra 7,9. Con la puerta de los bucles de Nicolás empata, 7,6.

**Dónde no conviene:** con trabajos cortos, porque despertar la placa lleva cerca de medio segundo, y en productos de matrices, donde empata.
Se midió en una sola placa, una Radeon RX 550. Con otras marcas no se probó.

**Pendiente:** las redes de neuronas con `FR` tardan entre 6 y 14 % más que con el compilador de la 1.20.0, en cinco comparaciones intercaladas.
Los juegos de la vida y `vueltas.adn` tardan lo mismo. No se sabe todavía por qué.

## 1.21.0: el positro-Nico (2026-12-29)

Nicolás pidió buscar a los que sienten la nariz, cruzarlos, y mezclarlos con los que avanzan y los que van para atrás. Los programas, el camino
completo y los genes están en [positronico](../pruebas/embrion/siembra/positronico/).

1. **Los que sienten.** De los mismos 200.000 gusanos, 1.778 retroceden si se les toca la nariz y 1.582 avanzan. La mayoría estaba quieta y se
   había contado como dormida.
2. **La primera mezcla no dio ninguno.** Las narices campeonas tienen el cuerpo duro, y sumadas a un corredor lo frenan.
3. **«Se cortan los genes. Deja que sume y que reste».** El corte caía en el mismo lugar en los dos padres, así que la cría medía el promedio y
   nunca crecía. Con un corte libre en cada padre, el mejor pasó de 14 a 29 genes en 24 tandas y nadó a 0,0312, récord.
4. **«Apenas haya ganadores, fusionarlos».** Sin camadas: el que gana entra y ya es padre. Con dos grupos, los que frenan y los que retroceden,
   apareció uno que avanza y escapa.
5. **«No lo fusiones, deja que encuentre una mejor forma de sí mismo».** Copias suyas con una semilla: un gen que llega, se repite, se pierde o
   cambia, u otro cableado. Sin tope para la fuerza de un gen ni para las parientas.
6. **«Si baja no lo uses».** De 97 pasos, el mejor era el 81. Ahora tiene que ganar en comienzos nuevos y superar su marca en 32 que no cambian.

| | Avanza, largos/s | Tocado retrocede | Hace todo |
|---|---|---|---|
| La campeona de la ventana (1.19.0) | 0,0067 | 0,0023 | 4 de 4 |
| El fusionado | 0,0153 | 0,0044 | 4 de 4 en los comienzos que lo eligieron; con otros fallaba |
| **El positro-Nico** | **0,0176** | **0,0076** | **16 de 16** |

**Qué dicen sus genes.** Tiene 53, pero los que dicen lo mismo se suman: son 24 perillas. Se apagó cada una por separado:

- **La nariz:** seis perillas que no cambian nada del nado. Sin ellas pierde la reversa.
- **El hilo:** las neuronas que se hablan llevan el susto al cuerpo. Sin él nada más rápido, a 0,0207, y no escapa.
- **El motor:** sin la fuerza a los músculos o sin sentir el doblez, el cuerpo se queda duro.
- **Ninguna alcanza sola,** y varias cambian de efecto según las otras.

**Lo que falta.** No se probó con el control en JavaScript, ni con otras cantidades de parientas, ni con hilos cortados. Los 50 por grupo, las cien
copias y los 32 comienzos son criterio, no medición.

## 1.21.0: sangre nueva (2026-12-28)

Nacieron otros cien mil con genes distintos; viajaron 582. Se cruzaron junto con los 564 de antes, con las mismas reglas de la 1.20.0.

| Generación | Avanzan | Van para atrás | Se quedan | Promedio, largos/s |
|---|---|---|---|---|
| 1 | 22 | 44 | 434 | 0,0004 |
| 3 | 291 | 34 | 175 | 0,0111 |
| 9 | 459 | 0 | 41 | 0,0201 |
| 30 | 480 | 0 | 20 | 0,0227 |
| 60 | 498 | 0 | 2 | 0,0264 |

**Esta vez ganaron los que avanzan.** Los de la marcha atrás, que habían ganado la primera cruza, desaparecieron en ocho generaciones. La
dirección no sale del cuerpo: depende de quién nació.

- **El más repetido de la última camada** nada a 0,0278: un largo de su cuerpo en 36 segundos, cuatro veces más rápido que el de la 1.19.0.
  Tiene 8 genes, contra 15.
- **Seis de esos genes nacieron juntos** en un solo gusano, por pura suerte. Sin cruzarse con nadie ya nadaba a 0,0184.
- **Tampoco se hablan sus neuronas,** y nada igual con 5, 16 o 20 parientas. No tiene ningún gen para el toque.
- **El control aparte** da los mismos números en 5 de 5 comienzos. En un nado de 60 segundos mantiene la velocidad, entre 0,0261 y 0,0275.
- **Todavía subía** en la generación 60, y quedaban 74 genomas distintos.

## 1.20.0: dejarlos libres (2026-12-28)

La siembra con juez se pasó a ADN ([sembrar.adn](../ejemplos/sembrar.adn)): ~1.830 semillas por minuto contra ~1.480 en JavaScript. Dio un
gusano que nada y huye en 96 de 96 pruebas con 13 a 20 parientas, a 0,0029 largos por segundo. Con uno de cada diez hilos cortado al azar huye
4 de 12. Se agregaron cortes al examen y una regla contra los repetidos, y la siembra se trabó: catorce vueltas sin subir. La regla nueva no
dejaba entrar a otra semilla con la misma nota.

«Estás metiendo mucha mano. Dejalo ser libre, más velocidad y ver qué pasa» (Nicolás). Se sacó el juez:

- **[nacer.adn](../ejemplos/nacer.adn):** cien mil gusanos de la suerte. Casi la mitad se mueve. Viajan 564: 191 avanzan y 373 van para atrás.
- **[cruzar.adn](../ejemplos/cruzar.adn):** «tomamos los mejores que nacieron y los cruzamos». Cuanto más lejos llegó uno, más veces es padre. La
  cría lleva el principio de uno y el final del otro. No se inventan genes y los padres mueren.

| Generación | Avanzan | Van para atrás | Se quedan | Promedio, largos/s |
|---|---|---|---|---|
| 1 | 20 | 37 | 443 | 0,0003 |
| 5 | 0 | 417 | 83 | 0,0090 |
| 9 | 0 | 500 | 0 | 0,0124 |
| 30 | 0 | 500 | 0 | 0,0132 |

La campeona de la 1.19.0 nada a 0,0066 y tiene 15 genes. En la última camada quedan tres genomas de 16 genes, casi iguales. Catorce de esos
genes ya estaban juntos en un solo gusano nacido de la suerte, que viajaba a 0,0040.

**Ninguna neurona le habla a otra.** El gen de mandar vale cero. Cada neurona siente cuánto se dobla el cuerpo y mueve su músculo; ese músculo
dobla el cuerpo, y eso lo siente la de al lado. La onda viaja por el cuerpo, no por los hilos. Por eso nada igual, número por número, con 11,
16 o 20 parientas. El control aparte da lo mismo en 5 de 5 comienzos, y en un nado de 3.000 pasos no se cansa.

- **No siente el toque:** tocado y sin tocar hace lo mismo. Nadie se lo pidió; sólo contaba viajar.
- **Dejó de mejorar** cerca de la generación 20. Cruzar mezcla lo que hay, y ya quedaba casi un solo genoma.
- **Es una sola cruza.** En una prueba con 19 padres ganaron los que avanzan, así que la dirección depende de quién nació.
- **El 500 de crías y las 60 generaciones son criterio, no medición.**

## 1.19.0: tres agujeros en el juez del nado (2026-12-28)

Se sembraron más vueltas para que el gusano fuera más rápido. Salió uno un 45 % más veloz que «escapaba siempre», y no era cierto.

- **Tocaba siempre en el mismo instante,** y las semillas aprendieron ese instante. Con el toque en 27 momentos, la campeona de la 1.18.0
  escapa 18 veces y la veloz, 7. Ahora cada arranque trae su momento.
- **La velocidad compensaba no huir.** Ahora la nota va por escalones: nadar, escapar de todos los toques y recién después ser veloz.
- **Faltaba el control:** repetir el arranque sin tocarlo. Lo trajo Yui. Varias que escapaban 12 de 12 iban para atrás igual: era vaivén. La
  red real bajó de 12 a 5.
- **La película mostraba otra red,** también señalado por Yui: tejía tres hilos por neurona y nadaba con 16. Se calculaban por separado.
  Ahora se teje una sola vez, y esos 1.978 hilos son los que nadan. Los 500 pasos dan lo mismo, número por número.
  De ésos existen en el gusano real 18 de cada 100, contra 25 de los tres primeros y 12 por suerte.

Con el juez corregido, cinco vueltas más para cada red, alimentada sólo de sus propias hijas. Doce arranques nuevos:

| Red | Nada, largos por segundo | Huye | Escapa |
|---|---|---|---|
| libre | 0,0063 | 0,0033 | 12 de 12 |
| parientas | 0,0059 | 0,0027 | 12 de 12 |
| mapa del gusano real | 0,0031 | 0,0001 | 12 de 12 |
| cercanas | 0,0017 | 0,0014 | 12 de 12 |

- **Ninguna gana con pruebas.** De seis familias nacidas de cero, escapan siempre 2 con parientas y 4 con el mapa real. La diferencia entre
  redes puede ser suerte de la familia.
- **Las comparaciones de la 1.18.0 quedan sin efecto:** usaban el juez con los agujeros.
- **La campeona nueva,** con enteros: 90 toques en diez arranques que no se usaron para elegirla, y escapó de los 90. Sin tocarla, nunca fue
  para atrás. Nada a 0,0066, la mitad que la anterior (0,0129), que escapa 23 de 36. Tiene 15 genes en vez de 19.
- **Es frágil.** Yui vio que la campeona de la 1.18.0 no escapa nunca con 15 parientas por neurona en vez de 16. La nueva tampoco aguanta
  el cambio, en 18 toques: con 14 casi no nada, con 15 nada a 0,0017 y escapa 10, y con 17 nada a 0,0047 y no escapa ninguno.

## 1.18.0: el embrión, sembrado (2026-12-28)

Nicolás pidió ver un gusano de verdad, tejido desde la mínima expresión. La primera versión tenía las reglas ajustadas a mano y él la frenó:
«¿no tenías que dejar volar las semillas hasta que alguna funcionara?». Se sembró todo de nuevo ([cómo](../pruebas/embrion/LEEME.md)).

- **El cuerpo:** 1.249 embriones de siete genes. El juez miró la mitad de las familias. En esa mitad la nota pasó de 0,58 a 0,77; en la tapada,
  apenas de 0,69 a 0,70.
- **Los nervios, y un juez con una rendija:** en la primera siembra también acertaban los mapas mezclados a propósito. Se tapaban pares, y una
  neurona con muchas conexiones se veía en las dos mitades. Tapando neuronas enteras, los mezclados dieron 0,000 y el verdadero 0,040.
- **La semilla con mejor nota dio cero en lo tapado:** había aprendido el examen de memoria. Por eso no se eligió a ninguna, sino lo que
  encontraron todas por separado.
- **Un solo gen apareció en las dos siembras,** al derecho (7 de 8) y con las mitades cambiadas (8 de 8): atarse a la parienta.

| Regla, tres hilos por neurona | Existen de verdad |
|---|---|
| por suerte | 12 % |
| las más cercanas, en el cuerpo ajustado a mano | 16 a 19 % |
| las más cercanas, en el cuerpo sembrado | 21 % |
| **las más parientas** | **25 %** |

- Con los nombres barajados 20.000 veces, ninguna igualó a las parientas.
- **Lo que eligió una persona:** qué genes había para sortear, quedarse con el único en común, desempatar por cercanía y que sean tres hilos.
  Esa última tabla usa el mapa entero, también la mitad con que se sembró.

**Los cables no ganaron.** Se sembraron neuronas que estiran un cable y sólo se atan donde se cruzan. Nota en la mitad tapada, al derecho y al
revés: un gen igual para todas, 0,019 y 0,027; un gen según la herencia de cada una, 0,033 y 0,043; las parientas solas, 0,069 y 0,027. La
herencia mejoró las dos mitades, pero no le gana a las parientas en las dos: quedan guardados, no descartados.

**Otra pregunta, otro juez.** Nicolás preguntó si las semillas no habrían encontrado una forma mejor que la del gusano. Un juez que mide
parecido no puede contestar eso, así que se cambió por el agua: gana la que nada y se echa atrás cuando le tocan la nariz. Compiten cinco
redes en el mismo cuerpo, cuatro de ellas con 3.341 hilos.

- **Primero, el agua:** una onda de cabeza a cola empuja para adelante, al revés para atrás, y un aleteo parejo no mueve nada. El freno de
  costado es 1,4 veces el de punta; en gusanos que nadan se midió entre 1,4 y 2
  ([fuente](https://pmc.ncbi.nlm.nih.gov/articles/PMC3379020)).
- **Sembrando siempre de cero,** seis siembras por red dieron un empate: parientas 0,0030 largos por segundo, azar 0,0029, real 0,0020,
  libre 0,0019, cercanas 0,0009. Muchas sólo nadaban desde el arranque con que habían aprendido.
- **«Eso te pasó por no retroalimentar al sistema»** (Nicolás). Las mejores de todas las redes volvieron a la tierra como padres de la siembra
  siguiente. Largos por segundo, lo peor de seis arranques nunca vistos:

| Red | De cero, promedio | De cero, la mejor | Retroalimentada |
|---|---|---|---|
| **parientas** | 0,0030 | 0,0080 | **0,0107 · 0,0117 · 0,0163** |
| libre | 0,0019 | 0,0060 | 0,0075 |
| cercanas | 0,0009 | 0,0035 | 0,0048 · 0,0052 |
| mapa del gusano real | 0,0020 | 0,0059 | 0,0037 · 0,0036 |
| azar | 0,0029 | 0,0073 | 0,0036 · 0,0036 |

- La red de las parientas gasta la mitad de cable que la real. **No prueba que sea mejor:** la campeona que alimentó a todas venía de las
  parientas y corría en su casa, el cuerpo es el nuestro y los músculos están corridos hacia atrás.
- La tercera vuelta es la más rápida, 0,0163, pero en algún arranque no escapa. En el ejemplo quedó la segunda, que hace las dos cosas.
- ADN y un programa aparte, los dos con enteros, dan los mismos 500 pasos número por número.
- Llega a 3 destellos por segundo, el tope de la casa. Eso se cuida sólo en la pantalla: la velocidad y los números que muestra
  son los del modelo (Nicolás). Nadando gasta entre un quinto y un tercio de un núcleo; frenado, nada.

## 1.17.0: el genoma de un gusano (2026-12-28)

Nicolás pidió meterle a la madre el genoma de un gusanito de genética pequeña. El entero de *C. elegans* tiene 100 millones de letras, así
que se tomó el de su mitocondria: un anillo de 13.794 letras y 36 genes, 12 de ellos de proteínas.

**Cada gen del gusano es una célula que lee su propia proteína.** Antes la secuencia la daba la suerte; ahora la da el genoma, y nace siempre
el mismo: 100 células, 42 dibujos y 9 frases. Una es `Si se cruzan leucina y histidina, nace leucidina.`

**Coincidencia:** los aminoácidos son 20, y los genes que dibujan y escriben, también. No se buscó.

**Lo que se eligió:**

1. **Los números son cuántas veces usa cada aminoácido,** y no las letras sueltas: así pesa la proteína entera, aunque las divisiones lean
   pocos lugares de ella.
2. **Qué aminoácido va con qué gen es un acuerdo,** por orden. No se acomodó para que saliera más lindo.
3. **El código se deduce:** si hay un `TGA` en medio de un gen, no puede ser el común. En las mitocondrias de vertebrados `AGA` y `AGG`
   son un final, y eso todavía no lo sabe.

**Se ve** que casi todo son anillos. Es que el gusano usa mucha fenilalanina y leucina, que piden los dos caminos. Que su genoma también sea
un anillo es casualidad.

**Pruebas:** las 12 proteínas coinciden con las que publica el NCBI. `genoma.js` traduce por su lado y compara: 122 genomas y 23.699
aminoácidos, entre el gusano y otros al azar. Las cuatro roturas a propósito se notan. Con el gusano, a lo sumo 2 destellos por segundo.

## 1.16.0: la madre dibuja y escribe (2026-12-28)

Nicolás pidió llevarla a los gráficos, a ver qué dibuja, y que escriba lo que le venga en mente. Con cuatro temperaturas y cinco genes que
nadie le ordenó, hizo un triángulo de flores hecho de triángulos de flores.

**Un dibujo es otra clase de célula,** hecha de trazos: fila y columna donde empieza, donde termina, y color. Por eso los genes que lo
giran o lo repiten se encadenan solos. Las letras también son trazos.

Lo que hubo que resolver:

1. **Nacían flacos.** Una célula de dibujo que leía un gen de sumar se quedaba muda. Ahora cada una lee sólo los genes de su tipo, como en
   un cuerpo.
2. **Se tapaban solos.** Sacar un trazo de cada tantos no servía: en una lista de tres, uno de cada tres es siempre el mismo. Ahora se
   cuenta la tinta. Y se aclara antes de copiar, porque después se rompía la simetría.
3. **ADN no podía leer las letras de un texto.** `Z letras LF t A` lo abre en una lista. Antes eso era un error que avisaba si faltaban los
   paréntesis de una etiqueta guardada, `LF (f)`; ese aviso ya no está.

**Medido:** 2.377 dibujos de semillas al azar, con sus trazos, colores y tinta en regla, y cada frase rehecha por otro programa. La forma
de los trazos se miró a ojo, no contra otro cálculo. En la ventana, pasando dibujos cada 300 milésimos, hubo a lo sumo 2 destellos por
segundo, y el tope es 3. Dormida, 0 milésimos de procesador en 2 segundos.

Lo que no puede: saber si un dibujo es lindo. Eso lo decide quien borra o guarda al hijo.

## 1.15.0: la madre asocia sola (2026-12-28)

Yui señaló que la madre sumaba precios con cantidades, y que podría aprender que precio por cantidad es importe. Doc propuso que se lo
dijera la semilla. Nicolás lo cambió: que pruebe distintas asociaciones hasta dar con respuestas sorprendentemente buenas, y que haya que
decirle sólo lo mínimo.

Medido antes, con 20.000 hijos de una semilla de dos listas: el 65 % tenía alguna mezcla sin sentido, y mezclaba el 36 % de los resultados
que se mostraban.

**Qué es una respuesta sorprendente** fue lo difícil. El primer boceto encontró todos los secretos, pero también inventaba en uno de cada
cinco señuelos. Lo que lo arregló, en orden:

1. Un número redondo prueba menos: se cuentan sólo los múltiplos de lo que comparte toda la lista.
2. Lo que da siempre lo mismo no prueba más que lo que varía en sus mellizos: un resto de a dos es una moneda al aire.
3. El cero se traga todo: sin esa regla inventó en 106 de 1.600 semillas, y con ella en 2 de 1.707.
4. Los mismos números hechos de otra manera son la misma célula disfrazada, y no se guardan dos veces.

**Con el compilador de verdad:** en 4.152 semillas sin secreto inventó 2 veces, y encontró los 631 secretos de las que tenían uno: una
lista que era la suma o el producto de otras dos. Con secretos de dos pasos, como
`a por b, más c`, encontró 2.571 de 2.572 cuando las listas tienen cuatro números o más, y 875 de 901 cuando tienen tres. Con 2 listas,
nacer tarda 0,13 segundos, y con 40 listas, 0,55.

Lo que no puede: 1 4 9 16 25 36 le parece poca evidencia y calla. Y si `lunes` y `martes` son ventas, no las suma a menos que otra lista
o el nombre se lo muestre.

**Pruebas:** `azar_madre.js` rehace por su lado cada cosa que dice haber aprendido, mide los inventos y sigue los números sin límite. Dos
roturas a propósito no se notaban: una mostró un control que sobraba, y se sacó; la otra, que faltaban señuelos con números redondos.

## 1.14.0: la célula madre (2026-12-28)

Pedido de Nicolás: mezclar los genes por secuencias, como el ADN real, y construir algo grande a partir de una célula pequeña. Los hijos
de la 1.13.0 eran hasta tres cuentas en fila. Ahora cada lista es una célula que se divide, los genes son funciones que se escriben una
sola vez, y se agregaron `BO` y los que cruzan dos listas.

**La herencia, medida antes de elegirla.** Se simuló a alguien que busca el total de precio por cantidad y conserva sólo los mejores, en
400 familias de 60 nacimientos. La suerte sola lo encuentra en el 4 % de los nacimientos.

| Cómo se mezcla | Últimos 10 nacimientos con el total | Familias que nunca lo vieron |
|---|---|---|
| La suerte es un padre más | 42 % | 55 % |
| Un guardado con la suerte, siempre | 32 % | 11 % |
| Dos guardados y un gen de la suerte | 58 % | 27 % |
| **Dos guardados y dos genes de la suerte** | **57 %** | **13 %** |
| Dos guardados, o uno y la suerte, por mitades | 47 % | 26 % |

**Después, con el compilador de verdad**, 36 familias de 60 nacimientos de cada lado, de a diez nacimientos:

| | 1 a 10 | 11 a 20 | 21 a 30 | 31 a 40 | 41 a 50 | 51 a 60 |
|---|---|---|---|---|---|---|
| Conserva los mejores | 11 % | 28 % | 38 % | 47 % | 53 % | 61 % |
| No conserva ninguno | 3 % | 3 % | 2 % | 3 % | 3 % | 2 % |

Lo que esto no dice: la herencia no sabe qué busca nadie, sólo sigue a quien borra. Y se midió con un solo objetivo y una sola semilla.

**Pruebas:** `azar_madre.js` lee la secuencia que lleva cada hijo, hace crecer el cuerpo por su lado y compara todo lo que muestra. También
comprueba que se parezca a sus padres. Las familias raras, con archivos tocados a mano, encontraron una falla: una secuencia más larga
que lo previsto cerraba el compilador sin aviso; ahora el lugar se reserva a su medida. De diez roturas a propósito se notaron nueve,
y la décima estaba en código que sobraba: se sacó.

## 1.13.0: el ADN madre (2026-12-28)

Es la idea con la que empezó el lenguaje. Nicolás la definió así: una secuencia mínima con la forma, sin saber qué va a ser, y otra
aparte con los parámetros. La primera propuesta de Doc era que la misma semilla diera siempre el mismo programa, y él la cambió:
dos corridas tienen que dar programas distintos, para sorprenderse con lo que inventa el lenguaje.

**La suerte también es suya:** la compuerta del `G`, un número entre todos los remeros, sumado y pasado por un hash. Se midió antes de
usarla, con 80 corridas de 8 carreras cada una, en el Pentium G5420:

| Vueltas hasta la meta | Sumas distintas, 4 remeros | Con un solo procesador |
|---|---|---|
| 1.000 | 1 de 640 | 1 de 640 |
| 10.000 | 21 | 47 |
| 100.000 | 608 | 580 |
| 1.000.000 | 640 | 598 |

Con pocas vueltas no hay suerte: cada remero termina antes de que el otro se despierte, y la suma da siempre 1003. Se eligió un
millón, que cuesta 0,6 ms por carrera, y ocho carreras por nacimiento. En 210 nacimientos hubo 210 sumas distintas y los siete genes
salieron parejos (chi cuadrado 4,9 con 6 grados de libertad); con un solo procesador, 140 de 140 y 4,6.

El hash es el que ya usaba el mapa conceptual. El nombre del hijo es el hash de su texto, y por eso alcanza con mirar si el archivo
existe para saber si ya nació.

**Pruebas:** `azar_madre.js` arma semillas al azar, lee qué genes dice tener cada hijo, hace la cuenta por su lado y la compara. También
compila al hijo solo y, en familias chicas, comprueba que nazcan todos una vez antes de que vuelva alguno.
`azar_madre.js suerte` mide si la suerte es pareja. Las cinco roturas hechas a propósito se notan; una, recién después de agregar el
caso de la forma larga. Una sexta no se notaba porque ese código sobraba, y se sacó.

## 1.12.0: los contadores con comas, escritos de cualquier manera (2026-12-28)

**Lo encontró Yui** al medir la 1.11.0: el mismo bucle, con la pregunta en la condición, no juntaba los contadores. Miró los
ejecutables y era así. Pasaba hasta en `ejemplos/remeros.adn`: `G d BO d H<= n C n OJ d P 0 Z d d BJ 1 A TAA`.

En vez de agregar esa escritura, se buscó qué tienen en común: **si `d` no divide, la vuelta sólo mueve `d`**, esté escrito donde
esté. Ahora entran la pregunta en la condición o en un `S`, con `H== 0`, `P 0`, `H> 0` o `P n OJ d H== 0`; el paso después del `S`,
en su `Y` o en su `T`; un `TAG` adentro; y el bucle que no dice dónde termina, como `G n OJ d P 0 Z d d BJ 1 A TAA`.

Con la condición original y 4 remeros, promedio de 8 posiciones de memoria, en milisegundos:

| | 1.11.0 | ahora | Go de 32 |
|---|---|---|---|
| 256 grandes y 256 chicos | 498 | 134 (128 a 140) | 208 |
| primos hasta 8 millones, un solo trabajo | 1803 | 149 (139 a 175) | 665 |

La 1.11.0 se midió en 2 posiciones. Con un remero, buscar el menor divisor de números chicos bajó de 73 a 32. Pierde cuando el
primero ya divide: 5 millones de números pares, de 38 a 43.

**Pruebas:** `azar_comas.js` ahora también exige que cada bucle que tiene que juntar contadores los junte, contándolos en el
ejecutable, y tiene señuelos, parecidos pero que no deben. Así se encontró otra escritura que faltaba: un "o" entre paréntesis después
del resto. Las ocho roturas hechas a propósito se notan; una sólo con un bucle que no termina nunca, que se probó a mano.

**En otro procesador.** Yui midió la 1.11.0 publicada en un AMD EPYC, con 4 remeros y Go 1.24.4 nativo. ADN corrió con sus
compiladores de Windows sobre una capa suya para Linux. En milisegundos:

| | 1.10.0 | 1.11.0 | Go de 32 | Go de 64 |
|---|---|---|---|---|
| primos hasta 3 millones | 115 | 20,6 | 85,9 | 100,3 |
| primos hasta 8 millones | 435,8 | 61,1 | 332,8 | 351 |
| 256 grandes y 256 chicos | 27,3 | 9,4 | 19,2 | 23,9 |

Es la primera medición de los contadores con comas fuera del Pentium G5420, y la mejora contra Go de 32 es parecida: 5,4 veces allá
y 4,6 acá en los primos hasta 8 millones.

## 1.11.0: un `while` con contadores separados por comas (2026-12-28)

La idea es de Nicolás Astorga: un solo `while`, en una línea, con varios contadores separados por comas, y un cierre cuando todos
terminan. "Lo que nos matan son las instrucciones". Entre núcleos sigue haciendo falta un `while` en cada uno, pero dentro de cada
remero los contadores van juntos: una misma instrucción divide el número por `d`, `d+2`, `d+4` y `d+6`.

En cada vuelta se arman dos marcas por contador: si ya pasó el final y si encontró un divisor. Sin marcas, los cuatro avanzan. Con
alguna, vale la primera de izquierda a derecha, así que sale por el mismo contador por el que habría salido de a uno. Con números de
menos de 2^24 entran cuatro, sin perder exactitud: si `d` no divide a `n`, el cociente está a `1/d` o más de un entero, y el redondeo
corre menos que eso. Con números más grandes entran dos.

Primero se midió en un prototipo en ensamblador. Milisegundos, promedio de 8 posiciones de memoria (de a), y Go en una sola:

| primos | remeros | Go | de a uno | dos con coma | cuatro con coma |
|---|---|---|---|---|---|
| hasta 3 millones | 1 | 365 | 373 (361 a 403) | 151 (149 a 153) | 81 (80 a 82) |
| | 2 | 200 | 200 (189 a 220) | 86 (83 a 90) | 43 (41 a 45) |
| | 4 | 141 | 144 (137 a 161) | 64 (62 a 75) | 30 (29 a 30) |
| 100.000 impares cerca de 2000 millones | 1 | 551 | 573 (549 a 614) | 210 (209 a 212) | |
| | 4 | 218 | 222 (212 a 249) | 93 (92 a 94) | |

De paso, con comas casi no importa el lugar de la memoria. Dio lo mismo que de a uno en 21.207 comparaciones, con los bordes de los
cuadrados de primos y de 2^24. En el oficio, hacer varias cuentas con una instrucción se llama SIMD.

**En el compilador** (`compilador/comas.inc`) no hay que escribir nada distinto. Lo reconoce solo cuando la condición compara `d` o
`d BO d` con algo que no es `d`, adentro hay un solo `S` que empieza con `algo OJ d H== 0`, y `d` sube por un número. Los contadores
con comas van delante del bucle escrito: saltean las vueltas donde no pasa nada y le dejan a él la vuelta con novedad. Por eso vale
para cualquier cosa que se haga al encontrar: contar divisores, buscar primos, descomponer en factores.

Primos hasta 8 millones en un solo trabajo, y la mezcla de 256 grandes y 256 chicos. Milisegundos, mediana de 5, y Go repartido a
mano en el primero. "Go de 64" usa `int`, lo que se escribe sin pensar; "Go de 32", `uint32`, que divide más rápido:

| | remeros | ADN | Go de 32 | Go de 64 |
|---|---|---|---|---|
| un solo trabajo | 1 | 363 | 1619 | 5214 |
| | 2 | 203 | 905 | 2852 |
| | 4 | 145 | 668 | 2056 |
| la mezcla | 1 | 377 | 555 | 1696 |
| | 2 | 211 | 317 | 936 |
| | 4 | 145 | 213 | 618 |

En ocho posiciones de memoria con 4 remeros, el promedio fue 157 (147 a 183) y 153 (146 a 164). Antes eran 1826 y 581.

**Una puerta para los contadores.** Prepararlos cuesta 16,5 ns y una vuelta 3,1. Con un divisor en cada vuelta, un bucle de 62 ms
pasaba a 331. Ahora, si juntos no avanzaron 6 vueltas, esperan el doble que la vez anterior; si avanzaron, vuelven enseguida. Y si
la novedad no puede terminar el bucle, no se intenta con menos de 16 vueltas por delante.

**Dónde pierde todavía,** en milisegundos: divisor en cada vuelta, 63 a 70; contar divisores de números chicos con muchos, como el
24, 57 a 67, y el 36, 73 a 91 (el 17 baja de 45 a 27 y el 41 de 88 a 32); números de más de 2^52, 220 a 234.

**Pruebas:** `azar_comas.js` compara con BigInt en los bordes de 2^23, 2^24, 2^30 y 2^52, negativos y cero, también con un
compilador que junta siempre. De nueve roturas a propósito, dos no se notaban: empezar en cero, que tiene que dar error, y un "o"
en la condición. Ahora se vigilan las dos.

## 1.11.0: la puerta que se cuenta sola y la compuerta (2026-12-28)

El tamaño del viaje, 100.000 ciclos, se había medido en un solo procesador. Las dos ideas que lo reemplazan son de Nicolás
Astorga, y ninguna mira el reloj.

**La puerta decide el tamaño, con un while y un contador.** Primero se la midió así: uno toca el timbre y cuenta vueltas de un
`while` hasta que el otro llega. En el Pentium G5420 son unas 360 vueltas si el otro recién se durmió, y unas 120.000 si dormía
hace rato (71 de cada 100 veces). En el programa, el `while` es el trabajo mismo:

- **Chicos:** mientras un remero se despierta, otro sigue trabajando, y los trabajos que hizo son el puñado. Baja a lo sumo a la
  mitad por vez, porque el que recién se durmió contesta enseguida y diría de menos. Con todos ocupados y más en la fila, se duplica.
- **El reparto:** mientras alguien contrata, cada uno se lleva un puñado. Cuando nadie debe un saludo, la fila ya está completa y
  se divide por los procesadores. Dividirla siempre llevó un millón de chicos de 700 viajes a 255.000.
- **Grandes:** el que dio una parte cuenta sus vueltas hasta que alguien la toma. Menos de dos puertas no se corta.

**La compuerta** es un contador siempre activo: los procesadores, menos los que trabajan, menos lo que está en la fila. Suma
cuando algo sale y resta cuando algo entra. El bucle la lee en cada vuelta, y si hay lugar, parte. Antes de tenerla, preguntar en
cada vuelta costaba entre 9 y 19 % en los primos, y preguntar cada tanto dejaba a otros esperando.

**En los primos la compuerta no gana tiempo: empata con la 1.10.0.** Una primera medición daba entre 13 y 15 % a favor (1780 contra
1555 ms en un solo trabajo), y era casualidad: el mismo programa tarda hasta un 30 % más o menos según el lugar de la memoria donde
cae su código. Se notó porque un compilador que nunca corta, y no pregunta nada, daba más lento que el que lee la compuerta. Al
repetirla corriendo el código de lugar, con 4 remeros, en milisegundos:

| | posiciones | 1.10.0, promedio | de a | ahora, promedio | de a |
|---|---|---|---|---|---|
| 192 trabajos chicos y 3 grandes | 8 | 171 | 145 a 183 | 176 | 145 a 191 |
| 256 grandes y 256 chicos, grandes primero | 8 | 564 | 474 a 602 | 581 | 480 a 636 |
| primos hasta 8 millones, un solo trabajo | 4 | 1651 | 1409 a 1815 | 1826 | 1759 a 1901 |

Lo que sí se ganó es no depender de un tamaño medido en un solo procesador. Las demás mediciones de esta sección se hicieron en una
sola posición, salvo la de los saludos: un millón de trabajos que suman 1, 243 a 235 ms; trabajos de 20.000 vueltas cortas con un
remero, 845 a 569 ms.

**Una llave por remero y un cierre general** es otra idea de Nicolás Astorga, probada en un prototipo en Go y todavía no en ADN. El
final de cada remero es su llave: quien se queda sin trabajo apaga la del que más tiene, éste sale del `while` y le da la mitad;
cuando nadie tiene nada, el cierre termina a todos. Así hay una sola pregunta por vuelta, y no dos. Con 4 remeros, los primos bajaron
de 186 a 164 ms contra la compuerta; las vueltas cortas, de 88 a 70 contra leerla en cada vuelta, pero leerla cada 16.384 tarda 56.
El prototipo tampoco se corrió de lugar.

**Lo que cuesta:**

- Los saludos van entre 10 y 15 % más lentos (de 107 a 116 ms), porque hay más cuentas en cada uno; Go tarda 152. Se corrió el código
  de lugar para descartar que fuera casualidad.
- Un solo bucle de 300 millones de vueltas cortas con 4 remeros pasó de 98 a 128 ms; con uno mejoró de 284 a 274. El bucle nuevo
  tarda lo mismo que uno escrito a mano. El de antes parece haber usado otra forma, que rinde más cuando dos hilos comparten núcleo;
  falta confirmarlo.
- En los bucles de vueltas cortas la compuerta se lee cada 16.384. Leerla en cada una los hizo hasta 4 veces más lentos.

**Pruebas:** en cada candado que se suelta se comprobó que la compuerta diera exacta, con 1, 2, 4 y 16 remeros; con una resta de
menos, se nota. `136_cortes` ahora incluye bucles con el fin incluido, que antes dejaban pasar una rotura, y `memoria.ps1` mide los
cortes con más vueltas y nota una fuga puesta a propósito.

**Lo que falta:** que el compilador elija dónde cae cada bucle, porque eso pesa más que todo lo de esta sección y tapa lo que se
quiere medir. Después, la llave, y medir en otros procesadores, que es para lo que se hizo.

## 1.10.0: los trabajos chicos viajan de a puñados (2026-12-28)

Repartir un millón de trabajos que sólo suman 1 tardaba más con cuatro remeros que con dos. La cuenta no era el problema: cada
trabajo pasaba solo por la puerta de la fila, y un remero se acostaba antes de que llegara el siguiente. Con los puñados solos,
todavía sin el saludo, se contaron entre 317.000 y 467.000 despertares por cada millón con cuatro remeros.

**La idea es de Nicolás Astorga:** dejar pasar a los chicos de a varios hasta que juntos llenen un tamaño, para que el límite sea
el procesador y no el método. Y cuando se propuso que el remero esperara un rato despierto, con un tope, su respuesta fue "un
saludo, nada de topes". Quedó así:

- **El puñado se mide solo.** Un remero toma uno, mide cuánto duró y el próximo viaje lleva los que entran en 100.000 ciclos (26
  microsegundos en esta máquina). Si el viaje se hace largo, lo que no empezó vuelve a la fila.
- **El que reparte debe un saludo.** Mientras reparte en cada vuelta de un bucle, despierta a alguien sólo cuando hay un viaje
  entero. Antes de hacer otra cosa (terminar el bucle, llamar a una función, empezar otro bucle, volver o dormirse) paga lo que
  debe. Eso lo escribe el compilador. Ningún remero mira el reloj para saber si dormirse ni espera despierto.
- **Mirar a los desocupados, sugerencia de Yui.** Los que vienen en camino tienen su parte de la fila, y el que se queda sin
  trabajo pone en la fila lo que otro tiene en la mano sin empezar. Importa cuando atrás de muchos chicos hay grandes.
- **El que se duerme en medio de un viaje** devuelve lo que no empezó y entrega lo que terminó: alguien podría estar esperándolo.

Milisegundos, mediana de 5, y entre paréntesis el procesador usado por todos los hilos (Pentium G5420, 2 núcleos y 4 hilos):

| | remeros | 1.9.0 | ahora | Go |
|---|---|---|---|---|
| un millón de trabajos que suman 1 | 1 | 623 (1047) | 251 (234) | 1045 (1047) |
| | 2 | 368 (641) | 219 (250) | 425 (750) |
| | 4 | 610 (1828) | 238 (281) | 485 (1312) |
| trabajos de 100 vueltas | 4 | 206 (594) | 88 (234) | |
| 40 tandas de 2000 chicos y 8 grandes | 2 | 249 (469) | 257 (453) | |
| | 4 | 178 (562) | 140 (469) | |
| ping-pong de saludos (mediana de 11) | 4 | 98 | 103 | 153 |

El tamaño del viaje salió de un barrido de 12.500 a 800.000 ciclos: más corto, los chicos pasan demasiado por la puerta (285 ms
contra 250); más largo, la mezcla con dos remeros empeora (262 contra 247). En el medio es casi plano.

Lo que no resuelve: con cuatro remeros los chicos no van más rápido que con dos, porque quien reparte es uno solo y ahora el
límite es él. Y si en un mismo bucle se alternan dos funciones, el viaje se corta en cada cambio.

## 1.10.0: los trabajos grandes se parten solos (2026-12-28)

La otra mitad de la misma idea de Nicolás: "mientras más grande, partilo en ese tamaño". El remero hace el bucle de a tramos que
duran un viaje. Después de cada tramo mira si hay un procesador desocupado y nada en la fila; si es así, da la mitad de lo que
falta, y esa mitad se parte igual. Nadie dice en cuántas partes, nunca se corta por debajo de dos tramos y, con todos ocupados,
no se corta.

- **Cuáles:** los bucles que sólo suman, en funciones dadas a un remero. Las condiciones están en `lenguaje.md`.
- **Cómo:** el compilador vuelve a escribir la función en ADN, con otra antes que hace el bucle entre dos números. Todo lo que ya
  sabía hacer con los bucles vale también ahí. Está en `compilador/cortes.inc`.
- **Las listas no se copian** para las partes: el que las dio espera, y mientras tanto nadie las escribe.
- **Los chicos no pagan:** hasta que un trabajo no dura un viaje entero, el bucle va como siempre. Si las vueltas son cortas, mirar
  el reloj costaría más que ellas, así que se cuentan 16.384.

Milisegundos, mediana de 3, y entre paréntesis el procesador usado por todos los hilos:

| Primos hasta 8 millones | 2 remeros | 4 remeros |
|---|---|---|
| un solo trabajo, sin partir | 3027 (2938) | 3044 (2984) |
| **un solo trabajo, se parte solo** | 2079 (4047) | 1785 (6344) |
| 16 trabajos escritos a mano | 2071 (3969) | 1820 (6641) |
| Go, 16 trabajos escritos a mano | 2866 (5547) | 2057 (7719) |

El procesador usado sube porque los cuatro hilos comparten dos núcleos. Lo que cuesta donde no conviene: entre nada y un 5 % en
trabajos cortos; el peor caso medido fue de 85 a 94 ms, con 100.000 trabajos de tres vueltas.

**Pruebas:** `136*`, y `azar_cortes.js`, que compara cada programa con el mismo sin remeros. También se corrió con un compilador
apurado, que corta cada 300 ciclos en vez de 100.000. El azar encontró un error antes de guardar: quedaban marcas de los bucles de
la función vieja al compilar la nueva. De cinco roturas a propósito se notan cuatro; la quinta, permitir que el número avance
adentro de un `S`, sólo cambia programas que ya no terminaban.

**Lo que falta:** totales con `DEC`, buscar el mayor o el menor, armar listas, fines que son una cuenta y no una variable, y los
bucles adentro de otra función llamada con `MI`.

## 1.9.0: la división a medida, idea de Nicolás (2026-12-28)

- **De dónde salió:** Go ganaba en los primos en paralelo, 2.109 ms contra 2.877. No era por los remeros: con uno solo también
  ganaba. ADN dividía siempre con la división de 64 bits, aunque los números fueran chicos.
- **La idea de Nicolás:** que se ajuste sola, empezando por 2 bits, después 4, 8, 16, 32 y, si hace falta, 64.
- **Se midió cada escalón** antes de elegir (Pentium G5420, ciclos de un resto que espera al anterior, unos 5 son del bucle):

  | Bits | Sin escalones chicos | Con el suyo |
  |---|---:|---:|
  | 2 y 4 | 31 | 10, con una tabla: el procesador no tiene esa división |
  | 8 y 16 | 31 a 32 | 26 |
  | 32 | 31 | 31 |
  | hasta 53 | 45 | 34, con la división de decimales del procesador |
  | 64 | 45 | 45 |

  Los de 8 y 16 bits quedaron afuera: ganan 5 ciclos cuando cada resto espera al anterior, pero preguntar por ellos lleva de 10 a
  12 o 14 los sueltos, y a 18 si los tamaños vienen mezclados.
- **Por qué la de 53 es exacta:** un cociente que no es entero está, por lo menos, a 1 / divisor del entero siguiente, y con hasta 53
  bits eso es más que lo que redondea el procesador. Cortarlo da siempre el correcto.
- **Resultado**, contra Go y tiempo total:

  | | Antes | Ahora | Go |
  |---|---:|---:|---:|
  | primos hasta 8.000.000 con 1 remero | 7.936 ms | 3.665 ms | 5.279 ms |
  | con 2 | 4.539 ms | 2.294 ms | 2.997 ms |
  | con 4 | 2.877 ms | 1.984 ms | 2.106 ms |
  | 50.000.000 de restos entre 7 de números chicos | 651 a 683 ms | 192 ms | 668 ms |
  | 30.000.000 de restos de números de 33 bits | 359 ms | 219 ms | 333 ms |

  Go puede dividir en 32 bits si quien programa elige ese tipo a mano; así baja de 32 a 11 ciclos por vuelta en los primos.
- **Pruebas:** `134_division_a_medida` cruza los bordes de cada escalón con todos los signos, y `azar_divisiones.js` compara contra
  Node. De 4 roturas a propósito, las pruebas notan las 4.

## 1.9.0: remeros, saludos y el Venn, con la ciencia de Janax (2026-12-28)

- **De Janax:** los camarotes con memoria propia, un remero por procesador, el buzón donde un saludo anterior no se pierde, dormir
  sin gastar, y el Venn con sus regiones, su mirada, su orden y su cantidad. El criterio de Janax acá es el valor del elemento.
- **Palabras nuevas:** `FR` y `FS`; lo demás usa `FB`, `LF`, `FH` y `FL` como las listas. El Venn no agrega ninguna: `C`, `NQ`, `P`,
  `H<` y `H>` valen también para listas. Son propuestas y Nicolás las puede cambiar.
- **Cuándo ya nadie puede saludar:** quien despierta a otro lo cuenta como despierto desde ese momento. Si no hay nadie despierto, ni
  en la fila, ni esperando algo de afuera, no lo va a haber. La primera versión avisaba a la caja con menos dueños y cortaba una
  cadena por el final. Ahora se avisa a quien nadie más podría saludar, sin contar a quienes esperan que él termine; si se esperan en
  círculo, al que se durmió primero.
- **Medido contra Go 1.27.4** (Pentium G5420, 2 núcleos y 4 hilos, tiempo total con el arranque):

  | | ADN | Go |
  |---|---:|---:|
  | 200.000 idas y vueltas entre dos camarotes | 143 ms | 240 ms |
  | 2.000.000 de saludos a uno solo | 185 ms | 203 ms |
  | un millón de trabajos que sólo suman 1 | 664 ms | 570 ms |
  | primos hasta 8.000.000, en 16 trabajos, antes de la división a medida | 2.937 ms | 2.125 ms |
  | común y unión de dos listas de un millón, 5 veces | 1.232 ms | 1.956 ms |
  | ordenar un millón de enteros, 5 veces (mediana de 3) | 472 ms | 538 ms |

  Las cuatro primeras son una corrida y el Venn dos: sirven para el orden de magnitud. La caja de Go tenía 1.024 lugares; la de ADN
  crece sola. Los mapas de Go se crearon con su tamaño.
- Los mismos primos con un remero tardan 7.934 ms, con dos 4.600 y con cuatro 2.937: 2,7 veces más rápido en 2 núcleos.
- Ordenar enteros elige sin saltos: adivinar mal la mitad de las veces costaba casi el doble (825 ms).
- Dormidos los dos camarotes, 0 ms de procesador en 5 segundos. La memoria no crece en 200.000 vueltas de cada cosa.
- **Contra la 1.8.0**, de 26 programas de la carrera, los que parecían más lentos se midieron 21 veces: `matriz_suma` gasta 3,1 % más,
  sin causa encontrada; los demás, entre -0,5 y +1,3 %.
- **Pruebas:** `azar_camarotes.js` compara cada programa contra el mismo sin remeros, con 1, 2, 4 y 9; `azar_venn.js`, contra un
  modelo. Los dos pasan también con la memoria devuelta llena de basura. `ventana.ps1` falló una vez con la máquina ocupada: no había
  llegado a sacar las fotos que pide para contar destellos. Con seis programas cargando el procesador, ocho mediciones dieron 2
  destellos por segundo; ahora, si faltan fotos, lo dice y mide otra vez.

## 1.9.0: archivos y centinela, con la ciencia de Janax (2026-12-28)

- **Pedido de Nicolás:** aplicar en ADN la tecnología de Janax que faltaba. Lo primero, los archivos (`archivos.inc`).
- **De Janax:** la etiqueta, compartir siempre el archivo, escribir sólo la diferencia, leer desde cualquier lugar y el centinela que
  duerme sin bucle. También su cuarentena por quietud: 67,803 ms, el percentil 99 de las pausas de quien está escribiendo.
- **Sin palabras nuevas:** la etiqueta va donde iría el nombre de una lista. Entre paréntesis si sale de una variable, la misma regla
  de los mapas; así `LF nombre` queda libre para el día en que se lean pedazos de un texto.
- **Una sola regla para escribir:** al archivo va lo que mostraría `V`. Al leer se quita ese último fin de renglón.
- **Un aviso anterior no se pierde**, como el saludo de Janax: se recuerda cómo estaba el archivo la última vez que se lo miró. Sólo se
  anota si el programa tiene algún `FL` de archivos.
- **`G` y los archivos:** una condición que sólo mira un archivo exige que adentro algo lo cambie o lo espere. Así no compila el bucle
  que da vueltas preguntando.
- **Medido** (Pentium G5420): 5.000.000 de renglones a una lista, 0,58 s; 5.000.000 de números, 0,22 s; agregar un renglón abriendo y
  cerrando, 66 µs. Dormido 3 segundos, 0 ciclos. Desde que alguien termina de escribir hasta que el programa lo muestra, de 78 a 91 ms.
- **Pruebas:** `azar_archivos.js` compara byte a byte contra un modelo y `centinela.js` escribe desde afuera.

## 1.9.0: los textos devuelven su memoria (2026-12-28)

- **De dónde salió:** una lista de puntos flacos que armó Yui a partir de un audio sobre ADN, con este en primer lugar. Nicolás puso
  la vara: que un programa aguante dos días sin engordar.
- **Medido antes:** cada texto distinto quedaba para siempre en un mapa escondido. Con textos nuevos en cada vuelta, 200.000 vueltas
  ocupaban 148 MB.
- **La regla ya existía para los números grandes** y ahora vale para los textos (`textos.inc`): lo que nace en una cuenta se va con
  la vuelta o con la función, y lo que se guarda tiene dueño. Un texto guardado dos veces no se copia, cuenta sus dueños; el último
  que lo suelta lo devuelve. No hay recolector ni pausas. El mapa escondido desapareció.
- **Dos días de trabajo:** 172.800.000 mensajes, uno por milésima, guardados en una variable, en una lista y en un mapa.
  Corridos de un tirón, en 71 segundos: 688 KB de principio a fin. Prueba las vueltas de dos días, no dos días de reloj.
- **Ciclos, en millones** (Pentium G5420, mediana de 5 a 7 corridas):

  | | 1.8.0 | Ahora |
  |---|---:|---:|
  | un millón de textos nuevos en una variable | 2.023 | 541 |
  | un millón de textos nuevos en una lista | 2.048 | 814 |
  | el mismo, con diez textos que se repiten | 549 | 488 |
  | `union_saludos` | 656 | 647 |
  | `union_pedazos` | 853 | 782 |
  | diez millones de copias de textos escritos en el programa | 251 | 327 |

  Pierde el último: guardar un texto cuesta unos 8 ciclos más, lo que lleva mirar si hay que soltar al anterior.
- **Pruebas:** `azar_textos.js` compara contra un modelo. Para que un texto devuelto antes de tiempo salte enseguida, se arma el
  compilador con `text_drop` llenando de `#` lo que devuelve, sin devolverlo, y se le pasa como tercer argumento. `memoria.ps1` suma
  cinco casos de textos y cuatro con un tope de 64 MB: el programa frena, avisa que no alcanza la memoria y dice la línea.
- De 13 roturas a propósito, las pruebas notan 12. La otra copia un texto de más y no cambia resultados.

## 1.8.0: la ventana (2026-12-27)

- **Pedido de Nicolás: una interfaz gráfica, a partir de Janax SO** y de cómo dibuja Hiperespacio. `FV p A` muestra una matriz de
  enteros y `FL s A` duerme hasta que pase algo, o hasta el tiempo que se le pida (`ventana.inc`).
- **`FV` y `FL` ya eran números romanos.** Se distinguen por el nombre: si existe, es la ventana; si es nuevo, es una declaración.
  Antes repetir un nombre daba error, así que ningún programa cambia.
- **La ventana vive en su propio hilo**, y contesta mientras el programa calcula. Lo que necesita de Windows se busca al abrir la
  primera: el que no la usa no paga nada.
- **Protección de brillo, pedido de Nicolás, en la ventana misma** y no en cada programa. La estela es la de los telares de
  Hiperespacio. Medido desde afuera, con otra cuenta, en un programa que prende y apaga todo el dibujo:

  | | Destellos en el peor segundo |
  |---|---:|
  | sin nada | 7 |
  | sólo la estela | 7 |
  | sólo el tope por casilla | 2 |
  | los dos | 2 |

  La estela sola suaviza lo que se mueve, pero no frena a quien prende y apaga: para eso está el tope.
- **Lo que cuesta:** mostrar 696 × 1000 casillas, 1,6 millones de ciclos, menos de medio milésimo de segundo. En un Pentium G5420,
  el cubo de los ejemplos gasta el 13 % de un núcleo mientras gira y nada cuando se frena. Con las 696.000 casillas cambiando
  siempre, el 26 %. Son ciclos contados: el reloj de procesos de Windows, que va de a 15 milésimos, daba entre 7 y 30 % para lo mismo.
- **Windows avisa que el mouse se movió aunque siga quieto.** Esos avisos despertaban al programa por nada; ya no pasan.
- **Criterio, no medición:** 256 sucesos guardados, y medio segundo entre dos cambios de tamaño del dibujo.
- **Pruebas:** `117_*` sin ventana, y `ventana.ps1` con una de verdad: colores, mouse, teclas, reloj, cierre, destellos y memoria.

## 1.7.0: todas las raíces, y matrices en capas (2026-12-27)

- **Pedido de Nicolás: todas las raíces, como las fracciones.** Una raíz es una base con una fracción de exponente, y multiplicar es
  sumar exponentes: `2^(1/3)` por `√2` es `2^(5/6)`. `RZ (x, n)` es la de índice n, y n también puede ser una fracción.
- **La forma:** debajo de una raíz cuadrada hay un entero, y debajo de las otras un par, el entero y su índice. No queda adentro
  ninguna potencia de ese índice, y el índice es el más chico posible: `RZ (4, 4)` es `√2`.
- **Dividir** por una suma con raíces de cualquier índice: se arman múltiplos del número y cada uno elimina una raíz de los que
  siguen, hasta que uno queda sin ninguna. Entre raíces cuadradas sigue como antes.
- **Matrices en capas, idea de Nicolás** (`capas.inc`): las fracciones en una matriz, y lo que acompaña a cada raíz en otra, con
  huecos donde no hay un término igual. Primero se resuelven las raíces, que dicen qué capa va con cuál y dónde cae, y después cada
  una es una cuenta de fracciones, o sea de enteros.
- **Con una sola raíz no hay capas**, también idea suya: la matriz entera queda enlazada a ella, como a su denominador.
- **Los huecos no ocupan:** cada capa nace rala y se llena sola si lo necesita. Con más de 32 raíces distintas, se sigue lugar por
  lugar. Ese 32 y lo que cuenta cada lectura (`LAYER_READ`) son criterio, probado en los casos de abajo.
- **Lo que ahorra**, en millones de ciclos, con el llenado incluido, contra la 1.6.0:

| Matriz de 200 × 200 | 1.6.0 | 1.7.0 |
|---|---|---|
| llenarla con `√2` | 47 | 22 |
| y sumarla 20 veces | 666 | 27 |
| y multiplicarla por ella misma | 3.856 | 29 |
| con fracciones y `√2`: 20 sumas | 793 | 74 |
| con fracciones y `√2`: el producto | 11.209 | 81 |
| escribir una casilla entre 20 sumas | 623 | 26 |

- **Contra Go**, en millones de ciclos, una sola corrida en una sola PC. El Go a mano sabe de antes qué raíz hay, cuál es el denominador y que todo entra en
  64 bits:

| Programa | ADN | Go (`big.Rat`) | Go a mano |
|---|---|---|---|
| `raices_matriz_producto`, 200 × 200 | 89 | 64.737 | 86 |
| `raices_matriz_suma`, 20 de 200 × 200 | 86 | 1.988 | 28 |

- **Donde no ahorra:** con una raíz distinta en cada casilla, entre 5 % y 10 % más que antes; con 30 raíces repartidas, la suma
  empata y el producto gana. La suma de matrices escrita a mano en Go gasta un tercio.
- **Pruebas:** `azar_exponentes.js`, contra un modelo que conoce los primos, y `azar_capas.js`, el mismo programa con matrices y
  casilla por casilla. La memoria no crece.
- **Fallas propias, encontradas al azar:** el índice 1 de una fracción se colgaba; una casilla cuyo denominador no entraba soltaba
  también la raíz de toda la matriz; una matriz escrita con todos sus valores dejaba las otras capas como listas;
  y un mapa ocupaba con sus palabras el lugar donde ahora se anota la raíz, así que devolverlo frenaba el programa. Ahora lo propio
  del mapa empieza donde termina la cabecera que comparte con listas y matrices.

## 1.6.0: matrices enteras con decimales (2026-12-27)

- **La idea es de Nicolás:** un valor es una variable doble, con numerador y denominador, y si el denominador es 1 es un entero.
  Las casillas guardan numeradores y la matriz entera se enlaza a un solo denominador (`calibre.inc`). Así sus cuentas son las
  de enteros, y si el denominador baja a 1, vuelve a ser de enteros.
- **A pedido:** una matriz encuentra su medida cuando entra en una cuenta entera. La suelta si se escribe algo que no entra, una
  raíz o un denominador que no lo divide, y las cuentas siguen lugar por lugar, con el mismo resultado. El denominador común
  tiene que ser menor que 2^61.
- **Un entero ya es un decimal**, también adentro de una matriz: con eso se mezclan matrices de `INT` y de `DEC`. Una de `INT`
  nunca se enlaza en su lugar, porque quien la prestó la lee como enteros.
- **Lo que ahorra:** veinte sumas de 200 × 200, sin contar el armado, pasaron de 671 a 38 millones de ciclos, con lo que cuesta
  encontrar la medida incluido. Con centésimos escritos como enteros son 3,6.
- **Lo que cuesta:** si en cada vuelta se escribe una casilla con un denominador que no entra, un 20 % más que antes (909 contra
  758). Con una raíz, lo mismo que antes.
- **Escribir encima:** si el número nuevo ocupa lo mismo que el que había en ese lugar, va sobre él, sin pedir ni devolver memoria.
- **Contra Go**, en millones de ciclos, mediana de 3, una sola PC:

| Programa | ADN | Go (`big.Rat`) | Go a mano, en centésimos |
|---|---|---|---|
| `decimales_matriz_producto`, 100 × 100 | 22 | 2.664 | 24 |
| `decimales_matriz_suma`, 20 de 200 × 200 | 60 | 1.538 | 25 |
| `decimales_matriz_inversos`, 40 × 40 | 75 | 246 | - |
| `decimales_inversos`, 1/1 + … + 1/5000 | 30 | 1.139 | - |

- **Híbrido al llenar, idea de Nicolás:** un entero se guarda entero; lo que no es entero, como un entero sobre la medida de la
  matriz, igual que quien trabaja en centésimos a mano; y como fracción sólo lo que no entra en ninguna. Nunca se redondea. La
  medida aparece con la primera casilla que la pide y crece con las que siguen.
- **Cuánto puede crecer:** cambiar la medida recorre toda la matriz, así que cada escritura paga por 16 casillas (`WRITE_PAYS`).
  Medido con 1, 4, 8, 16, 64 y sin tope, en cuatro formas de llenar: con 8, una mezcla de doce denominadores gasta 80 en vez de 22;
  con 64, el peor caso pasa de 88 a 169.
- **Dos totales enganchados al `G`, idea de Nicolás** (`totales.inc`): si un bucle sólo suma a un decimal, los enteros van a un
  total y las fracciones a otro, sobre un denominador común, y se juntan al salir. La fracción se simplifica una vez y no en cada
  vuelta: la suma de inversos pasó de 91 a 30. Si el total se lee adentro del bucle, se suma como está escrito.
- **El atajo del total no reconocía los decimales escritos** (`0.07`). Ahora sí: 400.000 sumas en bucles de 200 vueltas pasaron de
  131 a 10.
- **Lo que cuestan los dos totales:** en bucles de una sola vuelta, un 13 % más; si las medidas nunca se pueden juntar, un 8 % más.
  Un grupo de fracciones sale sólo si juntó dos o más, porque simplificarlo cuesta y tiene que haber ahorrado una suma.
- **Dividir números cortos:** las fracciones usaban siempre la división larga del procesador. Con la corta cuando alcanza, sumas y
  productos sueltos gastan entre 8 % y 10 % menos.
- **Donde gana Go:** la suma de matrices escrita a mano en centésimos (25 contra 60), y las fracciones gigantes (`decimales_raiz`,
  129 contra 254), como en la 1.5.0.
- **Pruebas:** 140 programas bien, las 17 pruebas al azar bien, y la memoria no crece. Las roturas a propósito
  encontraron cuatro bordes sin prueba, que ahora la tienen, y dos controles que sobraban, que se sacaron.
- **Una falla propia, encontrada al azar:** si la medida no entraba, la división ya se había cambiado por una multiplicación por
  el inverso y no volvía atrás.
- **Sin medir:** las matrices con raíces contra Go.
- **Para probar:** el atajo del total espera 48 vueltas, medidas con números sueltos; con matrices convendría mucho antes.

## 1.5.0: raíces exactas (2026-12-27)

- **La idea es de Nicolás:** guardar la raíz, trabajar desde ella y dar el resultado sólo cuando alguien pide la expresión. Salió
  de buscarle menos esfuerzo a la raíz de 2 por fracciones, el programa donde Go ganaba.
- **La forma:** una suma de pedazos, cada uno un decimal por la raíz de un entero. Usa el encabezado de las fracciones con una
  marca más, así que variables, listas, mapas y memoria la guardan sin cambios. En matemática, son los campos multicuadráticos.
- **Dividir** saca las raíces de abajo de a una, multiplicando por el mismo número con esa raíz de signo contrario.
- **Un número por sí mismo se espeja:** los pedazos de un lado de la diagonal se cuentan dos veces.
- **Mostrar era lo caro.** Escribir dos números de 25.000 cifras gastaba unos 156 millones de ciclos, dividiendo por 10^19 una y
  otra vez. Ahora una potencia de 10 corta el número en dos mitades y cada mitad en otras dos. Vale para todos los enteros
  largos, desde 10 dígitos de 64 bits: ahí se midió que empieza a convenir.
- **Contra Go** (mediana de 3, millones de ciclos, `node carrera/correr.js 3 go raices`). El programa de Go está escrito a mano
  para ese caso: ya sabe qué raíz va a haber, o cuántos bits alcanzan. ADN no lo sabe.

| Programa | ADN | Go | Frente a Go | Memoria, ADN y Go |
|---|---|---|---|---|
| potencia: (1 + √2) por sí mismo 16 veces, 50.175 letras | 27 | 32 | 18 % menos | 0,8 y 12 MB |
| cifras: 10.000 de la raíz de 2 | 25 | 36 | 29 % menos | sin medir y 12 MB |
| mayores: 300.000 comparaciones de tres raíces | 2.153 | 2.444 | 12 % menos | 0,7 y 17 MB |

- La raíz de 2 por fracciones, paso a paso, bajó de 381 a 251 al mostrar mejor, y Go gasta 128. La potencia de arriba llega a los
  mismos dos números con 27.
- La carrera entera, 21 programas: 8.453 contra 23.114, un 63 % menos. Go gana en dos: esas fracciones y `union_saludos`.
- `azar_raices.js` compara con un modelo que conoce todos los primos: 1.092 programas y 57.245 renglones. `azar_mostrar.js`
  revisa 3.000 números largos. De 31 roturas a propósito las pruebas notan 28; las otras tres sólo cambian cuánto tarda.

## 1.5.0: decimales exactos (2026-12-27)

- **La forma es de Nicolás:** numerador y denominador, para no perder cifras. **Yui** sugirió el denominador siempre positivo y
  reducir por el máximo común divisor. Así cada número tiene una sola forma, y comparar iguales es comparar bits.
- **Un entero ya es un decimal.** Una fracción usa el mismo encabezado que un entero grande, con una marca más. Por eso las
  variables, las listas, las funciones y la memoria ya sabían guardarla, y el código en el lugar para los números chicos es el
  mismo. Los `INT` no se volvieron más lentos: la carrera da 3.558 millones de ciclos (una corrida) y antes 3.652.
- **El factor común sale antes de multiplicar,** no después, como en las relaciones: los números no crecen más de lo necesario.
- **Contra Go.** Mismo trabajo y mismo resultado, mediana de 3, en millones de ciclos (`node carrera/correr.js 3 go decimales`).
  Go usa `big.Rat`; "a mano" es Go con enteros y la cantidad de decimales sabida de antemano por el programador.

| Programa | ADN | Go | Go a mano | Frente a Go | Memoria, ADN y Go |
|---|---|---|---|---|---|
| suma: tres millones de décimos | 2.148 | 9.647 | 30 | 78 % menos | 0,7 y 22 MB |
| interés compuesto, 39 tasas y 360 meses | 73 | 793 | 24 | 91 % menos | 0,7 y 17 MB |
| inversos: 1/1 + … + 1/5000 | 92 | 1.140 | | 92 % menos | 0,7 y 17 MB |
| raíz de 2 por fracciones, 50.173 letras | 381 | 136 | | gasta 2,8 veces más | 0,9 y 13 MB |

- **Dónde pierde.** La raíz duplica sus cifras en cada paso. Con 6.000 letras ADN gasta 15 contra 25, con 12.500 casi empatan (28 y
  31), y con 100.000 gasta 941 contra 388. Son los números después de mostrar mejor; la tabla es de antes.
- Contra Go a mano, la suma gasta 72 veces más y el interés 3. Es lo que cuesta no tener que saber cuántos decimales habrá.
- **Los atajos de bucles cuentan vueltas enteras.** Con un contador que va de 0.5 a 2.75 darían vueltas de menos o de más. Ahora
  preguntan el tipo al compilar: si hay un decimal, queda el bucle como se escribió. Con enteros no cuesta nada.
- `x JO 2` no es la misma operación si `x` es `INT` o `DEC`, aunque valga lo mismo: el espejo las distingue.
- `azar_decimales.js` compara con un modelo aparte: 435 programas, bucles incluidos. De 27 roturas a propósito, las pruebas
  notan 25, siete de ellas recién después de endurecerlas. Las otras dos sólo juntan memoria dentro de una misma cuenta.

## 1.4.0: cuánto cómputo se ahorra frente a Go (2026-12-27)

Ciclos que gasta el procesador en todos los hilos de cada programa (`carrera/ciclos.ps1`, mediana de 3), en millones. Los dos
hacen lo mismo y dan el mismo resultado. "A mano" es Go con la relación escrita por el programador.

| Programa | ADN | Go | Go a mano | Ahorro frente a Go |
|---|---|---|---|---|
| cuatro_productos | 9 | 254 | 20 | 96 % |
| cuatro_productos_sumados | 164 | 310 | 183 | 47 % |
| doble | 223 | 646 | 231 | 65 % |
| doble_con_resto | 145 | 444 | 193 | 67 % |
| factorial | 212 | 494 | | 57 % |
| matriz_producto | 81 | 1.099 | 202 | 93 % |
| matriz_suma | 225 | 571 | 457 | 61 % |
| producto | 9 | 129 | 21 | 93 % |
| producto_gigante | 9 | 364 | 21 | 97 % |
| suma | 9 | 345 | 20 | 97 % |
| suma_bajando | 9 | 348 | 21 | 97 % |
| suma_multiplos | 1.023 | 1.271 | 1.142 | 20 % |
| union_pedazos | 874 | 2.973 | | 71 % |
| union_saludos | 659 | 183 | | gasta 3,6 veces más |
| **total** | **3.652** | **9.431** | | **61 %** |

- Contra Go a mano, en los once que lo tienen: 1.906 contra 2.511, un 24 % menos. El resto del ahorro es que ADN encuentra solo la
  relación.
- El total depende de qué programas se elijan: éstos los elegimos nosotros.
- **Memoria** de `union_pedazos` (dos millones de números y dos millones de textos): 20 MB contra 196 a 244 de Go. Un número con su
  largo y el inverso del largo ocupa 32 bits de promedio. En Go, la lista de valores de cualquier tipo pide 128 bits por lugar,
  aparte del número.
- Una unión donde se pide un texto es el texto que muestra. Al principio, armar un saludo y compararlo tardaba 418 ns: casi 300 eran
  pedirle memoria a Windows y devolverla. Ahora una unión chica que se suelta queda a mano para la próxima, las cifras se escriben
  multiplicando por el inverso de 10 en vez de dividir, y los textos se comparan de a 8 letras: 167 ns.

## 1.4.0: unir bits (2026-12-27)

- **La idea es de Nicolás:** en vez de unir textos, unir bits, y así se une cualquier cosa. Y guardar de los números su inverso,
  para poder volver a la forma original.
- Se probaron 204.204 uniones de uno a cuatro números del 0 al 20, buscando las que dan los mismos bits:

| Cómo se guarda | Se confunden |
|---|---|
| sólo los bits | 123.822 |
| el número y después su inverso | 9.988 |
| el número y después dado vuelta | 22.143 |
| el número y después el inverso dado vuelta | 20.311 |
| cada bit con su inverso al lado, y un par igual al final | 0 |

- El inverso va sólo en el largo del pedazo, y después sus bits como son: 1.000 letras ocupan 8.028 bits en vez de 16.002.
- El primer 1 de un número no se guarda, porque siempre es 1; en su lugar va el signo.
- Una unión viaja como las listas, que ya sabían copiarse y devolver su memoria.
- Un texto de 283 millones de letras entra y vuelve entero.
- De 16 roturas a propósito, las pruebas notan 11 y otra se nota con ese texto enorme. Las cuatro restantes: una con un caso de
  memoria nuevo, dos inofensivas (una copia de más y un lugar que
  de todos modos devuelve el bucle) y una que no se nota aunque importa: sin el lugar de reserva se escribe fuera de lo pedido.

## 1.3.0: datos sueltos en los objetos (2026-12-27)

- **Un dato es una relación que termina en un valor.** No hizo falta un mecanismo aparte: se busca por el dato, se encadena y se
  corta con las mismas reglas. Cada palabra dice qué es en sus dos bits más bajos, así que no ocupa más.
- El tipo va al final de la pregunta (`LF casa (ana edad INT)`), como en `L n INT`, porque el compilador necesita saberlo antes de
  que el programa corra.
- **Una rotura que no cambia ningún resultado puede cambiar la velocidad.** Al hacer el mapa perezoso se quitó el desenganche de
  las relaciones cortadas, porque las pruebas no notaban su falta. Al cambiar un mismo dato muchas veces se amontonaban todas en
  un lugar: 10.391 ns por cambio con 20.000 relaciones. Repuesto, 231 ns.
- Quien recorre las relaciones de un objeto saca del camino las cortadas, así cada una se pasa una sola vez.
- De 16 roturas a propósito, las pruebas notan 14 (dos, recién con un caso de memoria nuevo). Las otras dos no cambian resultados.

## 1.2.0: objetos en un mapa conceptual (2026-12-27)

- **La idea es de Nicolás:** nada de fichas planas; objetos unidos por relaciones, y cada tipo de relación es una dimensión.
  Toda relación se lee de los dos lados.
- **Las banderas son suyas.** La primera propuesta obligaba a cada palabra a ser objeto o relación para siempre. Con una bandera
  para cada cosa puede ser ambas. Se guardan como cuentas, así se apagan solas.
- La primera versión colgaba cada relación de ocho cadenas, una por cada forma de preguntar. Ocupaba 645 bytes por relación para
  saber cosas que nadie había preguntado.
- **La corrección es de Nicolás:** que no sepa con qué se relaciona hasta que lo necesite, y que revise a profundidad 1 sólo la
  dirección necesaria. Ahora las relaciones van en una fila, y cada objeto sabe dónde empiezan las que salen de él y las que
  llegan. La pregunta sigue sólo ésas.
- Un objeto con muchas relaciones de clases distintas haría lenta cada pregunta. Se ordena sólo ese objeto, de ese lado, y recién
  cuando lo que ya se gastó de más paga ordenarlo. Medido en un Pentium G5420: un paso, 2,95 ns; encontrar un grupo ordenado,
  5 ns (2 pasos); ordenar, hasta 640 ns por relación cuando todas son de clases distintas (217 pasos). Con pocas clases cuesta
  entre 14 y 38 ns, así que ahí podría ordenarse antes; se eligió el peor caso para que nunca cueste más que lo ya gastado.
- Antes y ahora, con 20.000 relaciones:

| Mapa | Armarlo | Una pregunta | Bytes por relación |
|---|---|---|---|
| repartido | 26,2 → 6,7 ms | 470 → 476 ns | 645 → 171 |
| muchos viven en un lugar, ¿dónde vive uno? | 25,8 → 9,5 ms | 372 → 345 ns | 720 → 343 |
| un objeto con 51 clases | 26,2 → 8,8 ms | 353 → 443 ns | 722 → 340 |
| qué une a uno con un lugar | 25,6 → 8,9 ms | 236 → 234 ns | 720 → 248 |
| cadena de tres pasos | 33,4 → 8,7 ms | 742 → 727 ns | 889 → 234 |

- El objeto con 51 clases es el único que perdió: en ese promedio van incluidas las primeras preguntas, antes de ordenarse.
- Una relación cortada queda en la fila hasta que hay más cortadas que vivas; entonces la fila se junta y se olvida lo ordenado.
- `azar_mapa.js` compara contra un modelo aparte. Para probar siempre el camino ordenado, se arma el compilador con
  `SORT_STEPS` y `LOOKUP_STEPS` en 0 y se le pasa como tercer argumento.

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
