# El cerebro de la mosca de la fruta, en ADN

«¿Pero no lo podemos escribir en ADN a ver qué pasa?» (Nicolás).

Los cables son los de una mosca hembra de verdad, cerebro y médula: 153.962 neuronas, 3.037.361 cables y 23.556.214 sinapsis. Las neuronas son las del
[positro-Nico](../placa/siembra/entero/LEEME.md): se cargan de a un quinto por paso y no gritan más que uno. La única diferencia es que acá una neurona empujada para abajo se
calla, en vez de mandar al revés.

Después se la puso a volar: [La mosca en el aire](vuelo.md). Y después, en [un mundo que le contesta](mundo.md), donde aprendió a [posarse](pared.md).

## Qué se hace

Se toca durante 25 pasos un grupo de neuronas **puerta**, las que casi no escuchan a nadie y le hablan a una sola región, y se cuenta cuántas de las otras quedan encendidas (gritan
un décimo o más). Se toca una mitad de las puertas de la nariz (407), la otra mitad, y la mitad de las de las patas (367).

## Qué pasa

Con 30 de cada 100 neuronas que frenan y fuerza 2, al terminar el toque:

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

- **Los cables guían la señal.** Las dos mitades de la nariz no comparten ninguna puerta y encienden casi lo mismo. Con los mismos cables mezclados, la señal se desparrama.
- **El camino de la nariz a la memoria no lo puso nadie.** Salió solo del dibujo. Es un camino conocido de la mosca: del lóbulo de la antena al cuerpo de hongo.

## Los frenos

El archivo trae una columna para decir qué neuronas frenan, pero está vacía. Por eso se sortean, y se barrieron 12 combinaciones (`plan_barrido.txt`), con los cables de la mosca y
mezclados:

| Frenan, de cada 100 | Fuerza 1 | Fuerza 2 | Fuerza 3 |
|---|---|---|---|
| 0 | 810 | 20148 | 104647 |
| 15 | 364 | 9003 | 28230 |
| 30 | 270 | 3125 | 9507 |
| 45 | 170 | 1478 | 3672 |

Son las encendidas al tocar media nariz. Sin frenos y con fuerza 3 se prenden dos de cada tres neuronas del cuerpo, y nariz y patas comparten 71 %. Con 30 o más de cada 100, nunca
llegan al 2 %.

## Cómo se sabe que la cuenta está bien

`testigo.js` hace la misma cuenta escrita aparte. Da los mismos números en los 21 renglones comparados, 12 con los cables de la mosca y 9 mezclados.

## Lo que no dice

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

## De quién son los cables

BANC, el cerebro y cordón nervioso de la mosca: Bates y otros, 2025. La copia usada es la del depósito de José Betancourt, *Heavy-tailed connections support robust neural
communication*, <https://doi.org/10.5281/zenodo.23427197>, con licencia CC-BY 4.0. Acá se numeraron las neuronas y se juntaron en un solo cable las sinapsis de un mismo par.
