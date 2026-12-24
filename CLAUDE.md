# mk64-200cc

A Mario Kart 64: Recompiled mod that adds a 200cc option to Grand Prix and Versus. Built from
[MK64RecompModTemplate](https://github.com/sonicdcer/MK64RecompModTemplate).

## Keep this file current

This file is the project's memory. In the same commit as the change, update it when you:

- change something it describes (a file, hook, build step, or the release process);
- learn something non-obvious the hard way (a crash cause, a tool limitation, a decomp quirk);
- find a statement here that's wrong: fix or delete it rather than working around it.

Keep entries short and factual. Don't record what the code or git history already says plainly.

## Layout

- `src/cc200.c`: menu entry, selection, label drawing, results-screen hooks, top-speed scaling, trophy-save skip.
- `src/shells.c`: patched shell movement so shells scale with 200cc speed.
- `src/assets/label_200cc.inc.c`: generated "200cc" label texture; regenerate with `tools/label_200cc.py` (its docstring has the steps).
- `mod.toml`: manifest and the `speed_multiplier` config option.
- `mk64/`, `MarioKart64RecompSyms/`: submodules (decomp headers, recomp symbols). Init with plain `git submodule update --init`; recursive isn't needed.

## Design

- 200cc runs as `gCCSelection = CC_150` plus the mod's `sIs200cc` flag. Many tables are indexed by `gCCSelection`
  (top speeds with Battle at index 4, CPU tables in ROM, GP points), so a new CC value would mean patching them all.
- The menu entry sits after Extra, or after 150cc while Extra is locked; the mod bumps the cursor-limit tables at init.
- `render_menus` is already patched by the recomp, so the mod hooks it rather than patching it.
- Human karts are clamped per frame to `gKartTopSpeedTable`, so that's scaled along with `player->topSpeed`. CPU karts aren't clamped.
- Keep the `speed_multiplier` default at 1.25: players who never moved the slider would silently get a different 200cc.
- 200cc trophies aren't saved: trophies are stored per CC and 200cc has no slot.

## Gotchas

- Segmented addresses (`0x02xxxxxx`, e.g. `D_02007728`) must be written as literals: RecompModTool can't relocate
  references to segmented symbols, and the game crashes in RT64 when the display list runs.
- `RECOMP_HOOK_RETURN` functions take no arguments; stash what you need in the matching `RECOMP_HOOK`.
- Patched function bodies are copied from the decomp in `mk64/`; mark changed lines with `// Changed.`
- Replace the `.nrm` in the game's mods folder only while the game is closed.

## Build

Steps are in README.md; keep them current there. CI runs the same `just` recipes.

## Release

1. Bump `version` in `mod.toml` and merge.
2. Publish a GitHub release with tag `v<version>` (or push the tag). `.github/workflows/release.yaml` builds on Linux and
   attaches `mk64_200cc.nrm`, creating the release if it doesn't exist. It refuses tags that don't match `mod.toml`.

## Not done yet

- Later screens (`menu_items.c` draws of `D_800E8294[gCCSelection]`) still show the 150cc image in 200cc.
- The 200cc cup select shows the 150cc trophies.
- Versus and 2-player haven't been tested in game.
