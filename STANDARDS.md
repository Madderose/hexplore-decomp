# Code Quality Standards

This document is the human-readable companion to [`build/standards.json`](build/standards.json) (version `1.0.0`), modeled on `f3_decomp` and `f4_decomp`. All code committed under `src/staging/` and `src/game/` must satisfy these rules.

## The Two Laws

1. **The bytes win.** A candidate function is not matched unless it compiles under the target toolchain and flags to the exact target machine code (accounting only for declared relocations).
2. **Identical bytes alone are not a match.** Byte-exact output produced by decompiler dumps, raw pointer arithmetic, duplicate type definitions, conflicting symbol bindings, or unannotated assembly/compiler-steering hacks is rejected. The repository aims to be readable, maintainable C/C++ source code.

## Rule summary

Rules come from [`build/standards.json`](build/standards.json):

| ID | Kind | Title |
| --- | --- | --- |
| `Q3` | `refuse` | No decompiler leftovers |
| `Q4` | `refuse` | Fields by name |
| `Q5` | `refuse` | Shared types only |
| `Q6` | `refuse` | One name, one address, one definition |
| `Q7` | `refuse` | No fakematches or unannotated inline assembly |
| `Q9` | `flag` | Real names with provenance tags |

- **`refuse`**: Blocks submission/CI until fixed or justified with an approved escape hatch.
- **`flag`**: Accepted during staging, but tracked as open naming/annotation cleanup before final graduation.

---

## Q3 — No decompiler leftovers (`refuse`)

> Do not leave raw decompiler types, helper macros, or generated placeholder variable names such as `undefined1/2/4/8`, `CONCAT`, `SUB`, `ZEXT`, `SEXT`, `param_N`, `uVar/iVar/fVar/pVarN`, `local_<hex>`, or `in_<REG>`. Ordinary variable names such as `local_count` or `in_out_count` are allowed.
>
> **Fix:** Use real C/C++ types from `include/` and give every parameter and local a descriptive name.

**Bad:**
```c
undefined4 example_add(int param_1, undefined4 param_2)
{
    int iVar1;
    uint uVar2;
    int local_10;

    iVar1 = param_1 + (int)param_2;
    uVar2 = ZEXT14((unsigned char)iVar1);
    local_10 = (int)uVar2;
    return (undefined4)local_10;
}
```

**Good:**
```c
u32 example_add(s32 base_value, u32 delta)
{
    s32 sum = base_value + (s32)delta;
    u32 low_byte = (u32)(u8)sum;
    return low_byte;
}
```

---

## Q4 — Fields by name (`refuse`)

> Do not access struct or class members via raw pointer offset arithmetic such as `*(type*)((char*)ptr + 0x...)` unless annotated with `// RULE-EXCEPTION: Q4`.
>
> **Fix:** Declare and use named struct/class fields in `include/` instead of raw byte offsets.

**Bad:**
```c
s32 read_item_count(void* container)
{
    return *(s32*)((char*)container + 0x18);
}
```

**Good:**
```c
/* Declared in a shared header under include/ */
struct ExampleContainer {
    u8 header[0x18];
    s32 item_count;
};

s32 read_item_count(const struct ExampleContainer* container)
{
    return container->item_count;
}
```

If an offset genuinely cannot yet be mapped cleanly to a named field, annotate that exact line with `// RULE-EXCEPTION: Q4, <reason>` (see [Escape hatches](#escape-hatches)).

---

## Q5 — Shared types only (`refuse`)

> Do not privately redefine structs, classes, unions, or enums that are already defined in `include/`.
>
> **Fix:** Include the shared header from `include/` instead of redefining the type locally.

**Bad:**
```c
/* In src/staging/fun_example.cpp — duplicates a struct already in include/ */
struct ExampleHeader {
    u32 magic;
    u32 version;
};

u32 get_version(const struct ExampleHeader* hdr)
{
    return hdr->version;
}
```

**Good:**
```c
#include "hexplore_types.h"
#include "example_header.h" /* defines struct ExampleHeader */

u32 get_version(const struct ExampleHeader* hdr)
{
    return hdr->version;
}
```

---

## Q6 — One name, one address, one definition (`refuse`)

> Every function or global symbol name must bind to exactly one address across `build/symbols.json` and `build/units.json`.
>
> **Fix:** Use the existing bound name for that address, or choose a unique name.

**Bad:**
```json
{
  "functions": {
    "0x00401000": "reset_state",
    "0x00402000": "reset_state"
  }
}
```

**Good:**
```json
{
  "functions": {
    "0x00401000": "reset_render_state",
    "0x00402000": "reset_audio_state"
  }
}
```

Do not define two translation units that both emit the same symbol name, and do not rename a symbol in C/C++ without updating its binding in `build/symbols.json` / `build/units.json` and `include/`.

---

## Q7 — No fakematches or unannotated inline assembly (`refuse`)

> Do not use `__asm`, `_asm`, or `asm(...)` blocks unless annotated with `// ORIGINAL-ASM:` or `// RULE-EXCEPTION: Q7`. Do not use volatile register-steering tricks or dummy steering blocks unless annotated with `// RULE-EXCEPTION: Q7`.
>
> **Fix:** Rewrite the logic in idiomatic C/C++ that matches the compiler output, or document a verified exception.

**Bad:**
```c
s32 clamp_positive(s32 value)
{
    volatile s32 dummy = value;
    __asm {
        mov eax, dummy
        test eax, eax
        jge done
        xor eax, eax
    done:
        mov dummy, eax
    }
    return dummy;
}
```

**Good:**
```c
s32 clamp_positive(s32 value)
{
    if (value < 0) {
        return 0;
    }
    return value;
}
```

---

## Q9 — Real names with provenance tags (`flag`)

> Functions should carry a `// @hexplore 0xADDR` annotation and a provenance comment (`// src: EXE|CRT_LIB|COMMUNITY|GUESS`). Placeholder names such as `FUN_00xxxxxx` are accepted during staging but flagged as open naming work.
>
> **Fix:** Add `// @hexplore 0xADDR` and `// src: <source>` above the function definition and replace `FUN_` placeholders once identified.

**Flagged (missing annotation and placeholder name):**
```c
s32 FUN_00401000(s32 count)
{
    return count * 2;
}
```

**Good (staging — honest placeholder, annotated):**
```c
// @hexplore 0x00401000
// src: EXE 0x00401000
s32 FUN_00401000(s32 count)
{
    return count * 2;
}
```

**Good (identified and named):**
```c
// @hexplore 0x00401000
// src: EXE 0x00401000
s32 double_entry_count(s32 count)
{
    return count * 2;
}
```

Never invent a misleading name just to silence `Q9`. An honest `FUN_00xxxxxx` with `// src: EXE 0x00xxxxxx` is always better than a confident wrong guess.

---

## Escape hatches

Use escape hatches sparingly, on the specific line or block that needs them, and always include a concrete technical reason:

1. **`// RULE-EXCEPTION: <rule>, <reason>`**
   Documents an intentional, reviewed exception to a specific quality rule (`Q3`, `Q4`, `Q5`, `Q6`, `Q7`, or `Q9`).
   ```c
   // RULE-EXCEPTION: Q4, unmapped tail field inside variable-length record header
   u32 raw_flags = *(u32*)((char*)record + 0x2C);
   ```

2. **`// ORIGINAL-ASM: <evidence>`**
   Used for `Q7` when a function genuinely originated from inline assembly or a hand-written assembly stub in the original binary (for example, `cpuid`, `rdtsc`, low-level port/FPU helpers, or CRT thunks). State the evidence clearly.
   ```c
   // ORIGINAL-ASM: verified hand-written x86 prologue/epilogue and non-compiler instruction sequence in CRT stub
   __asm {
       /* ... */
   }
   ```
