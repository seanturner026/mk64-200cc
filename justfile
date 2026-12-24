set quiet

[private]
default:
    just --list --alias-style left --list-heading ''

# N64Recomp commit RecompModTool is built from; rerun `just setup` after bumping it.
n64recomp_sha := "598ce2080004a5672d604dceadbda436045307b7"
n64recomp := ".n64recomp"

# Apple clang can't target MIPS, so macOS uses Homebrew's llvm and lld.
mips_cc := env("CC", if os() == "macos" { "/opt/homebrew/opt/llvm/bin/clang" } else { "clang" })
mips_ld := env("LD", if os() == "macos" { "/opt/homebrew/opt/lld/bin/ld.lld" } else { "ld.lld" })

# build
# ------------------------------------------------------------------------------
alias b := build
[doc("Build the mod into build/mk64_200cc.nrm")]
[group("build")]
build:
    make -j "{{ num_cpus() }}" CC="{{ mips_cc }}" LD="{{ mips_ld }}"
    "{{ n64recomp }}/build/RecompModTool" mod.toml build

[doc("Fetch submodules and build RecompModTool; rerun after bumping the N64Recomp pin")]
[group("build")]
setup:
    #!/usr/bin/env bash
    set -euo pipefail
    git submodule update --init
    if [[ ! -d "{{ n64recomp }}/.git" ]]; then
        git clone --quiet https://github.com/N64Recomp/N64Recomp.git "{{ n64recomp }}"
    fi
    git -C "{{ n64recomp }}" fetch --quiet origin "{{ n64recomp_sha }}"
    git -C "{{ n64recomp }}" checkout --quiet "{{ n64recomp_sha }}"
    git -C "{{ n64recomp }}" submodule update --quiet --init --recursive
    cmake -S "{{ n64recomp }}" -B "{{ n64recomp }}/build" -DCMAKE_BUILD_TYPE=Release
    cmake --build "{{ n64recomp }}/build" --target RecompModTool -j "{{ num_cpus() }}"

[doc("Delete build output")]
[group("build")]
clean:
    make clean
