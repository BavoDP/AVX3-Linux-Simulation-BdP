""" Utility to determine if the currently running program is a script, or a
    built executable (created with PyInstaller, py2exe, etc.).

    Usage:
        from HamJet.Utils.IsExe import IS_EXE
"""

import os
import sys

# For PyInstaller Bundled executables, we could use:
#   ( getattr(sys, 'frozen', False) and hasattr(sys, '_MEIPASS') )
# But that's unique to PyInstaller - so instead we compare the name that was used in the user's command (from `sys.argv[0]`)
# to the name of the program that was executed (from `sys.executable`).
# When running as a script under Python, these will be 'MyApp' and 'python' respectively.
# When running as a built executable, they will both be the same thing - 'MyApp'.
#
# This is true for both Windows *and* Linux environments.
# See https://pyinstaller.org/en/stable/runtime-information.html.
#
if os.path.splitext(os.path.basename(sys.argv[0]))[0].lower() == os.path.splitext(os.path.basename(sys.executable))[0].lower():
    # Running as a built EXECUTABLE...
    IS_EXE = True
else:
    # Running as a SCRIPT via a python interpreter...
    IS_EXE = False

del sys
del os
