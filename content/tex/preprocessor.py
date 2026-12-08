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

try:
    from tree_sitter import Language, Parser
    import tree_sitter_cpp
except ImportError:
    CPP_PARSER = None
else:
    CPP_PARSER = Parser(Language(tree_sitter_cpp.language()))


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

PYTHON_TYPES = set('bool bytes dict float int list range set str tuple'.split())
CPP_NAMES = {'identifier', 'field_identifier', 'type_identifier', 'namespace_identifier'}
CPP_MACROS = {'preproc_def', 'preproc_function_def'}
NAME = re.compile(rb'[A-Za-z_][A-Za-z_0-9]*')
TEMPLATE = Path(__file__).resolve().parents[1] / 'contest' / 'template.cpp'

def find_start_comment(source, start=None):
    first = (-1, -1, None)
    for s, e in COMMENT_TYPES:
        i = source.find(s, start)
        if i != -1 and (i < first[0] or first[0] == -1):
            first = (i, i + len(s), e)

    return first

def cpp_name(node):
    while node is not None and node.type not in CPP_NAMES:
        if node.type == 'dependent_name':
            node = node.named_child(0)
        else:
            node = node.child_by_field_name('name') or node.child_by_field_name('field')
    return node

def cpp_roles(source):
    if CPP_PARSER is None:
        return {}
    pending = [CPP_PARSER.parse(source).root_node]
    nodes = []
    while pending:
        node = pending.pop()
        nodes.append(node)
        pending.extend(node.named_children)

    macros = set(re.findall(rb'^\s*#\s*define\s+([A-Za-z_]\w*)', TEMPLATE.read_bytes(), re.M))
    for node in nodes:
        if node.type in CPP_MACROS:
            name = node.child_by_field_name('name')
            if name is not None:
                macros.add(name.text)

    roles = {}
    for node in nodes:
        kind = node.type
        if kind in {'primitive_type', 'type_identifier', 'auto'}:
            roles[node.start_byte] = 'codeType'
        elif kind == 'sized_type_specifier':
            for word in re.finditer(rb'\b(?:signed|unsigned|short|long)\b', node.text):
                roles[node.start_byte + word.start()] = 'codeType'
        elif kind == 'function_declarator' or kind == 'call_expression':
            if kind == 'function_declarator':
                enclosing = node.parent
                while enclosing and enclosing.type in {'pointer_declarator', 'reference_declarator'}:
                    enclosing = enclosing.parent
                if not enclosing or enclosing.type != 'function_definition':
                    continue  # A declaration such as vector<int> a(n) is ambiguous in isolation.
            field = 'declarator' if kind == 'function_declarator' else 'function'
            name = cpp_name(node.child_by_field_name(field))
            if name is not None and name.type != 'type_identifier':
                roles[name.start_byte] = 'codeFunction'

    for node in nodes:
        if node.type in CPP_NAMES and node.text in macros:
            roles[node.start_byte] = 'codeMacro'
    return roles

def python_roles(source):
    lines = source.splitlines(keepends=True)
    offsets = [0]
    for line in lines:
        offsets.append(offsets[-1] + len(line.encode()))
    tokens = [token for token in tokenize.generate_tokens(io.StringIO(source).readline)
              if token.type in (tokenize.NAME, tokenize.OP, tokenize.STRING, tokenize.NUMBER)]
    roles = {}
    for token, nxt in zip(tokens, tokens[1:]):
        name = token.string
        if token.type == tokenize.NAME and (name in PYTHON_TYPES or nxt.string == '('):
            if not keyword.iskeyword(name) and NAME.fullmatch(name.encode()):
                row, col = token.start
                offset = offsets[row - 1] + len(lines[row - 1][:col].encode())
                roles[offset] = 'codeType' if name in PYTHON_TYPES else 'codeFunction'
    return roles

def mark_listing_roles(source, language):
    data = source.encode()
    if language == 'C++':
        roles = cpp_roles(data)
    elif language == 'Python':
        roles = python_roles(source)
    else:
        return source, False
    marked = []
    start = 0
    for offset, color in sorted(roles.items()):
        if NAME.match(data, offset):
            marked.extend((data[start:offset], rb'(*@\kactlRole{' + color.encode() + b'}@*)'))
            start = offset
    return b''.join(marked + [data[start:]]).decode(), bool(marked)

def emit_listing(out, source, caption, language, hashes=None):
    style = 'kactlcode'
    if hashes:
        out.append(r'\begingroup')
        out.append(r'\kactlprefixhashes{%s}' % ','.join(h[:2] for h in hashes))
        style = 'prefixhashes'
    source, marked = mark_listing_roles(source, language)
    # upLaTeX emits Japanese characters outside listings' token boxes.
    # Route them into the same fitted line as the surrounding ASCII.
    source, count = re.subn(r"[\u3000-\u30ff\u3400-\u9fff\uff00-\uffef]+",
                            lambda m: r"(*@\kactlCJK{%s}@*)" % m[0], source)
    extra = r", escapeinside={(*@}{@*)}" if marked or count else ''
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
