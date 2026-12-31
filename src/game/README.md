# Subsystem Translation Units (`src/game/`)

`src/game/` holds curated, multi-function C/C++ translation units organized by engine subsystem — graduated from [`src/staging/`](../staging/README.md) once their types, globals, and responsibilities are understood.

Typical subsystem groupings include:

- `filedb/` — archive, resource, and file database I/O
- `graphics/` — rendering, blitting, palette, and display management
- `sound/` — audio playback, mixing, and sound drivers
- `input/` — keyboard, mouse, and control handling
- `engine/` — core loop, simulation, scripting, and state management

*(Create subsystem directories as real matched code is graduated; do not commit empty placeholders.)*

## Graduation checklist

When moving matched functions from `src/staging/fun_<addr>.cpp` into `src/game/`:

1. Replace any remaining `FUN_00xxxxxx` placeholders with accurate names only when their behavior is confirmed (otherwise keep honest placeholders and `// src:` tags per rule `Q9`).
2. Move shared structs, enums, globals, and prototypes into `include/` (`Q5`, `Q6`) and eliminate raw byte offsets (`Q4`) and decompiler leftovers (`Q3`).
3. Update `build/units.json` (preserving all function addresses and byte counts — never weaken it) and `build/symbols.json`.
4. Verify everything stays byte-exact and green:
   ```bash
   uv run python tools/build_and_match.py --image local/hexplore.exe
   uv run python tools/compare_builds.py report
   uv run pytest
   ```
