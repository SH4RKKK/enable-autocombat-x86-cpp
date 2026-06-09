# enable-autocombat-x86-cpp

A 32-bit DLL that enables an autocombat mechanic when injected into a running process.
Uses a trampoline hook to patch the target function and force a fixed return value.

**Written:** June 2021  
**Language:** C++ (MSVC, x86)

## Notes

- The target address is cleared in this release, set `ACX86Address` to the correct value before use
- Unloads itself when NUMPAD9 is pressed
