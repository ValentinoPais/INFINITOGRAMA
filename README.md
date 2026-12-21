# Infinitograma

Un crucigrama que no se termina: crece desde el centro de la pantalla y da la vuelta sobre sí mismo. Es una página estática: no necesita servidor ni conexión a ninguna otra página.

## Publicarlo en GitHub Pages

1. Subí todo el contenido de esta carpeta a un repositorio nuevo, con `index.html` en la raíz.
2. En el repositorio: **Settings → Pages → Deploy from a branch**, rama `main`, carpeta `/ (root)`.
3. En un par de minutos queda en `https://<tu-usuario>.github.io/<nombre-del-repo>/`.

## En el celu

Abrí la dirección en el navegador del celu y elegí **Agregar a la pantalla de inicio** (en iPhone, desde el botón de compartir). Queda con su ícono y se abre a pantalla completa, sin la barra del navegador.

## Archivos

- `worlds/01.txt`: el crucigrama (104 × 104 casillas, `#` es negra).
- `clues.json`: la pista de cada palabra.
- `manifest.webmanifest` e `icon*.png`/`icon.svg`: nombre e ícono para instalarlo en el celu.
- `sw.js`: guarda los archivos en el celu para que abra al toque y funcione sin conexión. Si subís cambios y no aparecen, subí el número de `infinitograma-v6` (por ejemplo a `-v7`) adentro de ese archivo.

## Créditos

- Palabras: [an-array-of-spanish-words](https://github.com/words/an-array-of-spanish-words) (MIT) y [wordfreq](https://github.com/rspeer/wordfreq) (CC BY-SA 4.0).
