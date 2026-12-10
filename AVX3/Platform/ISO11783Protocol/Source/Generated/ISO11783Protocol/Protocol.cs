/// Packable struct declaration for ISO11783 Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o ./Source/Generated/ISO11783Protocol/Protocol.cs -d ../../Platform/ISO11783Types/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

using System;

using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;
using System.Collections.Generic;
using System.Linq;

// Defines

// Types
namespace HamJet.Protocols.ISO11783Protocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  Notifies the other nodes which NAME has claimed an address.
    //  Used for self-configuring nodes.: 0xee00
    //////////////////////////////////////////////////////////////////////////////
    public class AddressClaimed : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.ManufacturerCode ManufacturerCode = new HamJet.Types.ISO11783Types.ManufacturerCode();
        public HamJet.Types.ISO11783Types.IdentityNumber IdentityNumber = new HamJet.Types.ISO11783Types.IdentityNumber();
        public HamJet.Types.ISO11783Types.ECUInstance ECUInstance = new HamJet.Types.ISO11783Types.ECUInstance();
        public HamJet.Types.ISO11783Types.FunctionInstance FunctionInstance = new HamJet.Types.ISO11783Types.FunctionInstance();
        public HamJet.Types.ISO11783Types.Function Function = new HamJet.Types.ISO11783Types.Function();
        public bool Reserved = new bool();
        public HamJet.Types.ISO11783Types.DeviceClass DeviceClass = new HamJet.Types.ISO11783Types.DeviceClass();
        public HamJet.Types.ISO11783Types.DeviceClassInstance DeviceClassInstance = new HamJet.Types.ISO11783Types.DeviceClassInstance();
        public HamJet.Types.ISO11783Types.IndustryGroup IndustryGroup = new HamJet.Types.ISO11783Types.IndustryGroup();
        public bool ArbitraryAddressCapable = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ManufacturerCodeMetadata = new FieldMetadata(nameof(ManufacturerCode), 1, 1, 11, typeof(HamJet.Types.ISO11783Types.ManufacturerCode));
        public static FieldMetadata IdentityNumberMetadata = new FieldMetadata(nameof(IdentityNumber), 2, 1, 21, typeof(HamJet.Types.ISO11783Types.IdentityNumber));
        public static FieldMetadata ECUInstanceMetadata = new FieldMetadata(nameof(ECUInstance), 3, 1, 3, typeof(HamJet.Types.ISO11783Types.ECUInstance));
        public static FieldMetadata FunctionInstanceMetadata = new FieldMetadata(nameof(FunctionInstance), 4, 1, 5, typeof(HamJet.Types.ISO11783Types.FunctionInstance));
        public static FieldMetadata FunctionMetadata = new FieldMetadata(nameof(Function), 5, 1, 8, typeof(HamJet.Types.ISO11783Types.Function));
        public static FieldMetadata ReservedMetadata = new FieldMetadata(nameof(Reserved), 6, 1, 1, typeof(bool));
        public static FieldMetadata DeviceClassMetadata = new FieldMetadata(nameof(DeviceClass), 7, 1, 7, typeof(HamJet.Types.ISO11783Types.DeviceClass));
        public static FieldMetadata DeviceClassInstanceMetadata = new FieldMetadata(nameof(DeviceClassInstance), 8, 1, 4, typeof(HamJet.Types.ISO11783Types.DeviceClassInstance));
        public static FieldMetadata IndustryGroupMetadata = new FieldMetadata(nameof(IndustryGroup), 9, 1, 3, typeof(HamJet.Types.ISO11783Types.IndustryGroup));
        public static FieldMetadata ArbitraryAddressCapableMetadata = new FieldMetadata(nameof(ArbitraryAddressCapable), 10, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ManufacturerCodeMetadata,
            IdentityNumberMetadata,
            ECUInstanceMetadata,
            FunctionInstanceMetadata,
            FunctionMetadata,
            ReservedMetadata,
            DeviceClassMetadata,
            DeviceClassInstanceMetadata,
            IndustryGroupMetadata,
            ArbitraryAddressCapableMetadata,
        };


        /// Create a new, unfilled parameter group
        public AddressClaimed()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AddressClaimed(HamJet.Types.ISO11783Types.ManufacturerCode manufacturercode, HamJet.Types.ISO11783Types.IdentityNumber identitynumber, HamJet.Types.ISO11783Types.ECUInstance ecuinstance, HamJet.Types.ISO11783Types.FunctionInstance functioninstance, HamJet.Types.ISO11783Types.Function function, bool reserved, HamJet.Types.ISO11783Types.DeviceClass deviceclass, HamJet.Types.ISO11783Types.DeviceClassInstance deviceclassinstance, HamJet.Types.ISO11783Types.IndustryGroup industrygroup, bool arbitraryaddresscapable)
        {
            
            this.ManufacturerCode = manufacturercode;
            this.IdentityNumber = identitynumber;
            this.ECUInstance = ecuinstance;
            this.FunctionInstance = functioninstance;
            this.Function = function;
            this.Reserved = reserved;
            this.DeviceClass = deviceclass;
            this.DeviceClassInstance = deviceclassinstance;
            this.IndustryGroup = industrygroup;
            this.ArbitraryAddressCapable = arbitraryaddresscapable;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ManufacturerCode=" + ManufacturerCode.ToString()
                     + " " +
                    "IdentityNumber=" + IdentityNumber.ToString()
                     + " " +
                    "ECUInstance=" + ECUInstance.ToString()
                     + " " +
                    "FunctionInstance=" + FunctionInstance.ToString()
                     + " " +
                    "Function=" + Function.ToString()
                     + " " +
                    "Reserved=" + Reserved.ToString()
                     + " " +
                    "DeviceClass=" + DeviceClass.ToString()
                     + " " +
                    "DeviceClassInstance=" + DeviceClassInstance.ToString()
                     + " " +
                    "IndustryGroup=" + IndustryGroup.ToString()
                     + " " +
                    "ArbitraryAddressCapable=" + ArbitraryAddressCapable.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAddressClaimed; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                ManufacturerCode.PackInto( packer );

                IdentityNumber.PackInto( packer );

                ECUInstance.PackInto( packer );

                FunctionInstance.PackInto( packer );

                Function.PackInto( packer );

                Reserved.PackInto( 1, packer );

                DeviceClass.PackInto( packer );

                DeviceClassInstance.PackInto( packer );

                IndustryGroup.PackInto( packer );

                ArbitraryAddressCapable.PackInto( 1, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            ManufacturerCode.UnpackFrom( unpacker );

            IdentityNumber.UnpackFrom( unpacker );

            ECUInstance.UnpackFrom( unpacker );

            FunctionInstance.UnpackFrom( unpacker );

            Function.UnpackFrom( unpacker );

            Reserved.UnpackFrom( 1, unpacker );

            DeviceClass.UnpackFrom( unpacker );

            DeviceClassInstance.UnpackFrom( unpacker );

            IndustryGroup.UnpackFrom( unpacker );

            ArbitraryAddressCapable.UnpackFrom( 1, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ManufacturerCode):
                    value = this.ManufacturerCode;
                    break;
                case nameof(this.IdentityNumber):
                    value = this.IdentityNumber;
                    break;
                case nameof(this.ECUInstance):
                    value = this.ECUInstance;
                    break;
                case nameof(this.FunctionInstance):
                    value = this.FunctionInstance;
                    break;
                case nameof(this.Function):
                    value = this.Function;
                    break;
                case nameof(this.Reserved):
                    value = this.Reserved;
                    break;
                case nameof(this.DeviceClass):
                    value = this.DeviceClass;
                    break;
                case nameof(this.DeviceClassInstance):
                    value = this.DeviceClassInstance;
                    break;
                case nameof(this.IndustryGroup):
                    value = this.IndustryGroup;
                    break;
                case nameof(this.ArbitraryAddressCapable):
                    value = this.ArbitraryAddressCapable;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.ManufacturerCode = (HamJet.Types.ISO11783Types.ManufacturerCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.IdentityNumber = (HamJet.Types.ISO11783Types.IdentityNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ECUInstance = (HamJet.Types.ISO11783Types.ECUInstance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.FunctionInstance = (HamJet.Types.ISO11783Types.FunctionInstance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Function = (HamJet.Types.ISO11783Types.Function)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Reserved = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DeviceClass = (HamJet.Types.ISO11783Types.DeviceClass)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.DeviceClassInstance = (HamJet.Types.ISO11783Types.DeviceClassInstance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.IndustryGroup = (HamJet.Types.ISO11783Types.IndustryGroup)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.ArbitraryAddressCapable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent to a node to request a Parameter Group from that node.: 0xea00
    //////////////////////////////////////////////////////////////////////////////
    public class Request : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public uint RequestedPGN = new uint();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata RequestedPGNMetadata = new FieldMetadata(nameof(RequestedPGN), 1, 1, 24, typeof(uint));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            RequestedPGNMetadata,
        };


        /// Create a new, unfilled parameter group
        public Request()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public Request(uint requestedpgn)
        {
            
            this.RequestedPGN = requestedpgn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "RequestedPGN=" + RequestedPGN.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNRequest; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (3); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                RequestedPGN.PackInto( 24, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 3 )
            {
                // Fail - message too small!
                return false;
            }

            RequestedPGN.UnpackFrom( 24, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.RequestedPGN):
                    value = this.RequestedPGN;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.RequestedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to provide a handshaking mechanism between transmitting
    //  and receiving devices.: 0xe800
    //////////////////////////////////////////////////////////////////////////////
    public class AcknowledgementMessage : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.AcknowledgementType ControlByte = new HamJet.Types.ISO11783Types.AcknowledgementType();
        public byte GroupFunctionValue = new byte();
        public byte AddressAcknowledged = new byte();
        public uint RequestedPGN = new uint();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlByteMetadata = new FieldMetadata(nameof(ControlByte), 1, 1, 8, typeof(HamJet.Types.ISO11783Types.AcknowledgementType));
        public static FieldMetadata GroupFunctionValueMetadata = new FieldMetadata(nameof(GroupFunctionValue), 2, 1, 8, typeof(byte));
        public static FieldMetadata AddressAcknowledgedMetadata = new FieldMetadata(nameof(AddressAcknowledged), 4, 1, 8, typeof(byte));
        public static FieldMetadata RequestedPGNMetadata = new FieldMetadata(nameof(RequestedPGN), 5, 1, 24, typeof(uint));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlByteMetadata,
            GroupFunctionValueMetadata,
            AddressAcknowledgedMetadata,
            RequestedPGNMetadata,
        };


        /// Create a new, unfilled parameter group
        public AcknowledgementMessage()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AcknowledgementMessage(HamJet.Types.ISO11783Types.AcknowledgementType controlbyte, byte groupfunctionvalue, byte addressacknowledged, uint requestedpgn)
        {
            
            this.ControlByte = controlbyte;
            this.GroupFunctionValue = groupfunctionvalue;
            this.AddressAcknowledged = addressacknowledged;
            this.RequestedPGN = requestedpgn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlByte=" + ControlByte.ToString()
                     + " " +
                    "GroupFunctionValue=" + GroupFunctionValue.ToString()
                     + " " +
                    "AddressAcknowledged=" + AddressAcknowledged.ToString()
                     + " " +
                    "RequestedPGN=" + RequestedPGN.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAcknowledgementMessage; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                ControlByte.PackInto( packer );

                GroupFunctionValue.PackInto( 8, packer );

                // 16 bit fill
                packer.Add( 0xFFFFFFFFu, 16 );

                AddressAcknowledged.PackInto( 8, packer );

                RequestedPGN.PackInto( 24, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            ControlByte.UnpackFrom( unpacker );

            GroupFunctionValue.UnpackFrom( 8, unpacker );

            // 16 bit fill
            unpacker.Skip(16);

            AddressAcknowledged.UnpackFrom( 8, unpacker );

            RequestedPGN.UnpackFrom( 24, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlByte):
                    value = this.ControlByte;
                    break;
                case nameof(this.GroupFunctionValue):
                    value = this.GroupFunctionValue;
                    break;
                case nameof(this.AddressAcknowledged):
                    value = this.AddressAcknowledged;
                    break;
                case nameof(this.RequestedPGN):
                    value = this.RequestedPGN;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.ControlByte = (HamJet.Types.ISO11783Types.AcknowledgementType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.GroupFunctionValue = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.AddressAcknowledged = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.RequestedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  The "Transport Protocol - Connection Management" group function is used for the transfer
    //  of Parameter Groups that have 9 or more bytes of data. The specific function is defined
    //  by the value of the first field.
    //  0x10 (TP.CM_RTS): Connection Mode Request to Send
    //  0x11 (TP.CM_CTS): Connection Mode Clear to Send
    //  0x13 (TP.CM_EndOfMsgACK): End of Message Acknowledgement
    //  0xFF (TP.Conn_Abort): Connection Abort
    //  0x20 (TP.CM_BAM): Broadcast Announce Message (Not currently implemented): 0xec00
    //////////////////////////////////////////////////////////////////////////////
    public class ConnectionModeRequestToSend : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.GroupFunction ControlByte = HamJet.Types.ISO11783Types.GroupFunction.ConnectionModeRequestToSend;
        public ushort TotalMessageSize = new ushort();
        public byte TotalNumberOfPackets = new byte();
        public byte RESERVED = 0xFF;
        public uint PacketedPGN = new uint();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlByteMetadata = new FieldMetadata(nameof(ControlByte), 1, 1, 8, typeof(HamJet.Types.ISO11783Types.GroupFunction));
        public static FieldMetadata TotalMessageSizeMetadata = new FieldMetadata(nameof(TotalMessageSize), 2, 1, 16, typeof(ushort));
        public static FieldMetadata TotalNumberOfPacketsMetadata = new FieldMetadata(nameof(TotalNumberOfPackets), 3, 1, 8, typeof(byte));
        public static FieldMetadata RESERVEDMetadata = new FieldMetadata(nameof(RESERVED), 4, 1, 8, typeof(byte));
        public static FieldMetadata PacketedPGNMetadata = new FieldMetadata(nameof(PacketedPGN), 5, 1, 24, typeof(uint));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlByteMetadata,
            TotalMessageSizeMetadata,
            TotalNumberOfPacketsMetadata,
            RESERVEDMetadata,
            PacketedPGNMetadata,
        };


        /// Create a new, unfilled parameter group
        public ConnectionModeRequestToSend()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ConnectionModeRequestToSend(ushort totalmessagesize, byte totalnumberofpackets, uint packetedpgn)
        {
            
            this.TotalMessageSize = totalmessagesize;
            this.TotalNumberOfPackets = totalnumberofpackets;
            this.PacketedPGN = packetedpgn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlByte=" + ControlByte.ToString()
                     + " " +
                    "TotalMessageSize=" + TotalMessageSize.ToString()
                     + " " +
                    "TotalNumberOfPackets=" + TotalNumberOfPackets.ToString()
                     + " " +
                    "RESERVED=" + RESERVED.ToString()
                     + " " +
                    "PacketedPGN=" + PacketedPGN.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNConnectionModeRequestToSend; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                ControlByte.PackInto( packer );

                TotalMessageSize.PackInto( 16, packer );

                TotalNumberOfPackets.PackInto( 8, packer );

                RESERVED.PackInto( 8, packer );

                PacketedPGN.PackInto( 24, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            ControlByte.UnpackFrom( unpacker );

            TotalMessageSize.UnpackFrom( 16, unpacker );

            TotalNumberOfPackets.UnpackFrom( 8, unpacker );

            RESERVED.UnpackFrom( 8, unpacker );

            PacketedPGN.UnpackFrom( 24, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlByte):
                    value = this.ControlByte;
                    break;
                case nameof(this.TotalMessageSize):
                    value = this.TotalMessageSize;
                    break;
                case nameof(this.TotalNumberOfPackets):
                    value = this.TotalNumberOfPackets;
                    break;
                case nameof(this.RESERVED):
                    value = this.RESERVED;
                    break;
                case nameof(this.PacketedPGN):
                    value = this.PacketedPGN;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.ControlByte = (HamJet.Types.ISO11783Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.TotalMessageSize = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TotalNumberOfPackets = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.RESERVED = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PacketedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  @see ConnectionModeRequestToSend: 0xec00
    //////////////////////////////////////////////////////////////////////////////
    public class ConnectionModeClearToSend : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.GroupFunction ControlByte = HamJet.Types.ISO11783Types.GroupFunction.ConnectionModeClearToSend;
        public byte NumberOfPackets = new byte();
        public byte NextPacket = new byte();
        public byte[] RESERVED = new byte[2] { 0xFF, 0xFF };
        public uint PacketedPGN = new uint();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlByteMetadata = new FieldMetadata(nameof(ControlByte), 1, 1, 8, typeof(HamJet.Types.ISO11783Types.GroupFunction));
        public static FieldMetadata NumberOfPacketsMetadata = new FieldMetadata(nameof(NumberOfPackets), 2, 1, 8, typeof(byte));
        public static FieldMetadata NextPacketMetadata = new FieldMetadata(nameof(NextPacket), 3, 1, 8, typeof(byte));
        public static FieldMetadata RESERVEDMetadata = new FieldMetadata(nameof(RESERVED), 4, 2, 8, typeof(byte[]));
        public static FieldMetadata PacketedPGNMetadata = new FieldMetadata(nameof(PacketedPGN), 5, 1, 24, typeof(uint));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlByteMetadata,
            NumberOfPacketsMetadata,
            NextPacketMetadata,
            RESERVEDMetadata,
            PacketedPGNMetadata,
        };


        /// Create a new, unfilled parameter group
        public ConnectionModeClearToSend()
        {
            
        for (uint i=0; i< 2; i++)
        {
            RESERVED[i] = new byte();
        }
        }
        /// Create a new parameter group filled with the given values
        public ConnectionModeClearToSend(byte numberofpackets, byte nextpacket, uint packetedpgn)
        {
            
            this.NumberOfPackets = numberofpackets;
            this.NextPacket = nextpacket;
            this.PacketedPGN = packetedpgn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlByte=" + ControlByte.ToString()
                     + " " +
                    "NumberOfPackets=" + NumberOfPackets.ToString()
                     + " " +
                    "NextPacket=" + NextPacket.ToString()
                     + " " +
                    "RESERVED=" + "["+RESERVED[0].ToString()+"]" + "["+RESERVED[1].ToString()+"]"
                     + " " +
                    "PacketedPGN=" + PacketedPGN.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNConnectionModeClearToSend; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                ControlByte.PackInto( packer );

                NumberOfPackets.PackInto( 8, packer );

                NextPacket.PackInto( 8, packer );

                for (uint i = 0; i < 2; i++)
                {
                    RESERVED[i].PackInto( 8, packer );
                }

                PacketedPGN.PackInto( 24, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            ControlByte.UnpackFrom( unpacker );

            NumberOfPackets.UnpackFrom( 8, unpacker );

            NextPacket.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < 2; i++)
            {
                RESERVED[i].UnpackFrom( 8, unpacker );
            }

            PacketedPGN.UnpackFrom( 24, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlByte):
                    value = this.ControlByte;
                    break;
                case nameof(this.NumberOfPackets):
                    value = this.NumberOfPackets;
                    break;
                case nameof(this.NextPacket):
                    value = this.NextPacket;
                    break;
                case nameof(this.RESERVED):
                    value = this.RESERVED;
                    break;
                case nameof(this.PacketedPGN):
                    value = this.PacketedPGN;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.ControlByte = (HamJet.Types.ISO11783Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.NumberOfPackets = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.NextPacket = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.RESERVED[arrayIndex] = (byte)value;
                    break;
                case 5:
                    this.PacketedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  @see ConnectionModeRequestToSend: 0xec00
    //////////////////////////////////////////////////////////////////////////////
    public class EndOfMessageAcknowledgement : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.GroupFunction ControlByte = HamJet.Types.ISO11783Types.GroupFunction.EndOfMessageAcknowledgement;
        public ushort TotalMessageSize = new ushort();
        public byte TotalNumberOfPackets = new byte();
        public byte RESERVED = 0xFF;
        public uint PacketedPGN = new uint();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlByteMetadata = new FieldMetadata(nameof(ControlByte), 1, 1, 8, typeof(HamJet.Types.ISO11783Types.GroupFunction));
        public static FieldMetadata TotalMessageSizeMetadata = new FieldMetadata(nameof(TotalMessageSize), 2, 1, 16, typeof(ushort));
        public static FieldMetadata TotalNumberOfPacketsMetadata = new FieldMetadata(nameof(TotalNumberOfPackets), 3, 1, 8, typeof(byte));
        public static FieldMetadata RESERVEDMetadata = new FieldMetadata(nameof(RESERVED), 4, 1, 8, typeof(byte));
        public static FieldMetadata PacketedPGNMetadata = new FieldMetadata(nameof(PacketedPGN), 5, 1, 24, typeof(uint));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlByteMetadata,
            TotalMessageSizeMetadata,
            TotalNumberOfPacketsMetadata,
            RESERVEDMetadata,
            PacketedPGNMetadata,
        };


        /// Create a new, unfilled parameter group
        public EndOfMessageAcknowledgement()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EndOfMessageAcknowledgement(ushort totalmessagesize, byte totalnumberofpackets, uint packetedpgn)
        {
            
            this.TotalMessageSize = totalmessagesize;
            this.TotalNumberOfPackets = totalnumberofpackets;
            this.PacketedPGN = packetedpgn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlByte=" + ControlByte.ToString()
                     + " " +
                    "TotalMessageSize=" + TotalMessageSize.ToString()
                     + " " +
                    "TotalNumberOfPackets=" + TotalNumberOfPackets.ToString()
                     + " " +
                    "RESERVED=" + RESERVED.ToString()
                     + " " +
                    "PacketedPGN=" + PacketedPGN.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEndOfMessageAcknowledgement; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                ControlByte.PackInto( packer );

                TotalMessageSize.PackInto( 16, packer );

                TotalNumberOfPackets.PackInto( 8, packer );

                RESERVED.PackInto( 8, packer );

                PacketedPGN.PackInto( 24, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            ControlByte.UnpackFrom( unpacker );

            TotalMessageSize.UnpackFrom( 16, unpacker );

            TotalNumberOfPackets.UnpackFrom( 8, unpacker );

            RESERVED.UnpackFrom( 8, unpacker );

            PacketedPGN.UnpackFrom( 24, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlByte):
                    value = this.ControlByte;
                    break;
                case nameof(this.TotalMessageSize):
                    value = this.TotalMessageSize;
                    break;
                case nameof(this.TotalNumberOfPackets):
                    value = this.TotalNumberOfPackets;
                    break;
                case nameof(this.RESERVED):
                    value = this.RESERVED;
                    break;
                case nameof(this.PacketedPGN):
                    value = this.PacketedPGN;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.ControlByte = (HamJet.Types.ISO11783Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.TotalMessageSize = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TotalNumberOfPackets = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.RESERVED = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PacketedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  @see ConnectionModeRequestToSend: 0xec00
    //////////////////////////////////////////////////////////////////////////////
    public class ConnectionAbort : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.GroupFunction ControlByte = HamJet.Types.ISO11783Types.GroupFunction.ConnectionAbort;
        public byte[] RESERVED = new byte[4] { 0xFF, 0xFF, 0xFF, 0xFF };
        public uint PacketedPGN = new uint();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlByteMetadata = new FieldMetadata(nameof(ControlByte), 1, 1, 8, typeof(HamJet.Types.ISO11783Types.GroupFunction));
        public static FieldMetadata RESERVEDMetadata = new FieldMetadata(nameof(RESERVED), 2, 4, 8, typeof(byte[]));
        public static FieldMetadata PacketedPGNMetadata = new FieldMetadata(nameof(PacketedPGN), 3, 1, 24, typeof(uint));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlByteMetadata,
            RESERVEDMetadata,
            PacketedPGNMetadata,
        };


        /// Create a new, unfilled parameter group
        public ConnectionAbort()
        {
            
        for (uint i=0; i< 4; i++)
        {
            RESERVED[i] = new byte();
        }
        }
        /// Create a new parameter group filled with the given values
        public ConnectionAbort(uint packetedpgn)
        {
            
            this.PacketedPGN = packetedpgn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlByte=" + ControlByte.ToString()
                     + " " +
                    "RESERVED=" + "["+RESERVED[0].ToString()+"]" + "["+RESERVED[1].ToString()+"]" + "["+RESERVED[2].ToString()+"]" + "["+RESERVED[3].ToString()+"]"
                     + " " +
                    "PacketedPGN=" + PacketedPGN.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNConnectionAbort; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                ControlByte.PackInto( packer );

                for (uint i = 0; i < 4; i++)
                {
                    RESERVED[i].PackInto( 8, packer );
                }

                PacketedPGN.PackInto( 24, packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            ControlByte.UnpackFrom( unpacker );

            for (uint i = 0; i < 4; i++)
            {
                RESERVED[i].UnpackFrom( 8, unpacker );
            }

            PacketedPGN.UnpackFrom( 24, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlByte):
                    value = this.ControlByte;
                    break;
                case nameof(this.RESERVED):
                    value = this.RESERVED;
                    break;
                case nameof(this.PacketedPGN):
                    value = this.PacketedPGN;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.ControlByte = (HamJet.Types.ISO11783Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.RESERVED[arrayIndex] = (byte)value;
                    break;
                case 3:
                    this.PacketedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  An individual packet of a multi-packet message transfer.: 0xeb00
    //////////////////////////////////////////////////////////////////////////////
    public class TransportProtocolDataTransfer : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte SequenceNumber = new byte();
        public byte[] PacketisedData = new byte[7] ;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceNumberMetadata = new FieldMetadata(nameof(SequenceNumber), 1, 1, 8, typeof(byte));
        public static FieldMetadata PacketisedDataMetadata = new FieldMetadata(nameof(PacketisedData), 2, 7, 8, typeof(byte[]));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceNumberMetadata,
            PacketisedDataMetadata,
        };


        /// Create a new, unfilled parameter group
        public TransportProtocolDataTransfer()
        {
            
        for (uint i=0; i< 7; i++)
        {
            PacketisedData[i] = new byte();
        }
        }
        /// Create a new parameter group filled with the given values
        public TransportProtocolDataTransfer(byte sequencenumber, byte[] packetiseddata, uint numPacketisedData)
        {
            
            uint toCopy;
            this.SequenceNumber = sequencenumber;
            toCopy = numPacketisedData;
            if (numPacketisedData > 7)
            {
                toCopy = 7;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.PacketisedData[i] = packetiseddata[i];
            }
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceNumber=" + SequenceNumber.ToString()
                     + " " +
                    "PacketisedData=" + "["+PacketisedData[0].ToString()+"]" + "["+PacketisedData[1].ToString()+"]" + "["+PacketisedData[2].ToString()+"]" + "["+PacketisedData[3].ToString()+"]" + "["+PacketisedData[4].ToString()+"]" + "["+PacketisedData[5].ToString()+"]" + "["+PacketisedData[6].ToString()+"]"
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNTransportProtocolDataTransfer; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                SequenceNumber.PackInto( 8, packer );

                for (uint i = 0; i < 7; i++)
                {
                    PacketisedData[i].PackInto( 8, packer );
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            SequenceNumber.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < 7; i++)
            {
                PacketisedData[i].UnpackFrom( 8, unpacker );
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceNumber):
                    value = this.SequenceNumber;
                    break;
                case nameof(this.PacketisedData):
                    value = this.PacketisedData;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.SequenceNumber = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PacketisedData[arrayIndex] = (byte)value;
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Provides Coordinated Universal Time (UTC) and local-offset information for clock synchronisation.
    //  Default transmission mode is “on-request”.: 0xfee6
    //////////////////////////////////////////////////////////////////////////////
    public class TimeDate : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.ISO11783Types.Seconds Seconds = new HamJet.Types.ISO11783Types.Seconds();
        public HamJet.Types.ISO11783Types.Minutes Minutes = new HamJet.Types.ISO11783Types.Minutes();
        public HamJet.Types.ISO11783Types.Hours Hours = new HamJet.Types.ISO11783Types.Hours();
        public HamJet.Types.ISO11783Types.Month Month = new HamJet.Types.ISO11783Types.Month();
        public HamJet.Types.ISO11783Types.DayOfMonth Day = new HamJet.Types.ISO11783Types.DayOfMonth();
        public HamJet.Types.ISO11783Types.Year Year = new HamJet.Types.ISO11783Types.Year();
        public HamJet.Types.ISO11783Types.LocalMinuteOffset LocalMinuteOffset = new HamJet.Types.ISO11783Types.LocalMinuteOffset();
        public HamJet.Types.ISO11783Types.LocalHourOffset LocalHourOffset = new HamJet.Types.ISO11783Types.LocalHourOffset();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SecondsMetadata = new FieldMetadata(nameof(Seconds), 1, 1, 8, typeof(HamJet.Types.ISO11783Types.Seconds));
        public static FieldMetadata MinutesMetadata = new FieldMetadata(nameof(Minutes), 2, 1, 8, typeof(HamJet.Types.ISO11783Types.Minutes));
        public static FieldMetadata HoursMetadata = new FieldMetadata(nameof(Hours), 3, 1, 8, typeof(HamJet.Types.ISO11783Types.Hours));
        public static FieldMetadata MonthMetadata = new FieldMetadata(nameof(Month), 4, 1, 8, typeof(HamJet.Types.ISO11783Types.Month));
        public static FieldMetadata DayMetadata = new FieldMetadata(nameof(Day), 5, 1, 8, typeof(HamJet.Types.ISO11783Types.DayOfMonth));
        public static FieldMetadata YearMetadata = new FieldMetadata(nameof(Year), 6, 1, 8, typeof(HamJet.Types.ISO11783Types.Year));
        public static FieldMetadata LocalMinuteOffsetMetadata = new FieldMetadata(nameof(LocalMinuteOffset), 7, 1, 8, typeof(HamJet.Types.ISO11783Types.LocalMinuteOffset));
        public static FieldMetadata LocalHourOffsetMetadata = new FieldMetadata(nameof(LocalHourOffset), 8, 1, 8, typeof(HamJet.Types.ISO11783Types.LocalHourOffset));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SecondsMetadata,
            MinutesMetadata,
            HoursMetadata,
            MonthMetadata,
            DayMetadata,
            YearMetadata,
            LocalMinuteOffsetMetadata,
            LocalHourOffsetMetadata,
        };


        /// Create a new, unfilled parameter group
        public TimeDate()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public TimeDate(HamJet.Types.ISO11783Types.Seconds seconds, HamJet.Types.ISO11783Types.Minutes minutes, HamJet.Types.ISO11783Types.Hours hours, HamJet.Types.ISO11783Types.Month month, HamJet.Types.ISO11783Types.DayOfMonth day, HamJet.Types.ISO11783Types.Year year, HamJet.Types.ISO11783Types.LocalMinuteOffset localminuteoffset, HamJet.Types.ISO11783Types.LocalHourOffset localhouroffset)
        {
            
            this.Seconds = seconds;
            this.Minutes = minutes;
            this.Hours = hours;
            this.Month = month;
            this.Day = day;
            this.Year = year;
            this.LocalMinuteOffset = localminuteoffset;
            this.LocalHourOffset = localhouroffset;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Seconds=" + Seconds.ToString()
                     + " " +
                    "Minutes=" + Minutes.ToString()
                     + " " +
                    "Hours=" + Hours.ToString()
                     + " " +
                    "Month=" + Month.ToString()
                     + " " +
                    "Day=" + Day.ToString()
                     + " " +
                    "Year=" + Year.ToString()
                     + " " +
                    "LocalMinuteOffset=" + LocalMinuteOffset.ToString()
                     + " " +
                    "LocalHourOffset=" + LocalHourOffset.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNTimeDate; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (8); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                Seconds.PackInto( packer );

                Minutes.PackInto( packer );

                Hours.PackInto( packer );

                Month.PackInto( packer );

                Day.PackInto( packer );

                Year.PackInto( packer );

                LocalMinuteOffset.PackInto( packer );

                LocalHourOffset.PackInto( packer );
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            Seconds.UnpackFrom( unpacker );

            Minutes.UnpackFrom( unpacker );

            Hours.UnpackFrom( unpacker );

            Month.UnpackFrom( unpacker );

            Day.UnpackFrom( unpacker );

            Year.UnpackFrom( unpacker );

            LocalMinuteOffset.UnpackFrom( unpacker );

            LocalHourOffset.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Seconds):
                    value = this.Seconds;
                    break;
                case nameof(this.Minutes):
                    value = this.Minutes;
                    break;
                case nameof(this.Hours):
                    value = this.Hours;
                    break;
                case nameof(this.Month):
                    value = this.Month;
                    break;
                case nameof(this.Day):
                    value = this.Day;
                    break;
                case nameof(this.Year):
                    value = this.Year;
                    break;
                case nameof(this.LocalMinuteOffset):
                    value = this.LocalMinuteOffset;
                    break;
                case nameof(this.LocalHourOffset):
                    value = this.LocalHourOffset;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.Seconds = (HamJet.Types.ISO11783Types.Seconds)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Minutes = (HamJet.Types.ISO11783Types.Minutes)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Hours = (HamJet.Types.ISO11783Types.Hours)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Month = (HamJet.Types.ISO11783Types.Month)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Day = (HamJet.Types.ISO11783Types.DayOfMonth)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Year = (HamJet.Types.ISO11783Types.Year)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.LocalMinuteOffset = (HamJet.Types.ISO11783Types.LocalMinuteOffset)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.LocalHourOffset = (HamJet.Types.ISO11783Types.LocalHourOffset)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Identification of the component split into make, model, serial number, and unit number components separated by '`*`'.
    //  For blueARROW, the format is: `HAMJT*blue ARROW module-type*serial-number**`. An example is `HAMJT*blue ARROW JIM*B204050030600245-3**`.
    //  For AVX, the format is: `HAMJT*AVX unit-type*serial-number**`. An example is `HAMJT*AVX JCU*021123000345**`.: 0xfeeb
    //////////////////////////////////////////////////////////////////////////////
    public class ComponentIdentification : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Data.Utilities.Blob Identification = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata IdentificationMetadata = new FieldMetadata(nameof(Identification), 1, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            IdentificationMetadata,
        };


        /// Create a new, unfilled parameter group
        public ComponentIdentification()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ComponentIdentification(HamJet.Data.Utilities.Blob identification)
        {
            
            this.Identification = identification;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identification=" + HamJet.Data.Utilities.DataHelpers.DataToString(Identification.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNComponentIdentification; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (0 + Identification.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                for (uint i = 0; i < Identification.Count(); i++)
                {
                    packer.Add(Identification.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Identification.Allocate( blobSize );

            for (uint i = 0; i < Identification.Count(); i++)
            {
                Identification.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Identification):
                    value = this.Identification;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    // setFieldValue for blobs (Identification) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Software Identification with formatting as:
    //  blueARROW - `normal-version*backup-version*boot-block-version*protocol-version*`;
    //  MECS - `software-version**protocol-version*`;
    //  AVX - `package-version*application-version*bootloader-version*protocol-version*`.
    //  The protocol version is optional but required for any gateways.
    //  An example identification for a blueARROW JIM is `1.1B-5678*1.1C-5700*1.0-1234**`. Note the blank protocol version.
    //  An example identification for a MECS ACI is `5.4.0*2.0*`. ACI software v5.4.0 with XCP protocol version 2.0.
    //  An example identification for a AVX XCI is `12.345.1*2.5.12345.0.*5.9.3456.0*1.5*`.: 0xfeda
    //////////////////////////////////////////////////////////////////////////////
    public class SoftwareIdentification : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte NumberOfFields = new byte();
        public HamJet.Data.Utilities.Blob Identification = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata NumberOfFieldsMetadata = new FieldMetadata(nameof(NumberOfFields), 1, 1, 8, typeof(byte));
        public static FieldMetadata IdentificationMetadata = new FieldMetadata(nameof(Identification), 2, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            NumberOfFieldsMetadata,
            IdentificationMetadata,
        };


        /// Create a new, unfilled parameter group
        public SoftwareIdentification()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public SoftwareIdentification(byte numberoffields, HamJet.Data.Utilities.Blob identification)
        {
            
            this.NumberOfFields = numberoffields;
            this.Identification = identification;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "NumberOfFields=" + NumberOfFields.ToString()
                     + " " +
                    "Identification=" + HamJet.Data.Utilities.DataHelpers.DataToString(Identification.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNSoftwareIdentification; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1 + Identification.Count()); }

        /// Pack the fields into bytes and store in the buffer.
        ///
        /// @param into            The byte array to pack the fields into.
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        public uint PackIntoBytes( byte[] into )
        {
            return this.Pack( new Packer(into) );
        }

        public uint Pack( IPacker packer )
        {
            if ( packer.Capacity() >= this.EncodedSize() )
            {

                NumberOfFields.PackInto( 8, packer );

                for (uint i = 0; i < Identification.Count(); i++)
                {
                    packer.Add(Identification.Byte(i), 8);
                }
                // Pack any dead space with '1's (as per general CAN and NMEA2000 guidelines)
                // This won't add anything if we are already byte-aligned...
                packer.SkipToBoundary();

                return packer.Size();
            }
            else
            {
                return 0;
            }
        }

        /// @see IPackable.UnpackFromBytes
        ///
        public void UnpackFromBytes( byte[] bytes )
        {
            this.Unpack( new Unpacker( bytes ) );
        }

        public bool Unpack( IUnpacker unpacker )
        {
            int bufferLength = unpacker.Remaining();
            if ( bufferLength < 1 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Identification.Allocate( blobSize );

            NumberOfFields.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Identification.Count(); i++)
            {
                Identification.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.NumberOfFields):
                    value = this.NumberOfFields;
                    break;
                case nameof(this.Identification):
                    value = this.Identification;
                    break;
                default:
                    // Leave at null
                    break;
            }
            return value;
        }
        
        public void SetFieldValue( byte fieldNo, object value, int arrayIndex = -1 )
        {
            switch ( fieldNo )
            {
                case 1:
                    this.NumberOfFields = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    // setFieldValue for blobs (Identification) not implemented
                    break;
                default:
                    break;
            }
        }
    };



    public class ISO11783ProtocolMap
    {
        private static List<(string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _lookup = new List<(string, PGNumber, Type, FieldMetadata[])>()
        {
        };

        private static Dictionary<string, (string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _dictionaryPGName = _lookup.ToDictionary( e => e.PGName, e => e, StringComparer.OrdinalIgnoreCase );

        private static Dictionary<PGNumber, (string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _dictionaryPGN = _lookup.ToDictionary( e => e.PGN, e => e);

        // pgName is expected to have spaces removed.
        // The lookup is also case insensitive.
        public static FieldMetadata[] GetFieldMetaData( string pgName )
        {
            if ( _dictionaryPGName.TryGetValue( pgName, out var result ) )
            {
                return result.FieldMetadata;
            }
            return null;
        }

        public static PGNumber? GetPGN( string pgName )
        {
            if ( _dictionaryPGName.TryGetValue( pgName, out var result ) )
            {
                return result.PGN;
            }
            return null;
        }

        public static FieldMetadata[] GetFieldMetaData( PGNumber pgn )
        {
            if ( _dictionaryPGN.TryGetValue(pgn, out var result) )
            {
                return result.FieldMetadata;
            }
            return null;
        }

        public static string GetPGName( PGNumber pgn )
        {
            if ( _dictionaryPGN.TryGetValue( pgn, out var result ) )
            {
                return result.PGName;
            }
            return null;
        }

        public static (PGNumber PGN, uint FieldNo) GetPGAndFieldNo( string pgName, string fieldName )
        {
            if ( _dictionaryPGName.TryGetValue( pgName, out var result ) )
            {
                var field = result.FieldMetadata.FirstOrDefault( f => string.Equals( f.Name, fieldName, StringComparison.OrdinalIgnoreCase ) );

                if ( field.Name != null )
                {
                    return (result.PGN, field.FieldNo);
                }
            }

            // Failed
            return default;
        }

        public static (Type PGType, FieldMetadata[] FieldMetadata) GetPGAndFieldMetadata( PGNumber pgn )
        {
            if ( _dictionaryPGN.TryGetValue( pgn, out var result ) )
            {
                return (result.PGType, result.FieldMetadata);
            }
            return default;
        }
    }
}
// namespace HamJet.Protocols.ISO11783Protocol











































