# Infinitograma

Un crucigrama que no se termina: crece desde el centro de la pantalla y da la vuelta sobre sí mismo. Es una página estática: no necesita servidor, no usa inteligencia artificial mientras se juega y no se conecta a ninguna otra página (las tipografías vienen incluidas).

## Cómo se juega

- Tocá una casilla y escribí. Tocar de nuevo la misma casilla, o apretar **Espacio**, cambia entre horizontal y vertical.
- **Tab** salta a la palabra sin resolver más cercana.
- Cada palabra resuelta da una estrella por letra. Con las estrellas se compran colores, fondos especiales e íconos en la tienda (el botón con las estrellas, arriba a la derecha). En la vista previa de la tienda, el botón del engranaje abre las opciones: desenfocar y oscurecer el fondo, la intensidad de los colores y el tipo de línea del tablero.
- **Comprar letra**: mantené apretado el globo de la pista (lleva colgado el precio). Pone la letra correcta en la casilla elegida. La primera de una palabra sale 5 estrellas, la segunda 10, la tercera 15, y así.
- Las ventanas del inicio y de la tienda se cierran también revoleándolas con el mouse o con el dedo.
- Al volver a abrir la página se sigue donde se dejó: la misma semilla, el mismo lugar del tablero y la misma palabra. El botón de la casita lleva al inicio.

## Semillas

Hay un solo crucigrama de 104 × 104 casillas (2.198 palabras). La semilla no arma uno nuevo: decide desde qué lugar se lo mira y si se lo ve girado, así que dos semillas distintas son el mismo crucigrama empezado en otro lado. Lo que sí es propio de cada semilla es el avance: las letras, las palabras resueltas y las letras compradas se guardan por separado.

## Dónde se guarda el avance

En el navegador de cada dispositivo. No hay cuentas ni nube: si se borran los datos del sitio, o se juega desde otro celu o compu, el avance no está.

## Publicarlo en GitHub Pages

1. Subí todo el contenido de esta carpeta al repositorio, con `index.html` en la raíz.
2. En el repositorio: **Settings → Pages → Deploy from a branch**, rama `main`, carpeta `/ (root)`.
3. En un par de minutos queda en `https://<tu-usuario>.github.io/<nombre-del-repo>/`.

Al subir cambios no hay que tocar nada más: la próxima vez que alguien abra el juego con conexión ve lo último. Sin conexión se abre la última versión que haya quedado guardada.

## En el celu

Abrí la dirección en el navegador del celu y elegí **Agregar a la pantalla de inicio** (en iPhone, desde el botón de compartir). Queda con su ícono y se abre a pantalla completa, sin la barra del navegador.

## Archivos

- `index.html`: todo el juego (pantalla, sonidos, tienda).
- `worlds/01.txt`: el crucigrama (104 × 104 casillas, `#` es negra).
- `clues.json`: la pista de cada palabra.
- `fonts/`: las dos tipografías, con sus licencias.
- `licencias/`: las licencias de Paper Shaders y gradient-gl, las librerías de las que salen cuatro fondos especiales.
- `manifest.webmanifest` e `icon*.png` / `icon.svg`: nombre e ícono para instalarlo en el celu.
- `sw.js`: guarda los archivos en el dispositivo para que funcione sin conexión.
- `generador/`: el programa con el que se armó el crucigrama, el vocabulario y el banco de pistas. El juego no lo usa; sirve para armar un crucigrama nuevo (ver `generador/LEEME.md`). Se puede borrar de lo publicado sin que nada cambie.

## Créditos

- Palabras: [an-array-of-spanish-words](https://github.com/words/an-array-of-spanish-words) (MIT) y frecuencias de uso de [wordfreq](https://github.com/rspeer/wordfreq) (CC BY-SA 4.0), filtradas con el diccionario de español de Argentina (es_AR) de Hunspell.
- Tipografías: Fredoka y Outfit, con licencia SIL Open Font License 1.1 (los textos están en `fonts/`).
- Fondos especiales «Simplex», «Simplex manchas» y «Grano puntos»: adaptados de [Paper Shaders](https://github.com/paper-design/shaders), © 2026 Paper, con licencia Apache 2.0 (los textos están en `licencias/`). Se reescribieron para el motor del juego.
- Fondo especial «Gotas cítricas»: adaptado de [gradient-gl](https://github.com/metaory/gradient-gl), © 2025 metaory, con licencia MIT (el texto está en `licencias/`).
