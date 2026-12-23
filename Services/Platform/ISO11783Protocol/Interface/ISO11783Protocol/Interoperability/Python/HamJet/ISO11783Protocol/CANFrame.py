"""
    Helper functions for ISO11783 CAN frames.
    Direct copy from CANFrame.h helper functions, translated to Python
    @file   CANFrame.py
    @date   21/03/16
"""

# Public constants that can be used for decoding/encoding Arbitrators
#
PriorityOffset = 26;
PriorityMask = ( 0x00000007 << PriorityOffset );
R1Offset = 25;
R1Mask = ( 0x00000001 << R1Offset );
DPOffset = 24;
DPMask = ( 0x00000001 << DPOffset );
PFOffset = 16;
PFMask = ( 0x000000FF << PFOffset );
PSOffset = 8;
PSMask = ( 0x000000FF << PSOffset );
# PGN = R1 + DP + PF + PS
PGNOffset = PSOffset;
PGNMask = ( 0x0003FFFF << PGNOffset );
SourceOffset = 0;
SourceMask = ( 0x000000FF << SourceOffset );

PGNR1Mask = ( 0x00000001 << ( R1Offset - PGNOffset ) );
PGNDPMask = ( 0x00000001 << ( DPOffset - PGNOffset ) );
PGNPFMask = ( 0x000000FF << ( PFOffset - PGNOffset ) );
PGNPSMask = ( 0x000000FF << ( PSOffset - PGNOffset ) );

FirstPDU2 = 0xF000;
LastPDU1 = 0xEFFF;

PFFirstPDU2 = 0xF0;
PFLastPDU1 = 0xEF;

class Identifier:
        def __init__(self, identifier=0):
            self.identifier = identifier

        def Arbitrator(self):
            # The arbitrator is the identifier
            return self.identifier

        # Helper functions that set/extract the ISO11783 Priority from the Identifier.
        def SetPriority( self, priority ):
            self.identifier = ( self.identifier & ~PriorityMask ) | ( ( priority & 0x7 ) << PriorityOffset )

        def Priority(self):
            return (( self.identifier & PriorityMask ) >> PriorityOffset)

        # Helper functions that set/extract the ISO11783 PGN from the Identifier.
        def SetPGN(self, pgn ):
            self.identifier = ( self.identifier & ~PGNMask ) | ( ( pgn << PGNOffset ) & PGNMask )

        def PGN(self):
            # Assume PDU2 - extract the entire PGN from the identifier
            pgn = ( ( self.identifier & PGNMask ) >> PGNOffset );

            # Check for PDU1 format
            if ( ( ( self.identifier & PFMask ) >> PFOffset ) <= PFLastPDU1 ):
                # It's a PDU1 - mask off the destination address and extract the PGN
                pgn = ( ( ( self.identifier & ~PSMask ) & PGNMask ) >> PGNOffset );
            return pgn;

        # Helper functions that set/extract the ISO11783 Destination Address from the Identifier.
        # Note that PDU2 messages will return '255' (AddressGlobal).
        def SetDestination(self, address):
            pduFormat = ( self.identifier & PFMask ) >> PFOffset;
            if (pduFormat <= PFLastPDU1):
                self.identifier = ( self.identifier & ~PSMask ) | ( address << PSOffset )

        def Destination(self):
            # By default assume PDU2 - no Destination Address - destination is the Broadcast address
            destination = 255 #Address::AddressGlobal;

            # Check for PDU1 format
            pduFormat = (self.identifier & PFMask) >> PFOffset;

            if (pduFormat <= PFLastPDU1):
                # It's a PDU1 - extract the destination address from the identifier
                destination = ( ( self.identifier & PSMask ) >> PSOffset );

            return destination;

        # Helper functions that set/extract the ISO11783 Source Address from the Identifier.
        def SetSource( self, address ):
            self.identifier = ( self.identifier & ~SourceMask ) | ( address << SourceOffset );

        def Source(self):
            return ( ( self.identifier & SourceMask ) >> SourceOffset );

        # Helper function that extracts the ISO11783 "Data Page" bit from the Identifier.
        # The Data Page is set with the SetPGN() helper function.
        def DataPage(self):
            return ((self.identifier & DPMask) >> DPOffset);

        # Helper function that extracts the ISO11783 "R1" bit from the Identifier.
        # The R1 bit is set with the SetPGN() helper function.
        # PENDING:(WLF:) The 'R1' bit has been re-named to 'Extended Data Page' in a
        # later version of the ISO11783 spec. We should update...
        def R1(self):
            return ((self.identifier & R1Mask) >> R1Offset);
