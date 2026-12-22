# Generador del Infinitograma

Con esto se armó `worlds/01.txt`. El juego no usa nada de esta carpeta: está guardada acá para que armar un crucigrama nuevo no sea empezar de cero.

## Qué hay

- `cgen.c`: el programa que arma el crucigrama. Primero dibuja la trama de casillas negras y después la llena de palabras sin repetir ninguna.
- `vocabulario.txt`: 23.591 palabras de 4 a 9 letras, una por línea: `PALABRA frecuencia tiene_pista`. Van de la más usada a la menos usada y mezcladas dentro de cada nivel (así no ganan las que empiezan con A). La Ñ va escrita como `[`.
- `prohibidas.txt`: palabras que el diccionario acepta pero no queremos (nombres propios, groserías, formas raras). Ya están fuera del vocabulario.
- `pistas_banco.json`: 3.557 pistas escritas, incluidas las 2.198 del crucigrama actual.
- `revisar.py`: controla un crucigrama antes de publicarlo.
- `arreglar.py`: cambia palabras sueltas de un crucigrama ya hecho tocando lo menos posible.

## Cómo se arma uno nuevo

Hace falta `gcc` y `python3`.

```
gcc -O3 -march=native -o cgen cgen.c -lm
WU=1.0 WSQ=1.0 W4=1.5 W5=0.1 W8=0 W9=0.1 CLB=2.5 MAXST=60000 ./cgen 44 vocabulario.txt mundo.txt 0.33 4
python3 revisar.py mundo.txt faltan.txt
```

- El `44` es la tirada: con otro número sale otro crucigrama. Más o menos una de cada tres tiradas termina; si a los 60.000 pasos no cerró, se prueba otra.
- `0.33` es la proporción de casillas negras que se busca y `4` el largo mínimo de palabra. `W5` castiga las palabras de 5 letras para que no sean la mitad.
- Tarda alrededor de un minuto.

## Sacar palabras que no gustan

1. Se anotan en un archivo, una por línea, y también en `prohibidas.txt`.
2. `python3 arreglar.py mundo.txt esas.txt mundo2.txt` cambia cada una por otra que encaje, junto con las que la cruzan si hace falta. Conviene mirar lo que eligió: a veces pone una palabra rara.
3. Las que no pudo cambiar se arreglan con el generador, que rehace esa zona: `LOADW=mundo2.txt BAN=esas.txt ./cgen 2 vocabulario.txt mundo3.txt 0.33 4`. Con pocas palabras cambia poco; con muchas (más de diez) rehace cientos y agrega casillas negras, así que conviene hacerlo de a tandas chicas.

## Antes de publicarlo

1. `revisar.py` tiene que decir **LISTO PARA PUBLICAR**: ninguna palabra fuera del vocabulario, ninguna repetida ni prohibida, ninguna letra suelta y ninguna palabra huérfana (sin cruces).
2. Las palabras que quedan en `faltan.txt` necesitan pista. Se escriben a mano, se agregan a `pistas_banco.json` y en `vocabulario.txt` se les pone `1` en la tercera columna.
3. En el archivo del crucigrama se cambia cada `[` por `Ñ` y se guarda como `worlds/01.txt`. En `clues.json` van solo las pistas de las palabras que quedaron adentro.
4. En `index.html` se cambia `VER='v4'` por el número siguiente. **Eso borra el avance guardado de todos los jugadores**, porque las letras viejas ya no coinciden con las casillas nuevas.

## Cómo quedó el actual (diciembre de 2026)

2.198 palabras, 36 % de casillas negras, ninguna huérfana.

| | Antes | Ahora |
|---|---|---|
| Formas conjugadas de verbos | 24 % | 7 % |
| Palabras de 5 letras | 49 % | 44 % |
| Empiezan con A | 20 % | 18 % |

## Lo que sigue flojo

- **Sigue habiendo muchas de 5 letras.** Con palabras de 4 a 9 letras y un tercio de casillas negras, el largo promedio da 5. Para bajarlo en serio hay que aceptar menos negras, y ahí al programa le cuesta mucho más cerrar.
- **Quedan palabras de relleno** de 4 letras que casi nadie usa (ARTO, ASIN, PERI). El diccionario tiene muchas así y solo se sacan a mano.
- **Los nombres propios se filtran a mano.** Muchos pasan el diccionario porque también son palabras comunes (ROQUE, SIMÓN, ORTEGA).
- **Las conjugaciones que quedaron son las más comunes** (TENGO, VAMOS). Las raras están fuera del vocabulario.
