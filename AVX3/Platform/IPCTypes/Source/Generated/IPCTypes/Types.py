""" Protocol level IPCTypes formats definition, version 0.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/IPCTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' The UART-specific type of the message. Allows line and modem control messages to be sent. '''
class FrameType(Enum):
    # 0x0
    DataFrame = 0
    Break = 1
    Idle = 2
    RTS = 3
    CTS = 4


# Other stuff

