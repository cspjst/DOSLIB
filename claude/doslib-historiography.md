# DOSLIB historiography

Why DOSLIB is the way it is: what was considered, what the measurements said, and who decided. Chapters run in date order; times are GMT. Earlier chapters are only changed to correct facts.

DOSLIB wraps the DOS INT 21h API (files, memory, errors, system services) in C99 and 8086 asm under Open Watcom. MEMLIB vendors it.

---

## 1. From submodule to standalone library (Mar–Dec 2026, reconstruction)

*Reconstructed by Claude on 24 Dec 2026 from the git log, the README and the notes; no session discussed these decisions. Who decided is inferred from who committed.*

### 1.1 Origins
- Some headers carry copyright from 2024, and the README banner says 2024. The repo starts on 21 Mar 2026, the same day as BIOSLIB, and "unify file services after 3 yrs" (8 Sep) says the file services go back further still.
- The README points to BIOSLIB for the motive: HelpPC, and 8086 asm "like it was 1986".

### 1.2 BIOSLIB as a submodule (Mar–Sep 2026)
- From 22 Mar BIOSLIB was a git submodule, synced by hand many times ("Sync BIOSLIB submodule", "subpull", "Switch bioslib to SSH" on 18 Apr).
- **Mar–Jun:** file and memory services, date and time (26 Mar), the memory control block `dos_mcb_t` and the undocumented "get MCB" and "get invars" calls (3–4 Apr), the DTA and file find (22 May), error messages (24 May, moved into a .c on 7 Jun), file size (27 Jun).
- **8 Sep:** the test build switched to the small model, with far pointers for `dos_address_t` so it works there. These two commits carry a Claude trailer, before the commit rules existed (notes, "Legacy").

### 1.3 Standalone, versioned (Nov 2026)
- **7–9 Nov:** the submodule instructions were removed, DOSLIB built as its own library, DOS.lib, and `.gitmodules` deleted on 9 Nov. DOSLIB now has no dependencies.
- **10–11 Nov:** version 0.8.5, the README version from CMake, the version API, and the published `include/` and `lib/` via `transfer.sh`.
- **5 Dec:** function signatures changed for far pointers. **10 Dec:** DOS.lib and TEST.exe rebuilt on Linux.

### 1.4 Working with Claude (13 Dec 2026 on)
- The agreement and `claude/` folder arrived on 13 Dec; 20 and 24 Dec brought agreement updates only.

**What it adds up to:** DOSLIB dropped its BIOSLIB submodule for a standalone build in November, the same move every RETROLIB library made: each builds on its own, from vendored copies or none.

**Sources:** DOSLIB git log (21 Mar–24 Dec 2026); README.md.in; `transfer.sh`; `claude/doslib-notes.md`.
