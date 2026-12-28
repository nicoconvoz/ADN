# Cómo se sembró el embrión

| Archivo | Qué hace |
|---|---|
| `arbol.js`, `arbol2.js`, `zigoto.js`, `reglas.js` | de las listas publicadas a las 263 reglas y las 43 horas |
| `siembra/cuerpo.js`, `siembra/siembra_cuerpo.js` | hace crecer un cuerpo con siete genes; siembra y compara con el gusano |
| `siembra/telar.js`, `siembra/siembra_nervios.js` | teje con los genes que la suerte arme; con un argumento más, contra el mapa mezclado |
| `siembra/consenso.js` | lo que las siembras encontraron cada una por su lado |
| `siembra/prueba.js` | el mismo embrión que ADN, célula por célula, y sus hilos contra el mapa real |

Los datos no están en el repositorio. Van en `datos/`:

- `nace.csv`: tabla de nacimientos de [DevoLearn/DevoGraph](https://github.com/DevoLearn/DevoGraph) (MIT).
- `nervios.csv`: `herm_full_edgelist` de [openworm/ConnectomeToolbox](https://github.com/openworm/ConnectomeToolbox) (MIT).
- `lista.tsv`: lista de células de [openworm/OpenWormData](https://github.com/openworm/OpenWormData), que no declara licencia.
