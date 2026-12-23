"""Shell command replacements used by native make-based code generation."""

import glob
import os
import shutil
import sys
from pathlib import Path


def mkdir_p(paths):
    """Replacement for: mkdir -p <path>."""
    for path in paths:
        Path(path).mkdir(parents=True, exist_ok=True)


def rm_rf(patterns):
    """Replacement for: rm -rf <paths>."""
    for pattern in patterns:
        for path in glob.glob(pattern):
            if os.path.isdir(path):
                shutil.rmtree(path, ignore_errors=True)
            elif os.path.exists(path):
                os.remove(path)


def touch(paths):
    """Replacement for: touch <file>."""
    for path in paths:
        Path(path).touch()


def main():
    commands = {
        "mkdir-p": mkdir_p,
        "rm-rf": rm_rf,
        "touch": touch,
    }

    if len(sys.argv) < 2 or sys.argv[1] not in commands:
        command_list = ", ".join(sorted(commands))
        sys.stderr.write("Usage: ShellCommandHelpers.py <{}> <args...>\n".format(command_list))
        return 2

    commands[sys.argv[1]](sys.argv[2:])
    return 0


if __name__ == "__main__":
    sys.exit(main())
