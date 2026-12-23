"""A very simple C like language re-styler.  Re-indents to make the
code more readable.

 Usage: python restyle.py <input-name> <output-name>

Replaces astyle as it is buggy and slow.
"""
from __future__ import with_statement

import sys
import re

def main():
    src, dest = sys.argv[1:]

    lines = []
    in_void = False

    depth = 0
    splitter = re.compile(r'(\W)')
    case = re.compile(r'case .+\:')
    singleparen = re.compile(r'^\s*\)\s*$')
    singleparen_semi = re.compile(r'^\s*\);\s*$')
    nothingbutwhitespace = re.compile(r'^\s*$')
    endofblock = re.compile(r'^\s*\}\s*$')
    endofblock_semi = re.compile(r'^\s*\};\s*$')

    idx = 0
    with open(src) as f:
        for line in f:
            idx += 1
            line = line.strip()
            words = splitter.split(line)

            one_line_block = '{' in words and '}' in words

            if not one_line_block:
                depth -= len([x for x in words if x == '}'])
                if depth < 0:
                    depth = 0

            if line.startswith(('#', 'public:', 'private:', 'protected:', 'namespace')):
                pass
            elif depth > 0 and (case.match(line) or line == 'default:'):
                line = (' ' * ((depth-1)*4)) + line
            else:
                line = (' ' * (depth*4)) + line

            line = line.rstrip()

            if in_void and line.strip() == '':
                # Eat empty lines following an opening brace
                pass
            elif singleparen.match(line):
                lines[-1] += ")\n"
            elif singleparen_semi.match(line):
                lines[-1] += ");\n"
            elif nothingbutwhitespace.match(line):
                #if lines[-1].find("/") != -1 or not nothingbutwhitespace.match(lines[-1]):
                if len(lines) > 1:
                    if lines[-1].find("/") != -1:
                        lines.append(line)
                        lines.append(line)
                        in_void = False
            else:
                lines.append(line)
                in_void = False

            if not one_line_block:
                depth += len([x for x in words if x == '{'])

            if line.count('(') > line.count(')'):
                depth += 1
            elif line.count('(') < line.count(')'):
                depth -= 1
                if depth < 0:
                    depth = 0

            if endofblock.match(line) or endofblock_semi.match(line):
                # This USED to append a "\n", but all that seemed to be doing was double-line-spacing everything.
                # So now we do nothing and "stet".
                pass

            if line.strip() == '{':
                in_void = True

    with open(dest, 'w') as f:
        f.write('\n'.join(lines) + '\n')

if __name__ == '__main__':
    main()
