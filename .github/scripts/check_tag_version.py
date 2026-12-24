#!/usr/bin/env python3
"""Fails unless the given tag is "v" plus the manifest version in mod.toml."""

import sys
import tomllib


def main() -> int:
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <tag>", file=sys.stderr)
        return 2
    tag = sys.argv[1]

    with open("mod.toml", "rb") as f:
        version = tomllib.load(f)["manifest"]["version"]

    if tag != f"v{version}":
        print(f"Tag {tag} doesn't match mod.toml version {version}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
