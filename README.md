<img src="assets/icon.svg" width="64" height="64" alt="">

# hexplore-decomp

A clean-room, byte-exact matching decompilation harness for **Hexplore (1998, PC)**, modeled on [`momusdigital/fnv_decomp`](https://github.com/momusdigital/fnv_decomp), [`momusdigital/f4_decomp`](https://github.com/momusdigital/f4_decomp), and [`momusdigital/f3_decomp`](https://github.com/momusdigital/f3_decomp).

Maintained by [Madderose](https://github.com/Madderose). If this project is useful to you, you can support it on [Ko-fi](https://ko-fi.com/madderose).

## What this project is and is not

**This project is:**
- A research, modding, and software-preservation workspace for reconstructing readable C/C++ source code that compiles back to the exact machine-code bytes of the original retail Windows executable.
- A reproducible verification harness (PE analysis, function packing, compiler invocation, Capstone diffing, queue management, and quality linting).

**This project is not:**
- A distribution of Hexplore, its executable, DLLs, assets, audio, textures, data files, raw disassembly, or copyrightable bytes.
- A crack, bypass, or playable download. **You must supply your own legally owned copy** of Hexplore (1998) PC and place its executable under the gitignored `local/` directory.

## Target executable details

Analysis of the GOG v1.0 release (`Hexplore V1.0.0.0`, PE timestamp `1998-04-21T12:29:44Z`, `ImageBase 0x00400000`, `EntryPoint 0x0042bde0`) confirms:
- **Compiler:** Microsoft Visual C++ 4.1 (PE linker version `3.10`, statically linked CRT, no Rich header).
- **Executable sections:** `.text` holds the unpacked x86 game code (`201,728` bytes, `715` discovered functions including `5` thunks). The GOG build also carries a leftover `.cms_t` section (`44,544` bytes raw) from a removed wrapper stub; exclude it during analysis with `--exclude-section .cms_t`.
- **DirectX and multimedia imports:** `DDRAW.dll`, `DSOUND.dll`, and `smackw32.dll`.

## Repository layout

| Path | Purpose |
| --- | --- |
| `src/staging/` | Newly matched single-function translation units (`fun_<addr>.cpp`) emitted by the queue workflow before subsystem grouping. |
| `src/game/` | Curated subsystem translation units (`filedb`, `graphics`, `sound`, `input`, `engine`, etc.) promoted from `src/staging/`. |
| `include/` | Shared C89/C++98-compatible headers (`hexplore_types.h`, `hexplore_globals.h`, `hexplore_funcs.h`, and subsystem headers). |
| `build/` | Checked-in declarative metadata: `units.json`, `symbols.json`, `function_index.json`, `image_check.json`, and `standards.json`. |
| `tools/` | Python harness scripts (`analyze_exe.py`, `hexcheck.py`, `build_and_match.py`, `compare_builds.py`, `swarm_queue.py`, etc.). |
| `tests/` | Unit and harness tests executed via `pytest`. |
| `.github/` | Continuous integration workflows (syntax/standards checks and, where configured, matching verification). |
| `local/` | **Gitignored.** Your legally owned `hexplore.exe`, analysis reports, disassembly packs, scratch builds, and queue state. Never commit anything from here. |

## Environment and toolchain setup

### 1. Python environment (3.10+)

Dependencies (`capstone`, `pefile`, and dev dependency `pytest`) are declared in [`pyproject.toml`](pyproject.toml).

```bash
uv sync
```

Run the test suite to verify the Python environment:

```bash
uv run pytest
```

### 2. Linux Wine and archive extraction tools

On Linux hosts, the original Windows x86 compilers (MSVC / Watcom) run under Wine with a 32-bit prefix (`WINEARCH=win32`). Install `wine`, `wine32`, `wine64`, `7zip`, `cabextract`, and `msitools` using your distribution's package manager (for example, `apt install wine wine64 wine32 7zip cabextract msitools` on Debian after enabling `i386` multiarch).

### 3. Compiler and Wine environment variables

Configure the compiler roots for whichever toolchain matches your target build of Hexplore:

| Environment variable | Purpose |
| --- | --- |
| `HEXPLORE_MSVC4_ROOT` | Root directory of a local Microsoft Visual C++ 4.x installation (default preset `msvc4`, matching Hexplore's linker `3.10`). |
| `HEXPLORE_MSVC5_ROOT` | Root directory of a local Microsoft Visual C++ 5.0 installation. |
| `HEXPLORE_MSVC6_ROOT` | Root directory of a local Microsoft Visual C++ 6.0 installation. |
| `HEXPLORE_MSVC71_ROOT` | Root directory of a local Microsoft Visual C++ 7.1 (2003) installation. |
| `HEXPLORE_MSVC8_ROOT` | Root directory of a local Microsoft Visual C++ 8.0 (2005) installation. |
| `HEXPLORE_MSVC9_ROOT` | Root directory of a local Microsoft Visual C++ 9.0 (2008) installation. |
| `HEXPLORE_WATCOM_ROOT` | Root directory of a local Watcom / Open Watcom C/C++ installation. |
| `HEXPLORE_COMPILER_ROOT` | Generic fallback compiler root when overriding a single toolchain. |
| `HEXPLORE_WINEPREFIX` | Path to the Wine prefix used to run Windows compilers on Linux (kept outside the repo or under gitignored paths). |

Keep all compiler binaries, installers, and Wine prefixes outside git (and avoid spaces in MSVC 4.x paths).

## End-to-end workflow

Place your legally owned executable at `local/hexplore.exe`, then run the harness from the repository root:

```bash
# 1. Inspect the PE executable, populate build/ metadata, and write a local report
uv run python tools/analyze_exe.py --exe local/hexplore.exe --exclude-section .cms_t --write-build --report local/analysis_report.md

# 2. Initialize the function-matching work queue from build/ metadata
uv run python tools/swarm_queue.py init

# 3. Extract a self-contained matching pack for one function address
uv run python tools/hexcheck.py --pack 0x00401000 --exe local/hexplore.exe --out local/packs/00401000

# 4. Inspect the target function's disassembly locally (never commit the output)
uv run python tools/hexcheck.py --disasm 0x00401000 --exe local/hexplore.exe

# 5. Compile and byte-compare a candidate C/C++ file against the pack
uv run python tools/hexcheck.py src/staging/fun_00401000.cpp --pack local/packs/00401000 --exe local/hexplore.exe

# 6. Build and verify all units registered in build/units.json
uv run python tools/build_and_match.py --image local/hexplore.exe

# 7. Plan, shard, and report large build-and-match comparisons
uv run python tools/compare_builds.py plan
uv run python tools/compare_builds.py shard
uv run python tools/compare_builds.py report
```

See [`STANDARDS.md`](STANDARDS.md) for the code quality rules enforced across matched functions, and [`AGENTS.md`](AGENTS.md) for the automated swarm loop.

## Provenance tags

Every matched function and global symbol should carry a `// src:` provenance comment indicating where its signature, name, or behavior came from (enforced as rule `Q9` in [`build/standards.json`](build/standards.json)):

| Tag | Meaning |
| --- | --- |
| `EXE` | Derived directly from analyzing the retail `hexplore.exe` binary (address, imports, strings, call graph, or verified bytes). |
| `CRT_LIB` | Standard C/C++ runtime library or compiler helper function identified from compiler libraries/headers. |
| `COMMUNITY` | Informed by documented community research, patches, formats, or public technical notes (cite the source briefly when possible). |
| `GUESS` | Provisional name or signature hypothesis that still needs confirmation from callers, strings, or runtime behavior. |

Example:

```c
// @hexplore 0x00401000
// src: EXE 0x00401000
```

## License and legal notice

All original harness code, documentation, scripts, and clean-room reconstruction metadata in this repository are dedicated to the public domain under the **Creative Commons CC0 1.0 Universal** license. See [`LICENSE`](LICENSE) for the full legal text.

- *Hexplore* and all related names, logos, and trademarks belong to their respective rights holders. This project is not affiliated with or endorsed by them.
- No copyrighted game binaries, assets, raw disassembly, or extracted bytes are stored in this repository.
- **Takedown policy:** If you are a rights holder and believe any file in this repository infringes your rights, please open an issue or contact the repository maintainers directly with the specific file path(s) and basis for the claim. Verified issues will be removed promptly.
