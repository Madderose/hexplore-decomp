# Agent Playbook (Gemini Helium Swarm)

Operational guide for **Gemini Helium** agents working on `hexplore-decomp`. Read [`STANDARDS.md`](STANDARDS.md) and [`build/standards.json`](build/standards.json) before editing source files.

## Core loop

Execute one function at a time using this exact sequence:

1. **Claim** the next available function from the queue:
   ```bash
   uv run python tools/swarm_queue.py claim --agent <agent-id>
   ```
   Record the assigned claim ID, address (`0x00xxxxxx`), target compiler/flags, and output path (normally `src/staging/fun_<addr>.cpp`).

2. **Pack** the target function into a self-contained local matching pack (under gitignored `local/`):
   ```bash
   uv run python tools/hexcheck.py --pack 0x00xxxxxx --exe local/hexplore.exe --out local/packs/00xxxxxx
   ```

3. **Disasm** the target function locally to study its control flow, calling convention, stack frame, globals, and callees:
   ```bash
   uv run python tools/hexcheck.py --disasm 0x00xxxxxx --exe local/hexplore.exe
   ```
   Never commit disassembly output, pack files, or raw bytes.

4. **Write C/C++** in the staging file (`src/staging/fun_<addr>.cpp`):
   - Include shared headers (`"hexplore_types.h"`, `"hexplore_globals.h"`, `"hexplore_funcs.h"`) rather than redefining types (`Q5`).
   - Add `// @hexplore 0x00xxxxxx` and `// src: EXE 0x00xxxxxx` (or `CRT_LIB` / `COMMUNITY` / `GUESS`) above the function (`Q9`).
   - Avoid decompiler leftovers (`Q3`), raw struct byte offsets (`Q4`), duplicate symbol bindings (`Q6`), and fakematches / unannotated inline asm (`Q7`).

5. **Check with `hexcheck`**:
   ```bash
   uv run python tools/hexcheck.py src/staging/fun_00xxxxxx.cpp --pack local/packs/00xxxxxx --exe local/hexplore.exe
   ```
   Iterate until the function matches byte-for-byte with clean quality checks.

6. **Submit or give up**:
   - On a clean byte-exact match:
     ```bash
     uv run python tools/swarm_queue.py submit --claim <claim-id> --source src/staging/fun_00xxxxxx.cpp --exe local/hexplore.exe --pack local/packs/00xxxxxx
     ```
   - If stalled after focused attempts (compiler quirk, missing type/global, unmapped inline asm, or flag mismatch):
     ```bash
     uv run python tools/swarm_queue.py giveup --claim <claim-id> --category <category> --reason "<concise diagnosis>" --best-code <path>
     ```
     Include structured notes with `category`, `reason`, and `best_code` so the next worker or human can unblock it immediately.

## Debugging workflow

1. **Read the aligned `original | yours` Capstone diff** emitted by `hexcheck.py`.
2. **Fix the FIRST differing instruction first.** Early differences (prologue, calling convention, frame pointer, stack slot order, signed vs unsigned comparison, or loop layout) cascade into dozens of downstream mismatches. Do not chase later instructions until the first divergence disappears.
3. **Check instruction shape before micro-tweaking expressions:**
   - Calling convention (`__cdecl`, `__stdcall`, `__fastcall`, `__thiscall`).
   - Integer width and signedness (`s8`/`u8`, `s16`/`u16`, `s32`/`u32`, `s64`/`u64`).
   - Local declaration order and variable reuse (affects stack layout and register allocation).
   - `if`/`else` vs `switch` vs ternary and `for` vs `while` vs `do`/`while` control flow.
   - Constant folding, shift vs multiply/divide, and pointer vs array indexing.
4. **Verify compiler flags (`accept_also`)**: Confirm whether the unit matches under the primary flag set or an accepted alternate flag set declared in the build/pack config (`accept_also`). Do not silently invent unsupported flags or edit `build/units.json` to force a pass.

## Hard safety rules

- **Never commit** `local/`, `.exe`, `.dll`, `.obj`, `.lib`, `.pdb`, `.idb`, `.i64`, `.bnnd`, raw disassembly, packs, or copyrighted game bytes.
- **Never weaken `build/units.json`** (do not drop functions, shrink byte counts, loosen expectations, or alter target hashes to make checks pass).
- **Never edit `tools/` or `.github/`** during matching tasks. If you hit a harness bug, stop and report it instead of patching the checker.
- **Never run `git init`, `git clone`, or `git worktree`** inside Nextcloud-synced folders.
- **Never bypass `build/standards.json` rules** with unannotated inline asm or volatile register-steering fakematches. Use `// RULE-EXCEPTION: <rule>, <reason>` or `// ORIGINAL-ASM: <evidence>` only when genuinely justified and documented.
- **Stop and `giveup` when stalled.** Do not loop endlessly rewriting the same failing function. Record `category`, `reason`, and `best_code` clearly and move on.

## Verification & naming discipline

- **Honest naming:** If a function's purpose is genuinely unclear from its code, strings, imports, and callers, keep the honest placeholder name `FUN_00xxxxxx` with `// @hexplore 0x00xxxxxx` and `// src: EXE 0x00xxxxxx`. **Never invent misleading names** just to look complete or silence `Q9`.
- **When you do know the name:** Check `build/symbols.json` and `include/hexplore_funcs.h` first to preserve uniqueness (`Q6`), then use a concise, accurate `snake_case` or subsystem-matching name with the proper `// src:` provenance tag (`EXE`, `CRT_LIB`, `COMMUNITY`, or `GUESS`).
- **Rule compliance:** Before submitting, verify there are no `Q3`, `Q4`, `Q5`, `Q6`, or `Q7` violations against [`build/standards.json`](build/standards.json).
- **Global verification (after graduating or batching units):**
  ```bash
  uv run python tools/build_and_match.py --image local/hexplore.exe
  uv run python tools/compare_builds.py plan origin/main HEAD --out local/plan.json
  uv run python tools/compare_builds.py report --plan local/plan.json
  uv run pytest
  ```
