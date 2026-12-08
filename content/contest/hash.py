#!/usr/bin/env python3
"""Print the cumulative hashes shown in the notebook's code listings."""

import argparse
import hashlib
import os
import re
import subprocess
import sys


def prefix_hashes(source):
    lines = source.removesuffix('\n').split('\n') if source else []
    # Keep removed pragmas as blank lines so cpp's line markers still align.
    code = '\n'.join('' if '#pragma GCC target' in line else line
                     for line in lines)
    cpp = os.environ.get('KACTL_CPP', 'cpp')
    result = subprocess.run([cpp, '-dD', '-fpreprocessed', '-undef'],
                            input=code.encode(), stdout=subprocess.PIPE,
                            check=True)
    chunks = []
    for line in result.stdout.split(b'\n')[:-1]:
        marker = re.fullmatch(rb'# (\d+) "<stdin>"(?: \d+)*', line)
        if marker:
            start = int(marker[1]) - 1
            if start < len(chunks):
                raise ValueError("Explicit line directives are not supported.")
            chunks.extend([b''] * (start-len(chunks)))
        else:
            chunks.append(line.translate(None, b' \t\r\v\f'))
    if len(chunks) > len(lines):
        raise ValueError("Could not align hashes with source lines.")
    chunks.extend([b''] * (len(lines)-len(chunks)))
    digest = hashlib.md5()
    hashes = []
    for chunk in chunks:
        digest.update(chunk)
        hashes.append(digest.hexdigest())
    return hashes, digest.hexdigest()[:6]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", nargs="?", type=argparse.FileType("r"),
                        default=sys.stdin, help="one typed C++ snippet")
    args = parser.parse_args()
    try:
        hashes, _ = prefix_hashes(args.file.read())
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        parser.exit(1, f"Could not hash source: {err}\n")
    for i, digest in enumerate(hashes, 1):
        print(f"{i:4d} {digest[:2]}")


if __name__ == "__main__":
    main()
