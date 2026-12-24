# 200cc for Mario Kart 64: Recompiled

Adds a 200cc option to Grand Prix and Versus in [Mario Kart 64: Recompiled](https://github.com/sonicdcer/MarioKart64Recomp).

- 200cc appears on the CC menu after the other options, with no unlock needed.
- Karts, CPU racers, and shells all speed up together.
- Top speed is configurable in the mod menu ("200cc Speed Multiplier", 1.0x to 2.0x of 150cc, default 1.25x).
- 200cc Grand Prix trophies aren't saved, so your 150cc trophies are never overwritten.

## Install

Download `mk64_200cc.nrm` from [Releases](../../releases) and, with the game closed, put it in the game's `mods` folder.

## Building

Needs `just`, `make`, `cmake`, and clang + lld with MIPS support (on macOS, Homebrew's `llvm` and `lld`; Apple clang won't work).

```sh
just setup   # once: fetches submodules and builds RecompModTool
just build   # writes build/mk64_200cc.nrm
```

Based on [MK64RecompModTemplate](https://github.com/sonicdcer/MK64RecompModTemplate).
