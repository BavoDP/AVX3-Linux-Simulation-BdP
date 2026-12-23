""" Provides utility functions to help with command line arguments.
"""
import shlex
import sys


def Split(argsString, isWindows=None):
    r""" Splits a command-line string into separate arguments using the
        conventions of the host platform. Pass isWindows to override the
        platform detection.

            -o "C:\My Builds\out.hex"  ->  ['-o', 'C:\My Builds\out.hex']

        This is shlex.split() with escape processing disabled on Windows,
        where a backslash is a path separator rather than an escape
        character. Each setting below is needed for a different reason, and
        shlex applies surprising defaults if they are left alone.
    """
    if isWindows is None:
        isWindows = sys.platform.startswith('win')

    # POSIX mode treats quotation marks as grouping delimiters and removes
    # them once they have done their job, so '-o "out.hex"' yields 'out.hex'
    # rather than '"out.hex"'. The quotes are syntax, not part of the value,
    # and '"' is not a legal character in a Windows filename anyway.
    lex = shlex.shlex(argsString, posix=True)

    # Break arguments on whitespace only. By default shlex also breaks on any
    # character outside its 'wordchars' set, which would split '-o' into '-'
    # and 'o', and 'C:\out.hex' into several tokens.
    lex.whitespace_split = True

    # 'commenters' and 'escape' below are sets of characters rather than
    # on/off flags, so '' means "no character has this role".

    # Default is '#', which would discard the rest of the line as a comment
    # and silently truncate a value such as '-R A#1'. shlex.split() clears
    # this too.
    lex.commenters = ''

    if isWindows:
        # Default is '\', which consumes the following character. That turns
        # an unquoted 'D:\Build\Software.db' into 'D:BuildSoftware.db'. On
        # Windows a backslash is a path separator, so no character escapes.
        lex.escape = ''

    return list(lex)


def Process(argList, token):
    """ Takes a list of arguments (usually sys.argv[1:]) and adds in any extras
        found in files marked with the token argument (usually '-f').
        Returns the new list of arguments with arguments from any file added.
    """
    argListCopy = [i for i in argList]
    # Process the -f argument first if present
    while '-f' in argListCopy:
        fileIndex = argListCopy.index(token)
        fileName = argListCopy[fileIndex + 1]
        extraArgs = ""
        try:
            with open(fileName, 'r') as myfile:
                argsString = myfile.read().replace('\n', '')
                extraArgs = Split(argsString)
        except:
            assert False, "Couldn't open file '" + fileName + "'"
        # Remove the -f and the filename
        argListCopy.pop(fileIndex)
        argListCopy.pop(fileIndex)
        # Add the new arguments
        for i, extraArg in enumerate(extraArgs):
            argListCopy.insert(fileIndex + i, extraArg)

    return argListCopy