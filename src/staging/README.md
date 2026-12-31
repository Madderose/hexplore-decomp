# Staging Translation Units (`src/staging/`)

`src/staging/` holds newly matched, single-function translation units written during the matching loop:

```text
src/staging/fun_<addr>.cpp
```

## How files land here

1. Claim a function with `uv run python tools/swarm_queue.py claim --worker <worker-id>`.
2. Implement the function in `src/staging/fun_<addr>.cpp` using shared headers from `include/` and following [`STANDARDS.md`](../../STANDARDS.md).
3. Verify a byte-exact match with `tools/hexcheck.py`.
4. Submit the matched unit with:
   ```bash
   uv run python tools/swarm_queue.py submit --addr 0x00xxxxxx --file src/staging/fun_00xxxxxx.cpp
   ```

Staging files may temporarily keep honest placeholder names (`FUN_00xxxxxx`) as long as they include `// @hexplore 0xADDR` and `// src: ...` provenance tags (rule `Q9`).

## Graduating to `src/game/`

Once related functions, types, and globals are understood well enough to belong together, move them out of `src/staging/` into a cohesive subsystem file under [`src/game/`](../game/README.md), update `build/units.json` and `build/symbols.json`, and confirm both `build_and_match.py` and `compare_builds.py` stay green.
