# Reproducing the ISM Memory (RAM modules)

The source baseline is [monorepo revision 1e7f6c93](https://github.com/squirelworks/international-squirrel-machines/tree/1e7f6c93bb9fa88a6060b67d5cb8532861da5914/memory). The standalone generator lives in `scripts/build_memory.py`. Provide the shared KiCad library and Python build helpers on `PYTHONPATH` (org repos `ism-kicad-library` and `ism-hardware-build-tools`).

- Board / fab: `python3 scripts/build_memory.py`
- Firmware (SPD probe): build under `firmware/` with the Pico SDK (`ism_memory_spd` UF2)
- Mechanical: `cd shell && ./export.sh` — carrier tray/lid STL; STEP placeholders as committed
