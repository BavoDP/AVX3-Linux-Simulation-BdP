"""Helper functions and classes for use with generating code from XML using Mako Templates."""

import re
import getopt
import sys
import os
import textwrap
import datetime
import time
import codecs
import tempfile

from mako.template import Template
from filelock import FileLock, Timeout

DEBUG = True
LOCK_TIMEOUT_SECONDS = 60


def filedate(date=None):
    """Return the given date in @file format (dd/mm/yyyy). Use today's date
    if date is None.
    """
    if date is None:
        date = datetime.date.today()
    return date.strftime('%d/%m/%Y')

def parse_value(s):
    """Parse a string into an integer. String can be prefixed with '0b' for
    binary, '0x' for hex, or not prefixed for decimal.

    >>> parse_value('0b1001001')
    73
    >>> parse_value('0x42')
    66
    >>> parse_value('1234')
    1234
    >>> parse_value('asdf')
    Traceback (most recent call last):
        ...
    ValueError: invalid literal for int() with base 10: 'asdf'
    """
    if s.startswith('0b'):
        return int(s[2:], 2)
    elif s.startswith('0x'):
        return int(s[2:], 16)
    else:
        return int(s)

def parse_bool(s):
    """Parse a XML boolean.

    >>> parse_bool('true')
    True
    >>> parse_bool('0')
    False
    >>> parse_bool('True')
    Traceback (most recent call last):
        ...
    AssertionError: Invalid boolean value True
    """
    text = str(s)

    if text in ['true', '1']:
        return True
    elif text in ['false', '0']:
        return False
    else:
        assert False, 'Invalid boolean value %s' % text

def parse_values(s):
    return [parse_value(x.strip()) for x in s.split(',')]

def lcfirst(str):
    """Make the first UPPERCASE character(s) lower case.
    If you're looking for the lcfirst() that's used in Protocol templates...
    Congratulations!!! You've found it!!! What an absolute clusterfrak...

    >>> lcfirst('Hi there')
    'hi there'
    >>> lcfirst('AHOY To You')
    'ahoy To You'
    >>> lcfirst('what')
    'what'
    """
    x = 0
    while x < len(str) and str[x].isupper():
        str = str[0:x] + str[x].lower() + str[x + 1:]
        x += 1
    return str

def ucfirst(str):
    """Make the first character upper case.

    >>> ucfirst('foo')
    'Foo'
    >>> ucfirst('Bar')
    'Bar'
    """
    return str[0].upper() + str[1:]

def to_cstring(str):
    """Converts a string into a C string with all special characters
    properly escaped. Also encodes UTF characters into octal.

    >>> to_cstring('Foo\\nBar')
    'Foo\\\\nBar'
    >>> to_cstring('Foo\\tBar')
    'Foo\\\\tBar'
    >>> to_cstring(u'\u1234')
    '\\\\341\\\\210\\\\264'
    """
    for ch, replace in (('\n', '\\n'), ('\r', ''), ('\t', '\\t')):
        str = str.replace(ch, replace)

    out = ''

    for ch in str:
        for ch2 in ch.encode('utf8'):
            if ch2 >= 128:
                out += (r'\%3o' % ch2)
            else:
                out += chr(ch2)

    return out

def make_plainname(str):
    """Makes a plain, safe-anywhere version of the string by stripping
    anything that isn't an alpha or a digit.

    >>> make_plainname('Foo bar')
    'Foobar'
    >>> make_plainname('bA2::Foo::Bar::Baz')
    'bA2FooBarBaz'
    >>> make_plainname('/dev/ttys0')
    'devttys0'
    """

    out = ''

    for ch in str:
        if ch.isalnum():
            out += ch

    return out

def make_cstr(str):
    """Makes a 'C' language compatible string literal from a string"""
    str = str.replace('\\', '\\\\')
    str = str.replace('"', '\\"')
    str = str.replace('\r', '\\r')
    str = str.replace('\n', '\\n')
    return str

def make_codename(str, forceCapitalization = True):
    """Makes a 'C/C++/C#/Python' language compatible name from a string
        according to the HamJet Unified Coding Standard.

        See 'http://hamctl/trac/wiki/UnifiedCodingStandard#IdentifierNaming'.

        Basically all names are 'PascalCase', except for inline variables and
        function parameters (which are 'camelCase'); and private fields and
        constants (which are '_camelCase').

    >>> make_codename('Foo Bar Baz')
    'FooBarBaz'
    >>> make_codename('Foo bar')
    'FooBar'
    >>> make_codename('Foo, Bar')
    'FooBar'
    >>> make_codename('FOO bar')
    'FOOBar'
    >>> make_codename('Foo_bar')
    'Foo_bar'
    >>> make_codename('bA2::Foo::Bar::Baz')
    'bA2::Foo::Bar::Baz'
    >>> make_codename('/dev/ttys0')
    'DevTtys0'
    >>> make_codename('this Is my Name', False)
    'thisIsmyName'
    """
    # List of words that should NEVER have their first letter capitalised
    ucfirst_exempt = ['uP', 'bA2', 'imx6', 'iMX6']

    if str.find('::') >= 0:
        return str

    # Strip apostrophies so that "Michael's" doesn't become "MichaelS"
    str = str.replace("'", '')
    # Remove all non-identifiers (replace everything that isn't [a-zA-Z0-9_]
    # with a space
    str = re.sub(r'[\W]', ' ', str)
    # Capitalize each word and join them all together
    words = [ucfirst(x) if forceCapitalization and x not in ucfirst_exempt else x for x in str.split()]
    back = ''.join(words)

    # If the first character is a digit - prefix with '_'
    if back[0].isdigit():
        back = '_' + back

    return back

def make_pyfriendly(str):
    # Avoid clashes with reserved Python Keywords by prefixing with an underscore...
    if str in ("None", "True", "False"):
        return '_' + str
    return str


def fill(text, indent=4, limit=70, prefix=''):
    """ Convert and wrap a sentence at the given column. """
    text = ' '.join(text.split())
    prefix = indent * ' ' + prefix
    filled = textwrap.fill(text=text, width=limit, subsequent_indent=prefix,
                           initial_indent=prefix)
    return filled[len(prefix):]

def fill_with_attr(text, indent=4, limit=70, prefix=''):
    """ Convert and wrap a sentence at the given column, followed by attributes. """
    lines = text.split('@')
    filled = fill(lines[0], indent, limit, prefix)
    for line in lines[1:]:
        filled += '\r\n' + indent * ' ' + prefix + '@' + line.rstrip()
    return filled

def fix_wslpath(path):
    match = re.match(r'/mnt/(\w+)/(.+)$', path)

    if match:
        return '%s:/%s' % match.groups()
    return path

def do_eval(v):
    if v.startswith('0b'):
        return int(v[2:], 2)
    else:
        return eval(v)

def make_path(path, namespace = None):
    """Convert a file path from doxygen in a namespace into a clean,
    local version for use in a #include.

    >>> make_path('c:/projects/bA2/Common/bA2/Foo.h', 'bA2')
    'bA2/Foo'
    >>> make_path('c:/projects/bA2/Product/JCU/Generated/Baz.h', 'bA2')
    'Generated/Baz'
    >>> make_path('c:/long/path/Bar.cpp')
    'Bar'
    >>> make_path('c:/projects/bA2/Experiments/OverlayTest/Generated/HAL/Gary.h', 'bA2')
    'Generated/HAL/Gary'
    """
    parts = path.split('/')
    parts.reverse()

    if namespace:
        index = parts.index(namespace)
        assert index >= 0, 'Method is not in the %s namespace' % namespace
        parts = parts[:index+1]
    else:
        parts = parts[:1]

    index = parts[0].find('.')

    assert index > 0, 'Filename "%s" does not have an extension' % path
    parts[0] = parts[0][:index]

    # PENDING:(WLF:) bA2 MAGIC ALERT!!! bA2 MAGIC ALERT!!! FIX THIS SHIT!!!
    if 'Product' in parts:
        index = parts.index('Product')
        parts = parts[:index-1]

    if 'ProductTests' in parts:
        index = parts.index('ProductTests')
        parts = parts[:index-1]

    if 'Experiments' in parts:
        index = parts.index('Experiments')
        parts = parts[:index-1]

    parts.reverse()
    return '/'.join(parts)


def standardise_gen_path(path):
    """Find the path from the last 'standard' element in the path string.
    Required for SVN checked in generated files so that it is the same
    everywhere."""
    rootnames = ['BuildTools', 'trunk', 'branches', 'tags', 'releases']
    fullpath = os.path.abspath(path).replace('\\', '/')
    index = max([fullpath.rfind(root) for root in rootnames])
    return fullpath[(0 if index == -1 else index):]


def insert_space(matchobj):
    """Inserts a space for use when separating CamelCase words

    >>> re.sub('([A-Z]{2,})[a-z]', insert_space, 'TestTHISOne')
    'TestTHIS One'
    """
    string = matchobj.group(0)
    return string[:-2] + ' ' + string[-2:]


def to_u8_string_literal(string):
    """Convert a python string (which may contain unicode characters)
    to a python string containing the code to represent a C++ utf-8 string
    literal (without the u8"" bit).
    >>> to_u8_string_literal("foo bar")
    'foo bar'
    >>> to_u8_string_literal("Ω")
    '\\\\u03A9'
    >>> to_u8_string_literal("°C")
    '\\\\u00B0C'
    """
    return "".join([c if ord(c) < 0x7F else "\\u{:04X}".format(ord(c)) for c in string])


class Generator:
    """Provides a standard set of options to a generator"""

    def _unknown_extra(self, opt, arg):
        assert False, "Unrecognised option '%s'" % opt

    def usage(self):
        print("""%(name)s

Usage:
 %(name)s -t template-name [-Dname=value ...] [-o output-name] input ...

As an alternative to -t <filename>, the template itself may be passed in with -T.
""" % { 'name': sys.argv[0] })

    def getopts(self, extras = '', argslist = sys.argv[1:]):
        self.xsd = None
        self.template = None
        self.out = None
        self.defines = {}
        self.context = None
        self.pgfiles = []
        self.typesfiles = []
        self.include = set()
        self.exclude = set()
        self.namespace = ''

        opts, args = getopt.getopt(argslist, 't:T:o:D:s:h' + extras)

        try:
            for opt, arg in opts:
                if opt == '-t':
                    self.template = open( arg, 'r', encoding='utf-8' ).read()
                elif opt == '-T':
                    self.template = arg
                elif opt == '-o':
                    self.out = fix_wslpath(arg)
                elif opt == '-D':
                    name, value = arg.split('=')
                    self.defines[name] = value
                elif opt == '-h':
                    self.usage()
                    sys.exit(-1)
                elif opt == '-s':
                    self.xsd = arg
                # These options must be supplied as 'extras' if they are required
                elif opt == '-c':
                    self.context = arg
                elif opt == '-d':
                    self.typesfiles = [x.strip() for x in arg.split(',')]
                elif opt == '-p':
                    self.pgfiles.append(arg)
                elif opt == '-i':
                    self.include.update([x.strip() for x in arg.split(',')])
                elif opt == '-x':
                    self.exclude.update([x.strip() for x in arg.split(',')])
                elif opt == '-n':
                    self.namespace = arg
                else:
                    self._unknown_extra(opt, arg)

            assert self.template, 'Template option is required'
            assert len(args) >= 1, 'At least one input is required'
        except Exception as e:
            print('%s\n' % e)
            self.usage()
            sys.exit(-1)

        return args

    def write(self, search, only_on_change=False):
        # Add the default 'search' items
        search['defines'] = self.defines
        search['outfile'] = self.out
        search['helpers'] = sys.modules[__name__]
        if self.context:
            search['context'] = self.context

        tmpl = Template(text=self.template)
        got = tmpl.render(params=search)

        if self.out and got:
            do_write = True
            if only_on_change and os.path.exists(self.out):
                with open(self.out, 'r', encoding='utf-8') as existing_file:
                    existing = existing_file.read()
                    do_write = (got != existing)
            if do_write:
                # FileLock uses an OS-backed lock on the .lock file handle.
                # A leftover .lock path on disk does not block builders by itself,
                # builders only block while another live process still holds the
                # underlying file handle lock. Use a finite timeout so a hung
                # generator fails clearly instead of waiting forever.
                try:
                    with FileLock(self.out + ".lock", timeout=LOCK_TIMEOUT_SECONDS):
                        # Write to a temp file in the destination directory, then
                        # replace the target once the file contents are durable.
                        dir_name = os.path.dirname(os.path.abspath(self.out)) or "."
                        fd, tmp_path = tempfile.mkstemp(dir=dir_name, prefix=".tmp-", suffix="")
                        try:
                            with os.fdopen(fd, "w", encoding='utf-8') as f:
                                f.write(got)
                                f.flush()
                                os.fsync(f.fileno())
                            os.replace(tmp_path, self.out)
                        finally:
                            if os.path.exists(tmp_path):
                                os.remove(tmp_path)
                except Timeout as e:
                    raise RuntimeError(
                        "Timed out after %ss waiting for codegen lock '%s' while generating '%s'"
                        % (LOCK_TIMEOUT_SECONDS, self.out + ".lock", self.out)
                    ) from e
            else:
                if DEBUG:
                    print('No changes to %s!' % self.out)
        else:
            print(got, end="", file=sys.stdout)



if __name__ == '__main__':
    import doctest
    doctest.testmod()
