#!/usr/bin/env python3
# encoding: utf-8

# Source code preprocessor for KACTL build process.
# License: CC0

import sys
import getopt
import io
import keyword
from pathlib import Path
import re
import subprocess
import tokenize

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "contest"))
from hash import prefix_hashes


def escape(input):
    input = input.replace('<', r'\ensuremath{<}')
    input = input.replace('>', r'\ensuremath{>}')
    return input

def pathescape(input):
    input = input.replace('\\', r'\\')
    input = input.replace('_', r'\_')
    input = escape(input)
    return input

def codeescape(input):
    input = input.replace('_', r'\_')
    input = input.replace('\n', '\\\\\n')
    input = input.replace('{', r'\{')
    input = input.replace('}', r'\}')
    input = input.replace('^', r'\ensuremath{\hat{\;}}')
    input = escape(input)
    return input

def ordoescape(input, esc=True):
    if esc:
        input = escape(input)
    start = input.find("O(")
    if start >= 0:
        bracketcount = 1
        end = start+1
        while end+1<len(input) and bracketcount>0:
            end = end + 1
            if input[end] == '(':
                bracketcount = bracketcount + 1
            elif input[end] == ')':
                bracketcount = bracketcount - 1
        if bracketcount == 0:
            return r"%s\bigo{%s}%s" % (input[:start], input[start+2:end], ordoescape(input[end+1:], False))
    return input

def addref(caption, outstream):
    caption = pathescape(caption).strip()
    print(r"\kactlref{%s}" % caption, file=outstream)
    with open('header.tmp', 'a') as f:
        f.write(caption + "\n")

COMMENT_TYPES = [
    ('/**', '*/'),
    ("'''", "'''"),
    ('"""', '"""'),
]

CXX_IDENTIFIER = r'[A-Za-z_][A-Za-z_0-9]*'
CXX_NON_CODE = re.compile(
    r'//(?:\\\n|[^\n])*|/\*[\s\S]*?\*/|'
    r'R"([^ ()\\\t\r\n]{0,16})\([\s\S]*?\)\1"|'
    r'"(?:\\[\s\S]|[^"\\])*"|'
    r"(?<!\w)(?:u8|[LuU])?'(?:\\[\s\S]|[^'\\])*'"
)
CXX_TYPES = set('''
    auto bool char double float int long short signed unsigned void
    int32_t int64_t size_t uint32_t uint64_t __int128_t __uint128_t
    array bitset deque list map multiset pair priority_queue queue set
    stack string string_view tuple unordered_map unordered_set vector
    ll pii vc vi vll
'''.split())
CXX_CONTROL = set('''
    alignas alignof catch constexpr decltype delete for if new noexcept
    operator requires return sizeof static_assert switch throw typeid while
    const_cast dynamic_cast reinterpret_cast static_cast
'''.split())
PYTHON_TYPES = set('bool bytes dict float int list range set str tuple'.split())

def find_start_comment(source, start=None):
    first = (-1, -1, None)
    for s, e in COMMENT_TYPES:
        i = source.find(s, start)
        if i != -1 and (i < first[0] or first[0] == -1):
            first = (i, i + len(s), e)

    return first

def listing_roles(source, language):
    if language == 'C++':
        code = CXX_NON_CODE.sub(' ', source)
        matches = re.findall(
            rf'\b(?:class|struct|union|enum(?:\s+class)?)\s+({CXX_IDENTIFIER})'
            rf'|\busing\s+({CXX_IDENTIFIER})\s*='
            rf'|\btypedef\s+[^;{{}}\n]*\b({CXX_IDENTIFIER})\s*;', code)
        types = CXX_TYPES | {name for match in matches for name in match if name}
        calls = set(re.findall(
            rf'\b({CXX_IDENTIFIER})(?:<[A-Za-z_0-9:\s,*&]+>)?\s*\(', code))
        return calls - types - CXX_CONTROL, types
    if language == 'Python':
        tokens = [token for token in tokenize.generate_tokens(io.StringIO(source).readline)
                  if token.type in (tokenize.NAME, tokenize.OP, tokenize.STRING, tokenize.NUMBER)]
        types = PYTHON_TYPES | {nxt.string for token, nxt in zip(tokens, tokens[1:])
                               if token.string == 'class' and re.fullmatch(CXX_IDENTIFIER, nxt.string)}
        calls = {token.string for token, nxt in zip(tokens, tokens[1:])
                 if token.type == tokenize.NAME and nxt.string == '('
                 and not keyword.iskeyword(token.string) and re.fullmatch(CXX_IDENTIFIER, token.string)}
        return calls - types, types
    return set(), set()

def emit_listing(out, source, caption, language, hashes=None):
    style = 'kactlcode'
    if hashes:
        out.append(r'\begingroup')
        out.append(r'\kactlprefixhashes{%s}' % ','.join(h[:2] for h in hashes))
        style = 'prefixhashes'
    functions, types = listing_roles(source, language)
    extra = ''
    for group, names in enumerate((functions, types), 1):
        if names:
            extra += ', emph={[%d]{%s}}' % (group, ','.join(sorted(names)))
    # upLaTeX emits Japanese characters outside listings' token boxes.
    # Route them into the same fitted line as the surrounding ASCII.
    source, count = re.subn(r"[\u3000-\u30ff\u3400-\u9fff\uff00-\uffef]+",
                            lambda m: r"(*@\kactlCJK{%s}@*)" % m[0], source)
    if count:
        extra += r", escapeinside={(*@}{@*)}"
    out.append(r'\begin{lstlisting}[caption={%s}, language=%s, style=%s%s]' %
               (pathescape(caption), language, style, extra))
    out.extend((source, r'\end{lstlisting}'))
    if hashes:
        out.append(r'\endgroup')

def processwithcomments(caption, instream, outstream, listingslang):
    knowncommands = ['Author', 'Date', 'Description', 'Source', 'Time', 'Memory', 'License', 'Status', 'Usage', 'Details']
    requiredcommands = ['Author', 'Description']
    includelist = []
    error = ""
    warning = ""
    # Read lines from source file
    try:
        lines = instream.readlines()
    except:
        error = "Could not read source."
        lines = []
    nlines = list()
    for line in lines:
        if 'exclude-line' in line:
            continue
        if 'include-line' in line:
            line = line.replace('// ', '', 1)
        had_comment = "///" in line
        keep_include = 'keep-include' in line
        # Remove /// comments
        line = line.split("///")[0].rstrip()
        # Remove '#pragma once' lines
        if line == "#pragma once":
            continue
        if had_comment and not line:
            continue
        # Check includes
        include = parse_include(line)
        if include is not None and not keep_include:
            includelist.append(include)
            continue
        nlines.append(line)
    # Remove and process multiline comments
    source = '\n'.join(nlines)
    nsource = ''
    start, start2, end_str = find_start_comment(source)
    end = 0
    commands = {}
    while start >= 0 and not error:
        nsource = nsource.rstrip() + source[end:start]
        end = source.find(end_str, start2)
        if end<start:
            error = "Invalid %s %s comments." % (source[start:start2], end_str)
            break
        comment = source[start2:end].strip()
        end += len(end_str)
        start, start2, end_str = find_start_comment(source, end)

        commentlines = comment.split('\n')
        command = None
        value = ""
        for cline in commentlines:
            allow_command = False
            cline = cline.strip()
            if cline.startswith('*'):
                cline = cline[1:].strip()
                allow_command = True
            ind = cline.find(':')
            if allow_command and ind != -1 and ' ' not in cline[:ind] and cline[0].isalpha() and cline[0].isupper():
                if command:
                    if command not in knowncommands:
                        error = error + "Unknown command: " + command + ". "
                    commands[command] = value.lstrip()
                command = cline[:ind]
                value = cline[ind+1:].strip()
            else:
                value = value + '\n' + cline
        if command:
            if command not in knowncommands:
                error = error + "Unknown command: " + command + ". "
            commands[command] = value.lstrip()
    for rcommand in sorted(set(requiredcommands) - set(commands)):
        error = error + "Missing command: " + rcommand + ". "
    if end>=0:
        nsource = nsource.rstrip() + source[end:]
    nsource = nsource.strip()

    hashes, hsh = None, ''
    if not error and nsource and listingslang in ['C++', 'Java', 'Python']:
        try:
            hashes, hsh = prefix_hashes(nsource, listingslang == 'Python')
            hsh += ', '
        except (OSError, ValueError, subprocess.CalledProcessError,
                SyntaxError, tokenize.TokenError):
            error += "Could not hash source."
    # Produce output
    out = []
    if warning:
        out.append(r"\kactlwarning{%s: %s}" % (caption, warning))
    if error:
        out.append(r"\kactlerror{%s: %s}" % (caption, error))
    else:
        addref(caption, outstream)
        if commands.get("Description"):
            out.append(r"\defdescription{%s}" % escape(commands["Description"]))
        if commands.get("Usage"):
            out.append(r"\defusage{%s}" % codeescape(commands["Usage"]))
        if commands.get("Time"):
            out.append(r"\deftime{%s}" % ordoescape(commands["Time"]))
        if commands.get("Memory"):
            out.append(r"\defmemory{%s}" % ordoescape(commands["Memory"]))
        if includelist:
            out.append(r"\leftcaption{%s}" % pathescape(", ".join(includelist)))
        if nsource:
            out.append(r"\rightcaption{%s%d lines}" % (hsh, len(nsource.split("\n"))))
        emit_listing(out, nsource, caption, listingslang, hashes)

    for line in out:
        print(line, file=outstream)

def processraw(caption, instream, outstream, listingslang = 'raw'):
    try:
        source = instream.read().strip()
        hashes, hsh = None, ''
        if source and listingslang == 'C++':
            hashes, hsh = prefix_hashes(source)
            hsh += ', '
        addref(caption, outstream)
        out = [r"\rightcaption{%s%d lines}" % (hsh, len(source.splitlines()))]
        emit_listing(out, source, caption, listingslang, hashes)
        print('\n'.join(out), file=outstream)
    except:
        print(r"\kactlerror{Could not read source.}", file=outstream)

def processverbatim(caption, instream, outstream):
    try:
        source = instream.read().strip()
        addref(caption, outstream)
        print(r"\rightcaption{%d lines}" % len(source.split("\n")), file=outstream)
        # A Verbatim environment cannot be split between multicolumn columns.
        # Blank-line-separated blocks keep source newlines while allowing the
        # document to choose a column break between blocks.
        for index, block in enumerate(source.split("\n\n")):
            options = r"breaklines=true,breakanywhere=true,fontsize=\footnotesize"
            if index == 0:
                options += r",frame=topline"
            print(r"\begin{Verbatim}[%s]" % options, file=outstream)
            print(block, file=outstream)
            print(r"\end{Verbatim}", file=outstream)
    except:
        print(r"\kactlerror{Could not read source.}", file=outstream)

def parse_include(line):
    line = line.strip()
    if line.startswith("#include"):
        return line[8:].strip()
    return None

def getlang(input):
    return input.rsplit('.',1)[-1]

def getfilename(input):
    return input.rsplit('/',1)[-1]

def print_header(data, outstream):
    parts = data.split('|')
    until = parts[0].strip() or parts[1].strip()
    if not until:
        # Nothing on this page, skip it.
        return
    with open('header.tmp') as f:
        lines = [x.strip() for x in f.readlines()]
    if until not in lines:
        # Nothing new on the page.
        return

    ind = lines.index(until) + 1
    header_length = len("".join(lines[:ind]))
    def adjust(name):
        return name if name.startswith('.') else name.split('.')[0]
    output = r"\enspace{}".join(map(adjust, lines[:ind]))
    font_size = 10
    if header_length > 150:
        font_size = 8
    output = r"\hspace{3mm}\textbf{" + output + "}"
    output = "\\fontsize{%d}{%d}" % (font_size, font_size) + output
    print(output, file=outstream)
    with open('header.tmp', 'w') as f:
        for line in lines[ind:]:
            f.write(line + "\n")

def main():
    language = None
    caption = None
    instream = sys.stdin
    outstream = sys.stdout
    print_header_value = None
    try:
        opts, args = getopt.getopt(sys.argv[1:], "ho:i:l:c:", ["help", "output=", "input=", "language=", "caption=", "print-header="])
        for option, value in opts:
            if option in ("-h", "--help"):
                print("This is the help section for this program")
                print()
                print("Available commands are:")
                print("\t -o --output")
                print("\t -h --help")
                print("\t -i --input")
                print("\t -l --language")
                print("\t --print-header")
                return
            if option in ("-o", "--output"):
                outstream = open(value, "w")
            if option in ("-i", "--input"):
                instream = open(value)
                if language == None:
                    language = getlang(value)
                if caption == None:
                    caption = getfilename(value)
            if option in ("-l", "--language"):
                language = value
            if option in ("-c", "--caption"):
                caption = value
            if option == "--print-header":
                print_header_value = value
        if print_header_value is not None:
            print_header(print_header_value, outstream)
            return
        print(" * \x1b[1m{}\x1b[0m".format(caption))
        if language in ["cpp", "cc", "c", "h", "hpp"]:
            processwithcomments(caption, instream, outstream, 'C++')
        elif language in ["java", "kt"]:
            processwithcomments(caption, instream, outstream, 'Java')
        elif language == "ps":
            processraw(caption, instream, outstream) # PostScript was added in listings v1.4
        elif language == "raw":
            processraw(caption, instream, outstream)
        elif language == "text":
            processverbatim(caption, instream, outstream)
        elif language == "rawcpp":
            processraw(caption, instream, outstream, 'C++')
        elif language == "sh":
            processraw(caption, instream, outstream, 'bash')
        elif language == "py":
            processwithcomments(caption, instream, outstream, 'Python')
        elif language == "rawpy":
            processraw(caption, instream, outstream, 'Python')
        else:
            raise ValueError("Unknown language: " + str(language))
    except (ValueError, getopt.GetoptError, IOError) as err:
        print(str(err), file=sys.stderr)
        print("\t for help use --help", file=sys.stderr)
        return 2

if __name__ == "__main__":
    exit(main())
