# Cómo se sembró el embrión

| Archivo | Qué hace |
|---|---|
| `arbol.js`, `arbol2.js`, `zigoto.js`, `reglas.js` | de las listas publicadas a las 263 reglas y las 43 horas |
| `siembra/cuerpo.js`, `siembra/siembra_cuerpo.js` | hace crecer un cuerpo con siete genes; siembra y compara con el gusano |
| `siembra/telar.js`, `siembra/siembra_nervios.js` | teje con los genes que la suerte arme; con un argumento más, contra el mapa mezclado |
| `siembra/consenso.js` | lo que las siembras encontraron cada una por su lado |
| `siembra/cables.js`, `siembra/herencia.js`, `siembra/vara.js` | nervios que crecen como cables, y la nota que tenían que superar |
| `siembra/agua.js`, `siembra/agua_prueba.js` | el cuerpo que se dobla, el agua y su prueba |
| `siembra/nadar.js` | la carrera de las cinco redes; con `CALDO=1`, las mejores vuelven a la tierra |
| `siembra/vueltas.js` | más vueltas: cada red se alimenta sólo de sus propias hijas |
| `siembra/familias.js` | familias de cero, con el mismo tiempo para cada red |
| `siembra/examen.js` | el último examen, con enteros: arranques nuevos, el toque en cualquier momento y el control sin toque |
| `siembra/examen.adn` | el examen de otros cableados: de 13 a 20 parientas, y con hilos cortados al azar. Lee `tierra.txt` |
| `siembra/viajera.json`, `viajera2.json` | los genomas que aparecieron al cruzar a los que viajan: el primero va para atrás y el segundo avanza |
| `siembra/nado_entero.js` | la campeona (`campeona.json`) con enteros, como en ADN |
| `sin_ventana.js` | saca la ventana del ejemplo, para la prueba 141 |
| `siembra/prueba.js` | el mismo embrión que ADN, célula por célula, y sus hilos contra el mapa real |

Los datos no están en el repositorio. Van en `datos/`:

- `nace.csv`: tabla de nacimientos de [DevoLearn/DevoGraph](https://github.com/DevoLearn/DevoGraph) (MIT).
- `nervios.csv`: `herm_full_edgelist` de [openworm/ConnectomeToolbox](https://github.com/openworm/ConnectomeToolbox) (MIT).
- `lista.tsv`: lista de células de [openworm/OpenWormData](https://github.com/openworm/OpenWormData), que no declara licencia.
