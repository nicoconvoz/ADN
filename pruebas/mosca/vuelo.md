# La mosca en el aire

«¿La podemos dejar volar en una simulación abstracta y ver qué pasa si la tocamos?» (Nicolás).

Es el mismo cerebro de [LEEME.md](LEEME.md), ahora con un cuerpo muy simple: dos alas que empujan y, si una empuja más, dobla para el otro lado.

## De dónde salen las alas

`lados.js` busca las neuronas **de salida**: las que escuchan por cien sinapsis o más, casi no le hablan a nadie, y escuchan sobre todo en una zona y de un lado. En la zona de las
alas hay 23 a la izquierda y 24 a la derecha. En la de las patas, 195 y 202. Cada ala empuja el promedio de lo que gritan las suyas.

## Tocarla a oscuras

La mosca está quieta. Se tocan durante 25 pasos las puertas de un solo lado y se mira durante 75. Promedio de ocho sorteos de frenos (30 de cada 100, fuerza 2), en milésimas de lo
máximo que puede gritar una neurona:

| Se toca | Ala izquierda | Ala derecha | Patas izquierdas | Patas derechas |
|---|---|---|---|---|
| Patas izquierdas | 7,1 | 6,6 | **66,0** | 12,7 |
| Patas derechas | 6,1 | **12,1** | 13,7 | **58,1** |

Con la nariz, las alas no pasan de 0,3.

| | Cables de la mosca | Mezclados |
|---|---|---|
| Cuánto más responden las patas del lado tocado | 4,9 veces | 1,0 |
| Sorteos en que tocar un lado la lleva más hacia el otro que tocar el contrario | **8 de 8** | 3 de 8 |
| Diferencia de giro entre tocar un lado y el otro | 9,8 ± 1,7 grados | −2,3 ± 2,5 |
| Toques en que dobló para el lado opuesto al toque | 13 de 16 | 5 de 16 |

Con otros cuatro pares de frenos y fuerza (15 y 1,5; 30 y 1,5; 30 y 2,5; 45 y 2), dos sorteos de cada uno, la comparación entre lados da otra vez 8 de 8, y dobla para el lado
opuesto en 14 de 16 toques.

- **Tocada de un lado, tiende a irse para el otro.** El ala del lado tocado empuja más. Nadie lo programó: sale de qué zonas y lados unen los cables. Mezclarlos [dentro de cada zona](LEEME.md#el-cable-exacto-o-el-mapa-de-zonas) no lo borra.
- **No es parejo.** Tocada a la derecha se va siempre a la izquierda en los ocho sorteos. Tocada a la izquierda se va a la derecha sólo en cinco. En estos sorteos tira un poco hacia la
  izquierda.

## Con luz en los ojos

Con una luz pareja en los dos ojos las alas arrancan solas, pero con poca fuerza: a los 200 pasos empujan entre 22 y 27 milésimas y siguen subiendo. Desde ahí, en tres sorteos:

| Se toca | Cuánto cambia el empuje | Con los cables mezclados |
|---|---|---|
| Nariz | 0 a 3 % más | 5 a 6 % más |
| Patas | **10 a 45 % más** | 10 a 12 % más |

## Cómo se sabe que la cuenta está bien

`testigo_vuelo.js` hace el vuelo a oscuras escrito aparte. Da lo mismo en los 24 renglones comparados, 12 con los cables de la mosca y 12 mezclados: encendidas, empujes y giro.

## Lo que no dice

- El cuerpo es inventado: no hay aire, peso ni altura, y los grados dependen de una escala elegida (hasta 20 por paso). Vale el sentido del giro, no su tamaño.
- Las alas de verdad se manejan con músculos distintos para empujar y para doblar. Acá se promedian todas las neuronas de salida.
- El lado de una neurona es el lado donde escucha. No se comprobó a qué músculo llega.
- Es siempre la misma mosca: los sorteos cambian los frenos, no los cables.
- No vuelve a cambiar lo que siente mientras se mueve: todavía no hay mundo que le conteste.

## Para repetirlo

```
node --max-old-space-size=3000 lados.js
adn.exe vuelo.adn
vuelo.exe > salida.txt
node leeoscuro.js salida.txt
```

`vuelo.txt` trae un sorteo real y uno mezclado. Los 24 medidos a oscuras están en `vuelo_barrido.txt`.
