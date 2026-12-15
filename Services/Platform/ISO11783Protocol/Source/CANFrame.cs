///
/// Defines an ISO11783 CAN frame.
///
/// @file   CANFrame.cs
/// @date   21/03/2016
///

using System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

namespace HamJet.Protocols.ISO11783Protocol
{
    public class CANFrame : BaseCANFrame
    {
        public const int PriorityOffset = 26;
        public const uint PriorityMask = ( 0x00000007 << PriorityOffset );
        public const int ROffset = 25;
        public const uint RMask = ( 0x00000001 << ROffset );
        public const int PFOffset = 16;
        public const uint PFMask = ( 0x000000FF << PFOffset );
        public const int PSOffset = 8;
        public const uint PSMask = ( 0x000000FF << PSOffset );
        public const int PGNOffset = PSOffset;
        public const uint PGNMask = ( 0x0001FFFF << PGNOffset );
        public const int SourceOffset = 0;
        public const uint SourceMask = ( 0x000000FF << SourceOffset );

        public const uint FirstPDU2 = 0xF000;
        public const uint LastPDU1 = 0xEFFF;

        public const uint PFFirstPDU2 = 0xF0;
        public const uint PFLastPDU1 = 0xEF;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CANFrame( uint identifier, byte[] data, uint DLC, uint timeStamp )
            : base( identifier, data, DLC, timeStamp )
        {
        }

        public CANFrame( Priority priority, uint pgn, Address source, byte[] data )
            : base()
        {
            this.Priority = priority;
            this.Source = source;
            // BE SURE TO DO PGN LAST!!! That way the Arbitrator will get set correctly to Standard / Extended...
            // It's a bit of a cop-out way to solve the problem but it's simple and it works...
            this.PGN = pgn;
            this.Data = data;
            this.DLC = (uint) data.Length;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public Priority Priority
        {
            get => base.IsStandardIdentifier() ? Priority.PriorityLowest
                                               : (Priority)( ( base.Identifier & CANFrame.PriorityMask ) >> CANFrame.PriorityOffset );
            set
            {
                base.SetExtendedIdentifier( ( base.Identifier & ~PriorityMask ) |
                                            ( ( (uint)value << PriorityOffset ) & PriorityMask ) );
            }
        }

        public uint PGN
        {
            get
            {
                if ( base.IsStandardIdentifier() )
                {
                    // This is a standard (11 bit identifier) frame -> We return the identifier, with the msb set, as that matches the codegen'd PGNs
                    return base.Identifier;
                }
                else
                {
                    // This is an extended (19 bit identifier) frame, which is used for ISO11783

                    // Assume PDU2 - extract the entire PGN from the identifier
                    uint PGN = ( ( base.Identifier & CANFrame.PGNMask ) >> CANFrame.PGNOffset );

                    // Check for PDU1 format
                    if ( ( ( base.Identifier & CANFrame.PFMask ) >> CANFrame.PFOffset ) <= CANFrame.PFLastPDU1 )
                    {
                        // It's a PDU1 - mask off the destination address and extract the PGN
                        PGN = ( ( ( base.Identifier & ~CANFrame.PSMask ) & CANFrame.PGNMask ) >> CANFrame.PGNOffset );
                    }

                    return PGN;
                }
            }
            set
            {
                if ( ( value & StandardIdentifierBit ) != 0)
                {
                    base.SetStandardIdentifier( value );
                }
                else
                {
                    base.SetExtendedIdentifier( ( base.Identifier & ~PGNMask ) |
                                                ( ( value << PGNOffset ) & PGNMask ) );
                }
            }
        }

        public Address Destination
        {
            get
            {
                if ( base.IsStandardIdentifier() )
                {
                    return Address.AddressGlobal;
                }
                else
                {
                    // By default assume PDU2 - no Destination Address - destination is the Broadcast address
                    Address destination = Address.AddressGlobal;

                    // Check for PDU1 format
                    uint pduFormat = ( base.Identifier & CANFrame.PFMask ) >> CANFrame.PFOffset;

                    if ( pduFormat <= CANFrame.PFLastPDU1 )
                    {
                        // It's a PDU1 - extract the destination address from the identifier
                        destination = (Address) ( ( base.Identifier & CANFrame.PSMask ) >> CANFrame.PSOffset );
                    }

                    return destination;
                }
            }
            set
            {
                uint pduFormat = ( base.Identifier & CANFrame.PFMask ) >> CANFrame.PFOffset;

                if ( pduFormat <= PFLastPDU1 )
                {
                    base.SetExtendedIdentifier( ( base.Identifier & ~PSMask ) |
                                            ( ( (uint)value << PSOffset ) & PSMask) );
                }
            }
        }

        public Address Source
        {
            get => base.IsStandardIdentifier() ? Address.AddressGlobal
                                               : (Address)( ( base.Identifier & CANFrame.SourceMask ) >> CANFrame.SourceOffset );
            set
            {
                base.SetExtendedIdentifier( ( base.Identifier & ~SourceMask ) |
                                            ( ( (uint)value << SourceOffset ) & SourceMask ) );
            }
        }
    }
}
