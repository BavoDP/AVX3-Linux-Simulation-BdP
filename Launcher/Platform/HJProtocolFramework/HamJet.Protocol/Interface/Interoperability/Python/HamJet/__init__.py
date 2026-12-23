from pkgutil import extend_path
__path__ = extend_path(__path__, __name__)

import sys
import os

currentDir = os.path.split(os.path.realpath(__file__))[0]
interopDir = os.path.join(currentDir, os.pardir, os.pardir, os.pardir,  os.pardir,  "Source", "Generated")
interopDir = os.path.realpath(interopDir)

sys.path.append(interopDir)

from HamJet_Protocol_Interop_v1_Python import *