# La mosca se posa

En [el mundo](mundo.md) la mosca quedaba apretada contra la pared 211 de 300 pasos. Las tres ideas para arreglarlo son de Nicolás:

1. Usar la pared de su gusano: empuja justo lo que falta para que no pase, y nunca tira.
2. Darle un reposo: «a veces las moscas se asientan en la pared».
3. «Si todos los pelos de la panza al mismo tiempo tocan la superficie es que se afirmó, no debería asustarse».

## La regla

- **Asusta sólo lo que un lado siente y el otro no.** Contra la pared, la panza entera está apoyada y los dos lados sienten lo mismo.
- **Afirmada y sin susto, las patas agarran.** No avanza, pero puede girar.
- **Con susto, saltan** si empujan más que las alas contra la pared. Cada una se mide contra lo que hacía tranquila.
- Los pelos avisan cuando se doblan, no mientras siguen doblados.

Las patas tienen con qué: al tocarles los pelos de un costado, las de ese lado gritan entre 54 y 75 veces más que tranquilas, y las alas entre 21 y 37.

## Qué pasó

Vuela 300 pasos en el mismo cuarto. Después se la toca 25 pasos en los pelos izquierdos. Ocho sorteos de frenos con los cables de la mosca y cuatro mezclados:

| | Se posa | Llegadas a la pared | La tocan posada y sale |
|---|---|---|---|
| **Como es** | **8 de 8** | 1 | **8 de 8** |
| Sentidos cruzados | 8 de 8 | 1 | 8 de 8 |
| Sin sentir | 8 de 8 | 1 | 0 de 8 |
| Asustándose de todo, sin la regla | 0 de 8 | 2 a 84 | rebotaba |
| Cables mezclados | 4 de 4 | 1 | 0 de 4 |

**El lado del toque decide para dónde gira.** En las ocho, tocada a la izquierda gira más hacia la derecha que con los sentidos cruzados, entre 146 y 383 grados en 75 pasos.

## Qué es de ella y qué del cuerpo

- **Posarse es del cuerpo.** También se posa la que no siente nada.
- **Salir en seguida es en parte del cuerpo.** Sale entre 1 y 3 pasos después del toque, antes de que la señal recorra el cerebro: las patas ya empujaban algo más que tranquilas y el
  susto las suelta.
- **El giro es de ella:** se da vuelta al cruzarle los sentidos.
- La mezclada no sale, pero no es prueba limpia: tranquila ya grita cientos de veces más, y un toque casi no le suma.

## Lo que se probó antes y no alcanzó

| Intento | Resultado | Por qué |
|---|---|---|
| Sólo patas que saltan | 73 rebotes en 300 pasos, en el sorteo 42 | cada roce la asusta como si fuera el primero |
| Que se acostumbre al roce en 75 pasos | no se posó ninguna de 3 | se calma más lento de lo que rebota |
| Sacarle sólo el susto nuevo | no se quedó ninguna de 5 | las patas siguen saltando por el susto viejo |

## Cómo se sabe que la cuenta está bien

`testigo_pared.js` hace lo mismo escrito aparte, y da idéntico en las cinco maneras del sorteo 42.

## Lo que no dice

- No evita la pared: se posa en ella. Para esquivarla tendría que verla venir.
- Posada no decide irse sola. Sale si la tocan.
- Los frenos son sorteados, y el cuerpo, las patas y la regla son un modelo.

## Para repetirlo

```
node --max-old-space-size=3000 lados.js antena
adn.exe pared.adn
pared.exe
node leepared.js avance.txt
```

`pared.txt` trae un sorteo con las cinco maneras, cerca de minuto y medio. Los doce medidos están en `pared_barrido.txt`.
