/// Packable struct declaration for NMEA2000 Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/NMEA2000Protocol/Protocol.cs -d ../../Platform/NMEA2000Types/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.NMEA2000Protocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  The Request / Command / Acknowledge Group type of function is defined by first field.  The message will be a Request, Command, or Acknowledge Group Function.  These are defined as follows:
    //  Request Group Function ( 0 ): This message requests the transmission of a specific set of data in a Parameter Group by setting variable parameters within the Parameter Group specified by the field number.
    //  Field number and parameter value may appear in any order in this message.  When multiple fields and parameters are specified the request is treated as an "AND" function.
    //  This PGN may be used to set the transmission interval and the delay before the first transmission.
    //  It is recommended that only a System Tool alters the values of transmission time and that they be maintained after power cycling.
    //  All parameter value fields of this request must be padded if necessary to ensure byte boundaries are adhered to.
    //  Command Group Function ( 1 ): This Command message is directed to a specific address, the Global Address (255) shall not be used.
    //  This command sets the value of one, some or all parameters in a Parameter Group.
    //  The number of parameters to set is in field 5, then follows the field number and the new value repeated for each of them.
    //  A Parameter Group may contain one group of parameters out of multiple instances where the instance number of the group is given in one field.
    //  A command to set any parameter of such a group must contain the field number and value of the group instance number.
    //  Example is setting the name of a Tracked Target in PGN 128520, where the Target ID must be specified with the new Name.
    //  The field number and value of the group instance is included in the number of parameters to set (field 5) and is listed together with them.
    //  Field number and parameter value may appear in any order in this message, also all parameter value fields will be padded if necessary to ensure byte boundaries are adhered to.
    //  Acknowledge Group Function ( 2 ):  The Acknowledgement Reply is transmitted in response to a Request or Command Group Function message.
    //  In response to the Request Command, the Acknowledge is only required for a request that cannot be complied with.  All fields applicable to the requested message are transmitted,
    //  fields where the error does not exist are set to 0x0 (No Error/Acknowledge).
    //  Read Fields Group Function ( 3 ):  This Read Fields Group Function provides a means to read specific fields in a PGN.
    //  The receiver of this message is expected to transmit to the sender a Read Fields Reply Group Function.
    //  Read Fields Reply Group Function ( 4 ):  This Read Fields Reply Group Function is a reply to the Read Fields Group Function.
    //  Write Fields Group Function ( 5 ): This Write Fields Group Function provides a means to write specific fields in a PGN.
    //  The receiver of this message is expected to transmit to the sender a Write Fields Reply Group Function.
    //  Write Fields Reply Group Function ( 6 ):  This Write Fields Reply Group Function is a reply to the Write Fields Group Function.: 0x1ed00
    //////////////////////////////////////////////////////////////////////////////
    public class RequestGroupFunction : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.GroupFunction ComplexRequestGroupFunctionCode = HamJet.Types.NMEA2000Types.GroupFunction.RequestMessage;
        public uint RequestedPGN = new uint();
        public uint TransmissionInterval = new uint();
        public ushort TransmissionIntervalOffset = new ushort();
        public byte NumberOfPairsOfRequestParameters = new byte();
        public HamJet.Data.Utilities.Blob Parameters = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ComplexRequestGroupFunctionCodeMetadata = new FieldMetadata(nameof(ComplexRequestGroupFunctionCode), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.GroupFunction));
        public static FieldMetadata RequestedPGNMetadata = new FieldMetadata(nameof(RequestedPGN), 2, 1, 24, typeof(uint));
        public static FieldMetadata TransmissionIntervalMetadata = new FieldMetadata(nameof(TransmissionInterval), 3, 1, 32, typeof(uint));
        public static FieldMetadata TransmissionIntervalOffsetMetadata = new FieldMetadata(nameof(TransmissionIntervalOffset), 4, 1, 16, typeof(ushort));
        public static FieldMetadata NumberOfPairsOfRequestParametersMetadata = new FieldMetadata(nameof(NumberOfPairsOfRequestParameters), 5, 1, 8, typeof(byte));
        public static FieldMetadata ParametersMetadata = new FieldMetadata(nameof(Parameters), 6, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ComplexRequestGroupFunctionCodeMetadata,
            RequestedPGNMetadata,
            TransmissionIntervalMetadata,
            TransmissionIntervalOffsetMetadata,
            NumberOfPairsOfRequestParametersMetadata,
            ParametersMetadata,
        };


        /// Create a new, unfilled parameter group
        public RequestGroupFunction()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public RequestGroupFunction(uint requestedpgn, uint transmissioninterval, ushort transmissionintervaloffset, byte numberofpairsofrequestparameters, HamJet.Data.Utilities.Blob parameters)
        {
            
            this.RequestedPGN = requestedpgn;
            this.TransmissionInterval = transmissioninterval;
            this.TransmissionIntervalOffset = transmissionintervaloffset;
            this.NumberOfPairsOfRequestParameters = numberofpairsofrequestparameters;
            this.Parameters = parameters;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ComplexRequestGroupFunctionCode=" + ComplexRequestGroupFunctionCode.ToString()
                     + " " +
                    "RequestedPGN=" + RequestedPGN.ToString()
                     + " " +
                    "TransmissionInterval=" + TransmissionInterval.ToString()
                     + " " +
                    "TransmissionIntervalOffset=" + TransmissionIntervalOffset.ToString()
                     + " " +
                    "NumberOfPairsOfRequestParameters=" + NumberOfPairsOfRequestParameters.ToString()
                     + " " +
                    "Parameters=" + HamJet.Data.Utilities.DataHelpers.DataToString(Parameters.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNRequestGroupFunction; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (11 + Parameters.Count()); }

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

                ComplexRequestGroupFunctionCode.PackInto( packer );

                RequestedPGN.PackInto( 24, packer );

                TransmissionInterval.PackInto( 32, packer );

                TransmissionIntervalOffset.PackInto( 16, packer );

                NumberOfPairsOfRequestParameters.PackInto( 8, packer );

                for (uint i = 0; i < Parameters.Count(); i++)
                {
                    packer.Add(Parameters.Byte(i), 8);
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
            if ( bufferLength < 11 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Parameters.Allocate( blobSize );

            ComplexRequestGroupFunctionCode.UnpackFrom( unpacker );

            RequestedPGN.UnpackFrom( 24, unpacker );

            TransmissionInterval.UnpackFrom( 32, unpacker );

            TransmissionIntervalOffset.UnpackFrom( 16, unpacker );

            NumberOfPairsOfRequestParameters.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Parameters.Count(); i++)
            {
                Parameters.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ComplexRequestGroupFunctionCode):
                    value = this.ComplexRequestGroupFunctionCode;
                    break;
                case nameof(this.RequestedPGN):
                    value = this.RequestedPGN;
                    break;
                case nameof(this.TransmissionInterval):
                    value = this.TransmissionInterval;
                    break;
                case nameof(this.TransmissionIntervalOffset):
                    value = this.TransmissionIntervalOffset;
                    break;
                case nameof(this.NumberOfPairsOfRequestParameters):
                    value = this.NumberOfPairsOfRequestParameters;
                    break;
                case nameof(this.Parameters):
                    value = this.Parameters;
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
                    this.ComplexRequestGroupFunctionCode = (HamJet.Types.NMEA2000Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.RequestedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TransmissionInterval = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.TransmissionIntervalOffset = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.NumberOfPairsOfRequestParameters = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    // setFieldValue for blobs (Parameters) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  See Request Group Function for description.: 0x1ed00
    //////////////////////////////////////////////////////////////////////////////
    public class AcknowledgeGroupFunction : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.GroupFunction AcknowledgmentGroupFunctionCode = HamJet.Types.NMEA2000Types.GroupFunction.AcknowledgeMessage;
        public uint CommandedPGN = new uint();
        public HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement PGNErrorCode = new HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement();
        public HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement TransmissionInterval_PriorityErrorCode = new HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement();
        public byte NumberOfRequestedOrCommandedParameters = new byte();
        public HamJet.Data.Utilities.Blob Parameters = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AcknowledgmentGroupFunctionCodeMetadata = new FieldMetadata(nameof(AcknowledgmentGroupFunctionCode), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.GroupFunction));
        public static FieldMetadata CommandedPGNMetadata = new FieldMetadata(nameof(CommandedPGN), 2, 1, 24, typeof(uint));
        public static FieldMetadata PGNErrorCodeMetadata = new FieldMetadata(nameof(PGNErrorCode), 3, 1, 4, typeof(HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement));
        public static FieldMetadata TransmissionInterval_PriorityErrorCodeMetadata = new FieldMetadata(nameof(TransmissionInterval_PriorityErrorCode), 4, 1, 4, typeof(HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement));
        public static FieldMetadata NumberOfRequestedOrCommandedParametersMetadata = new FieldMetadata(nameof(NumberOfRequestedOrCommandedParameters), 5, 1, 8, typeof(byte));
        public static FieldMetadata ParametersMetadata = new FieldMetadata(nameof(Parameters), 6, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AcknowledgmentGroupFunctionCodeMetadata,
            CommandedPGNMetadata,
            PGNErrorCodeMetadata,
            TransmissionInterval_PriorityErrorCodeMetadata,
            NumberOfRequestedOrCommandedParametersMetadata,
            ParametersMetadata,
        };


        /// Create a new, unfilled parameter group
        public AcknowledgeGroupFunction()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AcknowledgeGroupFunction(uint commandedpgn, HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement pgnerrorcode, HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement transmissioninterval_priorityerrorcode, byte numberofrequestedorcommandedparameters, HamJet.Data.Utilities.Blob parameters)
        {
            
            this.CommandedPGN = commandedpgn;
            this.PGNErrorCode = pgnerrorcode;
            this.TransmissionInterval_PriorityErrorCode = transmissioninterval_priorityerrorcode;
            this.NumberOfRequestedOrCommandedParameters = numberofrequestedorcommandedparameters;
            this.Parameters = parameters;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "AcknowledgmentGroupFunctionCode=" + AcknowledgmentGroupFunctionCode.ToString()
                     + " " +
                    "CommandedPGN=" + CommandedPGN.ToString()
                     + " " +
                    "PGNErrorCode=" + PGNErrorCode.ToString()
                     + " " +
                    "TransmissionInterval_PriorityErrorCode=" + TransmissionInterval_PriorityErrorCode.ToString()
                     + " " +
                    "NumberOfRequestedOrCommandedParameters=" + NumberOfRequestedOrCommandedParameters.ToString()
                     + " " +
                    "Parameters=" + HamJet.Data.Utilities.DataHelpers.DataToString(Parameters.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAcknowledgeGroupFunction; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6 + Parameters.Count()); }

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

                AcknowledgmentGroupFunctionCode.PackInto( packer );

                CommandedPGN.PackInto( 24, packer );

                PGNErrorCode.PackInto( packer );

                TransmissionInterval_PriorityErrorCode.PackInto( packer );

                NumberOfRequestedOrCommandedParameters.PackInto( 8, packer );

                for (uint i = 0; i < Parameters.Count(); i++)
                {
                    packer.Add(Parameters.Byte(i), 8);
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
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Parameters.Allocate( blobSize );

            AcknowledgmentGroupFunctionCode.UnpackFrom( unpacker );

            CommandedPGN.UnpackFrom( 24, unpacker );

            PGNErrorCode.UnpackFrom( unpacker );

            TransmissionInterval_PriorityErrorCode.UnpackFrom( unpacker );

            NumberOfRequestedOrCommandedParameters.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Parameters.Count(); i++)
            {
                Parameters.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.AcknowledgmentGroupFunctionCode):
                    value = this.AcknowledgmentGroupFunctionCode;
                    break;
                case nameof(this.CommandedPGN):
                    value = this.CommandedPGN;
                    break;
                case nameof(this.PGNErrorCode):
                    value = this.PGNErrorCode;
                    break;
                case nameof(this.TransmissionInterval_PriorityErrorCode):
                    value = this.TransmissionInterval_PriorityErrorCode;
                    break;
                case nameof(this.NumberOfRequestedOrCommandedParameters):
                    value = this.NumberOfRequestedOrCommandedParameters;
                    break;
                case nameof(this.Parameters):
                    value = this.Parameters;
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
                    this.AcknowledgmentGroupFunctionCode = (HamJet.Types.NMEA2000Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CommandedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.PGNErrorCode = (HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.TransmissionInterval_PriorityErrorCode = (HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.NumberOfRequestedOrCommandedParameters = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    // setFieldValue for blobs (Parameters) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  See Request Group Function for description.: 0x1ed00
    //////////////////////////////////////////////////////////////////////////////
    public class CommandGroupFunction : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.GroupFunction CommandGroupFunctionCode = HamJet.Types.NMEA2000Types.GroupFunction.CommandMessage;
        public uint CommandedPGN = new uint();
        public HamJet.Types.NMEA2000Types.PrioritySet PrioritySetting = new HamJet.Types.NMEA2000Types.PrioritySet();
        public byte NumberOfPairsOfCommandedParameters = new byte();
        public HamJet.Data.Utilities.Blob Parameters = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CommandGroupFunctionCodeMetadata = new FieldMetadata(nameof(CommandGroupFunctionCode), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.GroupFunction));
        public static FieldMetadata CommandedPGNMetadata = new FieldMetadata(nameof(CommandedPGN), 2, 1, 24, typeof(uint));
        public static FieldMetadata PrioritySettingMetadata = new FieldMetadata(nameof(PrioritySetting), 3, 1, 4, typeof(HamJet.Types.NMEA2000Types.PrioritySet));
        public static FieldMetadata NumberOfPairsOfCommandedParametersMetadata = new FieldMetadata(nameof(NumberOfPairsOfCommandedParameters), 5, 1, 8, typeof(byte));
        public static FieldMetadata ParametersMetadata = new FieldMetadata(nameof(Parameters), 6, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CommandGroupFunctionCodeMetadata,
            CommandedPGNMetadata,
            PrioritySettingMetadata,
            NumberOfPairsOfCommandedParametersMetadata,
            ParametersMetadata,
        };


        /// Create a new, unfilled parameter group
        public CommandGroupFunction()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CommandGroupFunction(uint commandedpgn, HamJet.Types.NMEA2000Types.PrioritySet prioritysetting, byte numberofpairsofcommandedparameters, HamJet.Data.Utilities.Blob parameters)
        {
            
            this.CommandedPGN = commandedpgn;
            this.PrioritySetting = prioritysetting;
            this.NumberOfPairsOfCommandedParameters = numberofpairsofcommandedparameters;
            this.Parameters = parameters;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CommandGroupFunctionCode=" + CommandGroupFunctionCode.ToString()
                     + " " +
                    "CommandedPGN=" + CommandedPGN.ToString()
                     + " " +
                    "PrioritySetting=" + PrioritySetting.ToString()
                     + " " +
                    "NumberOfPairsOfCommandedParameters=" + NumberOfPairsOfCommandedParameters.ToString()
                     + " " +
                    "Parameters=" + HamJet.Data.Utilities.DataHelpers.DataToString(Parameters.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCommandGroupFunction; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6 + Parameters.Count()); }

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

                CommandGroupFunctionCode.PackInto( packer );

                CommandedPGN.PackInto( 24, packer );

                PrioritySetting.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );

                NumberOfPairsOfCommandedParameters.PackInto( 8, packer );

                for (uint i = 0; i < Parameters.Count(); i++)
                {
                    packer.Add(Parameters.Byte(i), 8);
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
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Parameters.Allocate( blobSize );

            CommandGroupFunctionCode.UnpackFrom( unpacker );

            CommandedPGN.UnpackFrom( 24, unpacker );

            PrioritySetting.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            NumberOfPairsOfCommandedParameters.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Parameters.Count(); i++)
            {
                Parameters.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CommandGroupFunctionCode):
                    value = this.CommandGroupFunctionCode;
                    break;
                case nameof(this.CommandedPGN):
                    value = this.CommandedPGN;
                    break;
                case nameof(this.PrioritySetting):
                    value = this.PrioritySetting;
                    break;
                case nameof(this.NumberOfPairsOfCommandedParameters):
                    value = this.NumberOfPairsOfCommandedParameters;
                    break;
                case nameof(this.Parameters):
                    value = this.Parameters;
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
                    this.CommandGroupFunctionCode = (HamJet.Types.NMEA2000Types.GroupFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CommandedPGN = (uint)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.PrioritySetting = (HamJet.Types.NMEA2000Types.PrioritySet)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.NumberOfPairsOfCommandedParameters = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    // setFieldValue for blobs (Parameters) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  The list of PGNs transmitted or received by this module.
    //  On J1939 networks, requesting this PGN will cause a receive list PGN and a separate
    //  transmit list PGN to be transmitted. See the function code field for the type.: 0x1ee00
    //////////////////////////////////////////////////////////////////////////////
    public class PGNList : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode GroupFunction = new HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode();
        public HamJet.Data.Utilities.Blob ParameterGroupNumbers = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GroupFunctionMetadata = new FieldMetadata(nameof(GroupFunction), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode));
        public static FieldMetadata ParameterGroupNumbersMetadata = new FieldMetadata(nameof(ParameterGroupNumbers), 2, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GroupFunctionMetadata,
            ParameterGroupNumbersMetadata,
        };


        /// Create a new, unfilled parameter group
        public PGNList()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PGNList(HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode groupfunction, HamJet.Data.Utilities.Blob parametergroupnumbers)
        {
            
            this.GroupFunction = groupfunction;
            this.ParameterGroupNumbers = parametergroupnumbers;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "GroupFunction=" + GroupFunction.ToString()
                     + " " +
                    "ParameterGroupNumbers=" + HamJet.Data.Utilities.DataHelpers.DataToString(ParameterGroupNumbers.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPGNList; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1 + ParameterGroupNumbers.Count()); }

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

                GroupFunction.PackInto( packer );

                for (uint i = 0; i < ParameterGroupNumbers.Count(); i++)
                {
                    packer.Add(ParameterGroupNumbers.Byte(i), 8);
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
            ParameterGroupNumbers.Allocate( blobSize );

            GroupFunction.UnpackFrom( unpacker );

            for (uint i = 0; i < ParameterGroupNumbers.Count(); i++)
            {
                ParameterGroupNumbers.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.GroupFunction):
                    value = this.GroupFunction;
                    break;
                case nameof(this.ParameterGroupNumbers):
                    value = this.ParameterGroupNumbers;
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
                    this.GroupFunction = (HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    // setFieldValue for blobs (ParameterGroupNumbers) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN provides a regular transmission of UTC time and
    //  date, as well as a synchronising mechanism for measurement data.: 0x1f010
    //////////////////////////////////////////////////////////////////////////////
    public class SystemTime : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.TimeSource Source = new HamJet.Types.NMEA2000Types.TimeSource();
        public HamJet.Types.NMEA2000Types.GenericDate Date = new HamJet.Types.NMEA2000Types.GenericDate();
        public HamJet.Types.NMEA2000Types.GenericTimeOfDay Time = new HamJet.Types.NMEA2000Types.GenericTimeOfDay();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SIDMetadata = new FieldMetadata(nameof(SID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata SourceMetadata = new FieldMetadata(nameof(Source), 2, 1, 4, typeof(HamJet.Types.NMEA2000Types.TimeSource));
        public static FieldMetadata DateMetadata = new FieldMetadata(nameof(Date), 4, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericDate));
        public static FieldMetadata TimeMetadata = new FieldMetadata(nameof(Time), 5, 1, 32, typeof(HamJet.Types.NMEA2000Types.GenericTimeOfDay));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SIDMetadata,
            SourceMetadata,
            DateMetadata,
            TimeMetadata,
        };


        /// Create a new, unfilled parameter group
        public SystemTime()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public SystemTime(HamJet.Types.NMEA2000Types.SequenceID sid, HamJet.Types.NMEA2000Types.TimeSource source, HamJet.Types.NMEA2000Types.GenericDate date, HamJet.Types.NMEA2000Types.GenericTimeOfDay time)
        {
            
            this.SID = sid;
            this.Source = source;
            this.Date = date;
            this.Time = time;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SID=" + SID.ToString()
                     + " " +
                    "Source=" + Source.ToString()
                     + " " +
                    "Date=" + Date.ToString()
                     + " " +
                    "Time=" + Time.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNSystemTime; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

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

                SID.PackInto( packer );

                Source.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );

                Date.PackInto( packer );

                Time.PackInto( packer );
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

            SID.UnpackFrom( unpacker );

            Source.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            Date.UnpackFrom( unpacker );

            Time.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SID):
                    value = this.SID;
                    break;
                case nameof(this.Source):
                    value = this.Source;
                    break;
                case nameof(this.Date):
                    value = this.Date;
                    break;
                case nameof(this.Time):
                    value = this.Time;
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
                    this.SID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Source = (HamJet.Types.NMEA2000Types.TimeSource)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Date = (HamJet.Types.NMEA2000Types.GenericDate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Time = (HamJet.Types.NMEA2000Types.GenericTimeOfDay)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN shall be transmitted by all NMEA devices.
    //  Reception of this PGN confirms that a device is still present on the network.
    //  Reception of this PGN may also be used to maintain an address to NAME association table within the receiving device.
    //  The transmission interval may be used by the receiving unit to determine the time-out value for the connection supervision.
    //  The value contained in Field 1 of this PGN reflects the PGN's current Transmission Interval. Changes to this PGN's Transmission
    //  Interval shall be reflected in Field 1: 0x1f011
    //////////////////////////////////////////////////////////////////////////////
    public class Heartbeat : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.DataInterval UpdateRate = new HamJet.Types.NMEA2000Types.DataInterval();
        public HamJet.Types.NMEA2000Types.GenericCounterShort HeartbeatSequenceCounter = new HamJet.Types.NMEA2000Types.GenericCounterShort();
        public HamJet.Types.NMEA2000Types.CANState Class1CANControllerState = new HamJet.Types.NMEA2000Types.CANState();
        public HamJet.Types.NMEA2000Types.CANState Class2SecondCANControllerState = new HamJet.Types.NMEA2000Types.CANState();
        public HamJet.Types.NMEA2000Types.DeviceStatus EquipmentStatus = new HamJet.Types.NMEA2000Types.DeviceStatus();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata UpdateRateMetadata = new FieldMetadata(nameof(UpdateRate), 1, 1, 16, typeof(HamJet.Types.NMEA2000Types.DataInterval));
        public static FieldMetadata HeartbeatSequenceCounterMetadata = new FieldMetadata(nameof(HeartbeatSequenceCounter), 2, 1, 8, typeof(HamJet.Types.NMEA2000Types.GenericCounterShort));
        public static FieldMetadata Class1CANControllerStateMetadata = new FieldMetadata(nameof(Class1CANControllerState), 3, 1, 2, typeof(HamJet.Types.NMEA2000Types.CANState));
        public static FieldMetadata Class2SecondCANControllerStateMetadata = new FieldMetadata(nameof(Class2SecondCANControllerState), 4, 1, 2, typeof(HamJet.Types.NMEA2000Types.CANState));
        public static FieldMetadata EquipmentStatusMetadata = new FieldMetadata(nameof(EquipmentStatus), 5, 1, 2, typeof(HamJet.Types.NMEA2000Types.DeviceStatus));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            UpdateRateMetadata,
            HeartbeatSequenceCounterMetadata,
            Class1CANControllerStateMetadata,
            Class2SecondCANControllerStateMetadata,
            EquipmentStatusMetadata,
        };


        /// Create a new, unfilled parameter group
        public Heartbeat()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public Heartbeat(HamJet.Types.NMEA2000Types.DataInterval updaterate, HamJet.Types.NMEA2000Types.GenericCounterShort heartbeatsequencecounter, HamJet.Types.NMEA2000Types.CANState class1cancontrollerstate, HamJet.Types.NMEA2000Types.CANState class2secondcancontrollerstate, HamJet.Types.NMEA2000Types.DeviceStatus equipmentstatus)
        {
            
            this.UpdateRate = updaterate;
            this.HeartbeatSequenceCounter = heartbeatsequencecounter;
            this.Class1CANControllerState = class1cancontrollerstate;
            this.Class2SecondCANControllerState = class2secondcancontrollerstate;
            this.EquipmentStatus = equipmentstatus;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "UpdateRate=" + UpdateRate.ToString()
                     + " " +
                    "HeartbeatSequenceCounter=" + HeartbeatSequenceCounter.ToString()
                     + " " +
                    "Class1CANControllerState=" + Class1CANControllerState.ToString()
                     + " " +
                    "Class2SecondCANControllerState=" + Class2SecondCANControllerState.ToString()
                     + " " +
                    "EquipmentStatus=" + EquipmentStatus.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHeartbeat; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 7; }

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

                UpdateRate.PackInto( packer );

                HeartbeatSequenceCounter.PackInto( packer );

                Class1CANControllerState.PackInto( packer );

                Class2SecondCANControllerState.PackInto( packer );

                EquipmentStatus.PackInto( packer );

                // 2 bit fill
                packer.Add( 0xFFFFFFFFu, 2 );

                // 32 bit fill
                packer.Add( 0xFFFFFFFFu, 32 );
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

            UpdateRate.UnpackFrom( unpacker );

            HeartbeatSequenceCounter.UnpackFrom( unpacker );

            Class1CANControllerState.UnpackFrom( unpacker );

            Class2SecondCANControllerState.UnpackFrom( unpacker );

            EquipmentStatus.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.UpdateRate):
                    value = this.UpdateRate;
                    break;
                case nameof(this.HeartbeatSequenceCounter):
                    value = this.HeartbeatSequenceCounter;
                    break;
                case nameof(this.Class1CANControllerState):
                    value = this.Class1CANControllerState;
                    break;
                case nameof(this.Class2SecondCANControllerState):
                    value = this.Class2SecondCANControllerState;
                    break;
                case nameof(this.EquipmentStatus):
                    value = this.EquipmentStatus;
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
                    this.UpdateRate = (HamJet.Types.NMEA2000Types.DataInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HeartbeatSequenceCounter = (HamJet.Types.NMEA2000Types.GenericCounterShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Class1CANControllerState = (HamJet.Types.NMEA2000Types.CANState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Class2SecondCANControllerState = (HamJet.Types.NMEA2000Types.CANState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EquipmentStatus = (HamJet.Types.NMEA2000Types.DeviceStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Provides product information onto the network that could be important for determining quality of data coming from this product. Each
    //  field must be provided if the data is typically available from such a product. At minimum the NMEA Network Database Version,
    //  NMEA Manufacturer's Product Code, and NMEA Certification Level must be provided.
    //  All ISO Request (PGN 059904) requests for the Product Information parameter group shall be destination address specific (as
    //  opposed to global). Once a node issues an ISO Request for Product Information, the node shall not issue a subsequent ISO
    //  Request for Product Information until the full response has been received for the first request or the response has timed out in
    //  accordance with ISO 11783-3, "Controller response time and time out defaults".
    //  All NMEA Request group function (PGN 126208) requests for the Product Information parameter group without specifying request
    //  parameters shall be destination address specific (as opposed to global). Once a node issues an NMEA Request for Product
    //  Information, the node shall not issue a subsequent NMEA Request for Product Information until the full response has been received
    //  for the first request or the response has timed out in accordance with ISO 11783-3, "Controller response time and time out defaults".
    //  Note 1: NMEA encourages manufacturers to provide the capability to support multiple NMEA Network Message database versions
    //  within their product. This provides a means for manufacturers products to retain backwards compatibility with previous versions of
    //  the database and existing legacy products.
    //  This parameter group contains static information and therefore should not be requested periodically, but may be requested as
    //  needed.: 0x1f014
    //////////////////////////////////////////////////////////////////////////////
    public class ProductInformation : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.GenericNumericIDMedium NMEANetworkMessageDatabaseVersion = new HamJet.Types.NMEA2000Types.GenericNumericIDMedium();
        public HamJet.Types.NMEA2000Types.GenericNumericIDMedium NMEAManufacturersProductCode = new HamJet.Types.NMEA2000Types.GenericNumericIDMedium();
        public HamJet.Data.Utilities.Blob ManufacturersModelID = new HamJet.Data.Utilities.Blob();
        public HamJet.Data.Utilities.Blob ManufacturersSoftwareVersionCode = new HamJet.Data.Utilities.Blob();
        public HamJet.Data.Utilities.Blob ManufacturersModelVersion = new HamJet.Data.Utilities.Blob();
        public HamJet.Data.Utilities.Blob ManufacturersModelSerialCode = new HamJet.Data.Utilities.Blob();
        public HamJet.Types.NMEA2000Types.NMEACertificationLevel NMEA2000CertificationLevel = new HamJet.Types.NMEA2000Types.NMEACertificationLevel();
        public HamJet.Types.NMEA2000Types.LoadEquivalencyNumber LoadEquivalency = new HamJet.Types.NMEA2000Types.LoadEquivalencyNumber();

        
        // Field Bounds
        public const uint ManufacturersModelIDCapacity = 32;
        public const uint ManufacturersSoftwareVersionCodeCapacity = 32;
        public const uint ManufacturersModelVersionCapacity = 32;
        public const uint ManufacturersModelSerialCodeCapacity = 32;

        
        // Field Metadata
        public static FieldMetadata NMEANetworkMessageDatabaseVersionMetadata = new FieldMetadata(nameof(NMEANetworkMessageDatabaseVersion), 1, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericNumericIDMedium));
        public static FieldMetadata NMEAManufacturersProductCodeMetadata = new FieldMetadata(nameof(NMEAManufacturersProductCode), 2, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericNumericIDMedium));
        public static FieldMetadata ManufacturersModelIDMetadata = new FieldMetadata(nameof(ManufacturersModelID), 3, 32, 8, typeof(HamJet.Data.Utilities.Blob));
        public static FieldMetadata ManufacturersSoftwareVersionCodeMetadata = new FieldMetadata(nameof(ManufacturersSoftwareVersionCode), 4, 32, 8, typeof(HamJet.Data.Utilities.Blob));
        public static FieldMetadata ManufacturersModelVersionMetadata = new FieldMetadata(nameof(ManufacturersModelVersion), 5, 32, 8, typeof(HamJet.Data.Utilities.Blob));
        public static FieldMetadata ManufacturersModelSerialCodeMetadata = new FieldMetadata(nameof(ManufacturersModelSerialCode), 6, 32, 8, typeof(HamJet.Data.Utilities.Blob));
        public static FieldMetadata NMEA2000CertificationLevelMetadata = new FieldMetadata(nameof(NMEA2000CertificationLevel), 7, 1, 8, typeof(HamJet.Types.NMEA2000Types.NMEACertificationLevel));
        public static FieldMetadata LoadEquivalencyMetadata = new FieldMetadata(nameof(LoadEquivalency), 8, 1, 8, typeof(HamJet.Types.NMEA2000Types.LoadEquivalencyNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            NMEANetworkMessageDatabaseVersionMetadata,
            NMEAManufacturersProductCodeMetadata,
            ManufacturersModelIDMetadata,
            ManufacturersSoftwareVersionCodeMetadata,
            ManufacturersModelVersionMetadata,
            ManufacturersModelSerialCodeMetadata,
            NMEA2000CertificationLevelMetadata,
            LoadEquivalencyMetadata,
        };


        /// Create a new, unfilled parameter group
        public ProductInformation()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ProductInformation(HamJet.Types.NMEA2000Types.GenericNumericIDMedium nmeanetworkmessagedatabaseversion, HamJet.Types.NMEA2000Types.GenericNumericIDMedium nmeamanufacturersproductcode, HamJet.Data.Utilities.Blob manufacturersmodelid, HamJet.Data.Utilities.Blob manufacturerssoftwareversioncode, HamJet.Data.Utilities.Blob manufacturersmodelversion, HamJet.Data.Utilities.Blob manufacturersmodelserialcode, HamJet.Types.NMEA2000Types.NMEACertificationLevel nmea2000certificationlevel, HamJet.Types.NMEA2000Types.LoadEquivalencyNumber loadequivalency)
        {
            
            this.NMEANetworkMessageDatabaseVersion = nmeanetworkmessagedatabaseversion;
            this.NMEAManufacturersProductCode = nmeamanufacturersproductcode;
            this.ManufacturersModelID = manufacturersmodelid;
            this.ManufacturersSoftwareVersionCode = manufacturerssoftwareversioncode;
            this.ManufacturersModelVersion = manufacturersmodelversion;
            this.ManufacturersModelSerialCode = manufacturersmodelserialcode;
            this.NMEA2000CertificationLevel = nmea2000certificationlevel;
            this.LoadEquivalency = loadequivalency;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "NMEANetworkMessageDatabaseVersion=" + NMEANetworkMessageDatabaseVersion.ToString()
                     + " " +
                    "NMEAManufacturersProductCode=" + NMEAManufacturersProductCode.ToString()
                     + " " +
                    "ManufacturersModelID=" + HamJet.Data.Utilities.DataHelpers.DataToString(ManufacturersModelID.Data())
                     + " " +
                    "ManufacturersSoftwareVersionCode=" + HamJet.Data.Utilities.DataHelpers.DataToString(ManufacturersSoftwareVersionCode.Data())
                     + " " +
                    "ManufacturersModelVersion=" + HamJet.Data.Utilities.DataHelpers.DataToString(ManufacturersModelVersion.Data())
                     + " " +
                    "ManufacturersModelSerialCode=" + HamJet.Data.Utilities.DataHelpers.DataToString(ManufacturersModelSerialCode.Data())
                     + " " +
                    "NMEA2000CertificationLevel=" + NMEA2000CertificationLevel.ToString()
                     + " " +
                    "LoadEquivalency=" + LoadEquivalency.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNProductInformation; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (134 + ManufacturersModelID.Count() + ManufacturersSoftwareVersionCode.Count() + ManufacturersModelVersion.Count() + ManufacturersModelSerialCode.Count()); }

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

                NMEANetworkMessageDatabaseVersion.PackInto( packer );

                NMEAManufacturersProductCode.PackInto( packer );

                for (uint i = 0; i < ManufacturersModelID.Count(); i++)
                {
                    packer.Add(ManufacturersModelID.Byte(i), 8);
                }

                for (uint i = 0; i < ManufacturersSoftwareVersionCode.Count(); i++)
                {
                    packer.Add(ManufacturersSoftwareVersionCode.Byte(i), 8);
                }

                for (uint i = 0; i < ManufacturersModelVersion.Count(); i++)
                {
                    packer.Add(ManufacturersModelVersion.Byte(i), 8);
                }

                for (uint i = 0; i < ManufacturersModelSerialCode.Count(); i++)
                {
                    packer.Add(ManufacturersModelSerialCode.Byte(i), 8);
                }

                NMEA2000CertificationLevel.PackInto( packer );

                LoadEquivalency.PackInto( packer );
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
            if ( bufferLength < 134 )
            {
                // Fail - message too small!
                return false;
            }

            NMEANetworkMessageDatabaseVersion.UnpackFrom( unpacker );

            NMEAManufacturersProductCode.UnpackFrom( unpacker );

            for (uint i = 0; i < ManufacturersModelID.Count(); i++)
            {
                ManufacturersModelID.SetByte(i, (byte)unpacker.Get(8));
            }

            for (uint i = 0; i < ManufacturersSoftwareVersionCode.Count(); i++)
            {
                ManufacturersSoftwareVersionCode.SetByte(i, (byte)unpacker.Get(8));
            }

            for (uint i = 0; i < ManufacturersModelVersion.Count(); i++)
            {
                ManufacturersModelVersion.SetByte(i, (byte)unpacker.Get(8));
            }

            for (uint i = 0; i < ManufacturersModelSerialCode.Count(); i++)
            {
                ManufacturersModelSerialCode.SetByte(i, (byte)unpacker.Get(8));
            }

            NMEA2000CertificationLevel.UnpackFrom( unpacker );

            LoadEquivalency.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.NMEANetworkMessageDatabaseVersion):
                    value = this.NMEANetworkMessageDatabaseVersion;
                    break;
                case nameof(this.NMEAManufacturersProductCode):
                    value = this.NMEAManufacturersProductCode;
                    break;
                case nameof(this.ManufacturersModelID):
                    value = this.ManufacturersModelID;
                    break;
                case nameof(this.ManufacturersSoftwareVersionCode):
                    value = this.ManufacturersSoftwareVersionCode;
                    break;
                case nameof(this.ManufacturersModelVersion):
                    value = this.ManufacturersModelVersion;
                    break;
                case nameof(this.ManufacturersModelSerialCode):
                    value = this.ManufacturersModelSerialCode;
                    break;
                case nameof(this.NMEA2000CertificationLevel):
                    value = this.NMEA2000CertificationLevel;
                    break;
                case nameof(this.LoadEquivalency):
                    value = this.LoadEquivalency;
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
                    this.NMEANetworkMessageDatabaseVersion = (HamJet.Types.NMEA2000Types.GenericNumericIDMedium)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.NMEAManufacturersProductCode = (HamJet.Types.NMEA2000Types.GenericNumericIDMedium)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    // setFieldValue for blobs (ManufacturersModelID) not implemented
                    break;
                case 4:
                    // setFieldValue for blobs (ManufacturersSoftwareVersionCode) not implemented
                    break;
                case 5:
                    // setFieldValue for blobs (ManufacturersModelVersion) not implemented
                    break;
                case 6:
                    // setFieldValue for blobs (ManufacturersModelSerialCode) not implemented
                    break;
                case 7:
                    this.NMEA2000CertificationLevel = (HamJet.Types.NMEA2000Types.NMEACertificationLevel)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.LoadEquivalency = (HamJet.Types.NMEA2000Types.LoadEquivalencyNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Destination Addressable Single Frame Proprietary.
    //  PENDING: Priority should be the priority of the PGN we are sending. Using
    //  6 for now as we will probably only send messages with a priority of 6 anyway.: 0xef00
    //////////////////////////////////////////////////////////////////////////////
    public class DestinationAddressableSingleFrame : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte PGNLSByte = new byte();
        public HamJet.Data.Utilities.Blob Data = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PGNLSByteMetadata = new FieldMetadata(nameof(PGNLSByte), 1, 1, 8, typeof(byte));
        public static FieldMetadata DataMetadata = new FieldMetadata(nameof(Data), 2, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PGNLSByteMetadata,
            DataMetadata,
        };


        /// Create a new, unfilled parameter group
        public DestinationAddressableSingleFrame()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DestinationAddressableSingleFrame(byte pgnlsbyte, HamJet.Data.Utilities.Blob data)
        {
            
            this.PGNLSByte = pgnlsbyte;
            this.Data = data;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "PGNLSByte=" + PGNLSByte.ToString()
                     + " " +
                    "Data=" + HamJet.Data.Utilities.DataHelpers.DataToString(Data.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDestinationAddressableSingleFrame; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1 + Data.Count()); }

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

                PGNLSByte.PackInto( 8, packer );

                for (uint i = 0; i < Data.Count(); i++)
                {
                    packer.Add(Data.Byte(i), 8);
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
            Data.Allocate( blobSize );

            PGNLSByte.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Data.Count(); i++)
            {
                Data.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.PGNLSByte):
                    value = this.PGNLSByte;
                    break;
                case nameof(this.Data):
                    value = this.Data;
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
                    this.PGNLSByte = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    // setFieldValue for blobs (Data) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Destination Addressable Fast-Packet Proprietary.
    //  PENDING: Priority should be the priority of the PGN we are sending. Using
    //  6 for now as we will probably only send messages with a priority of 6 anyway.: 0x1ef00
    //////////////////////////////////////////////////////////////////////////////
    public class DestinationAddressableFastPacket : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte PGNLSByte = new byte();
        public HamJet.Data.Utilities.Blob Data = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PGNLSByteMetadata = new FieldMetadata(nameof(PGNLSByte), 1, 1, 8, typeof(byte));
        public static FieldMetadata DataMetadata = new FieldMetadata(nameof(Data), 2, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PGNLSByteMetadata,
            DataMetadata,
        };


        /// Create a new, unfilled parameter group
        public DestinationAddressableFastPacket()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DestinationAddressableFastPacket(byte pgnlsbyte, HamJet.Data.Utilities.Blob data)
        {
            
            this.PGNLSByte = pgnlsbyte;
            this.Data = data;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "PGNLSByte=" + PGNLSByte.ToString()
                     + " " +
                    "Data=" + HamJet.Data.Utilities.DataHelpers.DataToString(Data.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDestinationAddressableFastPacket; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1 + Data.Count()); }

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

                PGNLSByte.PackInto( 8, packer );

                for (uint i = 0; i < Data.Count(); i++)
                {
                    packer.Add(Data.Byte(i), 8);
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
            Data.Allocate( blobSize );

            PGNLSByte.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < Data.Count(); i++)
            {
                Data.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.PGNLSByte):
                    value = this.PGNLSByte;
                    break;
                case nameof(this.Data):
                    value = this.Data;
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
                    this.PGNLSByte = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    // setFieldValue for blobs (Data) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Heading sensor value with a flag for True or Magnetic.  If the sensor value is Magnetic, the deviation field can be used to produce a
    //  Magnetic heading, and the variation field can be used to correct the Magnetic heading to produce a True heading.
    //  To obtain Magnetic Heading from the Heading Sensor Reading: Add Deviation to Heading Sensor Reading.
    //  To obtain True Heading: Add Variation to Magnetic Heading.
    //  The Heading Sensor Reading may or may not be corrected for Deviation and the Deviation field set to 'DataNotAvailable'. (A
    //  flux-gate compass may be compensated for Deviation without being able to produce the Deviation corresponding to every Heading)
    //  If the Heading sensor does not provide Variation by itself, it shall set the value to 'Data Not Available'.
    //  A source which provides Magnetic Variation only, should use PGN 127258 Magnetic Variation.
    //  Variation provided in this PGN is the one currently in use by this device. If this device is also a source of variation, it should also
    //  transmit Magnetic Variation PGN 127258.
    //  A steering compass must send rapidly, a second backup compass may send at a slower rate, a Variation only source may send this
    //  at a slow rate.
    //  A deviation table may be programmed into the compass using the  Command Group Function (PGN 126208) message and sending
    //  Heading Sensor Reading and Deviation for each entry of the table.: 0x1f112
    //////////////////////////////////////////////////////////////////////////////
    public class VesselHeading : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.HeadingSensorReading HeadingSensorReading = new HamJet.Types.NMEA2000Types.HeadingSensorReading();
        public HamJet.Types.NMEA2000Types.MagneticHeadingCorrection Deviation = new HamJet.Types.NMEA2000Types.MagneticHeadingCorrection();
        public HamJet.Types.NMEA2000Types.MagneticHeadingCorrection Variation = new HamJet.Types.NMEA2000Types.MagneticHeadingCorrection();
        public HamJet.Types.NMEA2000Types.DirectionReference HeadingSensorReference = new HamJet.Types.NMEA2000Types.DirectionReference();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata HeadingSensorReadingMetadata = new FieldMetadata(nameof(HeadingSensorReading), 2, 1, 16, typeof(HamJet.Types.NMEA2000Types.HeadingSensorReading));
        public static FieldMetadata DeviationMetadata = new FieldMetadata(nameof(Deviation), 3, 1, 16, typeof(HamJet.Types.NMEA2000Types.MagneticHeadingCorrection));
        public static FieldMetadata VariationMetadata = new FieldMetadata(nameof(Variation), 4, 1, 16, typeof(HamJet.Types.NMEA2000Types.MagneticHeadingCorrection));
        public static FieldMetadata HeadingSensorReferenceMetadata = new FieldMetadata(nameof(HeadingSensorReference), 5, 1, 2, typeof(HamJet.Types.NMEA2000Types.DirectionReference));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            HeadingSensorReadingMetadata,
            DeviationMetadata,
            VariationMetadata,
            HeadingSensorReferenceMetadata,
        };


        /// Create a new, unfilled parameter group
        public VesselHeading()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VesselHeading(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.HeadingSensorReading headingsensorreading, HamJet.Types.NMEA2000Types.MagneticHeadingCorrection deviation, HamJet.Types.NMEA2000Types.MagneticHeadingCorrection variation, HamJet.Types.NMEA2000Types.DirectionReference headingsensorreference)
        {
            
            this.SequenceID = sequenceid;
            this.HeadingSensorReading = headingsensorreading;
            this.Deviation = deviation;
            this.Variation = variation;
            this.HeadingSensorReference = headingsensorreference;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "HeadingSensorReading=" + HeadingSensorReading.ToString()
                     + " " +
                    "Deviation=" + Deviation.ToString()
                     + " " +
                    "Variation=" + Variation.ToString()
                     + " " +
                    "HeadingSensorReference=" + HeadingSensorReference.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVesselHeading; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 2; }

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

                SequenceID.PackInto( packer );

                HeadingSensorReading.PackInto( packer );

                Deviation.PackInto( packer );

                Variation.PackInto( packer );

                HeadingSensorReference.PackInto( packer );

                // 6 bit fill
                packer.Add( 0xFFFFFFFFu, 6 );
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

            SequenceID.UnpackFrom( unpacker );

            HeadingSensorReading.UnpackFrom( unpacker );

            Deviation.UnpackFrom( unpacker );

            Variation.UnpackFrom( unpacker );

            HeadingSensorReference.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.HeadingSensorReading):
                    value = this.HeadingSensorReading;
                    break;
                case nameof(this.Deviation):
                    value = this.Deviation;
                    break;
                case nameof(this.Variation):
                    value = this.Variation;
                    break;
                case nameof(this.HeadingSensorReference):
                    value = this.HeadingSensorReference;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HeadingSensorReading = (HamJet.Types.NMEA2000Types.HeadingSensorReading)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Deviation = (HamJet.Types.NMEA2000Types.MagneticHeadingCorrection)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Variation = (HamJet.Types.NMEA2000Types.MagneticHeadingCorrection)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HeadingSensorReference = (HamJet.Types.NMEA2000Types.DirectionReference)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Rate of Turn is the rate of change of the Heading.
    //  Heading is defined as the direction of the vertical projection of the fore-and-aft line of the ship onto the horizontal plane: 0x1f113
    //////////////////////////////////////////////////////////////////////////////
    public class RateOfTurn : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.RateofTurn RoT = new HamJet.Types.NMEA2000Types.RateofTurn();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata RoTMetadata = new FieldMetadata(nameof(RoT), 2, 1, 32, typeof(HamJet.Types.NMEA2000Types.RateofTurn));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            RoTMetadata,
        };


        /// Create a new, unfilled parameter group
        public RateOfTurn()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public RateOfTurn(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.RateofTurn rot)
        {
            
            this.SequenceID = sequenceid;
            this.RoT = rot;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "RoT=" + RoT.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNRateOfTurn; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 2; }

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

                SequenceID.PackInto( packer );

                RoT.PackInto( packer );

                // 24 bit fill
                packer.Add( 0xFFFFFFFFu, 24 );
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

            SequenceID.UnpackFrom( unpacker );

            RoT.UnpackFrom( unpacker );

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.RoT):
                    value = this.RoT;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.RoT = (HamJet.Types.NMEA2000Types.RateofTurn)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Provides data with a high update rate for a specific engine
    //  in a single frame message. The first field provides information as to
    //  which engine. This PGN if used with PGN 127489 will provide most Engine
    //  data.: 0x1f200
    //////////////////////////////////////////////////////////////////////////////
    public class EngineParametersRapidUpdate : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte EngineInstance = new byte();
        public HamJet.Types.NMEA2000Types.RateOfRotation EngineSpeed = new HamJet.Types.NMEA2000Types.RateOfRotation();
        public HamJet.Types.NMEA2000Types.GenericPressure EngineBoostPressure = new HamJet.Types.NMEA2000Types.GenericPressure();
        public HamJet.Types.NMEA2000Types.GenericPercentOfRange EngineTiltTrim = new HamJet.Types.NMEA2000Types.GenericPercentOfRange();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EngineInstanceMetadata = new FieldMetadata(nameof(EngineInstance), 1, 1, 8, typeof(byte));
        public static FieldMetadata EngineSpeedMetadata = new FieldMetadata(nameof(EngineSpeed), 2, 1, 16, typeof(HamJet.Types.NMEA2000Types.RateOfRotation));
        public static FieldMetadata EngineBoostPressureMetadata = new FieldMetadata(nameof(EngineBoostPressure), 3, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericPressure));
        public static FieldMetadata EngineTiltTrimMetadata = new FieldMetadata(nameof(EngineTiltTrim), 4, 1, 8, typeof(HamJet.Types.NMEA2000Types.GenericPercentOfRange));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EngineInstanceMetadata,
            EngineSpeedMetadata,
            EngineBoostPressureMetadata,
            EngineTiltTrimMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineParametersRapidUpdate()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineParametersRapidUpdate(byte engineinstance, HamJet.Types.NMEA2000Types.RateOfRotation enginespeed, HamJet.Types.NMEA2000Types.GenericPressure engineboostpressure, HamJet.Types.NMEA2000Types.GenericPercentOfRange enginetilttrim)
        {
            
            this.EngineInstance = engineinstance;
            this.EngineSpeed = enginespeed;
            this.EngineBoostPressure = engineboostpressure;
            this.EngineTiltTrim = enginetilttrim;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EngineInstance=" + EngineInstance.ToString()
                     + " " +
                    "EngineSpeed=" + EngineSpeed.ToString()
                     + " " +
                    "EngineBoostPressure=" + EngineBoostPressure.ToString()
                     + " " +
                    "EngineTiltTrim=" + EngineTiltTrim.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineParametersRapidUpdate; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 2; }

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

                EngineInstance.PackInto( 8, packer );

                EngineSpeed.PackInto( packer );

                EngineBoostPressure.PackInto( packer );

                EngineTiltTrim.PackInto( packer );

                // 16 bit fill
                packer.Add( 0xFFFFFFFFu, 16 );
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

            EngineInstance.UnpackFrom( 8, unpacker );

            EngineSpeed.UnpackFrom( unpacker );

            EngineBoostPressure.UnpackFrom( unpacker );

            EngineTiltTrim.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EngineInstance):
                    value = this.EngineInstance;
                    break;
                case nameof(this.EngineSpeed):
                    value = this.EngineSpeed;
                    break;
                case nameof(this.EngineBoostPressure):
                    value = this.EngineBoostPressure;
                    break;
                case nameof(this.EngineTiltTrim):
                    value = this.EngineTiltTrim;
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
                    this.EngineInstance = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EngineSpeed = (HamJet.Types.NMEA2000Types.RateOfRotation)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EngineBoostPressure = (HamJet.Types.NMEA2000Types.GenericPressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EngineTiltTrim = (HamJet.Types.NMEA2000Types.GenericPercentOfRange)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to provide real-time operational data and status relevant to a specific
    //  engine, indicated by the engine instance field. This message would normally be
    //  broadcast periodically to provide information for instrumentation or control
    //  functions.
    //  The Engine Discrete Status 1 and Engine Discrete Status 2 fields (11 and 12)
    //  are required and may not be transmitted as unavailable. Reserved bits
    //  in these two fields shall be set to 0.
    //  For example, if a sensor is not provided to detect water in the fuel, a 0 shall
    //  be placed in the corresponding bit position; If a sensor is provided to detect
    //  water in the fuel and water in the fuel is not indicated a 0 shall be placed in
    //  the bit position; The only time that a 1 is placed in the bit position is when
    //  both a sensor is provided to detect water in the fuel, and water in the fuel is
    //  indicated.: 0x1f201
    //////////////////////////////////////////////////////////////////////////////
    public class EngineParametersDynamic : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte EngineInstance = new byte();
        public HamJet.Types.NMEA2000Types.GenericPressure EngineOilPressure = new HamJet.Types.NMEA2000Types.GenericPressure();
        public HamJet.Types.NMEA2000Types.TemperatureHigh EngineOilTemperature = new HamJet.Types.NMEA2000Types.TemperatureHigh();
        public HamJet.Types.NMEA2000Types.GenericTemperature EngineTemperature = new HamJet.Types.NMEA2000Types.GenericTemperature();
        public HamJet.Types.NMEA2000Types.VoltageDC AlternatorPotential = new HamJet.Types.NMEA2000Types.VoltageDC();
        public HamJet.Types.NMEA2000Types.FlowRateLow FuelRate = new HamJet.Types.NMEA2000Types.FlowRateLow();
        public HamJet.Types.NMEA2000Types.RunTimeEngine TotalEngineHours = new HamJet.Types.NMEA2000Types.RunTimeEngine();
        public HamJet.Types.NMEA2000Types.GenericPressure EngineCoolantPressure = new HamJet.Types.NMEA2000Types.GenericPressure();
        public HamJet.Types.NMEA2000Types.GenericPressureHigh FuelPressure = new HamJet.Types.NMEA2000Types.GenericPressureHigh();
        public HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID EngineDiscreteStatus1 = new HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID();
        public HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID EngineDiscreteStatus2 = new HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID();
        public HamJet.Types.NMEA2000Types.GenericPercentOfRange PercentEngineLoad = new HamJet.Types.NMEA2000Types.GenericPercentOfRange();
        public HamJet.Types.NMEA2000Types.GenericPercentOfRange PercentEngineTorque = new HamJet.Types.NMEA2000Types.GenericPercentOfRange();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EngineInstanceMetadata = new FieldMetadata(nameof(EngineInstance), 1, 1, 8, typeof(byte));
        public static FieldMetadata EngineOilPressureMetadata = new FieldMetadata(nameof(EngineOilPressure), 2, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericPressure));
        public static FieldMetadata EngineOilTemperatureMetadata = new FieldMetadata(nameof(EngineOilTemperature), 3, 1, 16, typeof(HamJet.Types.NMEA2000Types.TemperatureHigh));
        public static FieldMetadata EngineTemperatureMetadata = new FieldMetadata(nameof(EngineTemperature), 4, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericTemperature));
        public static FieldMetadata AlternatorPotentialMetadata = new FieldMetadata(nameof(AlternatorPotential), 5, 1, 16, typeof(HamJet.Types.NMEA2000Types.VoltageDC));
        public static FieldMetadata FuelRateMetadata = new FieldMetadata(nameof(FuelRate), 6, 1, 16, typeof(HamJet.Types.NMEA2000Types.FlowRateLow));
        public static FieldMetadata TotalEngineHoursMetadata = new FieldMetadata(nameof(TotalEngineHours), 7, 1, 32, typeof(HamJet.Types.NMEA2000Types.RunTimeEngine));
        public static FieldMetadata EngineCoolantPressureMetadata = new FieldMetadata(nameof(EngineCoolantPressure), 8, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericPressure));
        public static FieldMetadata FuelPressureMetadata = new FieldMetadata(nameof(FuelPressure), 9, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericPressureHigh));
        public static FieldMetadata EngineDiscreteStatus1Metadata = new FieldMetadata(nameof(EngineDiscreteStatus1), 11, 1, 16, typeof(HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID));
        public static FieldMetadata EngineDiscreteStatus2Metadata = new FieldMetadata(nameof(EngineDiscreteStatus2), 12, 1, 16, typeof(HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID));
        public static FieldMetadata PercentEngineLoadMetadata = new FieldMetadata(nameof(PercentEngineLoad), 13, 1, 8, typeof(HamJet.Types.NMEA2000Types.GenericPercentOfRange));
        public static FieldMetadata PercentEngineTorqueMetadata = new FieldMetadata(nameof(PercentEngineTorque), 14, 1, 8, typeof(HamJet.Types.NMEA2000Types.GenericPercentOfRange));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EngineInstanceMetadata,
            EngineOilPressureMetadata,
            EngineOilTemperatureMetadata,
            EngineTemperatureMetadata,
            AlternatorPotentialMetadata,
            FuelRateMetadata,
            TotalEngineHoursMetadata,
            EngineCoolantPressureMetadata,
            FuelPressureMetadata,
            EngineDiscreteStatus1Metadata,
            EngineDiscreteStatus2Metadata,
            PercentEngineLoadMetadata,
            PercentEngineTorqueMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineParametersDynamic()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineParametersDynamic(byte engineinstance, HamJet.Types.NMEA2000Types.GenericPressure engineoilpressure, HamJet.Types.NMEA2000Types.TemperatureHigh engineoiltemperature, HamJet.Types.NMEA2000Types.GenericTemperature enginetemperature, HamJet.Types.NMEA2000Types.VoltageDC alternatorpotential, HamJet.Types.NMEA2000Types.FlowRateLow fuelrate, HamJet.Types.NMEA2000Types.RunTimeEngine totalenginehours, HamJet.Types.NMEA2000Types.GenericPressure enginecoolantpressure, HamJet.Types.NMEA2000Types.GenericPressureHigh fuelpressure, HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID enginediscretestatus1, HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID enginediscretestatus2, HamJet.Types.NMEA2000Types.GenericPercentOfRange percentengineload, HamJet.Types.NMEA2000Types.GenericPercentOfRange percentenginetorque)
        {
            
            this.EngineInstance = engineinstance;
            this.EngineOilPressure = engineoilpressure;
            this.EngineOilTemperature = engineoiltemperature;
            this.EngineTemperature = enginetemperature;
            this.AlternatorPotential = alternatorpotential;
            this.FuelRate = fuelrate;
            this.TotalEngineHours = totalenginehours;
            this.EngineCoolantPressure = enginecoolantpressure;
            this.FuelPressure = fuelpressure;
            this.EngineDiscreteStatus1 = enginediscretestatus1;
            this.EngineDiscreteStatus2 = enginediscretestatus2;
            this.PercentEngineLoad = percentengineload;
            this.PercentEngineTorque = percentenginetorque;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EngineInstance=" + EngineInstance.ToString()
                     + " " +
                    "EngineOilPressure=" + EngineOilPressure.ToString()
                     + " " +
                    "EngineOilTemperature=" + EngineOilTemperature.ToString()
                     + " " +
                    "EngineTemperature=" + EngineTemperature.ToString()
                     + " " +
                    "AlternatorPotential=" + AlternatorPotential.ToString()
                     + " " +
                    "FuelRate=" + FuelRate.ToString()
                     + " " +
                    "TotalEngineHours=" + TotalEngineHours.ToString()
                     + " " +
                    "EngineCoolantPressure=" + EngineCoolantPressure.ToString()
                     + " " +
                    "FuelPressure=" + FuelPressure.ToString()
                     + " " +
                    "EngineDiscreteStatus1=" + EngineDiscreteStatus1.ToString()
                     + " " +
                    "EngineDiscreteStatus2=" + EngineDiscreteStatus2.ToString()
                     + " " +
                    "PercentEngineLoad=" + PercentEngineLoad.ToString()
                     + " " +
                    "PercentEngineTorque=" + PercentEngineTorque.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineParametersDynamic; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 2; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (26); }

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

                EngineInstance.PackInto( 8, packer );

                EngineOilPressure.PackInto( packer );

                EngineOilTemperature.PackInto( packer );

                EngineTemperature.PackInto( packer );

                AlternatorPotential.PackInto( packer );

                FuelRate.PackInto( packer );

                TotalEngineHours.PackInto( packer );

                EngineCoolantPressure.PackInto( packer );

                FuelPressure.PackInto( packer );

                // 8 bit fill
                packer.Add( 0xFFFFFFFFu, 8 );

                EngineDiscreteStatus1.PackInto( packer );

                EngineDiscreteStatus2.PackInto( packer );

                PercentEngineLoad.PackInto( packer );

                PercentEngineTorque.PackInto( packer );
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
            if ( bufferLength < 26 )
            {
                // Fail - message too small!
                return false;
            }

            EngineInstance.UnpackFrom( 8, unpacker );

            EngineOilPressure.UnpackFrom( unpacker );

            EngineOilTemperature.UnpackFrom( unpacker );

            EngineTemperature.UnpackFrom( unpacker );

            AlternatorPotential.UnpackFrom( unpacker );

            FuelRate.UnpackFrom( unpacker );

            TotalEngineHours.UnpackFrom( unpacker );

            EngineCoolantPressure.UnpackFrom( unpacker );

            FuelPressure.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);

            EngineDiscreteStatus1.UnpackFrom( unpacker );

            EngineDiscreteStatus2.UnpackFrom( unpacker );

            PercentEngineLoad.UnpackFrom( unpacker );

            PercentEngineTorque.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EngineInstance):
                    value = this.EngineInstance;
                    break;
                case nameof(this.EngineOilPressure):
                    value = this.EngineOilPressure;
                    break;
                case nameof(this.EngineOilTemperature):
                    value = this.EngineOilTemperature;
                    break;
                case nameof(this.EngineTemperature):
                    value = this.EngineTemperature;
                    break;
                case nameof(this.AlternatorPotential):
                    value = this.AlternatorPotential;
                    break;
                case nameof(this.FuelRate):
                    value = this.FuelRate;
                    break;
                case nameof(this.TotalEngineHours):
                    value = this.TotalEngineHours;
                    break;
                case nameof(this.EngineCoolantPressure):
                    value = this.EngineCoolantPressure;
                    break;
                case nameof(this.FuelPressure):
                    value = this.FuelPressure;
                    break;
                case nameof(this.EngineDiscreteStatus1):
                    value = this.EngineDiscreteStatus1;
                    break;
                case nameof(this.EngineDiscreteStatus2):
                    value = this.EngineDiscreteStatus2;
                    break;
                case nameof(this.PercentEngineLoad):
                    value = this.PercentEngineLoad;
                    break;
                case nameof(this.PercentEngineTorque):
                    value = this.PercentEngineTorque;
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
                    this.EngineInstance = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EngineOilPressure = (HamJet.Types.NMEA2000Types.GenericPressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EngineOilTemperature = (HamJet.Types.NMEA2000Types.TemperatureHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EngineTemperature = (HamJet.Types.NMEA2000Types.GenericTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.AlternatorPotential = (HamJet.Types.NMEA2000Types.VoltageDC)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.FuelRate = (HamJet.Types.NMEA2000Types.FlowRateLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.TotalEngineHours = (HamJet.Types.NMEA2000Types.RunTimeEngine)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.EngineCoolantPressure = (HamJet.Types.NMEA2000Types.GenericPressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.FuelPressure = (HamJet.Types.NMEA2000Types.GenericPressureHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.EngineDiscreteStatus1 = (HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.EngineDiscreteStatus2 = (HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.PercentEngineLoad = (HamJet.Types.NMEA2000Types.GenericPercentOfRange)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.PercentEngineTorque = (HamJet.Types.NMEA2000Types.GenericPercentOfRange)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN provides latitude and longitude referenced to WGS84.
    //  Being defined as a single frame message, as opposed to other PGNs that include
    //  latitude and longitude and are defined as fast or multi-packet, this PGN lends
    //  itself to being transmitted more frequently without using up excessive bandwidth
    //  on the bus for the benefit of receiving equipment that may require rapid position
    //  updates.: 0x1f801
    //////////////////////////////////////////////////////////////////////////////
    public class PositionRapidUpdate : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.LatitudeWGS84 Latitude = new HamJet.Types.NMEA2000Types.LatitudeWGS84();
        public HamJet.Types.NMEA2000Types.LongitudeWGS84 Longitude = new HamJet.Types.NMEA2000Types.LongitudeWGS84();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LatitudeMetadata = new FieldMetadata(nameof(Latitude), 1, 1, 32, typeof(HamJet.Types.NMEA2000Types.LatitudeWGS84));
        public static FieldMetadata LongitudeMetadata = new FieldMetadata(nameof(Longitude), 2, 1, 32, typeof(HamJet.Types.NMEA2000Types.LongitudeWGS84));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LatitudeMetadata,
            LongitudeMetadata,
        };


        /// Create a new, unfilled parameter group
        public PositionRapidUpdate()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PositionRapidUpdate(HamJet.Types.NMEA2000Types.LatitudeWGS84 latitude, HamJet.Types.NMEA2000Types.LongitudeWGS84 longitude)
        {
            
            this.Latitude = latitude;
            this.Longitude = longitude;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Latitude=" + Latitude.ToString()
                     + " " +
                    "Longitude=" + Longitude.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPositionRapidUpdate; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 2; }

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

                Latitude.PackInto( packer );

                Longitude.PackInto( packer );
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

            Latitude.UnpackFrom( unpacker );

            Longitude.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Latitude):
                    value = this.Latitude;
                    break;
                case nameof(this.Longitude):
                    value = this.Longitude;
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
                    this.Latitude = (HamJet.Types.NMEA2000Types.LatitudeWGS84)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Longitude = (HamJet.Types.NMEA2000Types.LongitudeWGS84)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN is a single frame PGN that provides Course Over Ground (COG) and Speed Over Ground (SOG).
    //  Being a single frame message, as opposed to other PGNs that include COG and SOG and are defined as multi-packet,
    //  this PGN lends itself to being transmitted more frequently, without using up excessive bandwidth on the bus.
    //  This may be of benefit to receiving equipment requiring rapid COG and SOG updates.: 0x1f802
    //////////////////////////////////////////////////////////////////////////////
    public class COGandSOGRapidUpdate : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.DirectionReference COGReference = new HamJet.Types.NMEA2000Types.DirectionReference();
        public HamJet.Types.NMEA2000Types.CourseOverGround CourseOverGround = new HamJet.Types.NMEA2000Types.CourseOverGround();
        public HamJet.Types.NMEA2000Types.GenericSpeed SpeedOverGround = new HamJet.Types.NMEA2000Types.GenericSpeed();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata COGReferenceMetadata = new FieldMetadata(nameof(COGReference), 2, 1, 2, typeof(HamJet.Types.NMEA2000Types.DirectionReference));
        public static FieldMetadata CourseOverGroundMetadata = new FieldMetadata(nameof(CourseOverGround), 4, 1, 16, typeof(HamJet.Types.NMEA2000Types.CourseOverGround));
        public static FieldMetadata SpeedOverGroundMetadata = new FieldMetadata(nameof(SpeedOverGround), 5, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericSpeed));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            COGReferenceMetadata,
            CourseOverGroundMetadata,
            SpeedOverGroundMetadata,
        };


        /// Create a new, unfilled parameter group
        public COGandSOGRapidUpdate()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public COGandSOGRapidUpdate(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.DirectionReference cogreference, HamJet.Types.NMEA2000Types.CourseOverGround courseoverground, HamJet.Types.NMEA2000Types.GenericSpeed speedoverground)
        {
            
            this.SequenceID = sequenceid;
            this.COGReference = cogreference;
            this.CourseOverGround = courseoverground;
            this.SpeedOverGround = speedoverground;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "COGReference=" + COGReference.ToString()
                     + " " +
                    "CourseOverGround=" + CourseOverGround.ToString()
                     + " " +
                    "SpeedOverGround=" + SpeedOverGround.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCOGandSOGRapidUpdate; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 2; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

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

                SequenceID.PackInto( packer );

                COGReference.PackInto( packer );

                // 6 bit fill
                packer.Add( 0xFFFFFFFFu, 6 );

                CourseOverGround.PackInto( packer );

                SpeedOverGround.PackInto( packer );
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
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            SequenceID.UnpackFrom( unpacker );

            COGReference.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            CourseOverGround.UnpackFrom( unpacker );

            SpeedOverGround.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.COGReference):
                    value = this.COGReference;
                    break;
                case nameof(this.CourseOverGround):
                    value = this.CourseOverGround;
                    break;
                case nameof(this.SpeedOverGround):
                    value = this.SpeedOverGround;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.COGReference = (HamJet.Types.NMEA2000Types.DirectionReference)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CourseOverGround = (HamJet.Types.NMEA2000Types.CourseOverGround)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.SpeedOverGround = (HamJet.Types.NMEA2000Types.GenericSpeed)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN conveys a comprehensive set of Global Navigation Satellite System (GNSS) parameters,
    //  including position information. Equipment transmitting this PGN would typically also transmit PGN 129025 (Position, Rapid Update).
    //  The sequence ID may be used to synchronise the data with data from other PGNs originating from the same source.
    //  For example, a GPS chart plotter with integrated depth finder might output both PGN 128009 and PGN 129545 (water depth)
    //  for each position.: 0x1f805
    //////////////////////////////////////////////////////////////////////////////
    public class GNSSPositionData : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.GenericDate Positiondate = new HamJet.Types.NMEA2000Types.GenericDate();
        public HamJet.Types.NMEA2000Types.GenericTimeOfDay PositionTime = new HamJet.Types.NMEA2000Types.GenericTimeOfDay();
        public HamJet.Types.NMEA2000Types.LatitudeExtendedResolution Latitude = new HamJet.Types.NMEA2000Types.LatitudeExtendedResolution();
        public HamJet.Types.NMEA2000Types.LongitudeExtendedResolution Longitude = new HamJet.Types.NMEA2000Types.LongitudeExtendedResolution();
        public HamJet.Types.NMEA2000Types.AltitudeExtendedResolution Altitude = new HamJet.Types.NMEA2000Types.AltitudeExtendedResolution();
        public HamJet.Types.NMEA2000Types.TypeOfSystem TypeOfSystem = new HamJet.Types.NMEA2000Types.TypeOfSystem();
        public HamJet.Types.NMEA2000Types.QualityGNSS MethodGNSS = new HamJet.Types.NMEA2000Types.QualityGNSS();
        public HamJet.Types.NMEA2000Types.GNSSIntegrity Integrity = new HamJet.Types.NMEA2000Types.GNSSIntegrity();
        public HamJet.Types.NMEA2000Types.GenericCounterShort NumberOfSVs = new HamJet.Types.NMEA2000Types.GenericCounterShort();
        public HamJet.Types.NMEA2000Types.DOP HDOP = new HamJet.Types.NMEA2000Types.DOP();
        public HamJet.Types.NMEA2000Types.DOP PDOP = new HamJet.Types.NMEA2000Types.DOP();
        public HamJet.Types.NMEA2000Types.GeoidalSeparation GeoidalSeparation = new HamJet.Types.NMEA2000Types.GeoidalSeparation();
        public HamJet.Types.NMEA2000Types.GenericCounterShort NumberOfReferenceStations = new HamJet.Types.NMEA2000Types.GenericCounterShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata PositiondateMetadata = new FieldMetadata(nameof(Positiondate), 2, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericDate));
        public static FieldMetadata PositionTimeMetadata = new FieldMetadata(nameof(PositionTime), 3, 1, 32, typeof(HamJet.Types.NMEA2000Types.GenericTimeOfDay));
        public static FieldMetadata LatitudeMetadata = new FieldMetadata(nameof(Latitude), 4, 1, 64, typeof(HamJet.Types.NMEA2000Types.LatitudeExtendedResolution));
        public static FieldMetadata LongitudeMetadata = new FieldMetadata(nameof(Longitude), 5, 1, 64, typeof(HamJet.Types.NMEA2000Types.LongitudeExtendedResolution));
        public static FieldMetadata AltitudeMetadata = new FieldMetadata(nameof(Altitude), 6, 1, 64, typeof(HamJet.Types.NMEA2000Types.AltitudeExtendedResolution));
        public static FieldMetadata TypeOfSystemMetadata = new FieldMetadata(nameof(TypeOfSystem), 7, 1, 4, typeof(HamJet.Types.NMEA2000Types.TypeOfSystem));
        public static FieldMetadata MethodGNSSMetadata = new FieldMetadata(nameof(MethodGNSS), 8, 1, 4, typeof(HamJet.Types.NMEA2000Types.QualityGNSS));
        public static FieldMetadata IntegrityMetadata = new FieldMetadata(nameof(Integrity), 9, 1, 2, typeof(HamJet.Types.NMEA2000Types.GNSSIntegrity));
        public static FieldMetadata NumberOfSVsMetadata = new FieldMetadata(nameof(NumberOfSVs), 11, 1, 8, typeof(HamJet.Types.NMEA2000Types.GenericCounterShort));
        public static FieldMetadata HDOPMetadata = new FieldMetadata(nameof(HDOP), 12, 1, 16, typeof(HamJet.Types.NMEA2000Types.DOP));
        public static FieldMetadata PDOPMetadata = new FieldMetadata(nameof(PDOP), 13, 1, 16, typeof(HamJet.Types.NMEA2000Types.DOP));
        public static FieldMetadata GeoidalSeparationMetadata = new FieldMetadata(nameof(GeoidalSeparation), 14, 1, 32, typeof(HamJet.Types.NMEA2000Types.GeoidalSeparation));
        public static FieldMetadata NumberOfReferenceStationsMetadata = new FieldMetadata(nameof(NumberOfReferenceStations), 15, 1, 8, typeof(HamJet.Types.NMEA2000Types.GenericCounterShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            PositiondateMetadata,
            PositionTimeMetadata,
            LatitudeMetadata,
            LongitudeMetadata,
            AltitudeMetadata,
            TypeOfSystemMetadata,
            MethodGNSSMetadata,
            IntegrityMetadata,
            NumberOfSVsMetadata,
            HDOPMetadata,
            PDOPMetadata,
            GeoidalSeparationMetadata,
            NumberOfReferenceStationsMetadata,
        };


        /// Create a new, unfilled parameter group
        public GNSSPositionData()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GNSSPositionData(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.GenericDate positiondate, HamJet.Types.NMEA2000Types.GenericTimeOfDay positiontime, HamJet.Types.NMEA2000Types.LatitudeExtendedResolution latitude, HamJet.Types.NMEA2000Types.LongitudeExtendedResolution longitude, HamJet.Types.NMEA2000Types.AltitudeExtendedResolution altitude, HamJet.Types.NMEA2000Types.TypeOfSystem typeofsystem, HamJet.Types.NMEA2000Types.QualityGNSS methodgnss, HamJet.Types.NMEA2000Types.GNSSIntegrity integrity, HamJet.Types.NMEA2000Types.GenericCounterShort numberofsvs, HamJet.Types.NMEA2000Types.DOP hdop, HamJet.Types.NMEA2000Types.DOP pdop, HamJet.Types.NMEA2000Types.GeoidalSeparation geoidalseparation, HamJet.Types.NMEA2000Types.GenericCounterShort numberofreferencestations)
        {
            
            this.SequenceID = sequenceid;
            this.Positiondate = positiondate;
            this.PositionTime = positiontime;
            this.Latitude = latitude;
            this.Longitude = longitude;
            this.Altitude = altitude;
            this.TypeOfSystem = typeofsystem;
            this.MethodGNSS = methodgnss;
            this.Integrity = integrity;
            this.NumberOfSVs = numberofsvs;
            this.HDOP = hdop;
            this.PDOP = pdop;
            this.GeoidalSeparation = geoidalseparation;
            this.NumberOfReferenceStations = numberofreferencestations;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "Positiondate=" + Positiondate.ToString()
                     + " " +
                    "PositionTime=" + PositionTime.ToString()
                     + " " +
                    "Latitude=" + Latitude.ToString()
                     + " " +
                    "Longitude=" + Longitude.ToString()
                     + " " +
                    "Altitude=" + Altitude.ToString()
                     + " " +
                    "TypeOfSystem=" + TypeOfSystem.ToString()
                     + " " +
                    "MethodGNSS=" + MethodGNSS.ToString()
                     + " " +
                    "Integrity=" + Integrity.ToString()
                     + " " +
                    "NumberOfSVs=" + NumberOfSVs.ToString()
                     + " " +
                    "HDOP=" + HDOP.ToString()
                     + " " +
                    "PDOP=" + PDOP.ToString()
                     + " " +
                    "GeoidalSeparation=" + GeoidalSeparation.ToString()
                     + " " +
                    "NumberOfReferenceStations=" + NumberOfReferenceStations.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGNSSPositionData; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (43); }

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

                SequenceID.PackInto( packer );

                Positiondate.PackInto( packer );

                PositionTime.PackInto( packer );

                Latitude.PackInto( packer );

                Longitude.PackInto( packer );

                Altitude.PackInto( packer );

                TypeOfSystem.PackInto( packer );

                MethodGNSS.PackInto( packer );

                Integrity.PackInto( packer );

                // 6 bit fill
                packer.Add( 0xFFFFFFFFu, 6 );

                NumberOfSVs.PackInto( packer );

                HDOP.PackInto( packer );

                PDOP.PackInto( packer );

                GeoidalSeparation.PackInto( packer );

                NumberOfReferenceStations.PackInto( packer );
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
            if ( bufferLength < 43 )
            {
                // Fail - message too small!
                return false;
            }

            SequenceID.UnpackFrom( unpacker );

            Positiondate.UnpackFrom( unpacker );

            PositionTime.UnpackFrom( unpacker );

            Latitude.UnpackFrom( unpacker );

            Longitude.UnpackFrom( unpacker );

            Altitude.UnpackFrom( unpacker );

            TypeOfSystem.UnpackFrom( unpacker );

            MethodGNSS.UnpackFrom( unpacker );

            Integrity.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            NumberOfSVs.UnpackFrom( unpacker );

            HDOP.UnpackFrom( unpacker );

            PDOP.UnpackFrom( unpacker );

            GeoidalSeparation.UnpackFrom( unpacker );

            NumberOfReferenceStations.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.Positiondate):
                    value = this.Positiondate;
                    break;
                case nameof(this.PositionTime):
                    value = this.PositionTime;
                    break;
                case nameof(this.Latitude):
                    value = this.Latitude;
                    break;
                case nameof(this.Longitude):
                    value = this.Longitude;
                    break;
                case nameof(this.Altitude):
                    value = this.Altitude;
                    break;
                case nameof(this.TypeOfSystem):
                    value = this.TypeOfSystem;
                    break;
                case nameof(this.MethodGNSS):
                    value = this.MethodGNSS;
                    break;
                case nameof(this.Integrity):
                    value = this.Integrity;
                    break;
                case nameof(this.NumberOfSVs):
                    value = this.NumberOfSVs;
                    break;
                case nameof(this.HDOP):
                    value = this.HDOP;
                    break;
                case nameof(this.PDOP):
                    value = this.PDOP;
                    break;
                case nameof(this.GeoidalSeparation):
                    value = this.GeoidalSeparation;
                    break;
                case nameof(this.NumberOfReferenceStations):
                    value = this.NumberOfReferenceStations;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Positiondate = (HamJet.Types.NMEA2000Types.GenericDate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.PositionTime = (HamJet.Types.NMEA2000Types.GenericTimeOfDay)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Latitude = (HamJet.Types.NMEA2000Types.LatitudeExtendedResolution)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Longitude = (HamJet.Types.NMEA2000Types.LongitudeExtendedResolution)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Altitude = (HamJet.Types.NMEA2000Types.AltitudeExtendedResolution)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.TypeOfSystem = (HamJet.Types.NMEA2000Types.TypeOfSystem)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.MethodGNSS = (HamJet.Types.NMEA2000Types.QualityGNSS)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.Integrity = (HamJet.Types.NMEA2000Types.GNSSIntegrity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.NumberOfSVs = (HamJet.Types.NMEA2000Types.GenericCounterShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.HDOP = (HamJet.Types.NMEA2000Types.DOP)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.PDOP = (HamJet.Types.NMEA2000Types.DOP)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.GeoidalSeparation = (HamJet.Types.NMEA2000Types.GeoidalSeparation)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 15:
                    this.NumberOfReferenceStations = (HamJet.Types.NMEA2000Types.GenericCounterShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN provides the magnitude of position error perpendicular to the desired course.
    //  Definitions of Navigation Terminated Status Pair:
    //  No: Normal
    //  Yes: Last PGN when Navigation was terminated
    //  Error: Navigation Error
    //  Unavailable: Flag not supported: 0x1f903
    //////////////////////////////////////////////////////////////////////////////
    public class CrossTrackError : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.ModeData XTEMode = new HamJet.Types.NMEA2000Types.ModeData();
        public HamJet.Types.NMEA2000Types.GenericStatusPair NavigationTerminated = new HamJet.Types.NMEA2000Types.GenericStatusPair();
        public HamJet.Types.NMEA2000Types.XTE XTE = new HamJet.Types.NMEA2000Types.XTE();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata XTEModeMetadata = new FieldMetadata(nameof(XTEMode), 2, 1, 4, typeof(HamJet.Types.NMEA2000Types.ModeData));
        public static FieldMetadata NavigationTerminatedMetadata = new FieldMetadata(nameof(NavigationTerminated), 4, 1, 2, typeof(HamJet.Types.NMEA2000Types.GenericStatusPair));
        public static FieldMetadata XTEMetadata = new FieldMetadata(nameof(XTE), 5, 1, 32, typeof(HamJet.Types.NMEA2000Types.XTE));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            XTEModeMetadata,
            NavigationTerminatedMetadata,
            XTEMetadata,
        };


        /// Create a new, unfilled parameter group
        public CrossTrackError()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CrossTrackError(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.ModeData xtemode, HamJet.Types.NMEA2000Types.GenericStatusPair navigationterminated, HamJet.Types.NMEA2000Types.XTE xte)
        {
            
            this.SequenceID = sequenceid;
            this.XTEMode = xtemode;
            this.NavigationTerminated = navigationterminated;
            this.XTE = xte;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "XTEMode=" + XTEMode.ToString()
                     + " " +
                    "NavigationTerminated=" + NavigationTerminated.ToString()
                     + " " +
                    "XTE=" + XTE.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCrossTrackError; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (6); }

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

                SequenceID.PackInto( packer );

                XTEMode.PackInto( packer );

                // 2 bit fill
                packer.Add( 0xFFFFFFFFu, 2 );

                NavigationTerminated.PackInto( packer );

                XTE.PackInto( packer );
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
            if ( bufferLength < 6 )
            {
                // Fail - message too small!
                return false;
            }

            SequenceID.UnpackFrom( unpacker );

            XTEMode.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            NavigationTerminated.UnpackFrom( unpacker );

            XTE.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.XTEMode):
                    value = this.XTEMode;
                    break;
                case nameof(this.NavigationTerminated):
                    value = this.NavigationTerminated;
                    break;
                case nameof(this.XTE):
                    value = this.XTE;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.XTEMode = (HamJet.Types.NMEA2000Types.ModeData)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.NavigationTerminated = (HamJet.Types.NMEA2000Types.GenericStatusPair)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.XTE = (HamJet.Types.NMEA2000Types.XTE)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN provides essential navigation data for following a route. Transmissions
    //  will originate from products that can create and manage routes using way-points. This information
    //  is intended for navigational repeaters.
    //  Transmission intervals should be aligned to latitude and longitude update rates.: 0x1f904
    //////////////////////////////////////////////////////////////////////////////
    public class NavigationData : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.DistanceUnsigned DistanceToDestinationWaypoint = new HamJet.Types.NMEA2000Types.DistanceUnsigned();
        public HamJet.Types.NMEA2000Types.DirectionReference CourseBearingReference = new HamJet.Types.NMEA2000Types.DirectionReference();
        public HamJet.Types.NMEA2000Types.GenericStatusPair PerpendicularCrossed = new HamJet.Types.NMEA2000Types.GenericStatusPair();
        public HamJet.Types.NMEA2000Types.GenericStatusPair ArrivalCircleEntered = new HamJet.Types.NMEA2000Types.GenericStatusPair();
        public HamJet.Types.NMEA2000Types.CalculationType CalculationType = new HamJet.Types.NMEA2000Types.CalculationType();
        public HamJet.Types.NMEA2000Types.GenericTimeOfDay ETATime = new HamJet.Types.NMEA2000Types.GenericTimeOfDay();
        public HamJet.Types.NMEA2000Types.GenericDate ETADate = new HamJet.Types.NMEA2000Types.GenericDate();
        public HamJet.Types.NMEA2000Types.Bearing BearingOriginToDestinationWaypoint = new HamJet.Types.NMEA2000Types.Bearing();
        public HamJet.Types.NMEA2000Types.Bearing BearingPositionToDestinationWaypoint = new HamJet.Types.NMEA2000Types.Bearing();
        public HamJet.Types.NMEA2000Types.GenericNumericIDLarge OriginWaypointNumber = new HamJet.Types.NMEA2000Types.GenericNumericIDLarge();
        public HamJet.Types.NMEA2000Types.GenericNumericIDLarge DestinationWaypointNumber = new HamJet.Types.NMEA2000Types.GenericNumericIDLarge();
        public HamJet.Types.NMEA2000Types.LatitudeWGS84 DestinationWaypointLatitude = new HamJet.Types.NMEA2000Types.LatitudeWGS84();
        public HamJet.Types.NMEA2000Types.LongitudeWGS84 DestinationWaypointLongitude = new HamJet.Types.NMEA2000Types.LongitudeWGS84();
        public HamJet.Types.NMEA2000Types.GenericSpeedSignedLarge WaypointClosingVelocity = new HamJet.Types.NMEA2000Types.GenericSpeedSignedLarge();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata DistanceToDestinationWaypointMetadata = new FieldMetadata(nameof(DistanceToDestinationWaypoint), 2, 1, 32, typeof(HamJet.Types.NMEA2000Types.DistanceUnsigned));
        public static FieldMetadata CourseBearingReferenceMetadata = new FieldMetadata(nameof(CourseBearingReference), 3, 1, 2, typeof(HamJet.Types.NMEA2000Types.DirectionReference));
        public static FieldMetadata PerpendicularCrossedMetadata = new FieldMetadata(nameof(PerpendicularCrossed), 4, 1, 2, typeof(HamJet.Types.NMEA2000Types.GenericStatusPair));
        public static FieldMetadata ArrivalCircleEnteredMetadata = new FieldMetadata(nameof(ArrivalCircleEntered), 5, 1, 2, typeof(HamJet.Types.NMEA2000Types.GenericStatusPair));
        public static FieldMetadata CalculationTypeMetadata = new FieldMetadata(nameof(CalculationType), 6, 1, 2, typeof(HamJet.Types.NMEA2000Types.CalculationType));
        public static FieldMetadata ETATimeMetadata = new FieldMetadata(nameof(ETATime), 7, 1, 32, typeof(HamJet.Types.NMEA2000Types.GenericTimeOfDay));
        public static FieldMetadata ETADateMetadata = new FieldMetadata(nameof(ETADate), 8, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericDate));
        public static FieldMetadata BearingOriginToDestinationWaypointMetadata = new FieldMetadata(nameof(BearingOriginToDestinationWaypoint), 9, 1, 16, typeof(HamJet.Types.NMEA2000Types.Bearing));
        public static FieldMetadata BearingPositionToDestinationWaypointMetadata = new FieldMetadata(nameof(BearingPositionToDestinationWaypoint), 10, 1, 16, typeof(HamJet.Types.NMEA2000Types.Bearing));
        public static FieldMetadata OriginWaypointNumberMetadata = new FieldMetadata(nameof(OriginWaypointNumber), 11, 1, 32, typeof(HamJet.Types.NMEA2000Types.GenericNumericIDLarge));
        public static FieldMetadata DestinationWaypointNumberMetadata = new FieldMetadata(nameof(DestinationWaypointNumber), 12, 1, 32, typeof(HamJet.Types.NMEA2000Types.GenericNumericIDLarge));
        public static FieldMetadata DestinationWaypointLatitudeMetadata = new FieldMetadata(nameof(DestinationWaypointLatitude), 13, 1, 32, typeof(HamJet.Types.NMEA2000Types.LatitudeWGS84));
        public static FieldMetadata DestinationWaypointLongitudeMetadata = new FieldMetadata(nameof(DestinationWaypointLongitude), 14, 1, 32, typeof(HamJet.Types.NMEA2000Types.LongitudeWGS84));
        public static FieldMetadata WaypointClosingVelocityMetadata = new FieldMetadata(nameof(WaypointClosingVelocity), 15, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericSpeedSignedLarge));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            DistanceToDestinationWaypointMetadata,
            CourseBearingReferenceMetadata,
            PerpendicularCrossedMetadata,
            ArrivalCircleEnteredMetadata,
            CalculationTypeMetadata,
            ETATimeMetadata,
            ETADateMetadata,
            BearingOriginToDestinationWaypointMetadata,
            BearingPositionToDestinationWaypointMetadata,
            OriginWaypointNumberMetadata,
            DestinationWaypointNumberMetadata,
            DestinationWaypointLatitudeMetadata,
            DestinationWaypointLongitudeMetadata,
            WaypointClosingVelocityMetadata,
        };


        /// Create a new, unfilled parameter group
        public NavigationData()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public NavigationData(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.DistanceUnsigned distancetodestinationwaypoint, HamJet.Types.NMEA2000Types.DirectionReference coursebearingreference, HamJet.Types.NMEA2000Types.GenericStatusPair perpendicularcrossed, HamJet.Types.NMEA2000Types.GenericStatusPair arrivalcircleentered, HamJet.Types.NMEA2000Types.CalculationType calculationtype, HamJet.Types.NMEA2000Types.GenericTimeOfDay etatime, HamJet.Types.NMEA2000Types.GenericDate etadate, HamJet.Types.NMEA2000Types.Bearing bearingorigintodestinationwaypoint, HamJet.Types.NMEA2000Types.Bearing bearingpositiontodestinationwaypoint, HamJet.Types.NMEA2000Types.GenericNumericIDLarge originwaypointnumber, HamJet.Types.NMEA2000Types.GenericNumericIDLarge destinationwaypointnumber, HamJet.Types.NMEA2000Types.LatitudeWGS84 destinationwaypointlatitude, HamJet.Types.NMEA2000Types.LongitudeWGS84 destinationwaypointlongitude, HamJet.Types.NMEA2000Types.GenericSpeedSignedLarge waypointclosingvelocity)
        {
            
            this.SequenceID = sequenceid;
            this.DistanceToDestinationWaypoint = distancetodestinationwaypoint;
            this.CourseBearingReference = coursebearingreference;
            this.PerpendicularCrossed = perpendicularcrossed;
            this.ArrivalCircleEntered = arrivalcircleentered;
            this.CalculationType = calculationtype;
            this.ETATime = etatime;
            this.ETADate = etadate;
            this.BearingOriginToDestinationWaypoint = bearingorigintodestinationwaypoint;
            this.BearingPositionToDestinationWaypoint = bearingpositiontodestinationwaypoint;
            this.OriginWaypointNumber = originwaypointnumber;
            this.DestinationWaypointNumber = destinationwaypointnumber;
            this.DestinationWaypointLatitude = destinationwaypointlatitude;
            this.DestinationWaypointLongitude = destinationwaypointlongitude;
            this.WaypointClosingVelocity = waypointclosingvelocity;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "DistanceToDestinationWaypoint=" + DistanceToDestinationWaypoint.ToString()
                     + " " +
                    "CourseBearingReference=" + CourseBearingReference.ToString()
                     + " " +
                    "PerpendicularCrossed=" + PerpendicularCrossed.ToString()
                     + " " +
                    "ArrivalCircleEntered=" + ArrivalCircleEntered.ToString()
                     + " " +
                    "CalculationType=" + CalculationType.ToString()
                     + " " +
                    "ETATime=" + ETATime.ToString()
                     + " " +
                    "ETADate=" + ETADate.ToString()
                     + " " +
                    "BearingOriginToDestinationWaypoint=" + BearingOriginToDestinationWaypoint.ToString()
                     + " " +
                    "BearingPositionToDestinationWaypoint=" + BearingPositionToDestinationWaypoint.ToString()
                     + " " +
                    "OriginWaypointNumber=" + OriginWaypointNumber.ToString()
                     + " " +
                    "DestinationWaypointNumber=" + DestinationWaypointNumber.ToString()
                     + " " +
                    "DestinationWaypointLatitude=" + DestinationWaypointLatitude.ToString()
                     + " " +
                    "DestinationWaypointLongitude=" + DestinationWaypointLongitude.ToString()
                     + " " +
                    "WaypointClosingVelocity=" + WaypointClosingVelocity.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNNavigationData; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (34); }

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

                SequenceID.PackInto( packer );

                DistanceToDestinationWaypoint.PackInto( packer );

                CourseBearingReference.PackInto( packer );

                PerpendicularCrossed.PackInto( packer );

                ArrivalCircleEntered.PackInto( packer );

                CalculationType.PackInto( packer );

                ETATime.PackInto( packer );

                ETADate.PackInto( packer );

                BearingOriginToDestinationWaypoint.PackInto( packer );

                BearingPositionToDestinationWaypoint.PackInto( packer );

                OriginWaypointNumber.PackInto( packer );

                DestinationWaypointNumber.PackInto( packer );

                DestinationWaypointLatitude.PackInto( packer );

                DestinationWaypointLongitude.PackInto( packer );

                WaypointClosingVelocity.PackInto( packer );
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
            if ( bufferLength < 34 )
            {
                // Fail - message too small!
                return false;
            }

            SequenceID.UnpackFrom( unpacker );

            DistanceToDestinationWaypoint.UnpackFrom( unpacker );

            CourseBearingReference.UnpackFrom( unpacker );

            PerpendicularCrossed.UnpackFrom( unpacker );

            ArrivalCircleEntered.UnpackFrom( unpacker );

            CalculationType.UnpackFrom( unpacker );

            ETATime.UnpackFrom( unpacker );

            ETADate.UnpackFrom( unpacker );

            BearingOriginToDestinationWaypoint.UnpackFrom( unpacker );

            BearingPositionToDestinationWaypoint.UnpackFrom( unpacker );

            OriginWaypointNumber.UnpackFrom( unpacker );

            DestinationWaypointNumber.UnpackFrom( unpacker );

            DestinationWaypointLatitude.UnpackFrom( unpacker );

            DestinationWaypointLongitude.UnpackFrom( unpacker );

            WaypointClosingVelocity.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.DistanceToDestinationWaypoint):
                    value = this.DistanceToDestinationWaypoint;
                    break;
                case nameof(this.CourseBearingReference):
                    value = this.CourseBearingReference;
                    break;
                case nameof(this.PerpendicularCrossed):
                    value = this.PerpendicularCrossed;
                    break;
                case nameof(this.ArrivalCircleEntered):
                    value = this.ArrivalCircleEntered;
                    break;
                case nameof(this.CalculationType):
                    value = this.CalculationType;
                    break;
                case nameof(this.ETATime):
                    value = this.ETATime;
                    break;
                case nameof(this.ETADate):
                    value = this.ETADate;
                    break;
                case nameof(this.BearingOriginToDestinationWaypoint):
                    value = this.BearingOriginToDestinationWaypoint;
                    break;
                case nameof(this.BearingPositionToDestinationWaypoint):
                    value = this.BearingPositionToDestinationWaypoint;
                    break;
                case nameof(this.OriginWaypointNumber):
                    value = this.OriginWaypointNumber;
                    break;
                case nameof(this.DestinationWaypointNumber):
                    value = this.DestinationWaypointNumber;
                    break;
                case nameof(this.DestinationWaypointLatitude):
                    value = this.DestinationWaypointLatitude;
                    break;
                case nameof(this.DestinationWaypointLongitude):
                    value = this.DestinationWaypointLongitude;
                    break;
                case nameof(this.WaypointClosingVelocity):
                    value = this.WaypointClosingVelocity;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DistanceToDestinationWaypoint = (HamJet.Types.NMEA2000Types.DistanceUnsigned)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CourseBearingReference = (HamJet.Types.NMEA2000Types.DirectionReference)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PerpendicularCrossed = (HamJet.Types.NMEA2000Types.GenericStatusPair)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ArrivalCircleEntered = (HamJet.Types.NMEA2000Types.GenericStatusPair)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.CalculationType = (HamJet.Types.NMEA2000Types.CalculationType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.ETATime = (HamJet.Types.NMEA2000Types.GenericTimeOfDay)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.ETADate = (HamJet.Types.NMEA2000Types.GenericDate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.BearingOriginToDestinationWaypoint = (HamJet.Types.NMEA2000Types.Bearing)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.BearingPositionToDestinationWaypoint = (HamJet.Types.NMEA2000Types.Bearing)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.OriginWaypointNumber = (HamJet.Types.NMEA2000Types.GenericNumericIDLarge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.DestinationWaypointNumber = (HamJet.Types.NMEA2000Types.GenericNumericIDLarge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.DestinationWaypointLatitude = (HamJet.Types.NMEA2000Types.LatitudeWGS84)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.DestinationWaypointLongitude = (HamJet.Types.NMEA2000Types.LongitudeWGS84)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 15:
                    this.WaypointClosingVelocity = (HamJet.Types.NMEA2000Types.GenericSpeedSignedLarge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  The Set and Drift effect on the Vessel is the direction and the speed of a current. The Course and Speed (through water) vector
    //  added to the Set and Drift vector is the COG and SOG vector. The bearings may be True or Magnetic referenced.
    //  When Set and Drift is calculated from data from a GPS, a compass and a speed log, the Set and Drift estimate will be influenced by
    //  current, weather and anything that sets the ship off from the intended Course.
    //  The Sequence ID may be used to tie the data to time, position, sample number: 0x1f90b
    //////////////////////////////////////////////////////////////////////////////
    public class SetandDriftRapidUpdate : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.DirectionReference SetReference = new HamJet.Types.NMEA2000Types.DirectionReference();
        public HamJet.Types.NMEA2000Types.CurrentFlowDirection Set = new HamJet.Types.NMEA2000Types.CurrentFlowDirection();
        public HamJet.Types.NMEA2000Types.GenericSpeed Drift = new HamJet.Types.NMEA2000Types.GenericSpeed();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata SetReferenceMetadata = new FieldMetadata(nameof(SetReference), 2, 1, 2, typeof(HamJet.Types.NMEA2000Types.DirectionReference));
        public static FieldMetadata SetMetadata = new FieldMetadata(nameof(Set), 4, 1, 16, typeof(HamJet.Types.NMEA2000Types.CurrentFlowDirection));
        public static FieldMetadata DriftMetadata = new FieldMetadata(nameof(Drift), 5, 1, 16, typeof(HamJet.Types.NMEA2000Types.GenericSpeed));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            SetReferenceMetadata,
            SetMetadata,
            DriftMetadata,
        };


        /// Create a new, unfilled parameter group
        public SetandDriftRapidUpdate()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public SetandDriftRapidUpdate(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.DirectionReference setreference, HamJet.Types.NMEA2000Types.CurrentFlowDirection set, HamJet.Types.NMEA2000Types.GenericSpeed drift)
        {
            
            this.SequenceID = sequenceid;
            this.SetReference = setreference;
            this.Set = set;
            this.Drift = drift;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "SetReference=" + SetReference.ToString()
                     + " " +
                    "Set=" + Set.ToString()
                     + " " +
                    "Drift=" + Drift.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNSetandDriftRapidUpdate; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 3; }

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

                SequenceID.PackInto( packer );

                SetReference.PackInto( packer );

                // 6 bit fill
                packer.Add( 0xFFFFFFFFu, 6 );

                Set.PackInto( packer );

                Drift.PackInto( packer );

                // 16 bit fill
                packer.Add( 0xFFFFFFFFu, 16 );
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

            SequenceID.UnpackFrom( unpacker );

            SetReference.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            Set.UnpackFrom( unpacker );

            Drift.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.SetReference):
                    value = this.SetReference;
                    break;
                case nameof(this.Set):
                    value = this.Set;
                    break;
                case nameof(this.Drift):
                    value = this.Drift;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.SetReference = (HamJet.Types.NMEA2000Types.DirectionReference)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Set = (HamJet.Types.NMEA2000Types.CurrentFlowDirection)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Drift = (HamJet.Types.NMEA2000Types.GenericSpeed)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This PGN provides a single transmission containing GNSS status and dilution of precision components (DOP) that indicate the
    //  contribution of satellite geometry to the overall positioning error. There are three DOP parameters reported, horizontal (HDOP),
    //  Vertical (VDOP) and time (TDOP).: 0x1fa03
    //////////////////////////////////////////////////////////////////////////////
    public class GNSSDOPs : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.NMEA2000Types.SequenceID SequenceID = new HamJet.Types.NMEA2000Types.SequenceID();
        public HamJet.Types.NMEA2000Types.ModeGNSS SetMode = new HamJet.Types.NMEA2000Types.ModeGNSS();
        public HamJet.Types.NMEA2000Types.ModeGNSS OpMode = new HamJet.Types.NMEA2000Types.ModeGNSS();
        public HamJet.Types.NMEA2000Types.DOP HDOP = new HamJet.Types.NMEA2000Types.DOP();
        public HamJet.Types.NMEA2000Types.DOP VDOP = new HamJet.Types.NMEA2000Types.DOP();
        public HamJet.Types.NMEA2000Types.DOP TDOP = new HamJet.Types.NMEA2000Types.DOP();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SequenceIDMetadata = new FieldMetadata(nameof(SequenceID), 1, 1, 8, typeof(HamJet.Types.NMEA2000Types.SequenceID));
        public static FieldMetadata SetModeMetadata = new FieldMetadata(nameof(SetMode), 2, 1, 3, typeof(HamJet.Types.NMEA2000Types.ModeGNSS));
        public static FieldMetadata OpModeMetadata = new FieldMetadata(nameof(OpMode), 3, 1, 3, typeof(HamJet.Types.NMEA2000Types.ModeGNSS));
        public static FieldMetadata HDOPMetadata = new FieldMetadata(nameof(HDOP), 5, 1, 16, typeof(HamJet.Types.NMEA2000Types.DOP));
        public static FieldMetadata VDOPMetadata = new FieldMetadata(nameof(VDOP), 6, 1, 16, typeof(HamJet.Types.NMEA2000Types.DOP));
        public static FieldMetadata TDOPMetadata = new FieldMetadata(nameof(TDOP), 7, 1, 16, typeof(HamJet.Types.NMEA2000Types.DOP));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SequenceIDMetadata,
            SetModeMetadata,
            OpModeMetadata,
            HDOPMetadata,
            VDOPMetadata,
            TDOPMetadata,
        };


        /// Create a new, unfilled parameter group
        public GNSSDOPs()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GNSSDOPs(HamJet.Types.NMEA2000Types.SequenceID sequenceid, HamJet.Types.NMEA2000Types.ModeGNSS setmode, HamJet.Types.NMEA2000Types.ModeGNSS opmode, HamJet.Types.NMEA2000Types.DOP hdop, HamJet.Types.NMEA2000Types.DOP vdop, HamJet.Types.NMEA2000Types.DOP tdop)
        {
            
            this.SequenceID = sequenceid;
            this.SetMode = setmode;
            this.OpMode = opmode;
            this.HDOP = hdop;
            this.VDOP = vdop;
            this.TDOP = tdop;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "SequenceID=" + SequenceID.ToString()
                     + " " +
                    "SetMode=" + SetMode.ToString()
                     + " " +
                    "OpMode=" + OpMode.ToString()
                     + " " +
                    "HDOP=" + HDOP.ToString()
                     + " " +
                    "VDOP=" + VDOP.ToString()
                     + " " +
                    "TDOP=" + TDOP.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGNSSDOPs; }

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

                SequenceID.PackInto( packer );

                SetMode.PackInto( packer );

                OpMode.PackInto( packer );

                // 2 bit fill
                packer.Add( 0xFFFFFFFFu, 2 );

                HDOP.PackInto( packer );

                VDOP.PackInto( packer );

                TDOP.PackInto( packer );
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

            SequenceID.UnpackFrom( unpacker );

            SetMode.UnpackFrom( unpacker );

            OpMode.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            HDOP.UnpackFrom( unpacker );

            VDOP.UnpackFrom( unpacker );

            TDOP.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.SequenceID):
                    value = this.SequenceID;
                    break;
                case nameof(this.SetMode):
                    value = this.SetMode;
                    break;
                case nameof(this.OpMode):
                    value = this.OpMode;
                    break;
                case nameof(this.HDOP):
                    value = this.HDOP;
                    break;
                case nameof(this.VDOP):
                    value = this.VDOP;
                    break;
                case nameof(this.TDOP):
                    value = this.TDOP;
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
                    this.SequenceID = (HamJet.Types.NMEA2000Types.SequenceID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.SetMode = (HamJet.Types.NMEA2000Types.ModeGNSS)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.OpMode = (HamJet.Types.NMEA2000Types.ModeGNSS)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HDOP = (HamJet.Types.NMEA2000Types.DOP)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.VDOP = (HamJet.Types.NMEA2000Types.DOP)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.TDOP = (HamJet.Types.NMEA2000Types.DOP)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };



    public class NMEA2000ProtocolMap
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
// namespace HamJet.Protocols.NMEA2000Protocol











































