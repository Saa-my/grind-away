# Tools

These programs write the pictures, the guides and the tables of this project. You need them only if you want to change the project.

| Program | What it writes | Needs |
|---|---|---|
| `wiring.py` | the wire tables in `docs/`. It holds the only list of wires and compares it with the firmware | Python 3 |
| `diagrams.py` | the wiring diagrams | Pillow, Google Chrome |
| `explain.py` | the pictures of the scale, the dose and the hoppers | Pillow, Google Chrome |
| `steps.py`, `guides.py` | the four guides, as pages and as PDF files. All the words are in `steps.py` | Pillow, Google Chrome |
| `order_sheets.py` | the `SETTINGS.txt` files and the tables in `hardware/` | Python 3 |

After a change to a wire, edit `wiring.py`, and then run from the `timemore-078s` folder:

```sh
python3 tools/wiring.py
python3 tools/diagrams.py
python3 tools/guides.py
```

`python3 ../tools/check_links.py` checks every link and picture of the pages, for all the grinders.

The programs were used on a Mac only. The path to Google Chrome is in `draw.py`.

The 3D pictures were made in Blender and FreeCAD. The files that made them are not here. The parts themselves are here as STEP files.
