# El cerebro de la mosca de la fruta, en ADN

«¿Pero no lo podemos escribir en ADN a ver qué pasa?» (Nicolás).

Los cables son los de una mosca hembra de verdad, cerebro y médula: 153.962 neuronas, 3.037.361 cables y 23.556.214 sinapsis. La neurona sale de la del
[positro-Nico](../placa/siembra/entero/LEEME.md), simplificada: se carga de a poco con lo que escucha y no grita más que uno. Cambia esto:

- Todas son iguales y se cargan de a un quinto por paso. En el gusano cada una tiene su velocidad, un empuje propio, un cable a sí misma y siente cómo se dobla el cuerpo.
- Una neurona empujada para abajo se calla, en vez de mandar al revés.
- Lo que escucha se divide por todas las sinapsis que recibe. En el gusano, por la raíz de la cantidad de cables, que es 5 en todas.

Después se la puso a volar: [La mosca en el aire](vuelo.md). Y después, en [un mundo que le contesta](mundo.md), donde aprendió a [posarse](pared.md).

## Qué se hace

Se toca durante 25 pasos un grupo de neuronas **puerta**, las que casi no escuchan a nadie y le hablan a una sola región, y se cuenta cuántas de las otras quedan encendidas (gritan
un décimo o más). Se toca una mitad de las puertas de la nariz (407), la otra mitad, y la mitad de las de las patas (367).

## Qué pasa

Con 30 de cada 100 neuronas que frenan y fuerza 2, al terminar el toque, sin contar las tocadas. Es un solo sorteo, el 11. Las puertas nunca frenan:

| Se toca | Cables | Encendidas | Nariz | Memoria | Patas | Ojos |
|---|---|---|---|---|---|---|
| Media nariz | De la mosca | 3125 | 838 | 1053 | 2 | 2 |
| La otra media | De la mosca | 4057 | 1220 | 1240 | 8 | 2 |
| Las patas | De la mosca | 6135 | 0 | 0 | 5317 | 2 |
| Media nariz | Mezclados | 1619 | 34 | 46 | 142 | 916 |
| Las patas | Mezclados | 3041 | 79 | 81 | 231 | 1744 |

Cuántas comparten, de todas las que se encienden con uno u otro toque, en tres sorteos de frenos:

| Comparación | Cables de la mosca | Mezclados |
|---|---|---|
| Media nariz con la otra media | 61 %, 67 % y 63 % | 1 % en los tres |
| Media nariz con las patas | 0, 1 y 0 neuronas | 71, 65 y 57 neuronas |

- **Los cables guían la señal.** Las dos mitades de la nariz no comparten ninguna puerta, pero encienden en gran parte las mismas neuronas. Con los cables mezclados en todo el cuerpo, la señal se desparrama.
- **El camino de la nariz a la memoria no lo puso nadie.** Salió solo del dibujo. Es un camino conocido de la mosca: del lóbulo de la antena al cuerpo de hongo.

## ¿El cable exacto, o el mapa de zonas?

Mezclar todos los cables también rompe las zonas y los lados. Por eso se hizo otra mezcla, sólo entre cables de la misma zona y el mismo lado (`zonacable.js` y `mezclas.js`). En ocho
sorteos, del 21 al 28:

| Cables | Memoria encendida con media nariz | Media nariz con la otra media | Tocada de un lado, tira más al otro | Patas del lado tocado contra las otras |
|---|---|---|---|---|
| De la mosca | 783 a 1518 | 53 a 75 % | 8 de 8 | 2,2 a 5,9 veces |
| Mezclados dentro de cada zona y lado | 1044 a 1792 | 62 a 72 % | 8 de 8 | 3,3 a 5,3 veces |
| Mezclados en todo el cuerpo | 36 a 55 | 1 % | 3 de 8 | 0,9 a 1,2 veces |

**Alcanza con saber qué zonas y lados une cada cable.** Con quién exactamente habla cada neurona no hizo falta para nada de esto.

## Los frenos

El archivo trae una columna para decir qué neuronas frenan, pero está vacía. Por eso se sortean, y se barrieron 12 combinaciones (`plan_barrido.txt`), con los cables de la mosca y
mezclados:

| Frenan, de cada 100 | Fuerza 1 | Fuerza 2 | Fuerza 3 |
|---|---|---|---|
| 0 | 810 | 20148 | 104647 |
| 15 | 364 | 9003 | 28230 |
| 30 | 270 | 3125 | 9507 |
| 45 | 170 | 1478 | 3672 |

Son las encendidas al tocar media nariz. Sin frenos y con fuerza 3 se prenden dos de cada tres neuronas del cuerpo, y nariz y patas comparten 72 %. Con 30 o más de cada 100, nunca
llegan al 2 %.

## Si fuera otra neurona

La misma mosca con seis neuronas distintas (`neurona.js`), en ocho sorteos de frenos, con 30 de cada 100 y fuerza 2:

| Neurona | Encendidas, nariz y patas | Media nariz con la otra media | Nariz con patas | Tocada de un lado, tira más al otro |
|---|---|---|---|---|
| **La que usa:** aprieta, y callada si la frenan | 3806 y 5032 | 64 % | 0 % | 8 de 8 |
| Frenada manda al revés, como la del gusano | 4268 y 5260 | 62 % | 0 % | 7 de 8 |
| Recta con tope, sin apretar | 4087 y 5421 | 65 % | 0 % | 8 de 8 |
| Todo o nada, si pasa de la mitad | 103 y 115 | 14 % | 0 % | 0 de 8 |
| Todo o nada, si pasa de un quinto | 2981 y 7384 | 43 % | 0,2 % | 8 de 8 |
| Todo o nada, si pasa de un décimo | 50965 y 101742 | 76 % | 38 % | 8 de 8 |

- **Las tres que hablan más fuerte o más bajo dan casi lo mismo.** Cómo aprieta la neurona no cambia casi nada.
- **Las de todo o nada dependen del umbral.** Con la mitad la señal se muere, con un décimo es una avalancha y con un quinto también separa y escapa, aunque las dos mitades de la nariz se
  parecen menos.
- Las seis dividen por todas las sinapsis. La neurona completa del gusano no se probó en la mosca. Esta tabla sale de JavaScript y no tiene testigo.
- Con los cables mezclados, en cuatro sorteos, las tres primeras comparten 1 % en las dos comparaciones y escapan al otro lado en 1 de 4.

## Cómo se sabe que la cuenta está bien

`testigo.js` hace la misma cuenta escrita aparte. Da los mismos números en los 21 renglones comparados, 12 con los cables de la mosca y 9 mezclados.

## Lo que no dice

- Ocho sorteos no son ocho moscas: cambian los frenos, y los cables son siempre los mismos. Además se sortean de a una neurona, y en una mosca los frenos van por tipo.
- Qué regiones son patas, alas o nariz, y desde cuántas sinapsis una neurona es puerta o salida, es criterio. No se probaron otros.
- No es una mosca viva: no tiene cuerpo ni se sabe cómo dispara cada neurona.
- Los frenos son sorteados y la fuerza es criterio. Con los frenos de verdad podría dar distinto.
- La región de cada neurona es aquella donde más habla, y sale del mismo mapa de cables. Que lo cercano se encienda junto es en parte esperable, porque las neuronas de una región se
  conectan sobre todo entre ellas.
- Después del toque la actividad no se apaga. A los 200 pasos, tocar las patas deja 53.038 encendidas, la mayoría en los ojos. No se sabe si es algo de la mosca o de los frenos
  sorteados.

## Para repetirlo

Los datos no están en el repo. Se baja `banc_connections.csv.gz` (29 MB) de <https://zenodo.org/records/23427197> a una carpeta `descarga`, al lado de estos programas:

```
node --max-old-space-size=3000 pasar.js descarga/banc_connections.csv.gz datos
node --max-old-space-size=2500 zonas.js
adn.exe cerebro.adn
cerebro.exe
```

Con `plan.txt` como está tarda 14 segundos en un Pentium G5420. Leer los tres millones de cables lleva un cuarto de segundo. Los renglones con `@` traen: mezcla, frenos, fuerza,
sorteo, toque, tocadas, paso, encendidas, y cuántas son de ojos, nariz, memoria, boca, patas, alas, panza y resto. Los de `=`, cuántas comparten.

Las otras dos pruebas, con las puertas de [`vuelo.md`](vuelo.md) (`node lados.js`):

```
node --max-old-space-size=2500 zonacable.js
node mezclas.js 2 21 28
node neurona.js 0 21 28
```

En `mezclas.js`, 0 son los cables de la mosca, 1 mezclados en todo el cuerpo y 2 dentro de cada zona y lado.

## De quién son los cables

BANC, el cerebro y cordón nervioso de la mosca: Bates y otros, 2025. La copia usada es la del depósito de José Betancourt, *Heavy-tailed connections support robust neural
communication*, <https://doi.org/10.5281/zenodo.23427197>, con licencia CC-BY 4.0. Acá se numeraron las neuronas y se juntaron en un solo cable las sinapsis de un mismo par.
