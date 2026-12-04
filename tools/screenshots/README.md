# Screenshot tools

The pictures in `docs/screenshots` are made from the app's real QML pages, rendered offscreen with
fake controllers and example data. The interface code, styles, icons and fonts are the real ones;
the names, servers and numbers on screen are examples. Nothing here needs the app to be built or run.

Rebuild all of them after the interface changes:

```bash
QT_PREFIX=/path/to/Qt/6.10.x/gcc_64  tools/screenshots/build.sh
```

Needs Linux, Qt 6.10 with its tools, cmake, g++, python3 and Pillow (`pip install pillow`).
Running it twice gives identical files.

- `shot.cpp`: loads one page and saves a PNG.
- `render.py`: the list of pages and the fake data each page needs.
- `../annotate_screenshots.py`: adds the numbered arrows (positions are listed in `SPECS` there).

To add a page: add it to `JOBS` in `render.py`, add its arrows to `SPECS`, run the script. If a page
shows empty or fails, a controller or model it needs is missing from the fake data in `render.py`.
