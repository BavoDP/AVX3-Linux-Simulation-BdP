""" Provides definition of the interface for a ParameterGroup message, the base class for all ISO11783 CAN based protocols.
    Python uses Duck Typing so this isn't really required except to keep the templates looking similar.
@file   IParameterGroup.cs
@date   08/03/2016

"""

class IParameterGroup:
    def __init__(self):
        self.PGN = 0
        self.Priority = 0
        self.IsFastPacket = False

    # @return  The PGN for this parameter group.
    def PGN(self):
        return self.PGN

    # @return  The prority of this parameter group.
    def Priority(self):
        return self.Priority

    # @return  True if the parameter group should be sent using the
    #          NMEA2000 fast packet algorithm, False otherwise.
    def IsFastPacket(self):
        return self.IsFastPacket
