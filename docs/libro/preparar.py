#!/usr/bin/env python3
"""Une los capítulos de capitulos.txt en un único Markdown para pandoc.

- Cada fichero pasa a ser un capítulo (# Título) con un identificador propio.
- Los enlaces a otros capítulos se convierten en enlaces internos; el resto de
  enlaces relativos apuntan al fichero en GitHub; las imágenes se resuelven a
  rutas absolutas para que pandoc las incruste.
- Los bloques ```math (sintaxis de GitHub) pasan a $$ ... $$.
"""
import os, re, sys

RAIZ = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
GITHUB = 'https://github.com/racarla96/robot_mecanum/blob/main/'

def leer_capitulos():
    caps = []
    with open(os.path.join(os.path.dirname(__file__), 'capitulos.txt'), encoding='utf-8') as f:
        for linea in f:
            linea = linea.strip()
            if not linea or linea.startswith('#'):
                continue
            ruta, titulo = [s.strip() for s in linea.split('|', 1)]
            caps.append((ruta, titulo))
    return caps

def ident(ruta):
    return 'cap-' + re.sub(r'[^a-z0-9]+', '-', ruta.lower()).strip('-')

def main(salida):
    caps = leer_capitulos()
    ids = {os.path.normpath(r): ident(r) for r, _ in caps}
    partes = []
    for ruta, titulo in caps:
        absr = os.path.join(RAIZ, ruta)
        base = os.path.dirname(ruta)
        with open(absr, encoding='utf-8') as f:
            txt = f.read()
        # ```math -> $$
        txt = re.sub(r'```math\s*\n(.*?)\n```', lambda m: '$$\n' + m.group(1).strip() + '\n$$', txt, flags=re.S)
        # Quitar el primer título de nivel 1 (lo pone el capítulo)
        txt = re.sub(r'\A\s*#\s+[^\n]*\n', '', txt, count=1)
        # Quitar la numeración manual de los títulos ("## 3.1 Motor" -> "## Motor"):
        # la numeración la pone pandoc.
        txt = re.sub(r'^(#{2,6})\s+\d+(\.\d+)*\.?\s+', r'\1 ', txt, flags=re.M)
        # Imágenes ![alt](ruta)
        def img(m):
            alt, url = m.group(1), m.group(2)
            if re.match(r'^[a-z]+://', url):
                return m.group(0)
            return '![%s](%s)' % (alt, os.path.join(RAIZ, base, url.split(' ')[0]))
        txt = re.sub(r'!\[([^\]]*)\]\(([^)]+)\)', img, txt)
        # Enlaces [texto](ruta)
        def enl(m):
            texto, url = m.group(1), m.group(2)
            if re.match(r'^([a-z]+:|#)', url):
                return m.group(0)
            ruta_url, _, ancla = url.partition('#')
            destino = os.path.normpath(os.path.join(base, ruta_url))
            if destino in ids:
                return '[%s](#%s)' % (texto, ids[destino])
            return '[%s](%s%s)' % (texto, GITHUB, destino.replace(' ', '%20'))
        txt = re.sub(r'(?<!!)\[([^\]]+)\]\(([^)]+)\)', enl, txt)
        partes.append('# %s {#%s}\n\n%s\n' % (titulo, ident(ruta), txt.strip()))
    with open(salida, 'w', encoding='utf-8') as f:
        f.write('\n\n'.join(partes) + '\n')

if __name__ == '__main__':
    main(sys.argv[1])
