"""Canonical function span sizing for PE32 executables."""

from __future__ import annotations

from bisect import bisect_left
import json
from pathlib import Path
from typing import Any, Iterable

SIZE_BASIS = (
    "function entry to next entry in the same section, or containing section "
    "file-backed end, minus trailing 0xCC/0x90 padding; includes switch tables "
    "and inline data"
)


def address_number(value: int | str) -> int:
    """Convert an integer or hexadecimal string address into an int."""
    if isinstance(value, bool):
        raise ValueError(f"Invalid address value: {value!r}")
    if isinstance(value, int):
        return value
    if isinstance(value, str):
        text = value.strip()
        if not text:
            raise ValueError("Address string must not be empty")
        return int(text, 16)
    raise ValueError(f"Unsupported address type: {type(value).__name__}")


def _file_backed_size(virtual_size: int, raw_size: int) -> int:
    """Return the file-backed byte extent of a PE section."""
    if virtual_size:
        return min(virtual_size, raw_size)
    return raw_size


class FunctionSpans:
    """Compute canonical byte sizes for functions in a PE image."""

    def __init__(self, pe: Any, entries: Iterable[int | str | dict[str, Any]]):
        self.pe = pe
        addresses: set[int] = set()
        for entry in entries:
            if isinstance(entry, dict):
                addresses.add(address_number(entry["address"]))
            else:
                addresses.add(address_number(entry))
        self.entries: list[int] = sorted(addresses)
        self._cache: dict[int, int] = {}

    @classmethod
    def from_index(cls, pe: Any, index: str | Path) -> "FunctionSpans":
        """Load function entries from a JSON index file."""
        data = json.loads(Path(index).read_text(encoding="utf-8"))
        if isinstance(data, list):
            entries = data
        elif isinstance(data, dict) and "entries" in data:
            entries = data["entries"]
        elif isinstance(data, dict) and "functions" in data:
            entries = data["functions"]
        else:
            raise ValueError(f"Unsupported function index format in {index}")
        return cls(pe, entries)

    def size(self, address: int | str) -> int:
        """Return canonical trimmed byte size for the function at ``address``."""
        addr = address_number(address)
        if addr in self._cache:
            return self._cache[addr]

        idx = bisect_left(self.entries, addr)
        if idx >= len(self.entries) or self.entries[idx] != addr:
            raise ValueError(f"Function address 0x{addr:08x} not found in index")

        rva = addr - self.pe.base
        section_end_rva: int | None = None
        for sec_rva, virtual_size, raw_size, _raw in self.pe.sections:
            file_span = _file_backed_size(virtual_size, raw_size)
            if sec_rva <= rva < sec_rva + file_span:
                section_end_rva = sec_rva + file_span
                break

        if section_end_rva is None:
            raise ValueError(
                f"Function address 0x{addr:08x} is outside all file-backed PE sections"
            )

        end_addr = self.pe.base + section_end_rva
        if idx + 1 < len(self.entries) and self.entries[idx + 1] < end_addr:
            end_addr = self.entries[idx + 1]

        raw = self.pe.read(addr, end_addr - addr)
        trimmed = raw.rstrip(b"\xcc\x90")
        if not trimmed:
            raise ValueError(f"Function at 0x{addr:08x} consists entirely of padding")

        span = len(trimmed)
        self._cache[addr] = span
        return span
