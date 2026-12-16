# Libro del robot (HTML y PDF)

Une en un solo documento el README, `docs/*.md`, los README del firmware y de ROS 2, el capítulo de MATLAB
(`modelado/matlab/GUIA.md`) y el anexo de pendientes (`pendientes.md`).

```bash
sudo apt install pandoc            # >= 2.11
npm install playwright             # solo para el PDF (usa Chromium)
docs/libro/build.sh                # -> docs/libro/salida/robot_mecanum.html y .pdf
```

- El orden y el título de los capítulos se cambian en `capitulos.txt`.
- `preparar.py` reescribe los enlaces: los que apuntan a otro capítulo pasan a ser internos y el resto van a GitHub.
- Las ecuaciones se generan en MathML con la fuente Latin Modern Math incrustada, así que el HTML funciona sin
  conexión y en el móvil.
- `salida/` no se guarda en git: se regenera cuando cambie la documentación.
