# Tools

These programs write the pictures, the guides and the tables of this project. You need them only if you want to change the project.

| Program | What it writes | Needs |
|---|---|---|
| `wiring.py` | the wire tables in `docs/wiring.md`. It compares the wires with the program | Python 3 |
| `diagrams.py` | the wiring diagrams | Pillow, Google Chrome |
| `steps.py`, `guides.py` | the three guides, as pages and as PDF files. All the words are in `steps.py` | Pillow, Google Chrome |
| `order_sheets.py` | the `SETTINGS.txt` files and the tables in `hardware/` | Python 3 |

`python3 ../tools/check_links.py` checks every link and picture of the pages, for all the grinders.

The programs were used on a Mac only. The 3D pictures were made in Blender and FreeCAD. The files that made them are not here. The parts themselves are here as STEP files.
