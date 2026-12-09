# Do certain things if we are frozen by py2exe. Import this module first in any
# python app that is py2exe'd. Ideally we'd include this using the custom-boot-script
# py2exe option but that's not working

import sys

if hasattr(sys, "frozen"):
    # Disable linecache.getline() which is called by
    # traceback.extract_stack() when an exception occurs to try and read
    # the filenames embedded in the packaged python code.  This is really
    # annoying on windows when the d: or e: on our build box refers to
    # someone else's removable or network drive so the getline() call
    # causes it to ask them to insert a disk in that drive.
    import linecache
    def fake_getline(filename, lineno, module_globals=None):
        return ''
    linecache.orig_getline = linecache.getline
    linecache.getline = fake_getline

    del linecache, fake_getline

del sys

