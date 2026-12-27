# ADN

Un lenguaje de programación con alfabeto propio, creado por Nico. Su compilador está escrito a mano en assembler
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

```powershell
.\compilador\adn.exe .\ejemplos\suma.adn
.\ejemplos\suma.exe
```

## Construir y probar

```bash
bash compilador/armar.sh      # necesita FASM; la variable FASM indica dónde está
bash pruebas/correr.sh        # programas de prueba, cada uno con su resultado esperado
node pruebas/azar.js          # expresiones al azar comparadas contra otro motor
```

La referencia del lenguaje, con lo que ya funciona y lo que falta, está en
[documentacion/lenguaje.md](documentacion/lenguaje.md).
