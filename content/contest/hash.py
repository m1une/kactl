#!/usr/bin/env python3
"""Print the cumulative hashes shown in the notebook's code listings."""

import argparse
import hashlib
import io
import os
import re
import subprocess
import sys
import tokenize


def cpp_chunks(lines):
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
    return chunks


def python_chunks(source, count):
    chunks = [bytearray() for _ in range(count)]
    ignored = {tokenize.COMMENT, tokenize.NL, tokenize.ENDMARKER}
    for token in tokenize.generate_tokens(io.StringIO(source).readline):
        if token.type in ignored:
            continue
        # Preserve logical line ends and block structure, not indent width.
        text = {tokenize.INDENT: '>', tokenize.DEDENT: '<',
                tokenize.NEWLINE: ';'}.get(token.type, token.string)
        kind = tokenize.tok_name[token.type].encode()
        for i, piece in enumerate(text.splitlines(keepends=True),
                                  token.start[0]-1):
            if i >= count:
                break
            chunks[i].extend(kind + b':' + piece.encode() + b'\0')
    return chunks


def prefix_hashes(source, python=False):
    lines = source.removesuffix('\n').split('\n') if source else []
    chunks = python_chunks(source, len(lines)) if python else cpp_chunks(lines)
    digest = hashlib.md5()
    hashes = []
    for chunk in chunks:
        digest.update(chunk)
        hashes.append(digest.hexdigest())
    return hashes, digest.hexdigest()[:6]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", nargs="?", type=argparse.FileType("r"),
                        default=sys.stdin, help="one typed C++ or Python snippet")
    parser.add_argument("--python", action="store_true", help="Python stdin")
    args = parser.parse_args()
    try:
        python = args.python or args.file.name.endswith(".py")
        hashes, _ = prefix_hashes(args.file.read(), python)
    except (OSError, ValueError, subprocess.CalledProcessError,
            SyntaxError, tokenize.TokenError) as err:
        parser.exit(1, f"Could not hash source: {err}\n")
    for i, digest in enumerate(hashes, 1):
        print(f"{i:4d} {digest[:2]}")


if __name__ == "__main__":
    main()
