/// Packable struct declaration for IPC Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o ./Source/Generated/IPCProtocol/Protocol.cs -d ../../Platform/IPCTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.IPCProtocol
{


    //////////////////////////////////////////////////////////////////////////////
    //  A generic message with data. Used by type-agnostic layers
    //////////////////////////////////////////////////////////////////////////////
    public class GenericPipeMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public byte DataLength = new byte();
        public byte[] Data = new byte[128] ;

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public GenericPipeMessage() : base( 137, MessageFormat.Invalid)
        {
            
        for (uint i=0; i< 128; i++)
        {
            Data[i] = new byte();
        }
        }

        /// Create a new formatted message filled with the given values
        public GenericPipeMessage(byte datalength, byte[] data, uint numData) : base( 137, MessageFormat.Invalid)
        {
            
            uint toCopy;
            this.DataLength = datalength;
            toCopy = numData;
            if (numData > 128)
            {
                toCopy = 128;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Data[i] = data[i];
            }
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DataLength=" + DataLength.ToString()
                     + " " +
                    "Data=" + "["+Data[0].ToString()+"]" + "["+Data[1].ToString()+"]" + "["+Data[2].ToString()+"]" + "["+Data[3].ToString()+"]" + "["+Data[4].ToString()+"]" + "["+Data[5].ToString()+"]" + "["+Data[6].ToString()+"]" + "["+Data[7].ToString()+"]" + "["+Data[8].ToString()+"]" + "["+Data[9].ToString()+"]" + "["+Data[10].ToString()+"]" + "["+Data[11].ToString()+"]" + "["+Data[12].ToString()+"]" + "["+Data[13].ToString()+"]" + "["+Data[14].ToString()+"]" + "["+Data[15].ToString()+"]" + "["+Data[16].ToString()+"]" + "["+Data[17].ToString()+"]" + "["+Data[18].ToString()+"]" + "["+Data[19].ToString()+"]" + "["+Data[20].ToString()+"]" + "["+Data[21].ToString()+"]" + "["+Data[22].ToString()+"]" + "["+Data[23].ToString()+"]" + "["+Data[24].ToString()+"]" + "["+Data[25].ToString()+"]" + "["+Data[26].ToString()+"]" + "["+Data[27].ToString()+"]" + "["+Data[28].ToString()+"]" + "["+Data[29].ToString()+"]" + "["+Data[30].ToString()+"]" + "["+Data[31].ToString()+"]" + "["+Data[32].ToString()+"]" + "["+Data[33].ToString()+"]" + "["+Data[34].ToString()+"]" + "["+Data[35].ToString()+"]" + "["+Data[36].ToString()+"]" + "["+Data[37].ToString()+"]" + "["+Data[38].ToString()+"]" + "["+Data[39].ToString()+"]" + "["+Data[40].ToString()+"]" + "["+Data[41].ToString()+"]" + "["+Data[42].ToString()+"]" + "["+Data[43].ToString()+"]" + "["+Data[44].ToString()+"]" + "["+Data[45].ToString()+"]" + "["+Data[46].ToString()+"]" + "["+Data[47].ToString()+"]" + "["+Data[48].ToString()+"]" + "["+Data[49].ToString()+"]" + "["+Data[50].ToString()+"]" + "["+Data[51].ToString()+"]" + "["+Data[52].ToString()+"]" + "["+Data[53].ToString()+"]" + "["+Data[54].ToString()+"]" + "["+Data[55].ToString()+"]" + "["+Data[56].ToString()+"]" + "["+Data[57].ToString()+"]" + "["+Data[58].ToString()+"]" + "["+Data[59].ToString()+"]" + "["+Data[60].ToString()+"]" + "["+Data[61].ToString()+"]" + "["+Data[62].ToString()+"]" + "["+Data[63].ToString()+"]" + "["+Data[64].ToString()+"]" + "["+Data[65].ToString()+"]" + "["+Data[66].ToString()+"]" + "["+Data[67].ToString()+"]" + "["+Data[68].ToString()+"]" + "["+Data[69].ToString()+"]" + "["+Data[70].ToString()+"]" + "["+Data[71].ToString()+"]" + "["+Data[72].ToString()+"]" + "["+Data[73].ToString()+"]" + "["+Data[74].ToString()+"]" + "["+Data[75].ToString()+"]" + "["+Data[76].ToString()+"]" + "["+Data[77].ToString()+"]" + "["+Data[78].ToString()+"]" + "["+Data[79].ToString()+"]" + "["+Data[80].ToString()+"]" + "["+Data[81].ToString()+"]" + "["+Data[82].ToString()+"]" + "["+Data[83].ToString()+"]" + "["+Data[84].ToString()+"]" + "["+Data[85].ToString()+"]" + "["+Data[86].ToString()+"]" + "["+Data[87].ToString()+"]" + "["+Data[88].ToString()+"]" + "["+Data[89].ToString()+"]" + "["+Data[90].ToString()+"]" + "["+Data[91].ToString()+"]" + "["+Data[92].ToString()+"]" + "["+Data[93].ToString()+"]" + "["+Data[94].ToString()+"]" + "["+Data[95].ToString()+"]" + "["+Data[96].ToString()+"]" + "["+Data[97].ToString()+"]" + "["+Data[98].ToString()+"]" + "["+Data[99].ToString()+"]" + "["+Data[100].ToString()+"]" + "["+Data[101].ToString()+"]" + "["+Data[102].ToString()+"]" + "["+Data[103].ToString()+"]" + "["+Data[104].ToString()+"]" + "["+Data[105].ToString()+"]" + "["+Data[106].ToString()+"]" + "["+Data[107].ToString()+"]" + "["+Data[108].ToString()+"]" + "["+Data[109].ToString()+"]" + "["+Data[110].ToString()+"]" + "["+Data[111].ToString()+"]" + "["+Data[112].ToString()+"]" + "["+Data[113].ToString()+"]" + "["+Data[114].ToString()+"]" + "["+Data[115].ToString()+"]" + "["+Data[116].ToString()+"]" + "["+Data[117].ToString()+"]" + "["+Data[118].ToString()+"]" + "["+Data[119].ToString()+"]" + "["+Data[120].ToString()+"]" + "["+Data[121].ToString()+"]" + "["+Data[122].ToString()+"]" + "["+Data[123].ToString()+"]" + "["+Data[124].ToString()+"]" + "["+Data[125].ToString()+"]" + "["+Data[126].ToString()+"]" + "["+Data[127].ToString()+"]"
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (137); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                DataLength.PackInto( 8, packer );

                for (uint i = 0; i < 128; i++)
                {
                    Data[i].PackInto( 8, packer );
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
            if ( bufferLength < 137 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            DataLength.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < 128; i++)
            {
                Data[i].UnpackFrom( 8, unpacker );
            }
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A single CAN frame
    //////////////////////////////////////////////////////////////////////////////
    public class CANMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public uint Arbitrator = new uint();
        public uint DLC = new uint();
        public byte[] Data = new byte[8] ;
        public uint TimeStamp = new uint();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public CANMessage() : base( 28, MessageFormat.CAN)
        {
            
        for (uint i=0; i< 8; i++)
        {
            Data[i] = new byte();
        }
        }

        /// Create a new formatted message filled with the given values
        public CANMessage(uint arbitrator, uint dlc, byte[] data, uint numData, uint timestamp) : base( 28, MessageFormat.CAN)
        {
            
            uint toCopy;
            this.Arbitrator = arbitrator;
            this.DLC = dlc;
            toCopy = numData;
            if (numData > 8)
            {
                toCopy = 8;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Data[i] = data[i];
            }
            this.TimeStamp = timestamp;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Arbitrator=" + Arbitrator.ToString()
                     + " " +
                    "DLC=" + DLC.ToString()
                     + " " +
                    "Data=" + "["+Data[0].ToString()+"]" + "["+Data[1].ToString()+"]" + "["+Data[2].ToString()+"]" + "["+Data[3].ToString()+"]" + "["+Data[4].ToString()+"]" + "["+Data[5].ToString()+"]" + "["+Data[6].ToString()+"]" + "["+Data[7].ToString()+"]"
                     + " " +
                    "TimeStamp=" + TimeStamp.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (28); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Arbitrator.PackInto( 32, packer );

                DLC.PackInto( 32, packer );

                for (uint i = 0; i < 8; i++)
                {
                    Data[i].PackInto( 8, packer );
                }

                TimeStamp.PackInto( 32, packer );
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
            if ( bufferLength < 28 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Arbitrator.UnpackFrom( 32, unpacker );

            DLC.UnpackFrom( 32, unpacker );

            for (uint i = 0; i < 8; i++)
            {
                Data[i].UnpackFrom( 8, unpacker );
            }

            TimeStamp.UnpackFrom( 32, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A reading on a single ADC channel on a single ADC port
    //////////////////////////////////////////////////////////////////////////////
    public class ADCMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public ushort Value = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public ADCMessage() : base( 14, MessageFormat.ADC)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public ADCMessage(ushort port, ushort channel, ushort value) : base( 14, MessageFormat.ADC)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.Value = value;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "Value=" + Value.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                Value.PackInto( 16, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            Value.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A reading on a single GPIO pin on a single GPIO port
    //////////////////////////////////////////////////////////////////////////////
    public class IOPinMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public bool IsSet = new bool();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public IOPinMessage() : base( 13, MessageFormat.IOPin)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public IOPinMessage(ushort port, ushort channel, bool isset) : base( 13, MessageFormat.IOPin)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.IsSet = isset;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "IsSet=" + IsSet.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (13); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                IsSet.PackInto( 1, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );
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
            if ( bufferLength < 13 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            IsSet.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A PWM demand on a single PWM channel
    //////////////////////////////////////////////////////////////////////////////
    public class PWMMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public bool Enabled = new bool();
        public ushort Frequency = new ushort();
        public ushort Duty = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PWMMessage() : base( 17, MessageFormat.PWM)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public PWMMessage(ushort port, ushort channel, bool enabled, ushort frequency, ushort duty) : base( 17, MessageFormat.PWM)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.Enabled = enabled;
            this.Frequency = frequency;
            this.Duty = duty;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "Enabled=" + Enabled.ToString()
                     + " " +
                    "Frequency=" + Frequency.ToString()
                     + " " +
                    "Duty=" + Duty.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (17); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                Enabled.PackInto( 1, packer );

                Frequency.PackInto( 16, packer );

                Duty.PackInto( 16, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );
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
            if ( bufferLength < 17 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            Enabled.UnpackFrom( 1, unpacker );

            Frequency.UnpackFrom( 16, unpacker );

            Duty.UnpackFrom( 16, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A block of UART data
    //////////////////////////////////////////////////////////////////////////////
    public class UARTMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public uint Port = new uint();
        public HamJet.Types.IPCTypes.FrameType Frame = new HamJet.Types.IPCTypes.FrameType();
        public byte DataLength = new byte();
        public byte[] Data = new byte[128] ;

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public UARTMessage() : base( 142, MessageFormat.UART)
        {
            
        for (uint i=0; i< 128; i++)
        {
            Data[i] = new byte();
        }
        }

        /// Create a new formatted message filled with the given values
        public UARTMessage(uint port, HamJet.Types.IPCTypes.FrameType frame, byte datalength, byte[] data, uint numData) : base( 142, MessageFormat.UART)
        {
            
            uint toCopy;
            this.Port = port;
            this.Frame = frame;
            this.DataLength = datalength;
            toCopy = numData;
            if (numData > 128)
            {
                toCopy = 128;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Data[i] = data[i];
            }
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Frame=" + Frame.ToString()
                     + " " +
                    "DataLength=" + DataLength.ToString()
                     + " " +
                    "Data=" + "["+Data[0].ToString()+"]" + "["+Data[1].ToString()+"]" + "["+Data[2].ToString()+"]" + "["+Data[3].ToString()+"]" + "["+Data[4].ToString()+"]" + "["+Data[5].ToString()+"]" + "["+Data[6].ToString()+"]" + "["+Data[7].ToString()+"]" + "["+Data[8].ToString()+"]" + "["+Data[9].ToString()+"]" + "["+Data[10].ToString()+"]" + "["+Data[11].ToString()+"]" + "["+Data[12].ToString()+"]" + "["+Data[13].ToString()+"]" + "["+Data[14].ToString()+"]" + "["+Data[15].ToString()+"]" + "["+Data[16].ToString()+"]" + "["+Data[17].ToString()+"]" + "["+Data[18].ToString()+"]" + "["+Data[19].ToString()+"]" + "["+Data[20].ToString()+"]" + "["+Data[21].ToString()+"]" + "["+Data[22].ToString()+"]" + "["+Data[23].ToString()+"]" + "["+Data[24].ToString()+"]" + "["+Data[25].ToString()+"]" + "["+Data[26].ToString()+"]" + "["+Data[27].ToString()+"]" + "["+Data[28].ToString()+"]" + "["+Data[29].ToString()+"]" + "["+Data[30].ToString()+"]" + "["+Data[31].ToString()+"]" + "["+Data[32].ToString()+"]" + "["+Data[33].ToString()+"]" + "["+Data[34].ToString()+"]" + "["+Data[35].ToString()+"]" + "["+Data[36].ToString()+"]" + "["+Data[37].ToString()+"]" + "["+Data[38].ToString()+"]" + "["+Data[39].ToString()+"]" + "["+Data[40].ToString()+"]" + "["+Data[41].ToString()+"]" + "["+Data[42].ToString()+"]" + "["+Data[43].ToString()+"]" + "["+Data[44].ToString()+"]" + "["+Data[45].ToString()+"]" + "["+Data[46].ToString()+"]" + "["+Data[47].ToString()+"]" + "["+Data[48].ToString()+"]" + "["+Data[49].ToString()+"]" + "["+Data[50].ToString()+"]" + "["+Data[51].ToString()+"]" + "["+Data[52].ToString()+"]" + "["+Data[53].ToString()+"]" + "["+Data[54].ToString()+"]" + "["+Data[55].ToString()+"]" + "["+Data[56].ToString()+"]" + "["+Data[57].ToString()+"]" + "["+Data[58].ToString()+"]" + "["+Data[59].ToString()+"]" + "["+Data[60].ToString()+"]" + "["+Data[61].ToString()+"]" + "["+Data[62].ToString()+"]" + "["+Data[63].ToString()+"]" + "["+Data[64].ToString()+"]" + "["+Data[65].ToString()+"]" + "["+Data[66].ToString()+"]" + "["+Data[67].ToString()+"]" + "["+Data[68].ToString()+"]" + "["+Data[69].ToString()+"]" + "["+Data[70].ToString()+"]" + "["+Data[71].ToString()+"]" + "["+Data[72].ToString()+"]" + "["+Data[73].ToString()+"]" + "["+Data[74].ToString()+"]" + "["+Data[75].ToString()+"]" + "["+Data[76].ToString()+"]" + "["+Data[77].ToString()+"]" + "["+Data[78].ToString()+"]" + "["+Data[79].ToString()+"]" + "["+Data[80].ToString()+"]" + "["+Data[81].ToString()+"]" + "["+Data[82].ToString()+"]" + "["+Data[83].ToString()+"]" + "["+Data[84].ToString()+"]" + "["+Data[85].ToString()+"]" + "["+Data[86].ToString()+"]" + "["+Data[87].ToString()+"]" + "["+Data[88].ToString()+"]" + "["+Data[89].ToString()+"]" + "["+Data[90].ToString()+"]" + "["+Data[91].ToString()+"]" + "["+Data[92].ToString()+"]" + "["+Data[93].ToString()+"]" + "["+Data[94].ToString()+"]" + "["+Data[95].ToString()+"]" + "["+Data[96].ToString()+"]" + "["+Data[97].ToString()+"]" + "["+Data[98].ToString()+"]" + "["+Data[99].ToString()+"]" + "["+Data[100].ToString()+"]" + "["+Data[101].ToString()+"]" + "["+Data[102].ToString()+"]" + "["+Data[103].ToString()+"]" + "["+Data[104].ToString()+"]" + "["+Data[105].ToString()+"]" + "["+Data[106].ToString()+"]" + "["+Data[107].ToString()+"]" + "["+Data[108].ToString()+"]" + "["+Data[109].ToString()+"]" + "["+Data[110].ToString()+"]" + "["+Data[111].ToString()+"]" + "["+Data[112].ToString()+"]" + "["+Data[113].ToString()+"]" + "["+Data[114].ToString()+"]" + "["+Data[115].ToString()+"]" + "["+Data[116].ToString()+"]" + "["+Data[117].ToString()+"]" + "["+Data[118].ToString()+"]" + "["+Data[119].ToString()+"]" + "["+Data[120].ToString()+"]" + "["+Data[121].ToString()+"]" + "["+Data[122].ToString()+"]" + "["+Data[123].ToString()+"]" + "["+Data[124].ToString()+"]" + "["+Data[125].ToString()+"]" + "["+Data[126].ToString()+"]" + "["+Data[127].ToString()+"]"
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (142); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 32, packer );

                Frame.PackInto( packer );

                DataLength.PackInto( 8, packer );

                for (uint i = 0; i < 128; i++)
                {
                    Data[i].PackInto( 8, packer );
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
            if ( bufferLength < 142 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 32, unpacker );

            Frame.UnpackFrom( unpacker );

            DataLength.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < 128; i++)
            {
                Data[i].UnpackFrom( 8, unpacker );
            }
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A block of SPI data
    //////////////////////////////////////////////////////////////////////////////
    public class SPIMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort DataLength = new ushort();
        public byte[] Data = new byte[128] ;

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public SPIMessage() : base( 140, MessageFormat.SPI)
        {
            
        for (uint i=0; i< 128; i++)
        {
            Data[i] = new byte();
        }
        }

        /// Create a new formatted message filled with the given values
        public SPIMessage(ushort port, ushort datalength, byte[] data, uint numData) : base( 140, MessageFormat.SPI)
        {
            
            uint toCopy;
            this.Port = port;
            this.DataLength = datalength;
            toCopy = numData;
            if (numData > 128)
            {
                toCopy = 128;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Data[i] = data[i];
            }
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "DataLength=" + DataLength.ToString()
                     + " " +
                    "Data=" + "["+Data[0].ToString()+"]" + "["+Data[1].ToString()+"]" + "["+Data[2].ToString()+"]" + "["+Data[3].ToString()+"]" + "["+Data[4].ToString()+"]" + "["+Data[5].ToString()+"]" + "["+Data[6].ToString()+"]" + "["+Data[7].ToString()+"]" + "["+Data[8].ToString()+"]" + "["+Data[9].ToString()+"]" + "["+Data[10].ToString()+"]" + "["+Data[11].ToString()+"]" + "["+Data[12].ToString()+"]" + "["+Data[13].ToString()+"]" + "["+Data[14].ToString()+"]" + "["+Data[15].ToString()+"]" + "["+Data[16].ToString()+"]" + "["+Data[17].ToString()+"]" + "["+Data[18].ToString()+"]" + "["+Data[19].ToString()+"]" + "["+Data[20].ToString()+"]" + "["+Data[21].ToString()+"]" + "["+Data[22].ToString()+"]" + "["+Data[23].ToString()+"]" + "["+Data[24].ToString()+"]" + "["+Data[25].ToString()+"]" + "["+Data[26].ToString()+"]" + "["+Data[27].ToString()+"]" + "["+Data[28].ToString()+"]" + "["+Data[29].ToString()+"]" + "["+Data[30].ToString()+"]" + "["+Data[31].ToString()+"]" + "["+Data[32].ToString()+"]" + "["+Data[33].ToString()+"]" + "["+Data[34].ToString()+"]" + "["+Data[35].ToString()+"]" + "["+Data[36].ToString()+"]" + "["+Data[37].ToString()+"]" + "["+Data[38].ToString()+"]" + "["+Data[39].ToString()+"]" + "["+Data[40].ToString()+"]" + "["+Data[41].ToString()+"]" + "["+Data[42].ToString()+"]" + "["+Data[43].ToString()+"]" + "["+Data[44].ToString()+"]" + "["+Data[45].ToString()+"]" + "["+Data[46].ToString()+"]" + "["+Data[47].ToString()+"]" + "["+Data[48].ToString()+"]" + "["+Data[49].ToString()+"]" + "["+Data[50].ToString()+"]" + "["+Data[51].ToString()+"]" + "["+Data[52].ToString()+"]" + "["+Data[53].ToString()+"]" + "["+Data[54].ToString()+"]" + "["+Data[55].ToString()+"]" + "["+Data[56].ToString()+"]" + "["+Data[57].ToString()+"]" + "["+Data[58].ToString()+"]" + "["+Data[59].ToString()+"]" + "["+Data[60].ToString()+"]" + "["+Data[61].ToString()+"]" + "["+Data[62].ToString()+"]" + "["+Data[63].ToString()+"]" + "["+Data[64].ToString()+"]" + "["+Data[65].ToString()+"]" + "["+Data[66].ToString()+"]" + "["+Data[67].ToString()+"]" + "["+Data[68].ToString()+"]" + "["+Data[69].ToString()+"]" + "["+Data[70].ToString()+"]" + "["+Data[71].ToString()+"]" + "["+Data[72].ToString()+"]" + "["+Data[73].ToString()+"]" + "["+Data[74].ToString()+"]" + "["+Data[75].ToString()+"]" + "["+Data[76].ToString()+"]" + "["+Data[77].ToString()+"]" + "["+Data[78].ToString()+"]" + "["+Data[79].ToString()+"]" + "["+Data[80].ToString()+"]" + "["+Data[81].ToString()+"]" + "["+Data[82].ToString()+"]" + "["+Data[83].ToString()+"]" + "["+Data[84].ToString()+"]" + "["+Data[85].ToString()+"]" + "["+Data[86].ToString()+"]" + "["+Data[87].ToString()+"]" + "["+Data[88].ToString()+"]" + "["+Data[89].ToString()+"]" + "["+Data[90].ToString()+"]" + "["+Data[91].ToString()+"]" + "["+Data[92].ToString()+"]" + "["+Data[93].ToString()+"]" + "["+Data[94].ToString()+"]" + "["+Data[95].ToString()+"]" + "["+Data[96].ToString()+"]" + "["+Data[97].ToString()+"]" + "["+Data[98].ToString()+"]" + "["+Data[99].ToString()+"]" + "["+Data[100].ToString()+"]" + "["+Data[101].ToString()+"]" + "["+Data[102].ToString()+"]" + "["+Data[103].ToString()+"]" + "["+Data[104].ToString()+"]" + "["+Data[105].ToString()+"]" + "["+Data[106].ToString()+"]" + "["+Data[107].ToString()+"]" + "["+Data[108].ToString()+"]" + "["+Data[109].ToString()+"]" + "["+Data[110].ToString()+"]" + "["+Data[111].ToString()+"]" + "["+Data[112].ToString()+"]" + "["+Data[113].ToString()+"]" + "["+Data[114].ToString()+"]" + "["+Data[115].ToString()+"]" + "["+Data[116].ToString()+"]" + "["+Data[117].ToString()+"]" + "["+Data[118].ToString()+"]" + "["+Data[119].ToString()+"]" + "["+Data[120].ToString()+"]" + "["+Data[121].ToString()+"]" + "["+Data[122].ToString()+"]" + "["+Data[123].ToString()+"]" + "["+Data[124].ToString()+"]" + "["+Data[125].ToString()+"]" + "["+Data[126].ToString()+"]" + "["+Data[127].ToString()+"]"
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (140); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                DataLength.PackInto( 16, packer );

                for (uint i = 0; i < 128; i++)
                {
                    Data[i].PackInto( 8, packer );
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
            if ( bufferLength < 140 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            DataLength.UnpackFrom( 16, unpacker );

            for (uint i = 0; i < 128; i++)
            {
                Data[i].UnpackFrom( 8, unpacker );
            }
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A frame of I2C data
    //////////////////////////////////////////////////////////////////////////////
    public class I2CMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort SlaveAddress = new ushort();
        public byte DataLength = new byte();
        public byte[] Data = new byte[16] ;

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public I2CMessage() : base( 29, MessageFormat.I2C)
        {
            
        for (uint i=0; i< 16; i++)
        {
            Data[i] = new byte();
        }
        }

        /// Create a new formatted message filled with the given values
        public I2CMessage(ushort port, ushort slaveaddress, byte datalength, byte[] data, uint numData) : base( 29, MessageFormat.I2C)
        {
            
            uint toCopy;
            this.Port = port;
            this.SlaveAddress = slaveaddress;
            this.DataLength = datalength;
            toCopy = numData;
            if (numData > 16)
            {
                toCopy = 16;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Data[i] = data[i];
            }
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "SlaveAddress=" + SlaveAddress.ToString()
                     + " " +
                    "DataLength=" + DataLength.ToString()
                     + " " +
                    "Data=" + "["+Data[0].ToString()+"]" + "["+Data[1].ToString()+"]" + "["+Data[2].ToString()+"]" + "["+Data[3].ToString()+"]" + "["+Data[4].ToString()+"]" + "["+Data[5].ToString()+"]" + "["+Data[6].ToString()+"]" + "["+Data[7].ToString()+"]" + "["+Data[8].ToString()+"]" + "["+Data[9].ToString()+"]" + "["+Data[10].ToString()+"]" + "["+Data[11].ToString()+"]" + "["+Data[12].ToString()+"]" + "["+Data[13].ToString()+"]" + "["+Data[14].ToString()+"]" + "["+Data[15].ToString()+"]"
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (29); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                SlaveAddress.PackInto( 16, packer );

                DataLength.PackInto( 8, packer );

                for (uint i = 0; i < 16; i++)
                {
                    Data[i].PackInto( 8, packer );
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
            if ( bufferLength < 29 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            SlaveAddress.UnpackFrom( 16, unpacker );

            DataLength.UnpackFrom( 8, unpacker );

            for (uint i = 0; i < 16; i++)
            {
                Data[i].UnpackFrom( 8, unpacker );
            }
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A frame of ConstantCurrent data
    //////////////////////////////////////////////////////////////////////////////
    public class ConstantCurrentMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public ushort CurrentMilliamps = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public ConstantCurrentMessage() : base( 14, MessageFormat.ConstantCurrent)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public ConstantCurrentMessage(ushort port, ushort channel, ushort currentmilliamps) : base( 14, MessageFormat.ConstantCurrent)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.CurrentMilliamps = currentmilliamps;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "CurrentMilliamps=" + CurrentMilliamps.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                CurrentMilliamps.PackInto( 16, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            CurrentMilliamps.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A DAC demand on a single DAC channel
    //////////////////////////////////////////////////////////////////////////////
    public class DACMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public ushort Value = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public DACMessage() : base( 14, MessageFormat.DAC)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public DACMessage(ushort port, ushort channel, ushort value) : base( 14, MessageFormat.DAC)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.Value = value;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "Value=" + Value.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                Value.PackInto( 16, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            Value.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A set of Capture events on a single Capture channel
    //////////////////////////////////////////////////////////////////////////////
    public class CaptureMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public ushort NumberOfCounts = new ushort();
        public ushort[] Counts = new ushort[8] ;

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public CaptureMessage() : base( 30, MessageFormat.Capture)
        {
            
        for (uint i=0; i< 8; i++)
        {
            Counts[i] = new ushort();
        }
        }

        /// Create a new formatted message filled with the given values
        public CaptureMessage(ushort port, ushort channel, ushort numberofcounts, ushort[] counts, uint numCounts) : base( 30, MessageFormat.Capture)
        {
            
            uint toCopy;
            this.Port = port;
            this.Channel = channel;
            this.NumberOfCounts = numberofcounts;
            toCopy = numCounts;
            if (numCounts > 8)
            {
                toCopy = 8;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Counts[i] = counts[i];
            }
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "NumberOfCounts=" + NumberOfCounts.ToString()
                     + " " +
                    "Counts=" + "["+Counts[0].ToString()+"]" + "["+Counts[1].ToString()+"]" + "["+Counts[2].ToString()+"]" + "["+Counts[3].ToString()+"]" + "["+Counts[4].ToString()+"]" + "["+Counts[5].ToString()+"]" + "["+Counts[6].ToString()+"]" + "["+Counts[7].ToString()+"]"
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (30); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                NumberOfCounts.PackInto( 16, packer );

                for (uint i = 0; i < 8; i++)
                {
                    Counts[i].PackInto( 16, packer );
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
            if ( bufferLength < 30 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            NumberOfCounts.UnpackFrom( 16, unpacker );

            for (uint i = 0; i < 8; i++)
            {
                Counts[i].UnpackFrom( 16, unpacker );
            }
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A AAC configuration on a single AAC channel
    //////////////////////////////////////////////////////////////////////////////
    public class AACMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public ushort Mode = new ushort();
        public bool Enable = new bool();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public AACMessage() : base( 15, MessageFormat.AAC)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public AACMessage(ushort port, ushort channel, ushort mode, bool enable) : base( 15, MessageFormat.AAC)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.Mode = mode;
            this.Enable = enable;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "Mode=" + Mode.ToString()
                     + " " +
                    "Enable=" + Enable.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (15); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                Mode.PackInto( 16, packer );

                Enable.PackInto( 1, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );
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
            if ( bufferLength < 15 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            Mode.UnpackFrom( 16, unpacker );

            Enable.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A message describing the Power Train state
    //////////////////////////////////////////////////////////////////////////////
    public class PowerTrainMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort EngineSpeed = new ushort();
        public ushort ShaftSpeed = new ushort();
        public byte GearboxState = new byte();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PowerTrainMessage() : base( 13, MessageFormat.PowerTrain)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public PowerTrainMessage(ushort enginespeed, ushort shaftspeed, byte gearboxstate) : base( 13, MessageFormat.PowerTrain)
        {
            
            this.EngineSpeed = enginespeed;
            this.ShaftSpeed = shaftspeed;
            this.GearboxState = gearboxstate;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EngineSpeed=" + EngineSpeed.ToString()
                     + " " +
                    "ShaftSpeed=" + ShaftSpeed.ToString()
                     + " " +
                    "GearboxState=" + GearboxState.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (13); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                EngineSpeed.PackInto( 16, packer );

                ShaftSpeed.PackInto( 16, packer );

                GearboxState.PackInto( 8, packer );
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
            if ( bufferLength < 13 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            EngineSpeed.UnpackFrom( 16, unpacker );

            ShaftSpeed.UnpackFrom( 16, unpacker );

            GearboxState.UnpackFrom( 8, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A frame of VRU data
    //////////////////////////////////////////////////////////////////////////////
    public class VRUMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public short AccelerationX = new short();
        public short AccelerationY = new short();
        public short AccelerationZ = new short();
        public short OrientationRoll = new short();
        public short OrientationPitch = new short();
        public short OrientationYaw = new short();
        public short VelocityRoll = new short();
        public short VelocityPitch = new short();
        public short VelocityYaw = new short();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public VRUMessage() : base( 28, MessageFormat.VRU)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public VRUMessage(ushort port, short accelerationx, short accelerationy, short accelerationz, short orientationroll, short orientationpitch, short orientationyaw, short velocityroll, short velocitypitch, short velocityyaw) : base( 28, MessageFormat.VRU)
        {
            
            this.Port = port;
            this.AccelerationX = accelerationx;
            this.AccelerationY = accelerationy;
            this.AccelerationZ = accelerationz;
            this.OrientationRoll = orientationroll;
            this.OrientationPitch = orientationpitch;
            this.OrientationYaw = orientationyaw;
            this.VelocityRoll = velocityroll;
            this.VelocityPitch = velocitypitch;
            this.VelocityYaw = velocityyaw;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "AccelerationX=" + AccelerationX.ToString()
                     + " " +
                    "AccelerationY=" + AccelerationY.ToString()
                     + " " +
                    "AccelerationZ=" + AccelerationZ.ToString()
                     + " " +
                    "OrientationRoll=" + OrientationRoll.ToString()
                     + " " +
                    "OrientationPitch=" + OrientationPitch.ToString()
                     + " " +
                    "OrientationYaw=" + OrientationYaw.ToString()
                     + " " +
                    "VelocityRoll=" + VelocityRoll.ToString()
                     + " " +
                    "VelocityPitch=" + VelocityPitch.ToString()
                     + " " +
                    "VelocityYaw=" + VelocityYaw.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (28); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                AccelerationX.PackInto( 16, packer );

                AccelerationY.PackInto( 16, packer );

                AccelerationZ.PackInto( 16, packer );

                OrientationRoll.PackInto( 16, packer );

                OrientationPitch.PackInto( 16, packer );

                OrientationYaw.PackInto( 16, packer );

                VelocityRoll.PackInto( 16, packer );

                VelocityPitch.PackInto( 16, packer );

                VelocityYaw.PackInto( 16, packer );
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
            if ( bufferLength < 28 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            AccelerationX.UnpackFrom( 16, unpacker );

            AccelerationY.UnpackFrom( 16, unpacker );

            AccelerationZ.UnpackFrom( 16, unpacker );

            OrientationRoll.UnpackFrom( 16, unpacker );

            OrientationPitch.UnpackFrom( 16, unpacker );

            OrientationYaw.UnpackFrom( 16, unpacker );

            VelocityRoll.UnpackFrom( 16, unpacker );

            VelocityPitch.UnpackFrom( 16, unpacker );

            VelocityYaw.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Potentiometer demand on a single Potentiometer channel
    //////////////////////////////////////////////////////////////////////////////
    public class PotentiometerMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public ushort Value = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PotentiometerMessage() : base( 14, MessageFormat.Potentiometer)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public PotentiometerMessage(ushort port, ushort channel, ushort value) : base( 14, MessageFormat.Potentiometer)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.Value = value;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "Value=" + Value.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                Value.PackInto( 16, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            Value.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A transport for PDUs directly over IPC. Sized to match what we currently support
    //  over CAN (1785 with ISO11783 Connected Mode).
    //  PENDING: Check this works in all target environments.
    //  PENDING: If we don't ever need this much, consider reducing or adding variable sized arrays
    //  to this Protocol to reduce the memory and CPU requirements.
    //////////////////////////////////////////////////////////////////////////////
    public class PDUMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public uint PGN = new uint();
        public byte DestinationAddress = new byte();
        public byte SourceAddress = new byte();
        public ushort DataLength = new ushort();
        public byte[] Data = new byte[1785] ;

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PDUMessage() : base( 1801, MessageFormat.PDU)
        {
            
        for (uint i=0; i< 1785; i++)
        {
            Data[i] = new byte();
        }
        }

        /// Create a new formatted message filled with the given values
        public PDUMessage(uint pgn, byte destinationaddress, byte sourceaddress, ushort datalength, byte[] data, uint numData) : base( 1801, MessageFormat.PDU)
        {
            
            uint toCopy;
            this.PGN = pgn;
            this.DestinationAddress = destinationaddress;
            this.SourceAddress = sourceaddress;
            this.DataLength = datalength;
            toCopy = numData;
            if (numData > 1785)
            {
                toCopy = 1785;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Data[i] = data[i];
            }
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "PGN=" + PGN.ToString()
                     + " " +
                    "DestinationAddress=" + DestinationAddress.ToString()
                     + " " +
                    "SourceAddress=" + SourceAddress.ToString()
                     + " " +
                    "DataLength=" + DataLength.ToString()
                     + " " +
                    "Data=" + "["+Data[0].ToString()+"]" + "["+Data[1].ToString()+"]" + "["+Data[2].ToString()+"]" + "["+Data[3].ToString()+"]" + "["+Data[4].ToString()+"]" + "["+Data[5].ToString()+"]" + "["+Data[6].ToString()+"]" + "["+Data[7].ToString()+"]" + "["+Data[8].ToString()+"]" + "["+Data[9].ToString()+"]" + "["+Data[10].ToString()+"]" + "["+Data[11].ToString()+"]" + "["+Data[12].ToString()+"]" + "["+Data[13].ToString()+"]" + "["+Data[14].ToString()+"]" + "["+Data[15].ToString()+"]" + "["+Data[16].ToString()+"]" + "["+Data[17].ToString()+"]" + "["+Data[18].ToString()+"]" + "["+Data[19].ToString()+"]" + "["+Data[20].ToString()+"]" + "["+Data[21].ToString()+"]" + "["+Data[22].ToString()+"]" + "["+Data[23].ToString()+"]" + "["+Data[24].ToString()+"]" + "["+Data[25].ToString()+"]" + "["+Data[26].ToString()+"]" + "["+Data[27].ToString()+"]" + "["+Data[28].ToString()+"]" + "["+Data[29].ToString()+"]" + "["+Data[30].ToString()+"]" + "["+Data[31].ToString()+"]" + "["+Data[32].ToString()+"]" + "["+Data[33].ToString()+"]" + "["+Data[34].ToString()+"]" + "["+Data[35].ToString()+"]" + "["+Data[36].ToString()+"]" + "["+Data[37].ToString()+"]" + "["+Data[38].ToString()+"]" + "["+Data[39].ToString()+"]" + "["+Data[40].ToString()+"]" + "["+Data[41].ToString()+"]" + "["+Data[42].ToString()+"]" + "["+Data[43].ToString()+"]" + "["+Data[44].ToString()+"]" + "["+Data[45].ToString()+"]" + "["+Data[46].ToString()+"]" + "["+Data[47].ToString()+"]" + "["+Data[48].ToString()+"]" + "["+Data[49].ToString()+"]" + "["+Data[50].ToString()+"]" + "["+Data[51].ToString()+"]" + "["+Data[52].ToString()+"]" + "["+Data[53].ToString()+"]" + "["+Data[54].ToString()+"]" + "["+Data[55].ToString()+"]" + "["+Data[56].ToString()+"]" + "["+Data[57].ToString()+"]" + "["+Data[58].ToString()+"]" + "["+Data[59].ToString()+"]" + "["+Data[60].ToString()+"]" + "["+Data[61].ToString()+"]" + "["+Data[62].ToString()+"]" + "["+Data[63].ToString()+"]" + "["+Data[64].ToString()+"]" + "["+Data[65].ToString()+"]" + "["+Data[66].ToString()+"]" + "["+Data[67].ToString()+"]" + "["+Data[68].ToString()+"]" + "["+Data[69].ToString()+"]" + "["+Data[70].ToString()+"]" + "["+Data[71].ToString()+"]" + "["+Data[72].ToString()+"]" + "["+Data[73].ToString()+"]" + "["+Data[74].ToString()+"]" + "["+Data[75].ToString()+"]" + "["+Data[76].ToString()+"]" + "["+Data[77].ToString()+"]" + "["+Data[78].ToString()+"]" + "["+Data[79].ToString()+"]" + "["+Data[80].ToString()+"]" + "["+Data[81].ToString()+"]" + "["+Data[82].ToString()+"]" + "["+Data[83].ToString()+"]" + "["+Data[84].ToString()+"]" + "["+Data[85].ToString()+"]" + "["+Data[86].ToString()+"]" + "["+Data[87].ToString()+"]" + "["+Data[88].ToString()+"]" + "["+Data[89].ToString()+"]" + "["+Data[90].ToString()+"]" + "["+Data[91].ToString()+"]" + "["+Data[92].ToString()+"]" + "["+Data[93].ToString()+"]" + "["+Data[94].ToString()+"]" + "["+Data[95].ToString()+"]" + "["+Data[96].ToString()+"]" + "["+Data[97].ToString()+"]" + "["+Data[98].ToString()+"]" + "["+Data[99].ToString()+"]" + "["+Data[100].ToString()+"]" + "["+Data[101].ToString()+"]" + "["+Data[102].ToString()+"]" + "["+Data[103].ToString()+"]" + "["+Data[104].ToString()+"]" + "["+Data[105].ToString()+"]" + "["+Data[106].ToString()+"]" + "["+Data[107].ToString()+"]" + "["+Data[108].ToString()+"]" + "["+Data[109].ToString()+"]" + "["+Data[110].ToString()+"]" + "["+Data[111].ToString()+"]" + "["+Data[112].ToString()+"]" + "["+Data[113].ToString()+"]" + "["+Data[114].ToString()+"]" + "["+Data[115].ToString()+"]" + "["+Data[116].ToString()+"]" + "["+Data[117].ToString()+"]" + "["+Data[118].ToString()+"]" + "["+Data[119].ToString()+"]" + "["+Data[120].ToString()+"]" + "["+Data[121].ToString()+"]" + "["+Data[122].ToString()+"]" + "["+Data[123].ToString()+"]" + "["+Data[124].ToString()+"]" + "["+Data[125].ToString()+"]" + "["+Data[126].ToString()+"]" + "["+Data[127].ToString()+"]" + "["+Data[128].ToString()+"]" + "["+Data[129].ToString()+"]" + "["+Data[130].ToString()+"]" + "["+Data[131].ToString()+"]" + "["+Data[132].ToString()+"]" + "["+Data[133].ToString()+"]" + "["+Data[134].ToString()+"]" + "["+Data[135].ToString()+"]" + "["+Data[136].ToString()+"]" + "["+Data[137].ToString()+"]" + "["+Data[138].ToString()+"]" + "["+Data[139].ToString()+"]" + "["+Data[140].ToString()+"]" + "["+Data[141].ToString()+"]" + "["+Data[142].ToString()+"]" + "["+Data[143].ToString()+"]" + "["+Data[144].ToString()+"]" + "["+Data[145].ToString()+"]" + "["+Data[146].ToString()+"]" + "["+Data[147].ToString()+"]" + "["+Data[148].ToString()+"]" + "["+Data[149].ToString()+"]" + "["+Data[150].ToString()+"]" + "["+Data[151].ToString()+"]" + "["+Data[152].ToString()+"]" + "["+Data[153].ToString()+"]" + "["+Data[154].ToString()+"]" + "["+Data[155].ToString()+"]" + "["+Data[156].ToString()+"]" + "["+Data[157].ToString()+"]" + "["+Data[158].ToString()+"]" + "["+Data[159].ToString()+"]" + "["+Data[160].ToString()+"]" + "["+Data[161].ToString()+"]" + "["+Data[162].ToString()+"]" + "["+Data[163].ToString()+"]" + "["+Data[164].ToString()+"]" + "["+Data[165].ToString()+"]" + "["+Data[166].ToString()+"]" + "["+Data[167].ToString()+"]" + "["+Data[168].ToString()+"]" + "["+Data[169].ToString()+"]" + "["+Data[170].ToString()+"]" + "["+Data[171].ToString()+"]" + "["+Data[172].ToString()+"]" + "["+Data[173].ToString()+"]" + "["+Data[174].ToString()+"]" + "["+Data[175].ToString()+"]" + "["+Data[176].ToString()+"]" + "["+Data[177].ToString()+"]" + "["+Data[178].ToString()+"]" + "["+Data[179].ToString()+"]" + "["+Data[180].ToString()+"]" + "["+Data[181].ToString()+"]" + "["+Data[182].ToString()+"]" + "["+Data[183].ToString()+"]" + "["+Data[184].ToString()+"]" + "["+Data[185].ToString()+"]" + "["+Data[186].ToString()+"]" + "["+Data[187].ToString()+"]" + "["+Data[188].ToString()+"]" + "["+Data[189].ToString()+"]" + "["+Data[190].ToString()+"]" + "["+Data[191].ToString()+"]" + "["+Data[192].ToString()+"]" + "["+Data[193].ToString()+"]" + "["+Data[194].ToString()+"]" + "["+Data[195].ToString()+"]" + "["+Data[196].ToString()+"]" + "["+Data[197].ToString()+"]" + "["+Data[198].ToString()+"]" + "["+Data[199].ToString()+"]" + "["+Data[200].ToString()+"]" + "["+Data[201].ToString()+"]" + "["+Data[202].ToString()+"]" + "["+Data[203].ToString()+"]" + "["+Data[204].ToString()+"]" + "["+Data[205].ToString()+"]" + "["+Data[206].ToString()+"]" + "["+Data[207].ToString()+"]" + "["+Data[208].ToString()+"]" + "["+Data[209].ToString()+"]" + "["+Data[210].ToString()+"]" + "["+Data[211].ToString()+"]" + "["+Data[212].ToString()+"]" + "["+Data[213].ToString()+"]" + "["+Data[214].ToString()+"]" + "["+Data[215].ToString()+"]" + "["+Data[216].ToString()+"]" + "["+Data[217].ToString()+"]" + "["+Data[218].ToString()+"]" + "["+Data[219].ToString()+"]" + "["+Data[220].ToString()+"]" + "["+Data[221].ToString()+"]" + "["+Data[222].ToString()+"]" + "["+Data[223].ToString()+"]" + "["+Data[224].ToString()+"]" + "["+Data[225].ToString()+"]" + "["+Data[226].ToString()+"]" + "["+Data[227].ToString()+"]" + "["+Data[228].ToString()+"]" + "["+Data[229].ToString()+"]" + "["+Data[230].ToString()+"]" + "["+Data[231].ToString()+"]" + "["+Data[232].ToString()+"]" + "["+Data[233].ToString()+"]" + "["+Data[234].ToString()+"]" + "["+Data[235].ToString()+"]" + "["+Data[236].ToString()+"]" + "["+Data[237].ToString()+"]" + "["+Data[238].ToString()+"]" + "["+Data[239].ToString()+"]" + "["+Data[240].ToString()+"]" + "["+Data[241].ToString()+"]" + "["+Data[242].ToString()+"]" + "["+Data[243].ToString()+"]" + "["+Data[244].ToString()+"]" + "["+Data[245].ToString()+"]" + "["+Data[246].ToString()+"]" + "["+Data[247].ToString()+"]" + "["+Data[248].ToString()+"]" + "["+Data[249].ToString()+"]" + "["+Data[250].ToString()+"]" + "["+Data[251].ToString()+"]" + "["+Data[252].ToString()+"]" + "["+Data[253].ToString()+"]" + "["+Data[254].ToString()+"]" + "["+Data[255].ToString()+"]" + "["+Data[256].ToString()+"]" + "["+Data[257].ToString()+"]" + "["+Data[258].ToString()+"]" + "["+Data[259].ToString()+"]" + "["+Data[260].ToString()+"]" + "["+Data[261].ToString()+"]" + "["+Data[262].ToString()+"]" + "["+Data[263].ToString()+"]" + "["+Data[264].ToString()+"]" + "["+Data[265].ToString()+"]" + "["+Data[266].ToString()+"]" + "["+Data[267].ToString()+"]" + "["+Data[268].ToString()+"]" + "["+Data[269].ToString()+"]" + "["+Data[270].ToString()+"]" + "["+Data[271].ToString()+"]" + "["+Data[272].ToString()+"]" + "["+Data[273].ToString()+"]" + "["+Data[274].ToString()+"]" + "["+Data[275].ToString()+"]" + "["+Data[276].ToString()+"]" + "["+Data[277].ToString()+"]" + "["+Data[278].ToString()+"]" + "["+Data[279].ToString()+"]" + "["+Data[280].ToString()+"]" + "["+Data[281].ToString()+"]" + "["+Data[282].ToString()+"]" + "["+Data[283].ToString()+"]" + "["+Data[284].ToString()+"]" + "["+Data[285].ToString()+"]" + "["+Data[286].ToString()+"]" + "["+Data[287].ToString()+"]" + "["+Data[288].ToString()+"]" + "["+Data[289].ToString()+"]" + "["+Data[290].ToString()+"]" + "["+Data[291].ToString()+"]" + "["+Data[292].ToString()+"]" + "["+Data[293].ToString()+"]" + "["+Data[294].ToString()+"]" + "["+Data[295].ToString()+"]" + "["+Data[296].ToString()+"]" + "["+Data[297].ToString()+"]" + "["+Data[298].ToString()+"]" + "["+Data[299].ToString()+"]" + "["+Data[300].ToString()+"]" + "["+Data[301].ToString()+"]" + "["+Data[302].ToString()+"]" + "["+Data[303].ToString()+"]" + "["+Data[304].ToString()+"]" + "["+Data[305].ToString()+"]" + "["+Data[306].ToString()+"]" + "["+Data[307].ToString()+"]" + "["+Data[308].ToString()+"]" + "["+Data[309].ToString()+"]" + "["+Data[310].ToString()+"]" + "["+Data[311].ToString()+"]" + "["+Data[312].ToString()+"]" + "["+Data[313].ToString()+"]" + "["+Data[314].ToString()+"]" + "["+Data[315].ToString()+"]" + "["+Data[316].ToString()+"]" + "["+Data[317].ToString()+"]" + "["+Data[318].ToString()+"]" + "["+Data[319].ToString()+"]" + "["+Data[320].ToString()+"]" + "["+Data[321].ToString()+"]" + "["+Data[322].ToString()+"]" + "["+Data[323].ToString()+"]" + "["+Data[324].ToString()+"]" + "["+Data[325].ToString()+"]" + "["+Data[326].ToString()+"]" + "["+Data[327].ToString()+"]" + "["+Data[328].ToString()+"]" + "["+Data[329].ToString()+"]" + "["+Data[330].ToString()+"]" + "["+Data[331].ToString()+"]" + "["+Data[332].ToString()+"]" + "["+Data[333].ToString()+"]" + "["+Data[334].ToString()+"]" + "["+Data[335].ToString()+"]" + "["+Data[336].ToString()+"]" + "["+Data[337].ToString()+"]" + "["+Data[338].ToString()+"]" + "["+Data[339].ToString()+"]" + "["+Data[340].ToString()+"]" + "["+Data[341].ToString()+"]" + "["+Data[342].ToString()+"]" + "["+Data[343].ToString()+"]" + "["+Data[344].ToString()+"]" + "["+Data[345].ToString()+"]" + "["+Data[346].ToString()+"]" + "["+Data[347].ToString()+"]" + "["+Data[348].ToString()+"]" + "["+Data[349].ToString()+"]" + "["+Data[350].ToString()+"]" + "["+Data[351].ToString()+"]" + "["+Data[352].ToString()+"]" + "["+Data[353].ToString()+"]" + "["+Data[354].ToString()+"]" + "["+Data[355].ToString()+"]" + "["+Data[356].ToString()+"]" + "["+Data[357].ToString()+"]" + "["+Data[358].ToString()+"]" + "["+Data[359].ToString()+"]" + "["+Data[360].ToString()+"]" + "["+Data[361].ToString()+"]" + "["+Data[362].ToString()+"]" + "["+Data[363].ToString()+"]" + "["+Data[364].ToString()+"]" + "["+Data[365].ToString()+"]" + "["+Data[366].ToString()+"]" + "["+Data[367].ToString()+"]" + "["+Data[368].ToString()+"]" + "["+Data[369].ToString()+"]" + "["+Data[370].ToString()+"]" + "["+Data[371].ToString()+"]" + "["+Data[372].ToString()+"]" + "["+Data[373].ToString()+"]" + "["+Data[374].ToString()+"]" + "["+Data[375].ToString()+"]" + "["+Data[376].ToString()+"]" + "["+Data[377].ToString()+"]" + "["+Data[378].ToString()+"]" + "["+Data[379].ToString()+"]" + "["+Data[380].ToString()+"]" + "["+Data[381].ToString()+"]" + "["+Data[382].ToString()+"]" + "["+Data[383].ToString()+"]" + "["+Data[384].ToString()+"]" + "["+Data[385].ToString()+"]" + "["+Data[386].ToString()+"]" + "["+Data[387].ToString()+"]" + "["+Data[388].ToString()+"]" + "["+Data[389].ToString()+"]" + "["+Data[390].ToString()+"]" + "["+Data[391].ToString()+"]" + "["+Data[392].ToString()+"]" + "["+Data[393].ToString()+"]" + "["+Data[394].ToString()+"]" + "["+Data[395].ToString()+"]" + "["+Data[396].ToString()+"]" + "["+Data[397].ToString()+"]" + "["+Data[398].ToString()+"]" + "["+Data[399].ToString()+"]" + "["+Data[400].ToString()+"]" + "["+Data[401].ToString()+"]" + "["+Data[402].ToString()+"]" + "["+Data[403].ToString()+"]" + "["+Data[404].ToString()+"]" + "["+Data[405].ToString()+"]" + "["+Data[406].ToString()+"]" + "["+Data[407].ToString()+"]" + "["+Data[408].ToString()+"]" + "["+Data[409].ToString()+"]" + "["+Data[410].ToString()+"]" + "["+Data[411].ToString()+"]" + "["+Data[412].ToString()+"]" + "["+Data[413].ToString()+"]" + "["+Data[414].ToString()+"]" + "["+Data[415].ToString()+"]" + "["+Data[416].ToString()+"]" + "["+Data[417].ToString()+"]" + "["+Data[418].ToString()+"]" + "["+Data[419].ToString()+"]" + "["+Data[420].ToString()+"]" + "["+Data[421].ToString()+"]" + "["+Data[422].ToString()+"]" + "["+Data[423].ToString()+"]" + "["+Data[424].ToString()+"]" + "["+Data[425].ToString()+"]" + "["+Data[426].ToString()+"]" + "["+Data[427].ToString()+"]" + "["+Data[428].ToString()+"]" + "["+Data[429].ToString()+"]" + "["+Data[430].ToString()+"]" + "["+Data[431].ToString()+"]" + "["+Data[432].ToString()+"]" + "["+Data[433].ToString()+"]" + "["+Data[434].ToString()+"]" + "["+Data[435].ToString()+"]" + "["+Data[436].ToString()+"]" + "["+Data[437].ToString()+"]" + "["+Data[438].ToString()+"]" + "["+Data[439].ToString()+"]" + "["+Data[440].ToString()+"]" + "["+Data[441].ToString()+"]" + "["+Data[442].ToString()+"]" + "["+Data[443].ToString()+"]" + "["+Data[444].ToString()+"]" + "["+Data[445].ToString()+"]" + "["+Data[446].ToString()+"]" + "["+Data[447].ToString()+"]" + "["+Data[448].ToString()+"]" + "["+Data[449].ToString()+"]" + "["+Data[450].ToString()+"]" + "["+Data[451].ToString()+"]" + "["+Data[452].ToString()+"]" + "["+Data[453].ToString()+"]" + "["+Data[454].ToString()+"]" + "["+Data[455].ToString()+"]" + "["+Data[456].ToString()+"]" + "["+Data[457].ToString()+"]" + "["+Data[458].ToString()+"]" + "["+Data[459].ToString()+"]" + "["+Data[460].ToString()+"]" + "["+Data[461].ToString()+"]" + "["+Data[462].ToString()+"]" + "["+Data[463].ToString()+"]" + "["+Data[464].ToString()+"]" + "["+Data[465].ToString()+"]" + "["+Data[466].ToString()+"]" + "["+Data[467].ToString()+"]" + "["+Data[468].ToString()+"]" + "["+Data[469].ToString()+"]" + "["+Data[470].ToString()+"]" + "["+Data[471].ToString()+"]" + "["+Data[472].ToString()+"]" + "["+Data[473].ToString()+"]" + "["+Data[474].ToString()+"]" + "["+Data[475].ToString()+"]" + "["+Data[476].ToString()+"]" + "["+Data[477].ToString()+"]" + "["+Data[478].ToString()+"]" + "["+Data[479].ToString()+"]" + "["+Data[480].ToString()+"]" + "["+Data[481].ToString()+"]" + "["+Data[482].ToString()+"]" + "["+Data[483].ToString()+"]" + "["+Data[484].ToString()+"]" + "["+Data[485].ToString()+"]" + "["+Data[486].ToString()+"]" + "["+Data[487].ToString()+"]" + "["+Data[488].ToString()+"]" + "["+Data[489].ToString()+"]" + "["+Data[490].ToString()+"]" + "["+Data[491].ToString()+"]" + "["+Data[492].ToString()+"]" + "["+Data[493].ToString()+"]" + "["+Data[494].ToString()+"]" + "["+Data[495].ToString()+"]" + "["+Data[496].ToString()+"]" + "["+Data[497].ToString()+"]" + "["+Data[498].ToString()+"]" + "["+Data[499].ToString()+"]" + "["+Data[500].ToString()+"]" + "["+Data[501].ToString()+"]" + "["+Data[502].ToString()+"]" + "["+Data[503].ToString()+"]" + "["+Data[504].ToString()+"]" + "["+Data[505].ToString()+"]" + "["+Data[506].ToString()+"]" + "["+Data[507].ToString()+"]" + "["+Data[508].ToString()+"]" + "["+Data[509].ToString()+"]" + "["+Data[510].ToString()+"]" + "["+Data[511].ToString()+"]" + "["+Data[512].ToString()+"]" + "["+Data[513].ToString()+"]" + "["+Data[514].ToString()+"]" + "["+Data[515].ToString()+"]" + "["+Data[516].ToString()+"]" + "["+Data[517].ToString()+"]" + "["+Data[518].ToString()+"]" + "["+Data[519].ToString()+"]" + "["+Data[520].ToString()+"]" + "["+Data[521].ToString()+"]" + "["+Data[522].ToString()+"]" + "["+Data[523].ToString()+"]" + "["+Data[524].ToString()+"]" + "["+Data[525].ToString()+"]" + "["+Data[526].ToString()+"]" + "["+Data[527].ToString()+"]" + "["+Data[528].ToString()+"]" + "["+Data[529].ToString()+"]" + "["+Data[530].ToString()+"]" + "["+Data[531].ToString()+"]" + "["+Data[532].ToString()+"]" + "["+Data[533].ToString()+"]" + "["+Data[534].ToString()+"]" + "["+Data[535].ToString()+"]" + "["+Data[536].ToString()+"]" + "["+Data[537].ToString()+"]" + "["+Data[538].ToString()+"]" + "["+Data[539].ToString()+"]" + "["+Data[540].ToString()+"]" + "["+Data[541].ToString()+"]" + "["+Data[542].ToString()+"]" + "["+Data[543].ToString()+"]" + "["+Data[544].ToString()+"]" + "["+Data[545].ToString()+"]" + "["+Data[546].ToString()+"]" + "["+Data[547].ToString()+"]" + "["+Data[548].ToString()+"]" + "["+Data[549].ToString()+"]" + "["+Data[550].ToString()+"]" + "["+Data[551].ToString()+"]" + "["+Data[552].ToString()+"]" + "["+Data[553].ToString()+"]" + "["+Data[554].ToString()+"]" + "["+Data[555].ToString()+"]" + "["+Data[556].ToString()+"]" + "["+Data[557].ToString()+"]" + "["+Data[558].ToString()+"]" + "["+Data[559].ToString()+"]" + "["+Data[560].ToString()+"]" + "["+Data[561].ToString()+"]" + "["+Data[562].ToString()+"]" + "["+Data[563].ToString()+"]" + "["+Data[564].ToString()+"]" + "["+Data[565].ToString()+"]" + "["+Data[566].ToString()+"]" + "["+Data[567].ToString()+"]" + "["+Data[568].ToString()+"]" + "["+Data[569].ToString()+"]" + "["+Data[570].ToString()+"]" + "["+Data[571].ToString()+"]" + "["+Data[572].ToString()+"]" + "["+Data[573].ToString()+"]" + "["+Data[574].ToString()+"]" + "["+Data[575].ToString()+"]" + "["+Data[576].ToString()+"]" + "["+Data[577].ToString()+"]" + "["+Data[578].ToString()+"]" + "["+Data[579].ToString()+"]" + "["+Data[580].ToString()+"]" + "["+Data[581].ToString()+"]" + "["+Data[582].ToString()+"]" + "["+Data[583].ToString()+"]" + "["+Data[584].ToString()+"]" + "["+Data[585].ToString()+"]" + "["+Data[586].ToString()+"]" + "["+Data[587].ToString()+"]" + "["+Data[588].ToString()+"]" + "["+Data[589].ToString()+"]" + "["+Data[590].ToString()+"]" + "["+Data[591].ToString()+"]" + "["+Data[592].ToString()+"]" + "["+Data[593].ToString()+"]" + "["+Data[594].ToString()+"]" + "["+Data[595].ToString()+"]" + "["+Data[596].ToString()+"]" + "["+Data[597].ToString()+"]" + "["+Data[598].ToString()+"]" + "["+Data[599].ToString()+"]" + "["+Data[600].ToString()+"]" + "["+Data[601].ToString()+"]" + "["+Data[602].ToString()+"]" + "["+Data[603].ToString()+"]" + "["+Data[604].ToString()+"]" + "["+Data[605].ToString()+"]" + "["+Data[606].ToString()+"]" + "["+Data[607].ToString()+"]" + "["+Data[608].ToString()+"]" + "["+Data[609].ToString()+"]" + "["+Data[610].ToString()+"]" + "["+Data[611].ToString()+"]" + "["+Data[612].ToString()+"]" + "["+Data[613].ToString()+"]" + "["+Data[614].ToString()+"]" + "["+Data[615].ToString()+"]" + "["+Data[616].ToString()+"]" + "["+Data[617].ToString()+"]" + "["+Data[618].ToString()+"]" + "["+Data[619].ToString()+"]" + "["+Data[620].ToString()+"]" + "["+Data[621].ToString()+"]" + "["+Data[622].ToString()+"]" + "["+Data[623].ToString()+"]" + "["+Data[624].ToString()+"]" + "["+Data[625].ToString()+"]" + "["+Data[626].ToString()+"]" + "["+Data[627].ToString()+"]" + "["+Data[628].ToString()+"]" + "["+Data[629].ToString()+"]" + "["+Data[630].ToString()+"]" + "["+Data[631].ToString()+"]" + "["+Data[632].ToString()+"]" + "["+Data[633].ToString()+"]" + "["+Data[634].ToString()+"]" + "["+Data[635].ToString()+"]" + "["+Data[636].ToString()+"]" + "["+Data[637].ToString()+"]" + "["+Data[638].ToString()+"]" + "["+Data[639].ToString()+"]" + "["+Data[640].ToString()+"]" + "["+Data[641].ToString()+"]" + "["+Data[642].ToString()+"]" + "["+Data[643].ToString()+"]" + "["+Data[644].ToString()+"]" + "["+Data[645].ToString()+"]" + "["+Data[646].ToString()+"]" + "["+Data[647].ToString()+"]" + "["+Data[648].ToString()+"]" + "["+Data[649].ToString()+"]" + "["+Data[650].ToString()+"]" + "["+Data[651].ToString()+"]" + "["+Data[652].ToString()+"]" + "["+Data[653].ToString()+"]" + "["+Data[654].ToString()+"]" + "["+Data[655].ToString()+"]" + "["+Data[656].ToString()+"]" + "["+Data[657].ToString()+"]" + "["+Data[658].ToString()+"]" + "["+Data[659].ToString()+"]" + "["+Data[660].ToString()+"]" + "["+Data[661].ToString()+"]" + "["+Data[662].ToString()+"]" + "["+Data[663].ToString()+"]" + "["+Data[664].ToString()+"]" + "["+Data[665].ToString()+"]" + "["+Data[666].ToString()+"]" + "["+Data[667].ToString()+"]" + "["+Data[668].ToString()+"]" + "["+Data[669].ToString()+"]" + "["+Data[670].ToString()+"]" + "["+Data[671].ToString()+"]" + "["+Data[672].ToString()+"]" + "["+Data[673].ToString()+"]" + "["+Data[674].ToString()+"]" + "["+Data[675].ToString()+"]" + "["+Data[676].ToString()+"]" + "["+Data[677].ToString()+"]" + "["+Data[678].ToString()+"]" + "["+Data[679].ToString()+"]" + "["+Data[680].ToString()+"]" + "["+Data[681].ToString()+"]" + "["+Data[682].ToString()+"]" + "["+Data[683].ToString()+"]" + "["+Data[684].ToString()+"]" + "["+Data[685].ToString()+"]" + "["+Data[686].ToString()+"]" + "["+Data[687].ToString()+"]" + "["+Data[688].ToString()+"]" + "["+Data[689].ToString()+"]" + "["+Data[690].ToString()+"]" + "["+Data[691].ToString()+"]" + "["+Data[692].ToString()+"]" + "["+Data[693].ToString()+"]" + "["+Data[694].ToString()+"]" + "["+Data[695].ToString()+"]" + "["+Data[696].ToString()+"]" + "["+Data[697].ToString()+"]" + "["+Data[698].ToString()+"]" + "["+Data[699].ToString()+"]" + "["+Data[700].ToString()+"]" + "["+Data[701].ToString()+"]" + "["+Data[702].ToString()+"]" + "["+Data[703].ToString()+"]" + "["+Data[704].ToString()+"]" + "["+Data[705].ToString()+"]" + "["+Data[706].ToString()+"]" + "["+Data[707].ToString()+"]" + "["+Data[708].ToString()+"]" + "["+Data[709].ToString()+"]" + "["+Data[710].ToString()+"]" + "["+Data[711].ToString()+"]" + "["+Data[712].ToString()+"]" + "["+Data[713].ToString()+"]" + "["+Data[714].ToString()+"]" + "["+Data[715].ToString()+"]" + "["+Data[716].ToString()+"]" + "["+Data[717].ToString()+"]" + "["+Data[718].ToString()+"]" + "["+Data[719].ToString()+"]" + "["+Data[720].ToString()+"]" + "["+Data[721].ToString()+"]" + "["+Data[722].ToString()+"]" + "["+Data[723].ToString()+"]" + "["+Data[724].ToString()+"]" + "["+Data[725].ToString()+"]" + "["+Data[726].ToString()+"]" + "["+Data[727].ToString()+"]" + "["+Data[728].ToString()+"]" + "["+Data[729].ToString()+"]" + "["+Data[730].ToString()+"]" + "["+Data[731].ToString()+"]" + "["+Data[732].ToString()+"]" + "["+Data[733].ToString()+"]" + "["+Data[734].ToString()+"]" + "["+Data[735].ToString()+"]" + "["+Data[736].ToString()+"]" + "["+Data[737].ToString()+"]" + "["+Data[738].ToString()+"]" + "["+Data[739].ToString()+"]" + "["+Data[740].ToString()+"]" + "["+Data[741].ToString()+"]" + "["+Data[742].ToString()+"]" + "["+Data[743].ToString()+"]" + "["+Data[744].ToString()+"]" + "["+Data[745].ToString()+"]" + "["+Data[746].ToString()+"]" + "["+Data[747].ToString()+"]" + "["+Data[748].ToString()+"]" + "["+Data[749].ToString()+"]" + "["+Data[750].ToString()+"]" + "["+Data[751].ToString()+"]" + "["+Data[752].ToString()+"]" + "["+Data[753].ToString()+"]" + "["+Data[754].ToString()+"]" + "["+Data[755].ToString()+"]" + "["+Data[756].ToString()+"]" + "["+Data[757].ToString()+"]" + "["+Data[758].ToString()+"]" + "["+Data[759].ToString()+"]" + "["+Data[760].ToString()+"]" + "["+Data[761].ToString()+"]" + "["+Data[762].ToString()+"]" + "["+Data[763].ToString()+"]" + "["+Data[764].ToString()+"]" + "["+Data[765].ToString()+"]" + "["+Data[766].ToString()+"]" + "["+Data[767].ToString()+"]" + "["+Data[768].ToString()+"]" + "["+Data[769].ToString()+"]" + "["+Data[770].ToString()+"]" + "["+Data[771].ToString()+"]" + "["+Data[772].ToString()+"]" + "["+Data[773].ToString()+"]" + "["+Data[774].ToString()+"]" + "["+Data[775].ToString()+"]" + "["+Data[776].ToString()+"]" + "["+Data[777].ToString()+"]" + "["+Data[778].ToString()+"]" + "["+Data[779].ToString()+"]" + "["+Data[780].ToString()+"]" + "["+Data[781].ToString()+"]" + "["+Data[782].ToString()+"]" + "["+Data[783].ToString()+"]" + "["+Data[784].ToString()+"]" + "["+Data[785].ToString()+"]" + "["+Data[786].ToString()+"]" + "["+Data[787].ToString()+"]" + "["+Data[788].ToString()+"]" + "["+Data[789].ToString()+"]" + "["+Data[790].ToString()+"]" + "["+Data[791].ToString()+"]" + "["+Data[792].ToString()+"]" + "["+Data[793].ToString()+"]" + "["+Data[794].ToString()+"]" + "["+Data[795].ToString()+"]" + "["+Data[796].ToString()+"]" + "["+Data[797].ToString()+"]" + "["+Data[798].ToString()+"]" + "["+Data[799].ToString()+"]" + "["+Data[800].ToString()+"]" + "["+Data[801].ToString()+"]" + "["+Data[802].ToString()+"]" + "["+Data[803].ToString()+"]" + "["+Data[804].ToString()+"]" + "["+Data[805].ToString()+"]" + "["+Data[806].ToString()+"]" + "["+Data[807].ToString()+"]" + "["+Data[808].ToString()+"]" + "["+Data[809].ToString()+"]" + "["+Data[810].ToString()+"]" + "["+Data[811].ToString()+"]" + "["+Data[812].ToString()+"]" + "["+Data[813].ToString()+"]" + "["+Data[814].ToString()+"]" + "["+Data[815].ToString()+"]" + "["+Data[816].ToString()+"]" + "["+Data[817].ToString()+"]" + "["+Data[818].ToString()+"]" + "["+Data[819].ToString()+"]" + "["+Data[820].ToString()+"]" + "["+Data[821].ToString()+"]" + "["+Data[822].ToString()+"]" + "["+Data[823].ToString()+"]" + "["+Data[824].ToString()+"]" + "["+Data[825].ToString()+"]" + "["+Data[826].ToString()+"]" + "["+Data[827].ToString()+"]" + "["+Data[828].ToString()+"]" + "["+Data[829].ToString()+"]" + "["+Data[830].ToString()+"]" + "["+Data[831].ToString()+"]" + "["+Data[832].ToString()+"]" + "["+Data[833].ToString()+"]" + "["+Data[834].ToString()+"]" + "["+Data[835].ToString()+"]" + "["+Data[836].ToString()+"]" + "["+Data[837].ToString()+"]" + "["+Data[838].ToString()+"]" + "["+Data[839].ToString()+"]" + "["+Data[840].ToString()+"]" + "["+Data[841].ToString()+"]" + "["+Data[842].ToString()+"]" + "["+Data[843].ToString()+"]" + "["+Data[844].ToString()+"]" + "["+Data[845].ToString()+"]" + "["+Data[846].ToString()+"]" + "["+Data[847].ToString()+"]" + "["+Data[848].ToString()+"]" + "["+Data[849].ToString()+"]" + "["+Data[850].ToString()+"]" + "["+Data[851].ToString()+"]" + "["+Data[852].ToString()+"]" + "["+Data[853].ToString()+"]" + "["+Data[854].ToString()+"]" + "["+Data[855].ToString()+"]" + "["+Data[856].ToString()+"]" + "["+Data[857].ToString()+"]" + "["+Data[858].ToString()+"]" + "["+Data[859].ToString()+"]" + "["+Data[860].ToString()+"]" + "["+Data[861].ToString()+"]" + "["+Data[862].ToString()+"]" + "["+Data[863].ToString()+"]" + "["+Data[864].ToString()+"]" + "["+Data[865].ToString()+"]" + "["+Data[866].ToString()+"]" + "["+Data[867].ToString()+"]" + "["+Data[868].ToString()+"]" + "["+Data[869].ToString()+"]" + "["+Data[870].ToString()+"]" + "["+Data[871].ToString()+"]" + "["+Data[872].ToString()+"]" + "["+Data[873].ToString()+"]" + "["+Data[874].ToString()+"]" + "["+Data[875].ToString()+"]" + "["+Data[876].ToString()+"]" + "["+Data[877].ToString()+"]" + "["+Data[878].ToString()+"]" + "["+Data[879].ToString()+"]" + "["+Data[880].ToString()+"]" + "["+Data[881].ToString()+"]" + "["+Data[882].ToString()+"]" + "["+Data[883].ToString()+"]" + "["+Data[884].ToString()+"]" + "["+Data[885].ToString()+"]" + "["+Data[886].ToString()+"]" + "["+Data[887].ToString()+"]" + "["+Data[888].ToString()+"]" + "["+Data[889].ToString()+"]" + "["+Data[890].ToString()+"]" + "["+Data[891].ToString()+"]" + "["+Data[892].ToString()+"]" + "["+Data[893].ToString()+"]" + "["+Data[894].ToString()+"]" + "["+Data[895].ToString()+"]" + "["+Data[896].ToString()+"]" + "["+Data[897].ToString()+"]" + "["+Data[898].ToString()+"]" + "["+Data[899].ToString()+"]" + "["+Data[900].ToString()+"]" + "["+Data[901].ToString()+"]" + "["+Data[902].ToString()+"]" + "["+Data[903].ToString()+"]" + "["+Data[904].ToString()+"]" + "["+Data[905].ToString()+"]" + "["+Data[906].ToString()+"]" + "["+Data[907].ToString()+"]" + "["+Data[908].ToString()+"]" + "["+Data[909].ToString()+"]" + "["+Data[910].ToString()+"]" + "["+Data[911].ToString()+"]" + "["+Data[912].ToString()+"]" + "["+Data[913].ToString()+"]" + "["+Data[914].ToString()+"]" + "["+Data[915].ToString()+"]" + "["+Data[916].ToString()+"]" + "["+Data[917].ToString()+"]" + "["+Data[918].ToString()+"]" + "["+Data[919].ToString()+"]" + "["+Data[920].ToString()+"]" + "["+Data[921].ToString()+"]" + "["+Data[922].ToString()+"]" + "["+Data[923].ToString()+"]" + "["+Data[924].ToString()+"]" + "["+Data[925].ToString()+"]" + "["+Data[926].ToString()+"]" + "["+Data[927].ToString()+"]" + "["+Data[928].ToString()+"]" + "["+Data[929].ToString()+"]" + "["+Data[930].ToString()+"]" + "["+Data[931].ToString()+"]" + "["+Data[932].ToString()+"]" + "["+Data[933].ToString()+"]" + "["+Data[934].ToString()+"]" + "["+Data[935].ToString()+"]" + "["+Data[936].ToString()+"]" + "["+Data[937].ToString()+"]" + "["+Data[938].ToString()+"]" + "["+Data[939].ToString()+"]" + "["+Data[940].ToString()+"]" + "["+Data[941].ToString()+"]" + "["+Data[942].ToString()+"]" + "["+Data[943].ToString()+"]" + "["+Data[944].ToString()+"]" + "["+Data[945].ToString()+"]" + "["+Data[946].ToString()+"]" + "["+Data[947].ToString()+"]" + "["+Data[948].ToString()+"]" + "["+Data[949].ToString()+"]" + "["+Data[950].ToString()+"]" + "["+Data[951].ToString()+"]" + "["+Data[952].ToString()+"]" + "["+Data[953].ToString()+"]" + "["+Data[954].ToString()+"]" + "["+Data[955].ToString()+"]" + "["+Data[956].ToString()+"]" + "["+Data[957].ToString()+"]" + "["+Data[958].ToString()+"]" + "["+Data[959].ToString()+"]" + "["+Data[960].ToString()+"]" + "["+Data[961].ToString()+"]" + "["+Data[962].ToString()+"]" + "["+Data[963].ToString()+"]" + "["+Data[964].ToString()+"]" + "["+Data[965].ToString()+"]" + "["+Data[966].ToString()+"]" + "["+Data[967].ToString()+"]" + "["+Data[968].ToString()+"]" + "["+Data[969].ToString()+"]" + "["+Data[970].ToString()+"]" + "["+Data[971].ToString()+"]" + "["+Data[972].ToString()+"]" + "["+Data[973].ToString()+"]" + "["+Data[974].ToString()+"]" + "["+Data[975].ToString()+"]" + "["+Data[976].ToString()+"]" + "["+Data[977].ToString()+"]" + "["+Data[978].ToString()+"]" + "["+Data[979].ToString()+"]" + "["+Data[980].ToString()+"]" + "["+Data[981].ToString()+"]" + "["+Data[982].ToString()+"]" + "["+Data[983].ToString()+"]" + "["+Data[984].ToString()+"]" + "["+Data[985].ToString()+"]" + "["+Data[986].ToString()+"]" + "["+Data[987].ToString()+"]" + "["+Data[988].ToString()+"]" + "["+Data[989].ToString()+"]" + "["+Data[990].ToString()+"]" + "["+Data[991].ToString()+"]" + "["+Data[992].ToString()+"]" + "["+Data[993].ToString()+"]" + "["+Data[994].ToString()+"]" + "["+Data[995].ToString()+"]" + "["+Data[996].ToString()+"]" + "["+Data[997].ToString()+"]" + "["+Data[998].ToString()+"]" + "["+Data[999].ToString()+"]" + "["+Data[1000].ToString()+"]" + "["+Data[1001].ToString()+"]" + "["+Data[1002].ToString()+"]" + "["+Data[1003].ToString()+"]" + "["+Data[1004].ToString()+"]" + "["+Data[1005].ToString()+"]" + "["+Data[1006].ToString()+"]" + "["+Data[1007].ToString()+"]" + "["+Data[1008].ToString()+"]" + "["+Data[1009].ToString()+"]" + "["+Data[1010].ToString()+"]" + "["+Data[1011].ToString()+"]" + "["+Data[1012].ToString()+"]" + "["+Data[1013].ToString()+"]" + "["+Data[1014].ToString()+"]" + "["+Data[1015].ToString()+"]" + "["+Data[1016].ToString()+"]" + "["+Data[1017].ToString()+"]" + "["+Data[1018].ToString()+"]" + "["+Data[1019].ToString()+"]" + "["+Data[1020].ToString()+"]" + "["+Data[1021].ToString()+"]" + "["+Data[1022].ToString()+"]" + "["+Data[1023].ToString()+"]" + "["+Data[1024].ToString()+"]" + "["+Data[1025].ToString()+"]" + "["+Data[1026].ToString()+"]" + "["+Data[1027].ToString()+"]" + "["+Data[1028].ToString()+"]" + "["+Data[1029].ToString()+"]" + "["+Data[1030].ToString()+"]" + "["+Data[1031].ToString()+"]" + "["+Data[1032].ToString()+"]" + "["+Data[1033].ToString()+"]" + "["+Data[1034].ToString()+"]" + "["+Data[1035].ToString()+"]" + "["+Data[1036].ToString()+"]" + "["+Data[1037].ToString()+"]" + "["+Data[1038].ToString()+"]" + "["+Data[1039].ToString()+"]" + "["+Data[1040].ToString()+"]" + "["+Data[1041].ToString()+"]" + "["+Data[1042].ToString()+"]" + "["+Data[1043].ToString()+"]" + "["+Data[1044].ToString()+"]" + "["+Data[1045].ToString()+"]" + "["+Data[1046].ToString()+"]" + "["+Data[1047].ToString()+"]" + "["+Data[1048].ToString()+"]" + "["+Data[1049].ToString()+"]" + "["+Data[1050].ToString()+"]" + "["+Data[1051].ToString()+"]" + "["+Data[1052].ToString()+"]" + "["+Data[1053].ToString()+"]" + "["+Data[1054].ToString()+"]" + "["+Data[1055].ToString()+"]" + "["+Data[1056].ToString()+"]" + "["+Data[1057].ToString()+"]" + "["+Data[1058].ToString()+"]" + "["+Data[1059].ToString()+"]" + "["+Data[1060].ToString()+"]" + "["+Data[1061].ToString()+"]" + "["+Data[1062].ToString()+"]" + "["+Data[1063].ToString()+"]" + "["+Data[1064].ToString()+"]" + "["+Data[1065].ToString()+"]" + "["+Data[1066].ToString()+"]" + "["+Data[1067].ToString()+"]" + "["+Data[1068].ToString()+"]" + "["+Data[1069].ToString()+"]" + "["+Data[1070].ToString()+"]" + "["+Data[1071].ToString()+"]" + "["+Data[1072].ToString()+"]" + "["+Data[1073].ToString()+"]" + "["+Data[1074].ToString()+"]" + "["+Data[1075].ToString()+"]" + "["+Data[1076].ToString()+"]" + "["+Data[1077].ToString()+"]" + "["+Data[1078].ToString()+"]" + "["+Data[1079].ToString()+"]" + "["+Data[1080].ToString()+"]" + "["+Data[1081].ToString()+"]" + "["+Data[1082].ToString()+"]" + "["+Data[1083].ToString()+"]" + "["+Data[1084].ToString()+"]" + "["+Data[1085].ToString()+"]" + "["+Data[1086].ToString()+"]" + "["+Data[1087].ToString()+"]" + "["+Data[1088].ToString()+"]" + "["+Data[1089].ToString()+"]" + "["+Data[1090].ToString()+"]" + "["+Data[1091].ToString()+"]" + "["+Data[1092].ToString()+"]" + "["+Data[1093].ToString()+"]" + "["+Data[1094].ToString()+"]" + "["+Data[1095].ToString()+"]" + "["+Data[1096].ToString()+"]" + "["+Data[1097].ToString()+"]" + "["+Data[1098].ToString()+"]" + "["+Data[1099].ToString()+"]" + "["+Data[1100].ToString()+"]" + "["+Data[1101].ToString()+"]" + "["+Data[1102].ToString()+"]" + "["+Data[1103].ToString()+"]" + "["+Data[1104].ToString()+"]" + "["+Data[1105].ToString()+"]" + "["+Data[1106].ToString()+"]" + "["+Data[1107].ToString()+"]" + "["+Data[1108].ToString()+"]" + "["+Data[1109].ToString()+"]" + "["+Data[1110].ToString()+"]" + "["+Data[1111].ToString()+"]" + "["+Data[1112].ToString()+"]" + "["+Data[1113].ToString()+"]" + "["+Data[1114].ToString()+"]" + "["+Data[1115].ToString()+"]" + "["+Data[1116].ToString()+"]" + "["+Data[1117].ToString()+"]" + "["+Data[1118].ToString()+"]" + "["+Data[1119].ToString()+"]" + "["+Data[1120].ToString()+"]" + "["+Data[1121].ToString()+"]" + "["+Data[1122].ToString()+"]" + "["+Data[1123].ToString()+"]" + "["+Data[1124].ToString()+"]" + "["+Data[1125].ToString()+"]" + "["+Data[1126].ToString()+"]" + "["+Data[1127].ToString()+"]" + "["+Data[1128].ToString()+"]" + "["+Data[1129].ToString()+"]" + "["+Data[1130].ToString()+"]" + "["+Data[1131].ToString()+"]" + "["+Data[1132].ToString()+"]" + "["+Data[1133].ToString()+"]" + "["+Data[1134].ToString()+"]" + "["+Data[1135].ToString()+"]" + "["+Data[1136].ToString()+"]" + "["+Data[1137].ToString()+"]" + "["+Data[1138].ToString()+"]" + "["+Data[1139].ToString()+"]" + "["+Data[1140].ToString()+"]" + "["+Data[1141].ToString()+"]" + "["+Data[1142].ToString()+"]" + "["+Data[1143].ToString()+"]" + "["+Data[1144].ToString()+"]" + "["+Data[1145].ToString()+"]" + "["+Data[1146].ToString()+"]" + "["+Data[1147].ToString()+"]" + "["+Data[1148].ToString()+"]" + "["+Data[1149].ToString()+"]" + "["+Data[1150].ToString()+"]" + "["+Data[1151].ToString()+"]" + "["+Data[1152].ToString()+"]" + "["+Data[1153].ToString()+"]" + "["+Data[1154].ToString()+"]" + "["+Data[1155].ToString()+"]" + "["+Data[1156].ToString()+"]" + "["+Data[1157].ToString()+"]" + "["+Data[1158].ToString()+"]" + "["+Data[1159].ToString()+"]" + "["+Data[1160].ToString()+"]" + "["+Data[1161].ToString()+"]" + "["+Data[1162].ToString()+"]" + "["+Data[1163].ToString()+"]" + "["+Data[1164].ToString()+"]" + "["+Data[1165].ToString()+"]" + "["+Data[1166].ToString()+"]" + "["+Data[1167].ToString()+"]" + "["+Data[1168].ToString()+"]" + "["+Data[1169].ToString()+"]" + "["+Data[1170].ToString()+"]" + "["+Data[1171].ToString()+"]" + "["+Data[1172].ToString()+"]" + "["+Data[1173].ToString()+"]" + "["+Data[1174].ToString()+"]" + "["+Data[1175].ToString()+"]" + "["+Data[1176].ToString()+"]" + "["+Data[1177].ToString()+"]" + "["+Data[1178].ToString()+"]" + "["+Data[1179].ToString()+"]" + "["+Data[1180].ToString()+"]" + "["+Data[1181].ToString()+"]" + "["+Data[1182].ToString()+"]" + "["+Data[1183].ToString()+"]" + "["+Data[1184].ToString()+"]" + "["+Data[1185].ToString()+"]" + "["+Data[1186].ToString()+"]" + "["+Data[1187].ToString()+"]" + "["+Data[1188].ToString()+"]" + "["+Data[1189].ToString()+"]" + "["+Data[1190].ToString()+"]" + "["+Data[1191].ToString()+"]" + "["+Data[1192].ToString()+"]" + "["+Data[1193].ToString()+"]" + "["+Data[1194].ToString()+"]" + "["+Data[1195].ToString()+"]" + "["+Data[1196].ToString()+"]" + "["+Data[1197].ToString()+"]" + "["+Data[1198].ToString()+"]" + "["+Data[1199].ToString()+"]" + "["+Data[1200].ToString()+"]" + "["+Data[1201].ToString()+"]" + "["+Data[1202].ToString()+"]" + "["+Data[1203].ToString()+"]" + "["+Data[1204].ToString()+"]" + "["+Data[1205].ToString()+"]" + "["+Data[1206].ToString()+"]" + "["+Data[1207].ToString()+"]" + "["+Data[1208].ToString()+"]" + "["+Data[1209].ToString()+"]" + "["+Data[1210].ToString()+"]" + "["+Data[1211].ToString()+"]" + "["+Data[1212].ToString()+"]" + "["+Data[1213].ToString()+"]" + "["+Data[1214].ToString()+"]" + "["+Data[1215].ToString()+"]" + "["+Data[1216].ToString()+"]" + "["+Data[1217].ToString()+"]" + "["+Data[1218].ToString()+"]" + "["+Data[1219].ToString()+"]" + "["+Data[1220].ToString()+"]" + "["+Data[1221].ToString()+"]" + "["+Data[1222].ToString()+"]" + "["+Data[1223].ToString()+"]" + "["+Data[1224].ToString()+"]" + "["+Data[1225].ToString()+"]" + "["+Data[1226].ToString()+"]" + "["+Data[1227].ToString()+"]" + "["+Data[1228].ToString()+"]" + "["+Data[1229].ToString()+"]" + "["+Data[1230].ToString()+"]" + "["+Data[1231].ToString()+"]" + "["+Data[1232].ToString()+"]" + "["+Data[1233].ToString()+"]" + "["+Data[1234].ToString()+"]" + "["+Data[1235].ToString()+"]" + "["+Data[1236].ToString()+"]" + "["+Data[1237].ToString()+"]" + "["+Data[1238].ToString()+"]" + "["+Data[1239].ToString()+"]" + "["+Data[1240].ToString()+"]" + "["+Data[1241].ToString()+"]" + "["+Data[1242].ToString()+"]" + "["+Data[1243].ToString()+"]" + "["+Data[1244].ToString()+"]" + "["+Data[1245].ToString()+"]" + "["+Data[1246].ToString()+"]" + "["+Data[1247].ToString()+"]" + "["+Data[1248].ToString()+"]" + "["+Data[1249].ToString()+"]" + "["+Data[1250].ToString()+"]" + "["+Data[1251].ToString()+"]" + "["+Data[1252].ToString()+"]" + "["+Data[1253].ToString()+"]" + "["+Data[1254].ToString()+"]" + "["+Data[1255].ToString()+"]" + "["+Data[1256].ToString()+"]" + "["+Data[1257].ToString()+"]" + "["+Data[1258].ToString()+"]" + "["+Data[1259].ToString()+"]" + "["+Data[1260].ToString()+"]" + "["+Data[1261].ToString()+"]" + "["+Data[1262].ToString()+"]" + "["+Data[1263].ToString()+"]" + "["+Data[1264].ToString()+"]" + "["+Data[1265].ToString()+"]" + "["+Data[1266].ToString()+"]" + "["+Data[1267].ToString()+"]" + "["+Data[1268].ToString()+"]" + "["+Data[1269].ToString()+"]" + "["+Data[1270].ToString()+"]" + "["+Data[1271].ToString()+"]" + "["+Data[1272].ToString()+"]" + "["+Data[1273].ToString()+"]" + "["+Data[1274].ToString()+"]" + "["+Data[1275].ToString()+"]" + "["+Data[1276].ToString()+"]" + "["+Data[1277].ToString()+"]" + "["+Data[1278].ToString()+"]" + "["+Data[1279].ToString()+"]" + "["+Data[1280].ToString()+"]" + "["+Data[1281].ToString()+"]" + "["+Data[1282].ToString()+"]" + "["+Data[1283].ToString()+"]" + "["+Data[1284].ToString()+"]" + "["+Data[1285].ToString()+"]" + "["+Data[1286].ToString()+"]" + "["+Data[1287].ToString()+"]" + "["+Data[1288].ToString()+"]" + "["+Data[1289].ToString()+"]" + "["+Data[1290].ToString()+"]" + "["+Data[1291].ToString()+"]" + "["+Data[1292].ToString()+"]" + "["+Data[1293].ToString()+"]" + "["+Data[1294].ToString()+"]" + "["+Data[1295].ToString()+"]" + "["+Data[1296].ToString()+"]" + "["+Data[1297].ToString()+"]" + "["+Data[1298].ToString()+"]" + "["+Data[1299].ToString()+"]" + "["+Data[1300].ToString()+"]" + "["+Data[1301].ToString()+"]" + "["+Data[1302].ToString()+"]" + "["+Data[1303].ToString()+"]" + "["+Data[1304].ToString()+"]" + "["+Data[1305].ToString()+"]" + "["+Data[1306].ToString()+"]" + "["+Data[1307].ToString()+"]" + "["+Data[1308].ToString()+"]" + "["+Data[1309].ToString()+"]" + "["+Data[1310].ToString()+"]" + "["+Data[1311].ToString()+"]" + "["+Data[1312].ToString()+"]" + "["+Data[1313].ToString()+"]" + "["+Data[1314].ToString()+"]" + "["+Data[1315].ToString()+"]" + "["+Data[1316].ToString()+"]" + "["+Data[1317].ToString()+"]" + "["+Data[1318].ToString()+"]" + "["+Data[1319].ToString()+"]" + "["+Data[1320].ToString()+"]" + "["+Data[1321].ToString()+"]" + "["+Data[1322].ToString()+"]" + "["+Data[1323].ToString()+"]" + "["+Data[1324].ToString()+"]" + "["+Data[1325].ToString()+"]" + "["+Data[1326].ToString()+"]" + "["+Data[1327].ToString()+"]" + "["+Data[1328].ToString()+"]" + "["+Data[1329].ToString()+"]" + "["+Data[1330].ToString()+"]" + "["+Data[1331].ToString()+"]" + "["+Data[1332].ToString()+"]" + "["+Data[1333].ToString()+"]" + "["+Data[1334].ToString()+"]" + "["+Data[1335].ToString()+"]" + "["+Data[1336].ToString()+"]" + "["+Data[1337].ToString()+"]" + "["+Data[1338].ToString()+"]" + "["+Data[1339].ToString()+"]" + "["+Data[1340].ToString()+"]" + "["+Data[1341].ToString()+"]" + "["+Data[1342].ToString()+"]" + "["+Data[1343].ToString()+"]" + "["+Data[1344].ToString()+"]" + "["+Data[1345].ToString()+"]" + "["+Data[1346].ToString()+"]" + "["+Data[1347].ToString()+"]" + "["+Data[1348].ToString()+"]" + "["+Data[1349].ToString()+"]" + "["+Data[1350].ToString()+"]" + "["+Data[1351].ToString()+"]" + "["+Data[1352].ToString()+"]" + "["+Data[1353].ToString()+"]" + "["+Data[1354].ToString()+"]" + "["+Data[1355].ToString()+"]" + "["+Data[1356].ToString()+"]" + "["+Data[1357].ToString()+"]" + "["+Data[1358].ToString()+"]" + "["+Data[1359].ToString()+"]" + "["+Data[1360].ToString()+"]" + "["+Data[1361].ToString()+"]" + "["+Data[1362].ToString()+"]" + "["+Data[1363].ToString()+"]" + "["+Data[1364].ToString()+"]" + "["+Data[1365].ToString()+"]" + "["+Data[1366].ToString()+"]" + "["+Data[1367].ToString()+"]" + "["+Data[1368].ToString()+"]" + "["+Data[1369].ToString()+"]" + "["+Data[1370].ToString()+"]" + "["+Data[1371].ToString()+"]" + "["+Data[1372].ToString()+"]" + "["+Data[1373].ToString()+"]" + "["+Data[1374].ToString()+"]" + "["+Data[1375].ToString()+"]" + "["+Data[1376].ToString()+"]" + "["+Data[1377].ToString()+"]" + "["+Data[1378].ToString()+"]" + "["+Data[1379].ToString()+"]" + "["+Data[1380].ToString()+"]" + "["+Data[1381].ToString()+"]" + "["+Data[1382].ToString()+"]" + "["+Data[1383].ToString()+"]" + "["+Data[1384].ToString()+"]" + "["+Data[1385].ToString()+"]" + "["+Data[1386].ToString()+"]" + "["+Data[1387].ToString()+"]" + "["+Data[1388].ToString()+"]" + "["+Data[1389].ToString()+"]" + "["+Data[1390].ToString()+"]" + "["+Data[1391].ToString()+"]" + "["+Data[1392].ToString()+"]" + "["+Data[1393].ToString()+"]" + "["+Data[1394].ToString()+"]" + "["+Data[1395].ToString()+"]" + "["+Data[1396].ToString()+"]" + "["+Data[1397].ToString()+"]" + "["+Data[1398].ToString()+"]" + "["+Data[1399].ToString()+"]" + "["+Data[1400].ToString()+"]" + "["+Data[1401].ToString()+"]" + "["+Data[1402].ToString()+"]" + "["+Data[1403].ToString()+"]" + "["+Data[1404].ToString()+"]" + "["+Data[1405].ToString()+"]" + "["+Data[1406].ToString()+"]" + "["+Data[1407].ToString()+"]" + "["+Data[1408].ToString()+"]" + "["+Data[1409].ToString()+"]" + "["+Data[1410].ToString()+"]" + "["+Data[1411].ToString()+"]" + "["+Data[1412].ToString()+"]" + "["+Data[1413].ToString()+"]" + "["+Data[1414].ToString()+"]" + "["+Data[1415].ToString()+"]" + "["+Data[1416].ToString()+"]" + "["+Data[1417].ToString()+"]" + "["+Data[1418].ToString()+"]" + "["+Data[1419].ToString()+"]" + "["+Data[1420].ToString()+"]" + "["+Data[1421].ToString()+"]" + "["+Data[1422].ToString()+"]" + "["+Data[1423].ToString()+"]" + "["+Data[1424].ToString()+"]" + "["+Data[1425].ToString()+"]" + "["+Data[1426].ToString()+"]" + "["+Data[1427].ToString()+"]" + "["+Data[1428].ToString()+"]" + "["+Data[1429].ToString()+"]" + "["+Data[1430].ToString()+"]" + "["+Data[1431].ToString()+"]" + "["+Data[1432].ToString()+"]" + "["+Data[1433].ToString()+"]" + "["+Data[1434].ToString()+"]" + "["+Data[1435].ToString()+"]" + "["+Data[1436].ToString()+"]" + "["+Data[1437].ToString()+"]" + "["+Data[1438].ToString()+"]" + "["+Data[1439].ToString()+"]" + "["+Data[1440].ToString()+"]" + "["+Data[1441].ToString()+"]" + "["+Data[1442].ToString()+"]" + "["+Data[1443].ToString()+"]" + "["+Data[1444].ToString()+"]" + "["+Data[1445].ToString()+"]" + "["+Data[1446].ToString()+"]" + "["+Data[1447].ToString()+"]" + "["+Data[1448].ToString()+"]" + "["+Data[1449].ToString()+"]" + "["+Data[1450].ToString()+"]" + "["+Data[1451].ToString()+"]" + "["+Data[1452].ToString()+"]" + "["+Data[1453].ToString()+"]" + "["+Data[1454].ToString()+"]" + "["+Data[1455].ToString()+"]" + "["+Data[1456].ToString()+"]" + "["+Data[1457].ToString()+"]" + "["+Data[1458].ToString()+"]" + "["+Data[1459].ToString()+"]" + "["+Data[1460].ToString()+"]" + "["+Data[1461].ToString()+"]" + "["+Data[1462].ToString()+"]" + "["+Data[1463].ToString()+"]" + "["+Data[1464].ToString()+"]" + "["+Data[1465].ToString()+"]" + "["+Data[1466].ToString()+"]" + "["+Data[1467].ToString()+"]" + "["+Data[1468].ToString()+"]" + "["+Data[1469].ToString()+"]" + "["+Data[1470].ToString()+"]" + "["+Data[1471].ToString()+"]" + "["+Data[1472].ToString()+"]" + "["+Data[1473].ToString()+"]" + "["+Data[1474].ToString()+"]" + "["+Data[1475].ToString()+"]" + "["+Data[1476].ToString()+"]" + "["+Data[1477].ToString()+"]" + "["+Data[1478].ToString()+"]" + "["+Data[1479].ToString()+"]" + "["+Data[1480].ToString()+"]" + "["+Data[1481].ToString()+"]" + "["+Data[1482].ToString()+"]" + "["+Data[1483].ToString()+"]" + "["+Data[1484].ToString()+"]" + "["+Data[1485].ToString()+"]" + "["+Data[1486].ToString()+"]" + "["+Data[1487].ToString()+"]" + "["+Data[1488].ToString()+"]" + "["+Data[1489].ToString()+"]" + "["+Data[1490].ToString()+"]" + "["+Data[1491].ToString()+"]" + "["+Data[1492].ToString()+"]" + "["+Data[1493].ToString()+"]" + "["+Data[1494].ToString()+"]" + "["+Data[1495].ToString()+"]" + "["+Data[1496].ToString()+"]" + "["+Data[1497].ToString()+"]" + "["+Data[1498].ToString()+"]" + "["+Data[1499].ToString()+"]" + "["+Data[1500].ToString()+"]" + "["+Data[1501].ToString()+"]" + "["+Data[1502].ToString()+"]" + "["+Data[1503].ToString()+"]" + "["+Data[1504].ToString()+"]" + "["+Data[1505].ToString()+"]" + "["+Data[1506].ToString()+"]" + "["+Data[1507].ToString()+"]" + "["+Data[1508].ToString()+"]" + "["+Data[1509].ToString()+"]" + "["+Data[1510].ToString()+"]" + "["+Data[1511].ToString()+"]" + "["+Data[1512].ToString()+"]" + "["+Data[1513].ToString()+"]" + "["+Data[1514].ToString()+"]" + "["+Data[1515].ToString()+"]" + "["+Data[1516].ToString()+"]" + "["+Data[1517].ToString()+"]" + "["+Data[1518].ToString()+"]" + "["+Data[1519].ToString()+"]" + "["+Data[1520].ToString()+"]" + "["+Data[1521].ToString()+"]" + "["+Data[1522].ToString()+"]" + "["+Data[1523].ToString()+"]" + "["+Data[1524].ToString()+"]" + "["+Data[1525].ToString()+"]" + "["+Data[1526].ToString()+"]" + "["+Data[1527].ToString()+"]" + "["+Data[1528].ToString()+"]" + "["+Data[1529].ToString()+"]" + "["+Data[1530].ToString()+"]" + "["+Data[1531].ToString()+"]" + "["+Data[1532].ToString()+"]" + "["+Data[1533].ToString()+"]" + "["+Data[1534].ToString()+"]" + "["+Data[1535].ToString()+"]" + "["+Data[1536].ToString()+"]" + "["+Data[1537].ToString()+"]" + "["+Data[1538].ToString()+"]" + "["+Data[1539].ToString()+"]" + "["+Data[1540].ToString()+"]" + "["+Data[1541].ToString()+"]" + "["+Data[1542].ToString()+"]" + "["+Data[1543].ToString()+"]" + "["+Data[1544].ToString()+"]" + "["+Data[1545].ToString()+"]" + "["+Data[1546].ToString()+"]" + "["+Data[1547].ToString()+"]" + "["+Data[1548].ToString()+"]" + "["+Data[1549].ToString()+"]" + "["+Data[1550].ToString()+"]" + "["+Data[1551].ToString()+"]" + "["+Data[1552].ToString()+"]" + "["+Data[1553].ToString()+"]" + "["+Data[1554].ToString()+"]" + "["+Data[1555].ToString()+"]" + "["+Data[1556].ToString()+"]" + "["+Data[1557].ToString()+"]" + "["+Data[1558].ToString()+"]" + "["+Data[1559].ToString()+"]" + "["+Data[1560].ToString()+"]" + "["+Data[1561].ToString()+"]" + "["+Data[1562].ToString()+"]" + "["+Data[1563].ToString()+"]" + "["+Data[1564].ToString()+"]" + "["+Data[1565].ToString()+"]" + "["+Data[1566].ToString()+"]" + "["+Data[1567].ToString()+"]" + "["+Data[1568].ToString()+"]" + "["+Data[1569].ToString()+"]" + "["+Data[1570].ToString()+"]" + "["+Data[1571].ToString()+"]" + "["+Data[1572].ToString()+"]" + "["+Data[1573].ToString()+"]" + "["+Data[1574].ToString()+"]" + "["+Data[1575].ToString()+"]" + "["+Data[1576].ToString()+"]" + "["+Data[1577].ToString()+"]" + "["+Data[1578].ToString()+"]" + "["+Data[1579].ToString()+"]" + "["+Data[1580].ToString()+"]" + "["+Data[1581].ToString()+"]" + "["+Data[1582].ToString()+"]" + "["+Data[1583].ToString()+"]" + "["+Data[1584].ToString()+"]" + "["+Data[1585].ToString()+"]" + "["+Data[1586].ToString()+"]" + "["+Data[1587].ToString()+"]" + "["+Data[1588].ToString()+"]" + "["+Data[1589].ToString()+"]" + "["+Data[1590].ToString()+"]" + "["+Data[1591].ToString()+"]" + "["+Data[1592].ToString()+"]" + "["+Data[1593].ToString()+"]" + "["+Data[1594].ToString()+"]" + "["+Data[1595].ToString()+"]" + "["+Data[1596].ToString()+"]" + "["+Data[1597].ToString()+"]" + "["+Data[1598].ToString()+"]" + "["+Data[1599].ToString()+"]" + "["+Data[1600].ToString()+"]" + "["+Data[1601].ToString()+"]" + "["+Data[1602].ToString()+"]" + "["+Data[1603].ToString()+"]" + "["+Data[1604].ToString()+"]" + "["+Data[1605].ToString()+"]" + "["+Data[1606].ToString()+"]" + "["+Data[1607].ToString()+"]" + "["+Data[1608].ToString()+"]" + "["+Data[1609].ToString()+"]" + "["+Data[1610].ToString()+"]" + "["+Data[1611].ToString()+"]" + "["+Data[1612].ToString()+"]" + "["+Data[1613].ToString()+"]" + "["+Data[1614].ToString()+"]" + "["+Data[1615].ToString()+"]" + "["+Data[1616].ToString()+"]" + "["+Data[1617].ToString()+"]" + "["+Data[1618].ToString()+"]" + "["+Data[1619].ToString()+"]" + "["+Data[1620].ToString()+"]" + "["+Data[1621].ToString()+"]" + "["+Data[1622].ToString()+"]" + "["+Data[1623].ToString()+"]" + "["+Data[1624].ToString()+"]" + "["+Data[1625].ToString()+"]" + "["+Data[1626].ToString()+"]" + "["+Data[1627].ToString()+"]" + "["+Data[1628].ToString()+"]" + "["+Data[1629].ToString()+"]" + "["+Data[1630].ToString()+"]" + "["+Data[1631].ToString()+"]" + "["+Data[1632].ToString()+"]" + "["+Data[1633].ToString()+"]" + "["+Data[1634].ToString()+"]" + "["+Data[1635].ToString()+"]" + "["+Data[1636].ToString()+"]" + "["+Data[1637].ToString()+"]" + "["+Data[1638].ToString()+"]" + "["+Data[1639].ToString()+"]" + "["+Data[1640].ToString()+"]" + "["+Data[1641].ToString()+"]" + "["+Data[1642].ToString()+"]" + "["+Data[1643].ToString()+"]" + "["+Data[1644].ToString()+"]" + "["+Data[1645].ToString()+"]" + "["+Data[1646].ToString()+"]" + "["+Data[1647].ToString()+"]" + "["+Data[1648].ToString()+"]" + "["+Data[1649].ToString()+"]" + "["+Data[1650].ToString()+"]" + "["+Data[1651].ToString()+"]" + "["+Data[1652].ToString()+"]" + "["+Data[1653].ToString()+"]" + "["+Data[1654].ToString()+"]" + "["+Data[1655].ToString()+"]" + "["+Data[1656].ToString()+"]" + "["+Data[1657].ToString()+"]" + "["+Data[1658].ToString()+"]" + "["+Data[1659].ToString()+"]" + "["+Data[1660].ToString()+"]" + "["+Data[1661].ToString()+"]" + "["+Data[1662].ToString()+"]" + "["+Data[1663].ToString()+"]" + "["+Data[1664].ToString()+"]" + "["+Data[1665].ToString()+"]" + "["+Data[1666].ToString()+"]" + "["+Data[1667].ToString()+"]" + "["+Data[1668].ToString()+"]" + "["+Data[1669].ToString()+"]" + "["+Data[1670].ToString()+"]" + "["+Data[1671].ToString()+"]" + "["+Data[1672].ToString()+"]" + "["+Data[1673].ToString()+"]" + "["+Data[1674].ToString()+"]" + "["+Data[1675].ToString()+"]" + "["+Data[1676].ToString()+"]" + "["+Data[1677].ToString()+"]" + "["+Data[1678].ToString()+"]" + "["+Data[1679].ToString()+"]" + "["+Data[1680].ToString()+"]" + "["+Data[1681].ToString()+"]" + "["+Data[1682].ToString()+"]" + "["+Data[1683].ToString()+"]" + "["+Data[1684].ToString()+"]" + "["+Data[1685].ToString()+"]" + "["+Data[1686].ToString()+"]" + "["+Data[1687].ToString()+"]" + "["+Data[1688].ToString()+"]" + "["+Data[1689].ToString()+"]" + "["+Data[1690].ToString()+"]" + "["+Data[1691].ToString()+"]" + "["+Data[1692].ToString()+"]" + "["+Data[1693].ToString()+"]" + "["+Data[1694].ToString()+"]" + "["+Data[1695].ToString()+"]" + "["+Data[1696].ToString()+"]" + "["+Data[1697].ToString()+"]" + "["+Data[1698].ToString()+"]" + "["+Data[1699].ToString()+"]" + "["+Data[1700].ToString()+"]" + "["+Data[1701].ToString()+"]" + "["+Data[1702].ToString()+"]" + "["+Data[1703].ToString()+"]" + "["+Data[1704].ToString()+"]" + "["+Data[1705].ToString()+"]" + "["+Data[1706].ToString()+"]" + "["+Data[1707].ToString()+"]" + "["+Data[1708].ToString()+"]" + "["+Data[1709].ToString()+"]" + "["+Data[1710].ToString()+"]" + "["+Data[1711].ToString()+"]" + "["+Data[1712].ToString()+"]" + "["+Data[1713].ToString()+"]" + "["+Data[1714].ToString()+"]" + "["+Data[1715].ToString()+"]" + "["+Data[1716].ToString()+"]" + "["+Data[1717].ToString()+"]" + "["+Data[1718].ToString()+"]" + "["+Data[1719].ToString()+"]" + "["+Data[1720].ToString()+"]" + "["+Data[1721].ToString()+"]" + "["+Data[1722].ToString()+"]" + "["+Data[1723].ToString()+"]" + "["+Data[1724].ToString()+"]" + "["+Data[1725].ToString()+"]" + "["+Data[1726].ToString()+"]" + "["+Data[1727].ToString()+"]" + "["+Data[1728].ToString()+"]" + "["+Data[1729].ToString()+"]" + "["+Data[1730].ToString()+"]" + "["+Data[1731].ToString()+"]" + "["+Data[1732].ToString()+"]" + "["+Data[1733].ToString()+"]" + "["+Data[1734].ToString()+"]" + "["+Data[1735].ToString()+"]" + "["+Data[1736].ToString()+"]" + "["+Data[1737].ToString()+"]" + "["+Data[1738].ToString()+"]" + "["+Data[1739].ToString()+"]" + "["+Data[1740].ToString()+"]" + "["+Data[1741].ToString()+"]" + "["+Data[1742].ToString()+"]" + "["+Data[1743].ToString()+"]" + "["+Data[1744].ToString()+"]" + "["+Data[1745].ToString()+"]" + "["+Data[1746].ToString()+"]" + "["+Data[1747].ToString()+"]" + "["+Data[1748].ToString()+"]" + "["+Data[1749].ToString()+"]" + "["+Data[1750].ToString()+"]" + "["+Data[1751].ToString()+"]" + "["+Data[1752].ToString()+"]" + "["+Data[1753].ToString()+"]" + "["+Data[1754].ToString()+"]" + "["+Data[1755].ToString()+"]" + "["+Data[1756].ToString()+"]" + "["+Data[1757].ToString()+"]" + "["+Data[1758].ToString()+"]" + "["+Data[1759].ToString()+"]" + "["+Data[1760].ToString()+"]" + "["+Data[1761].ToString()+"]" + "["+Data[1762].ToString()+"]" + "["+Data[1763].ToString()+"]" + "["+Data[1764].ToString()+"]" + "["+Data[1765].ToString()+"]" + "["+Data[1766].ToString()+"]" + "["+Data[1767].ToString()+"]" + "["+Data[1768].ToString()+"]" + "["+Data[1769].ToString()+"]" + "["+Data[1770].ToString()+"]" + "["+Data[1771].ToString()+"]" + "["+Data[1772].ToString()+"]" + "["+Data[1773].ToString()+"]" + "["+Data[1774].ToString()+"]" + "["+Data[1775].ToString()+"]" + "["+Data[1776].ToString()+"]" + "["+Data[1777].ToString()+"]" + "["+Data[1778].ToString()+"]" + "["+Data[1779].ToString()+"]" + "["+Data[1780].ToString()+"]" + "["+Data[1781].ToString()+"]" + "["+Data[1782].ToString()+"]" + "["+Data[1783].ToString()+"]" + "["+Data[1784].ToString()+"]"
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1801); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                PGN.PackInto( 32, packer );

                DestinationAddress.PackInto( 8, packer );

                SourceAddress.PackInto( 8, packer );

                DataLength.PackInto( 16, packer );

                for (uint i = 0; i < 1785; i++)
                {
                    Data[i].PackInto( 8, packer );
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
            if ( bufferLength < 1801 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            PGN.UnpackFrom( 32, unpacker );

            DestinationAddress.UnpackFrom( 8, unpacker );

            SourceAddress.UnpackFrom( 8, unpacker );

            DataLength.UnpackFrom( 16, unpacker );

            for (uint i = 0; i < 1785; i++)
            {
                Data[i].UnpackFrom( 8, unpacker );
            }
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to command an input axis to a given value, e.g. in a HW Emulator
    //////////////////////////////////////////////////////////////////////////////
    public class AxisInputMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public byte Identifier = new byte();
        public short Input = new short();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public AxisInputMessage() : base( 11, MessageFormat.AxisInput)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public AxisInputMessage(byte identifier, short input) : base( 11, MessageFormat.AxisInput)
        {
            
            this.Identifier = identifier;
            this.Input = input;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "Input=" + Input.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (11); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 8, packer );

                Input.PackInto( 16, packer );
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

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 8, unpacker );

            Input.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to trigger a button push for a given time (in ms). Setting
    //  PressTime to zero will cancel any existing push.
    //////////////////////////////////////////////////////////////////////////////
    public class ButtonPressMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public byte Identifier = new byte();
        public ushort PressTime = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public ButtonPressMessage() : base( 11, MessageFormat.ButtonPress)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public ButtonPressMessage(byte identifier, ushort presstime) : base( 11, MessageFormat.ButtonPress)
        {
            
            this.Identifier = identifier;
            this.PressTime = presstime;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "PressTime=" + PressTime.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (11); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 8, packer );

                PressTime.PackInto( 16, packer );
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

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 8, unpacker );

            PressTime.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Pulse In input on a single Pulse In channel
    //////////////////////////////////////////////////////////////////////////////
    public class PulseInMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public ushort Channel = new ushort();
        public uint Frequency = new uint();
        public ushort DutyCycle = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PulseInMessage() : base( 18, MessageFormat.PulseIn)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public PulseInMessage(ushort port, ushort channel, uint frequency, ushort dutycycle) : base( 18, MessageFormat.PulseIn)
        {
            
            this.Port = port;
            this.Channel = channel;
            this.Frequency = frequency;
            this.DutyCycle = dutycycle;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Channel=" + Channel.ToString()
                     + " " +
                    "Frequency=" + Frequency.ToString()
                     + " " +
                    "DutyCycle=" + DutyCycle.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (18); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Channel.PackInto( 16, packer );

                Frequency.PackInto( 32, packer );

                DutyCycle.PackInto( 16, packer );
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
            if ( bufferLength < 18 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Channel.UnpackFrom( 16, unpacker );

            Frequency.UnpackFrom( 32, unpacker );

            DutyCycle.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  A Pulse Out pattern on a single Pulse Out Port
    //////////////////////////////////////////////////////////////////////////////
    public class PulseOutMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Port = new ushort();
        public int Frequency = new int();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PulseOutMessage() : base( 14, MessageFormat.PulseOut)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public PulseOutMessage(ushort port, int frequency) : base( 14, MessageFormat.PulseOut)
        {
            
            this.Port = port;
            this.Frequency = frequency;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Port=" + Port.ToString()
                     + " " +
                    "Frequency=" + Frequency.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Port.PackInto( 16, packer );

                Frequency.PackInto( 32, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Port.UnpackFrom( 16, unpacker );

            Frequency.UnpackFrom( 32, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to communicate a digital level between a Level Source and Level Sink Wire.
    //////////////////////////////////////////////////////////////////////////////
    public class LevelWireMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public bool IsHigh = new bool();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public LevelWireMessage() : base( 11, MessageFormat.LevelWire)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public LevelWireMessage(ushort identifier, bool ishigh) : base( 11, MessageFormat.LevelWire)
        {
            
            this.Identifier = identifier;
            this.IsHigh = ishigh;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "IsHigh=" + IsHigh.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (11); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                IsHigh.PackInto( 1, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );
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

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            IsHigh.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to communicate an analog voltage level between a Voltage Source and Voltage Sink Wire.
    //////////////////////////////////////////////////////////////////////////////
    public class VoltageWireMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public ushort MilliVolts = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public VoltageWireMessage() : base( 12, MessageFormat.VoltageWire)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public VoltageWireMessage(ushort identifier, ushort millivolts) : base( 12, MessageFormat.VoltageWire)
        {
            
            this.Identifier = identifier;
            this.MilliVolts = millivolts;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "MilliVolts=" + MilliVolts.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (12); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                MilliVolts.PackInto( 16, packer );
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
            if ( bufferLength < 12 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            MilliVolts.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to communicate an analog current level between a Current Source and Current Sink Wire.
    //////////////////////////////////////////////////////////////////////////////
    public class CurrentWireMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public uint MicroAmps = new uint();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public CurrentWireMessage() : base( 14, MessageFormat.CurrentWire)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public CurrentWireMessage(ushort identifier, uint microamps) : base( 14, MessageFormat.CurrentWire)
        {
            
            this.Identifier = identifier;
            this.MicroAmps = microamps;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "MicroAmps=" + MicroAmps.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                MicroAmps.PackInto( 32, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            MicroAmps.UnpackFrom( 32, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to communicate a pulse train between a Pulse Source and Pulse Sink Wire.
    //////////////////////////////////////////////////////////////////////////////
    public class PulseWireMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public int MilliHertz = new int();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public PulseWireMessage() : base( 14, MessageFormat.PulseWire)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public PulseWireMessage(ushort identifier, int millihertz) : base( 14, MessageFormat.PulseWire)
        {
            
            this.Identifier = identifier;
            this.MilliHertz = millihertz;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "MilliHertz=" + MilliHertz.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                MilliHertz.PackInto( 32, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            MilliHertz.UnpackFrom( 32, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to communicate led status message for automation.
    //////////////////////////////////////////////////////////////////////////////
    public class LEDStatusMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public byte LedState = new byte();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public LEDStatusMessage() : base( 11, MessageFormat.LEDStatus)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public LEDStatusMessage(ushort identifier, byte ledstate) : base( 11, MessageFormat.LEDStatus)
        {
            
            this.Identifier = identifier;
            this.LedState = ledstate;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "LedState=" + LedState.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (11); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                LedState.PackInto( 8, packer );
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

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            LedState.UnpackFrom( 8, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to communicate an voltage level for automation.
    //////////////////////////////////////////////////////////////////////////////
    public class VoltageLevelMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public ushort MilliVolts = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public VoltageLevelMessage() : base( 12, MessageFormat.VoltageLevel)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public VoltageLevelMessage(ushort identifier, ushort millivolts) : base( 12, MessageFormat.VoltageLevel)
        {
            
            this.Identifier = identifier;
            this.MilliVolts = millivolts;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "MilliVolts=" + MilliVolts.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (12); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                MilliVolts.PackInto( 16, packer );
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
            if ( bufferLength < 12 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            MilliVolts.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used for emulation of Shore Charging systems
    //////////////////////////////////////////////////////////////////////////////
    public class ShoreChargingDemandMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Voltage = new ushort();
        public bool SwitchState = new bool();
        public ushort Current = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public ShoreChargingDemandMessage() : base( 13, MessageFormat.ShoreChargingDemand)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public ShoreChargingDemandMessage(ushort voltage, bool switchstate, ushort current) : base( 13, MessageFormat.ShoreChargingDemand)
        {
            
            this.Voltage = voltage;
            this.SwitchState = switchstate;
            this.Current = current;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Voltage=" + Voltage.ToString()
                     + " " +
                    "SwitchState=" + SwitchState.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (13); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Voltage.PackInto( 16, packer );

                SwitchState.PackInto( 1, packer );

                Current.PackInto( 16, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );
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
            if ( bufferLength < 13 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Voltage.UnpackFrom( 16, unpacker );

            SwitchState.UnpackFrom( 1, unpacker );

            Current.UnpackFrom( 16, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used for emulation of Shore Charging systems
    //////////////////////////////////////////////////////////////////////////////
    public class ShoreChargingFeedbackMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort InletVoltage = new ushort();
        public ushort DCLinkVoltage = new ushort();
        public bool SwitchState = new bool();
        public ushort Current = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public ShoreChargingFeedbackMessage() : base( 15, MessageFormat.ShoreChargingFeedback)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public ShoreChargingFeedbackMessage(ushort inletvoltage, ushort dclinkvoltage, bool switchstate, ushort current) : base( 15, MessageFormat.ShoreChargingFeedback)
        {
            
            this.InletVoltage = inletvoltage;
            this.DCLinkVoltage = dclinkvoltage;
            this.SwitchState = switchstate;
            this.Current = current;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InletVoltage=" + InletVoltage.ToString()
                     + " " +
                    "DCLinkVoltage=" + DCLinkVoltage.ToString()
                     + " " +
                    "SwitchState=" + SwitchState.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (15); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                InletVoltage.PackInto( 16, packer );

                DCLinkVoltage.PackInto( 16, packer );

                SwitchState.PackInto( 1, packer );

                Current.PackInto( 16, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );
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
            if ( bufferLength < 15 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            InletVoltage.UnpackFrom( 16, unpacker );

            DCLinkVoltage.UnpackFrom( 16, unpacker );

            SwitchState.UnpackFrom( 1, unpacker );

            Current.UnpackFrom( 16, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used to set input state of a Digital Input
    //////////////////////////////////////////////////////////////////////////////
    public class DigitalInputMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public ushort InputIsActive = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public DigitalInputMessage() : base( 12, MessageFormat.DigitalInput)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public DigitalInputMessage(ushort identifier, ushort inputisactive) : base( 12, MessageFormat.DigitalInput)
        {
            
            this.Identifier = identifier;
            this.InputIsActive = inputisactive;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "InputIsActive=" + InputIsActive.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (12); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                InputIsActive.PackInto( 16, packer );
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
            if ( bufferLength < 12 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            InputIsActive.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used for requesting output state of a Digital Output
    //////////////////////////////////////////////////////////////////////////////
    public class DigitalOutputMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public ushort DigitalOutput = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public DigitalOutputMessage() : base( 12, MessageFormat.DigitalOutput)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public DigitalOutputMessage(ushort identifier, ushort digitaloutput) : base( 12, MessageFormat.DigitalOutput)
        {
            
            this.Identifier = identifier;
            this.DigitalOutput = digitaloutput;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "DigitalOutput=" + DigitalOutput.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (12); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                DigitalOutput.PackInto( 16, packer );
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
            if ( bufferLength < 12 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            DigitalOutput.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Used for setting single analogue Input
    //////////////////////////////////////////////////////////////////////////////
    public class AnalogueInputMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public uint AnalogInput = new uint();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public AnalogueInputMessage() : base( 14, MessageFormat.AnalogueInput)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public AnalogueInputMessage(ushort identifier, uint analoginput) : base( 14, MessageFormat.AnalogueInput)
        {
            
            this.Identifier = identifier;
            this.AnalogInput = analoginput;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "AnalogInput=" + AnalogInput.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                AnalogInput.PackInto( 32, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            AnalogInput.UnpackFrom( 32, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reading of a single analogue Output
    //////////////////////////////////////////////////////////////////////////////
    public class AnalogueOutputMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public uint AnalogOutput = new uint();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public AnalogueOutputMessage() : base( 14, MessageFormat.AnalogueOutput)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public AnalogueOutputMessage(ushort identifier, uint analogoutput) : base( 14, MessageFormat.AnalogueOutput)
        {
            
            this.Identifier = identifier;
            this.AnalogOutput = analogoutput;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "AnalogOutput=" + AnalogOutput.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (14); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                AnalogOutput.PackInto( 32, packer );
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
            if ( bufferLength < 14 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            AnalogOutput.UnpackFrom( 32, unpacker );
            return true;
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reading state of a Relay output
    //////////////////////////////////////////////////////////////////////////////
    public class RelayStateMessage : HamJet.Protocols.BaseProtocol.FormattedMessage, IPackable
    {
        /// Fields
        
        // Fields
        public ushort Identifier = new ushort();
        public ushort State = new ushort();

        
        // Field Bounds


        /// Create a new, unfilled formatted message
        public RelayStateMessage() : base( 12, MessageFormat.RelayState)
        {
            
        }

        /// Create a new formatted message filled with the given values
        public RelayStateMessage(ushort identifier, ushort state) : base( 12, MessageFormat.RelayState)
        {
            
            this.Identifier = identifier;
            this.State = state;
        }
        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Identifier=" + Identifier.ToString()
                     + " " +
                    "State=" + State.ToString()
                    );
        }

        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (12); }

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

                Length.PackInto( 32, packer );

                Format.PackInto( packer );

                Identifier.PackInto( 16, packer );

                State.PackInto( 16, packer );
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
            if ( bufferLength < 12 )
            {
                // Fail - message too small!
                return false;
            }

            Length.UnpackFrom( 32, unpacker );

            Format.UnpackFrom( unpacker );

            Identifier.UnpackFrom( 16, unpacker );

            State.UnpackFrom( 16, unpacker );
            return true;
        }
    };


    public class IPCProtocolMap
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
// namespace HamJet.Protocols.IPCProtocol











































