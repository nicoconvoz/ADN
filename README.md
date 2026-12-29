# ADN

[![License: Apache 2.0](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)
[![DOI](https://img.shields.io/badge/DOI-10.5281%2Fzenodo.25690170-blue.svg)](https://doi.org/10.5281/zenodo.25690170)

🌐 **[La página](https://nicoconvoz.github.io/ADN/)** · 📒 **[Referencia del lenguaje](documentacion/lenguaje.md)**

Un lenguaje de programación con alfabeto propio, creado por Nicolás Astorga. Su compilador está escrito a mano en assembler
(FASM) y produce programas nativos de Windows de 64 bits, sin enlazador ni bibliotecas de terceros.

```
M suma
L n INT A
Z total 0 A
Z i 1 A
G i H<= n
    Z total total BJ i A
    Z i i BJ 1 A
TAA
TAG total A

M principal
V MI suma (4) A
TGA
```

## Uso

El compilador ya armado está en la [última versión](https://github.com/nicoconvoz/ADN/releases/latest), con los ejemplos.
También se puede [construir](#construir-y-probar).

```powershell
.\compilador\adn.exe .\ejemplos\suma.adn
.\ejemplos\suma.exe
```

## La placa de video

Una fila `FR` reparte trabajos entre los procesadores. Con `FP` van a la placa de video, miles a la vez:

```
FP mundos INT A
FB mundos MI vida (i, 300) A
V LF mundos 1 A
```

No hay otro lenguaje que aprender: es la misma función, y la respuesta es la misma, número por número. Los dos mil juegos de la vida de
[placa.adn](ejemplos/placa.adn) tardaron 13 segundos en el procesador y 3,3 en la placa; desde la segunda vez, 2,5. Lo que la placa no puede
hacer lo hacen los procesadores. [Qué puede y cuándo conviene](documentacion/lenguaje.md#fp-la-fila-de-la-placa-de-video).

## El ADN madre

Se escriben dos secuencias, la forma y los datos, y de una célula madre crece el programa. Cada vez que se compila nace otro:

```
BJ JB BO A
producto pan leche queso miel A
precio 1200 1850 9400 5200 A
cantidad 40 25 6 10 A
importe 48000 46250 56400 52000 A
```

Nadie le dice qué es cada lista. Prueba todas las cuentas hasta que una no puede ser casualidad, y entonces lo cuenta: `importe es
precio por cantidad`. Cada letra de la forma es una división. El hijo queda escrito en ADN, al lado del `.exe`, y es padre de los que
siguen; el que se borra no deja descendencia.

Con `FV` en la forma también dibuja, y con `V` escribe. Esto lo hizo con cuatro temperaturas:

![Un triángulo de flores hecho de triángulos de flores](https://nicoconvoz.github.io/ADN/flores.png)

Los datos pueden ser también los genes de un ser vivo. Este salió del genoma de un gusano, [gusano.adn](ejemplos/gusano.adn):

![Seis anillos que se cruzan y forman una flor](https://nicoconvoz.github.io/ADN/gusano.png)

[Cómo funciona](documentacion/lenguaje.md#el-adn-madre-un-programa-que-nace-distinto-cada-vez).

## Un gusano desde una sola célula

[embrion.adn](ejemplos/embrion.adn) hace crecer un *C. elegans* desde su primera célula: 671 nacen, 113 mueren, y las 558 que quedan tejen sus
nervios, se estiran y salen nadando. Nadie les dice dónde ir ni cómo moverse. Si le tocan la nariz, se echa atrás.

![Nueve cuadros: el embrión crece, teje sus nervios, se estira y nada](https://nicoconvoz.github.io/ADN/embrion.png)

[Qué sale del gusano real y qué encontró la suerte](documentacion/lenguaje.md#el-embrión).

Ese cuerpo también se puede soltar al agua. [nacer.adn](ejemplos/nacer.adn) hace nacer cien mil gusanos con genes al azar, sin elegir a
ninguno, y [cruzar.adn](ejemplos/cruzar.adn) deja que tengan hijos los que viajaron. En nueve generaciones nadaban los 500, y llegaron al doble
de velocidad que el de la ventana. [Lo que apareció](documentacion/lenguaje.md#gusanos-libres).

## Construir y probar

```bash
FASM=/ruta/a/FASM.EXE bash compilador/armar.sh   # FASM se baja de https://flatassembler.net
bash pruebas/correr.sh        # programas de prueba, cada uno con su resultado esperado
node pruebas/azar.js          # expresiones al azar comparadas contra otro motor
node pruebas/azar_listas.js   # listas y matrices al azar
node pruebas/azar_matrices.js # cuentas con matrices enteras
node pruebas/azar_placa.js    # matrices en la placa de video, contra el procesador
bash pruebas/placa.sh         # que la placa trabaje de verdad, y que un archivo guardado roto sólo cueste tiempo
node pruebas/azar_inmensas.js # matrices con más lugares de los que cuenta el procesador
powershell -ExecutionPolicy Bypass -File pruebas/memoria.ps1 # la memoria no crece con las vueltas
powershell -ExecutionPolicy Bypass -File pruebas/ventana.ps1 # la ventana de verdad, y que nada destelle
node pruebas/azar_mapa.js     # objetos y relaciones
node pruebas/azar_uniones.js  # uniones de bits
node pruebas/azar_textos.js   # textos guardados, copiados y soltados
node pruebas/azar_programas.js # programas enteros al azar
node pruebas/azar_grandes.js  # números de cientos de cifras
node pruebas/azar_decimales.js # decimales exactos
node pruebas/azar_comas.js    # bucles que buscan divisores, contra BigInt
node pruebas/azar_raices.js   # raíces exactas, contra un modelo que conoce todos los primos
node pruebas/azar_exponentes.js # raíces de cualquier índice
node pruebas/azar_matrices_decimales.js # matrices enteras de decimales y raíces
node pruebas/azar_capas.js    # matrices con raíces, enteras y casilla por casilla
node pruebas/azar_totales.js   # los dos totales de un bucle, contra fracciones exactas
node pruebas/azar_mostrar.js  # números de miles de cifras en pantalla
node pruebas/azar_puerta.js   # bucles al borde de los números chicos
node pruebas/azar_nidos.js    # bucles en una línea, con llaves
node pruebas/azar_restos.js   # restos que caminan con el bucle
node pruebas/azar_atajos.js   # tablas espejadas y bucles donde sólo vale la última vuelta
node pruebas/azar_divisiones.js # divisiones de todos los tamaños
node pruebas/azar_archivos.js # archivos, byte por byte
node pruebas/centinela.js     # el centinela que duerme hasta que un archivo cambia
node pruebas/azar_camarotes.js # remeros y saludos, contra lo mismo sin ellos
node pruebas/azar_cortes.js    # trabajos grandes que se parten solos, contra lo mismo sin partir
node pruebas/azar_venn.js     # listas como conjuntos, y en orden
node pruebas/genoma.js        # genomas al azar y el de un gusano, traducidos por otro programa
node pruebas/azar_madre.js    # semillas al azar y todo lo que nace de ellas; con "suerte", qué tan pareja es
node carrera/correr.js        # los mismos programas en ADN y en Go: tiempo y ciclos (necesita Go)
```

La referencia del lenguaje, con lo que ya funciona y lo que falta, está en
[documentacion/lenguaje.md](documentacion/lenguaje.md).

## Tripulación

Las ideas, el alfabeto y la dirección son de Nicolás Astorga. Lo ayudaron dos asistentes de inteligencia artificial: Doc
(Claude, de Anthropic), en el compilador, las pruebas y la documentación, y Yui (Codex, de OpenAI), en el contorno
inicial de la idea.

## Donaciones

ADN se hace para donarlo al mundo, abierto. El código es gratis y lo va a seguir siendo: la licencia Apache 2.0 no se puede retirar, y nadie necesita pagar nada para usarlo, estudiarlo o venderlo.

Lo que se done tiene destino, y lo escribo acá para que quede comprometido:

1. **Ayudar a los que menos tienen.**
2. **Pagar el laboratorio**, para poder seguir construyendo y midiendo.
3. **Fundar una escuela**, para que esto se reparta en personas y no solo en repositorios.

Si eso te hace sentido y querés empujar:

| Red | Dirección | Qué mandar |
|---|---|---|
| **Bitcoin** (BTC) | `16HuYtsnx9AUcpr6i7z1VkC6atSvK8LGHy` | BTC por la red Bitcoin |
| **BNB Smart Chain** (BEP20) | `0xe87b4589a53443d8ffed2e9b5a7ef58f261f087c` | **Solo** BTC en BEP20 (BTCB, el contrato que termina en `ead9c`) |

> ⚠️ Mandá cada moneda **solo por su red**. Otro token u otra red se pierden y no se pueden recuperar. Las direcciones son
> de depósito de Binance y pueden cambiar: antes de un envío grande, confirmá que siguen siendo estas en esta página.

## Citar

Astorga, Nicolás. *ADN: un lenguaje de programación con alfabeto propio*. Versión 1.21.0, 2026.
[10.5281/zenodo.25771416](https://doi.org/10.5281/zenodo.25771416). El DOI de todas las versiones es
[10.5281/zenodo.25690170](https://doi.org/10.5281/zenodo.25690170), que lleva siempre a la última.

## Licencia

[Apache 2.0](LICENSE). Copyright 2026 Nicolás Astorga y Resources Open Doors S.A.S.
