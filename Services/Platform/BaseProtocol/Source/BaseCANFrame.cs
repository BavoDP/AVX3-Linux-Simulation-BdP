/// Provides definition of a CAN frame, the base class for all CAN frame classes.
///
/// @file   CANFrame.cs
/// @date   21/03/2016
///

using System;

namespace HamJet.Protocols.BaseProtocol
{
    public class BaseCANFrame
    {
        public const uint DataCapacity = 8;

        public BaseCANFrame()
        {
            this.Identifier = 0;
            this.Data = new byte[DataCapacity];
            this.DLC = 0;
            this.TimeStamp = 0;
        }

        public BaseCANFrame( uint identifier, byte[] data, uint DLC, uint timeStamp )
        {
            if (DataCapacity < DLC)
            {
                throw new Exception("DLC can't be greater than DataCapacity(" + DataCapacity.ToString() + ")");
            }
            this.Identifier = identifier;

            this.Data = new byte[DLC];
            for ( uint i = 0; i < DLC; i++ )
            {
                this.Data[i] = data[i];
            }
            this.DLC = DLC;
            this.TimeStamp = timeStamp;
        }

        public uint Identifier { get; private set; }

        public uint DLC { get; set; }

        public byte[] Data { get; set; }

        public uint TimeStamp { get; set; }

        public const uint StandardIdentifierBit = 0x80000000;
        public const uint StandardIdentifierMask = 0x7FF;
        public const uint ExtendedIdentifierMask = 0x1FFFFFFF;

        public bool IsStandardIdentifier()
        {
            return (this.Identifier & StandardIdentifierBit ) != 0;
        }
        public void SetStandardIdentifier( uint identifier )
        {
            this.Identifier = ( identifier & StandardIdentifierMask ) | StandardIdentifierBit;
        }
        public void SetExtendedIdentifier( uint identifier )
        {
            // This also clears the StandardIdentifierBit
            this.Identifier = ( identifier & ExtendedIdentifierMask );
        }
    }
}
