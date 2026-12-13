/// Packable struct declaration for PLE Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/PLEProtocol/Protocol.cs -d ../../Platform/PLETypes/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.PLEProtocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  Periodic "I'm alive" message sent by every node. Ported directly from bA2: 0xff81
    //////////////////////////////////////////////////////////////////////////////
    public class Heartbeat : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.UnitType Unit = new HamJet.Types.PLETypes.UnitType();
        public HamJet.Types.PLETypes.NodeType Node = new HamJet.Types.PLETypes.NodeType();
        public HamJet.Types.PLETypes.UnitNodeNumber UnitNodeNumber = new HamJet.Types.PLETypes.UnitNodeNumber();
        public HamJet.Types.HJTypes.GUID28 UnitGUID = new HamJet.Types.HJTypes.GUID28();
        public HamJet.Types.PLETypes.Mode Mode = new HamJet.Types.PLETypes.Mode();
        public HamJet.Types.HJTypes.PropulsionLineLocation Location = new HamJet.Types.HJTypes.PropulsionLineLocation();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata UnitMetadata = new FieldMetadata(nameof(Unit), 1, 1, 8, typeof(HamJet.Types.PLETypes.UnitType));
        public static FieldMetadata NodeMetadata = new FieldMetadata(nameof(Node), 2, 1, 8, typeof(HamJet.Types.PLETypes.NodeType));
        public static FieldMetadata UnitNodeNumberMetadata = new FieldMetadata(nameof(UnitNodeNumber), 4, 1, 3, typeof(HamJet.Types.PLETypes.UnitNodeNumber));
        public static FieldMetadata UnitGUIDMetadata = new FieldMetadata(nameof(UnitGUID), 5, 1, 28, typeof(HamJet.Types.HJTypes.GUID28));
        public static FieldMetadata ModeMetadata = new FieldMetadata(nameof(Mode), 6, 1, 4, typeof(HamJet.Types.PLETypes.Mode));
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 7, 1, 3, typeof(HamJet.Types.HJTypes.PropulsionLineLocation));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            UnitMetadata,
            NodeMetadata,
            UnitNodeNumberMetadata,
            UnitGUIDMetadata,
            ModeMetadata,
            LocationMetadata,
        };


        /// Create a new, unfilled parameter group
        public Heartbeat()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public Heartbeat(HamJet.Types.PLETypes.UnitType unit, HamJet.Types.PLETypes.NodeType node, HamJet.Types.PLETypes.UnitNodeNumber unitnodenumber, HamJet.Types.HJTypes.GUID28 unitguid, HamJet.Types.PLETypes.Mode mode, HamJet.Types.HJTypes.PropulsionLineLocation location)
        {
            
            this.Unit = unit;
            this.Node = node;
            this.UnitNodeNumber = unitnodenumber;
            this.UnitGUID = unitguid;
            this.Mode = mode;
            this.Location = location;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Unit=" + Unit.ToString()
                     + " " +
                    "Node=" + Node.ToString()
                     + " " +
                    "UnitNodeNumber=" + UnitNodeNumber.ToString()
                     + " " +
                    "UnitGUID=" + UnitGUID.ToString()
                     + " " +
                    "Mode=" + Mode.ToString()
                     + " " +
                    "Location=" + Location.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHeartbeat; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                Unit.PackInto( packer );

                Node.PackInto( packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );

                UnitNodeNumber.PackInto( packer );

                UnitGUID.PackInto( packer );

                Mode.PackInto( packer );

                Location.PackInto( packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Unit.UnpackFrom( unpacker );

            Node.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            UnitNodeNumber.UnpackFrom( unpacker );

            UnitGUID.UnpackFrom( unpacker );

            Mode.UnpackFrom( unpacker );

            Location.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Unit):
                    value = this.Unit;
                    break;
                case nameof(this.Node):
                    value = this.Node;
                    break;
                case nameof(this.UnitNodeNumber):
                    value = this.UnitNodeNumber;
                    break;
                case nameof(this.UnitGUID):
                    value = this.UnitGUID;
                    break;
                case nameof(this.Mode):
                    value = this.Mode;
                    break;
                case nameof(this.Location):
                    value = this.Location;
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
                    this.Unit = (HamJet.Types.PLETypes.UnitType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Node = (HamJet.Types.PLETypes.NodeType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.UnitNodeNumber = (HamJet.Types.PLETypes.UnitNodeNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.UnitGUID = (HamJet.Types.HJTypes.GUID28)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Mode = (HamJet.Types.PLETypes.Mode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.Location = (HamJet.Types.HJTypes.PropulsionLineLocation)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff82
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.ElectricMachineControlMode Mode = new HamJet.Types.PLETypes.ElectricMachineControlMode();
        public HamJet.Types.PLETypes.RPMBipolar ElectricMachineRPM = new HamJet.Types.PLETypes.RPMBipolar();
        public HamJet.Types.PLETypes.PowerBipolarVeryHigh ImpellerLoad = new HamJet.Types.PLETypes.PowerBipolarVeryHigh();
        public HamJet.Types.PLETypes.PowerBipolarVeryHigh ElectricMachineIdealPower = new HamJet.Types.PLETypes.PowerBipolarVeryHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ModeMetadata = new FieldMetadata(nameof(Mode), 1, 1, 3, typeof(HamJet.Types.PLETypes.ElectricMachineControlMode));
        public static FieldMetadata ElectricMachineRPMMetadata = new FieldMetadata(nameof(ElectricMachineRPM), 2, 1, 16, typeof(HamJet.Types.PLETypes.RPMBipolar));
        public static FieldMetadata ImpellerLoadMetadata = new FieldMetadata(nameof(ImpellerLoad), 3, 1, 16, typeof(HamJet.Types.PLETypes.PowerBipolarVeryHigh));
        public static FieldMetadata ElectricMachineIdealPowerMetadata = new FieldMetadata(nameof(ElectricMachineIdealPower), 4, 1, 16, typeof(HamJet.Types.PLETypes.PowerBipolarVeryHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ModeMetadata,
            ElectricMachineRPMMetadata,
            ImpellerLoadMetadata,
            ElectricMachineIdealPowerMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineFeedback(HamJet.Types.PLETypes.ElectricMachineControlMode mode, HamJet.Types.PLETypes.RPMBipolar electricmachinerpm, HamJet.Types.PLETypes.PowerBipolarVeryHigh impellerload, HamJet.Types.PLETypes.PowerBipolarVeryHigh electricmachineidealpower)
        {
            
            this.Mode = mode;
            this.ElectricMachineRPM = electricmachinerpm;
            this.ImpellerLoad = impellerload;
            this.ElectricMachineIdealPower = electricmachineidealpower;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Mode=" + Mode.ToString()
                     + " " +
                    "ElectricMachineRPM=" + ElectricMachineRPM.ToString()
                     + " " +
                    "ImpellerLoad=" + ImpellerLoad.ToString()
                     + " " +
                    "ElectricMachineIdealPower=" + ElectricMachineIdealPower.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricMachineFeedback; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                Mode.PackInto( packer );

                ElectricMachineRPM.PackInto( packer );

                ImpellerLoad.PackInto( packer );

                ElectricMachineIdealPower.PackInto( packer );

                // 5 bit fill
                packer.Add( 0xFFFFFFFFu, 5 );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Mode.UnpackFrom( unpacker );

            ElectricMachineRPM.UnpackFrom( unpacker );

            ImpellerLoad.UnpackFrom( unpacker );

            ElectricMachineIdealPower.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Mode):
                    value = this.Mode;
                    break;
                case nameof(this.ElectricMachineRPM):
                    value = this.ElectricMachineRPM;
                    break;
                case nameof(this.ImpellerLoad):
                    value = this.ImpellerLoad;
                    break;
                case nameof(this.ElectricMachineIdealPower):
                    value = this.ElectricMachineIdealPower;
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
                    this.Mode = (HamJet.Types.PLETypes.ElectricMachineControlMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ElectricMachineRPM = (HamJet.Types.PLETypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ImpellerLoad = (HamJet.Types.PLETypes.PowerBipolarVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.ElectricMachineIdealPower = (HamJet.Types.PLETypes.PowerBipolarVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff83
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.ElectricMachineControlMode Mode = new HamJet.Types.PLETypes.ElectricMachineControlMode();
        public HamJet.Types.PLETypes.RPMBipolar RPMDemand = new HamJet.Types.PLETypes.RPMBipolar();
        public HamJet.Types.PLETypes.TorqueBipolar TorqueDemand = new HamJet.Types.PLETypes.TorqueBipolar();
        public HamJet.Types.PLETypes.PowerBipolarVeryHigh PowerDemand = new HamJet.Types.PLETypes.PowerBipolarVeryHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ModeMetadata = new FieldMetadata(nameof(Mode), 1, 1, 3, typeof(HamJet.Types.PLETypes.ElectricMachineControlMode));
        public static FieldMetadata RPMDemandMetadata = new FieldMetadata(nameof(RPMDemand), 2, 1, 16, typeof(HamJet.Types.PLETypes.RPMBipolar));
        public static FieldMetadata TorqueDemandMetadata = new FieldMetadata(nameof(TorqueDemand), 3, 1, 16, typeof(HamJet.Types.PLETypes.TorqueBipolar));
        public static FieldMetadata PowerDemandMetadata = new FieldMetadata(nameof(PowerDemand), 4, 1, 16, typeof(HamJet.Types.PLETypes.PowerBipolarVeryHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ModeMetadata,
            RPMDemandMetadata,
            TorqueDemandMetadata,
            PowerDemandMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineDemand(HamJet.Types.PLETypes.ElectricMachineControlMode mode, HamJet.Types.PLETypes.RPMBipolar rpmdemand, HamJet.Types.PLETypes.TorqueBipolar torquedemand, HamJet.Types.PLETypes.PowerBipolarVeryHigh powerdemand)
        {
            
            this.Mode = mode;
            this.RPMDemand = rpmdemand;
            this.TorqueDemand = torquedemand;
            this.PowerDemand = powerdemand;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Mode=" + Mode.ToString()
                     + " " +
                    "RPMDemand=" + RPMDemand.ToString()
                     + " " +
                    "TorqueDemand=" + TorqueDemand.ToString()
                     + " " +
                    "PowerDemand=" + PowerDemand.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricMachineDemand; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                Mode.PackInto( packer );

                RPMDemand.PackInto( packer );

                TorqueDemand.PackInto( packer );

                PowerDemand.PackInto( packer );

                // 5 bit fill
                packer.Add( 0xFFFFFFFFu, 5 );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Mode.UnpackFrom( unpacker );

            RPMDemand.UnpackFrom( unpacker );

            TorqueDemand.UnpackFrom( unpacker );

            PowerDemand.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Mode):
                    value = this.Mode;
                    break;
                case nameof(this.RPMDemand):
                    value = this.RPMDemand;
                    break;
                case nameof(this.TorqueDemand):
                    value = this.TorqueDemand;
                    break;
                case nameof(this.PowerDemand):
                    value = this.PowerDemand;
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
                    this.Mode = (HamJet.Types.PLETypes.ElectricMachineControlMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.RPMDemand = (HamJet.Types.PLETypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TorqueDemand = (HamJet.Types.PLETypes.TorqueBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PowerDemand = (HamJet.Types.PLETypes.PowerBipolarVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff84
    //////////////////////////////////////////////////////////////////////////////
    public class EngineFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.RPM Droop = new HamJet.Types.PLETypes.RPM();
        public HamJet.Types.PLETypes.PowerBipolarVeryHigh LoadPower = new HamJet.Types.PLETypes.PowerBipolarVeryHigh();
        public HamJet.Types.HJTypes.SignalBipolar LoadPercent = new HamJet.Types.HJTypes.SignalBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DroopMetadata = new FieldMetadata(nameof(Droop), 1, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata LoadPowerMetadata = new FieldMetadata(nameof(LoadPower), 2, 1, 16, typeof(HamJet.Types.PLETypes.PowerBipolarVeryHigh));
        public static FieldMetadata LoadPercentMetadata = new FieldMetadata(nameof(LoadPercent), 3, 1, 16, typeof(HamJet.Types.HJTypes.SignalBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DroopMetadata,
            LoadPowerMetadata,
            LoadPercentMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineFeedback(HamJet.Types.PLETypes.RPM droop, HamJet.Types.PLETypes.PowerBipolarVeryHigh loadpower, HamJet.Types.HJTypes.SignalBipolar loadpercent)
        {
            
            this.Droop = droop;
            this.LoadPower = loadpower;
            this.LoadPercent = loadpercent;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Droop=" + Droop.ToString()
                     + " " +
                    "LoadPower=" + LoadPower.ToString()
                     + " " +
                    "LoadPercent=" + LoadPercent.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineFeedback; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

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

                Droop.PackInto( packer );

                LoadPower.PackInto( packer );

                LoadPercent.PackInto( packer );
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

            Droop.UnpackFrom( unpacker );

            LoadPower.UnpackFrom( unpacker );

            LoadPercent.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Droop):
                    value = this.Droop;
                    break;
                case nameof(this.LoadPower):
                    value = this.LoadPower;
                    break;
                case nameof(this.LoadPercent):
                    value = this.LoadPercent;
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
                    this.Droop = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LoadPower = (HamJet.Types.PLETypes.PowerBipolarVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.LoadPercent = (HamJet.Types.HJTypes.SignalBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  NOTE - The Battery is Emulated (or simulated) outside of the PLE (as of right now),
    //  but the PLE does need to know so it can simulate the Electric Machine Feedback.: 0xff85
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.PowerBipolarVeryHigh AvailableDischargePower = new HamJet.Types.PLETypes.PowerBipolarVeryHigh();
        public HamJet.Types.PLETypes.PowerBipolarVeryHigh AvailableChargePower = new HamJet.Types.PLETypes.PowerBipolarVeryHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AvailableDischargePowerMetadata = new FieldMetadata(nameof(AvailableDischargePower), 1, 1, 16, typeof(HamJet.Types.PLETypes.PowerBipolarVeryHigh));
        public static FieldMetadata AvailableChargePowerMetadata = new FieldMetadata(nameof(AvailableChargePower), 2, 1, 16, typeof(HamJet.Types.PLETypes.PowerBipolarVeryHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AvailableDischargePowerMetadata,
            AvailableChargePowerMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryStatus(HamJet.Types.PLETypes.PowerBipolarVeryHigh availabledischargepower, HamJet.Types.PLETypes.PowerBipolarVeryHigh availablechargepower)
        {
            
            this.AvailableDischargePower = availabledischargepower;
            this.AvailableChargePower = availablechargepower;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "AvailableDischargePower=" + AvailableDischargePower.ToString()
                     + " " +
                    "AvailableChargePower=" + AvailableChargePower.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryStatus; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (4); }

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

                AvailableDischargePower.PackInto( packer );

                AvailableChargePower.PackInto( packer );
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
            if ( bufferLength < 4 )
            {
                // Fail - message too small!
                return false;
            }

            AvailableDischargePower.UnpackFrom( unpacker );

            AvailableChargePower.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.AvailableDischargePower):
                    value = this.AvailableDischargePower;
                    break;
                case nameof(this.AvailableChargePower):
                    value = this.AvailableChargePower;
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
                    this.AvailableDischargePower = (HamJet.Types.PLETypes.PowerBipolarVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.AvailableChargePower = (HamJet.Types.PLETypes.PowerBipolarVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff86
    //////////////////////////////////////////////////////////////////////////////
    public class JetFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.RPMBipolar JetShaftRPM = new HamJet.Types.PLETypes.RPMBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata JetShaftRPMMetadata = new FieldMetadata(nameof(JetShaftRPM), 1, 1, 16, typeof(HamJet.Types.PLETypes.RPMBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            JetShaftRPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetFeedback(HamJet.Types.PLETypes.RPMBipolar jetshaftrpm)
        {
            
            this.JetShaftRPM = jetshaftrpm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "JetShaftRPM=" + JetShaftRPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetFeedback; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (2); }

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

                JetShaftRPM.PackInto( packer );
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
            if ( bufferLength < 2 )
            {
                // Fail - message too small!
                return false;
            }

            JetShaftRPM.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.JetShaftRPM):
                    value = this.JetShaftRPM;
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
                    this.JetShaftRPM = (HamJet.Types.PLETypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff87
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimAxisStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AxisID Instance = new HamJet.Types.PLETypes.AxisID();
        public HamJet.Types.PLETypes.VoltageLow FeedbackA = new HamJet.Types.PLETypes.VoltageLow();
        public HamJet.Types.PLETypes.VoltageLow FeedbackB = new HamJet.Types.PLETypes.VoltageLow();
        public HamJet.Types.PLETypes.CurrentBipolarShort ValveACurrent = new HamJet.Types.PLETypes.CurrentBipolarShort();
        public HamJet.Types.PLETypes.CurrentBipolarShort ValveBCurrent = new HamJet.Types.PLETypes.CurrentBipolarShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InstanceMetadata = new FieldMetadata(nameof(Instance), 1, 1, 8, typeof(HamJet.Types.PLETypes.AxisID));
        public static FieldMetadata FeedbackAMetadata = new FieldMetadata(nameof(FeedbackA), 2, 1, 16, typeof(HamJet.Types.PLETypes.VoltageLow));
        public static FieldMetadata FeedbackBMetadata = new FieldMetadata(nameof(FeedbackB), 3, 1, 16, typeof(HamJet.Types.PLETypes.VoltageLow));
        public static FieldMetadata ValveACurrentMetadata = new FieldMetadata(nameof(ValveACurrent), 4, 1, 8, typeof(HamJet.Types.PLETypes.CurrentBipolarShort));
        public static FieldMetadata ValveBCurrentMetadata = new FieldMetadata(nameof(ValveBCurrent), 5, 1, 8, typeof(HamJet.Types.PLETypes.CurrentBipolarShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InstanceMetadata,
            FeedbackAMetadata,
            FeedbackBMetadata,
            ValveACurrentMetadata,
            ValveBCurrentMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimAxisStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimAxisStatus(HamJet.Types.PLETypes.AxisID instance, HamJet.Types.PLETypes.VoltageLow feedbacka, HamJet.Types.PLETypes.VoltageLow feedbackb, HamJet.Types.PLETypes.CurrentBipolarShort valveacurrent, HamJet.Types.PLETypes.CurrentBipolarShort valvebcurrent)
        {
            
            this.Instance = instance;
            this.FeedbackA = feedbacka;
            this.FeedbackB = feedbackb;
            this.ValveACurrent = valveacurrent;
            this.ValveBCurrent = valvebcurrent;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Instance=" + Instance.ToString()
                     + " " +
                    "FeedbackA=" + FeedbackA.ToString()
                     + " " +
                    "FeedbackB=" + FeedbackB.ToString()
                     + " " +
                    "ValveACurrent=" + ValveACurrent.ToString()
                     + " " +
                    "ValveBCurrent=" + ValveBCurrent.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimAxisStatus; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                Instance.PackInto( packer );

                FeedbackA.PackInto( packer );

                FeedbackB.PackInto( packer );

                ValveACurrent.PackInto( packer );

                ValveBCurrent.PackInto( packer );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Instance.UnpackFrom( unpacker );

            FeedbackA.UnpackFrom( unpacker );

            FeedbackB.UnpackFrom( unpacker );

            ValveACurrent.UnpackFrom( unpacker );

            ValveBCurrent.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Instance):
                    value = this.Instance;
                    break;
                case nameof(this.FeedbackA):
                    value = this.FeedbackA;
                    break;
                case nameof(this.FeedbackB):
                    value = this.FeedbackB;
                    break;
                case nameof(this.ValveACurrent):
                    value = this.ValveACurrent;
                    break;
                case nameof(this.ValveBCurrent):
                    value = this.ValveBCurrent;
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
                    this.Instance = (HamJet.Types.PLETypes.AxisID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.FeedbackA = (HamJet.Types.PLETypes.VoltageLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.FeedbackB = (HamJet.Types.PLETypes.VoltageLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.ValveACurrent = (HamJet.Types.PLETypes.CurrentBipolarShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ValveBCurrent = (HamJet.Types.PLETypes.CurrentBipolarShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff88
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimTransmissionStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.CurrentBipolarShort ReverseCurrent = new HamJet.Types.PLETypes.CurrentBipolarShort();
        public HamJet.Types.PLETypes.CurrentBipolarShort NeutralCurrent = new HamJet.Types.PLETypes.CurrentBipolarShort();
        public HamJet.Types.PLETypes.CurrentBipolarShort DriveCurrent = new HamJet.Types.PLETypes.CurrentBipolarShort();
        public HamJet.Types.PLETypes.RPM RPM = new HamJet.Types.PLETypes.RPM();
        public bool ReverseFeedback = new bool();
        public bool NeutralFeedback = new bool();
        public bool DriveFeedback = new bool();
        public bool ShaftBrakeEngaged = false;
        public bool ShaftBrakeFailed = false;
        public bool ShaftBrakeInhibibited = false;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ReverseCurrentMetadata = new FieldMetadata(nameof(ReverseCurrent), 1, 1, 8, typeof(HamJet.Types.PLETypes.CurrentBipolarShort));
        public static FieldMetadata NeutralCurrentMetadata = new FieldMetadata(nameof(NeutralCurrent), 2, 1, 8, typeof(HamJet.Types.PLETypes.CurrentBipolarShort));
        public static FieldMetadata DriveCurrentMetadata = new FieldMetadata(nameof(DriveCurrent), 3, 1, 8, typeof(HamJet.Types.PLETypes.CurrentBipolarShort));
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 4, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata ReverseFeedbackMetadata = new FieldMetadata(nameof(ReverseFeedback), 5, 1, 1, typeof(bool));
        public static FieldMetadata NeutralFeedbackMetadata = new FieldMetadata(nameof(NeutralFeedback), 6, 1, 1, typeof(bool));
        public static FieldMetadata DriveFeedbackMetadata = new FieldMetadata(nameof(DriveFeedback), 7, 1, 1, typeof(bool));
        public static FieldMetadata ShaftBrakeEngagedMetadata = new FieldMetadata(nameof(ShaftBrakeEngaged), 8, 1, 1, typeof(bool));
        public static FieldMetadata ShaftBrakeFailedMetadata = new FieldMetadata(nameof(ShaftBrakeFailed), 9, 1, 1, typeof(bool));
        public static FieldMetadata ShaftBrakeInhibibitedMetadata = new FieldMetadata(nameof(ShaftBrakeInhibibited), 10, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ReverseCurrentMetadata,
            NeutralCurrentMetadata,
            DriveCurrentMetadata,
            RPMMetadata,
            ReverseFeedbackMetadata,
            NeutralFeedbackMetadata,
            DriveFeedbackMetadata,
            ShaftBrakeEngagedMetadata,
            ShaftBrakeFailedMetadata,
            ShaftBrakeInhibibitedMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimTransmissionStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimTransmissionStatus(HamJet.Types.PLETypes.CurrentBipolarShort reversecurrent, HamJet.Types.PLETypes.CurrentBipolarShort neutralcurrent, HamJet.Types.PLETypes.CurrentBipolarShort drivecurrent, HamJet.Types.PLETypes.RPM rpm, bool reversefeedback, bool neutralfeedback, bool drivefeedback, bool shaftbrakeengaged, bool shaftbrakefailed, bool shaftbrakeinhibibited)
        {
            
            this.ReverseCurrent = reversecurrent;
            this.NeutralCurrent = neutralcurrent;
            this.DriveCurrent = drivecurrent;
            this.RPM = rpm;
            this.ReverseFeedback = reversefeedback;
            this.NeutralFeedback = neutralfeedback;
            this.DriveFeedback = drivefeedback;
            this.ShaftBrakeEngaged = shaftbrakeengaged;
            this.ShaftBrakeFailed = shaftbrakefailed;
            this.ShaftBrakeInhibibited = shaftbrakeinhibibited;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ReverseCurrent=" + ReverseCurrent.ToString()
                     + " " +
                    "NeutralCurrent=" + NeutralCurrent.ToString()
                     + " " +
                    "DriveCurrent=" + DriveCurrent.ToString()
                     + " " +
                    "RPM=" + RPM.ToString()
                     + " " +
                    "ReverseFeedback=" + ReverseFeedback.ToString()
                     + " " +
                    "NeutralFeedback=" + NeutralFeedback.ToString()
                     + " " +
                    "DriveFeedback=" + DriveFeedback.ToString()
                     + " " +
                    "ShaftBrakeEngaged=" + ShaftBrakeEngaged.ToString()
                     + " " +
                    "ShaftBrakeFailed=" + ShaftBrakeFailed.ToString()
                     + " " +
                    "ShaftBrakeInhibibited=" + ShaftBrakeInhibibited.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimTransmissionStatus; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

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

                ReverseCurrent.PackInto( packer );

                NeutralCurrent.PackInto( packer );

                DriveCurrent.PackInto( packer );

                RPM.PackInto( packer );

                ReverseFeedback.PackInto( 1, packer );

                NeutralFeedback.PackInto( 1, packer );

                DriveFeedback.PackInto( 1, packer );

                //
                // Extension. 2024-ShaftBrake

                ShaftBrakeEngaged.PackInto( 1, packer );

                ShaftBrakeFailed.PackInto( 1, packer );

                ShaftBrakeInhibibited.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0xFFFFFFFFu, 2 );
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

            ReverseCurrent.UnpackFrom( unpacker );

            NeutralCurrent.UnpackFrom( unpacker );

            DriveCurrent.UnpackFrom( unpacker );

            RPM.UnpackFrom( unpacker );

            ReverseFeedback.UnpackFrom( 1, unpacker );

            NeutralFeedback.UnpackFrom( 1, unpacker );

            DriveFeedback.UnpackFrom( 1, unpacker );

            if ( bufferLength < 6 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. 2024-ShaftBrake
            //

            ShaftBrakeEngaged.UnpackFrom( 1, unpacker );

            ShaftBrakeFailed.UnpackFrom( 1, unpacker );

            ShaftBrakeInhibibited.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ReverseCurrent):
                    value = this.ReverseCurrent;
                    break;
                case nameof(this.NeutralCurrent):
                    value = this.NeutralCurrent;
                    break;
                case nameof(this.DriveCurrent):
                    value = this.DriveCurrent;
                    break;
                case nameof(this.RPM):
                    value = this.RPM;
                    break;
                case nameof(this.ReverseFeedback):
                    value = this.ReverseFeedback;
                    break;
                case nameof(this.NeutralFeedback):
                    value = this.NeutralFeedback;
                    break;
                case nameof(this.DriveFeedback):
                    value = this.DriveFeedback;
                    break;
                case nameof(this.ShaftBrakeEngaged):
                    value = this.ShaftBrakeEngaged;
                    break;
                case nameof(this.ShaftBrakeFailed):
                    value = this.ShaftBrakeFailed;
                    break;
                case nameof(this.ShaftBrakeInhibibited):
                    value = this.ShaftBrakeInhibibited;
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
                    this.ReverseCurrent = (HamJet.Types.PLETypes.CurrentBipolarShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.NeutralCurrent = (HamJet.Types.PLETypes.CurrentBipolarShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.DriveCurrent = (HamJet.Types.PLETypes.CurrentBipolarShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.RPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ReverseFeedback = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.NeutralFeedback = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DriveFeedback = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.ShaftBrakeEngaged = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.ShaftBrakeFailed = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.ShaftBrakeInhibibited = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff89
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimEngineStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.RPM RPM = new HamJet.Types.PLETypes.RPM();
        public bool IgnitionPower = new bool();
        public bool IgnitionStarter = new bool();
        public bool ECUEnabled = new bool();
        public HamJet.Types.PLETypes.ThrottleDemandType SelectedThrottle = new HamJet.Types.PLETypes.ThrottleDemandType();
        public HamJet.Types.HJTypes.PercentageShortBipolar ThrottleLocal = new HamJet.Types.HJTypes.PercentageShortBipolar();
        public HamJet.Types.PLETypes.VoltageShort InputInc = new HamJet.Types.PLETypes.VoltageShort();
        public HamJet.Types.PLETypes.VoltageShort InputDec = new HamJet.Types.PLETypes.VoltageShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 1, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata IgnitionPowerMetadata = new FieldMetadata(nameof(IgnitionPower), 2, 1, 1, typeof(bool));
        public static FieldMetadata IgnitionStarterMetadata = new FieldMetadata(nameof(IgnitionStarter), 3, 1, 1, typeof(bool));
        public static FieldMetadata ECUEnabledMetadata = new FieldMetadata(nameof(ECUEnabled), 4, 1, 1, typeof(bool));
        public static FieldMetadata SelectedThrottleMetadata = new FieldMetadata(nameof(SelectedThrottle), 5, 1, 4, typeof(HamJet.Types.PLETypes.ThrottleDemandType));
        public static FieldMetadata ThrottleLocalMetadata = new FieldMetadata(nameof(ThrottleLocal), 6, 1, 8, typeof(HamJet.Types.HJTypes.PercentageShortBipolar));
        public static FieldMetadata InputIncMetadata = new FieldMetadata(nameof(InputInc), 7, 1, 8, typeof(HamJet.Types.PLETypes.VoltageShort));
        public static FieldMetadata InputDecMetadata = new FieldMetadata(nameof(InputDec), 8, 1, 8, typeof(HamJet.Types.PLETypes.VoltageShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            RPMMetadata,
            IgnitionPowerMetadata,
            IgnitionStarterMetadata,
            ECUEnabledMetadata,
            SelectedThrottleMetadata,
            ThrottleLocalMetadata,
            InputIncMetadata,
            InputDecMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimEngineStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimEngineStatus(HamJet.Types.PLETypes.RPM rpm, bool ignitionpower, bool ignitionstarter, bool ecuenabled, HamJet.Types.PLETypes.ThrottleDemandType selectedthrottle, HamJet.Types.HJTypes.PercentageShortBipolar throttlelocal, HamJet.Types.PLETypes.VoltageShort inputinc, HamJet.Types.PLETypes.VoltageShort inputdec)
        {
            
            this.RPM = rpm;
            this.IgnitionPower = ignitionpower;
            this.IgnitionStarter = ignitionstarter;
            this.ECUEnabled = ecuenabled;
            this.SelectedThrottle = selectedthrottle;
            this.ThrottleLocal = throttlelocal;
            this.InputInc = inputinc;
            this.InputDec = inputdec;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "RPM=" + RPM.ToString()
                     + " " +
                    "IgnitionPower=" + IgnitionPower.ToString()
                     + " " +
                    "IgnitionStarter=" + IgnitionStarter.ToString()
                     + " " +
                    "ECUEnabled=" + ECUEnabled.ToString()
                     + " " +
                    "SelectedThrottle=" + SelectedThrottle.ToString()
                     + " " +
                    "ThrottleLocal=" + ThrottleLocal.ToString()
                     + " " +
                    "InputInc=" + InputInc.ToString()
                     + " " +
                    "InputDec=" + InputDec.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimEngineStatus; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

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

                RPM.PackInto( packer );

                IgnitionPower.PackInto( 1, packer );

                IgnitionStarter.PackInto( 1, packer );

                ECUEnabled.PackInto( 1, packer );

                SelectedThrottle.PackInto( packer );

                ThrottleLocal.PackInto( packer );

                InputInc.PackInto( packer );

                InputDec.PackInto( packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );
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

            RPM.UnpackFrom( unpacker );

            IgnitionPower.UnpackFrom( 1, unpacker );

            IgnitionStarter.UnpackFrom( 1, unpacker );

            ECUEnabled.UnpackFrom( 1, unpacker );

            SelectedThrottle.UnpackFrom( unpacker );

            ThrottleLocal.UnpackFrom( unpacker );

            InputInc.UnpackFrom( unpacker );

            InputDec.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.RPM):
                    value = this.RPM;
                    break;
                case nameof(this.IgnitionPower):
                    value = this.IgnitionPower;
                    break;
                case nameof(this.IgnitionStarter):
                    value = this.IgnitionStarter;
                    break;
                case nameof(this.ECUEnabled):
                    value = this.ECUEnabled;
                    break;
                case nameof(this.SelectedThrottle):
                    value = this.SelectedThrottle;
                    break;
                case nameof(this.ThrottleLocal):
                    value = this.ThrottleLocal;
                    break;
                case nameof(this.InputInc):
                    value = this.InputInc;
                    break;
                case nameof(this.InputDec):
                    value = this.InputDec;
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
                    this.RPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.IgnitionPower = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.IgnitionStarter = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.ECUEnabled = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.SelectedThrottle = (HamJet.Types.PLETypes.ThrottleDemandType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.ThrottleLocal = (HamJet.Types.HJTypes.PercentageShortBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.InputInc = (HamJet.Types.PLETypes.VoltageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.InputDec = (HamJet.Types.PLETypes.VoltageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff8a
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimEngineInputsStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.Current InputmA = new HamJet.Types.HJTypes.Current();
        public HamJet.Types.HJTypes.Voltage InputVolts = new HamJet.Types.HJTypes.Voltage();
        public HamJet.Types.HJTypes.Frequency InputFreq = new HamJet.Types.HJTypes.Frequency();
        public HamJet.Types.HJTypes.PercentageShort InputPWM = new HamJet.Types.HJTypes.PercentageShort();
        public HamJet.Types.HJTypes.PercentageShort Demand = new HamJet.Types.HJTypes.PercentageShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InputmAMetadata = new FieldMetadata(nameof(InputmA), 1, 1, 16, typeof(HamJet.Types.HJTypes.Current));
        public static FieldMetadata InputVoltsMetadata = new FieldMetadata(nameof(InputVolts), 2, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata InputFreqMetadata = new FieldMetadata(nameof(InputFreq), 3, 1, 16, typeof(HamJet.Types.HJTypes.Frequency));
        public static FieldMetadata InputPWMMetadata = new FieldMetadata(nameof(InputPWM), 4, 1, 8, typeof(HamJet.Types.HJTypes.PercentageShort));
        public static FieldMetadata DemandMetadata = new FieldMetadata(nameof(Demand), 5, 1, 8, typeof(HamJet.Types.HJTypes.PercentageShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InputmAMetadata,
            InputVoltsMetadata,
            InputFreqMetadata,
            InputPWMMetadata,
            DemandMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimEngineInputsStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimEngineInputsStatus(HamJet.Types.HJTypes.Current inputma, HamJet.Types.HJTypes.Voltage inputvolts, HamJet.Types.HJTypes.Frequency inputfreq, HamJet.Types.HJTypes.PercentageShort inputpwm, HamJet.Types.HJTypes.PercentageShort demand)
        {
            
            this.InputmA = inputma;
            this.InputVolts = inputvolts;
            this.InputFreq = inputfreq;
            this.InputPWM = inputpwm;
            this.Demand = demand;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InputmA=" + InputmA.ToString()
                     + " " +
                    "InputVolts=" + InputVolts.ToString()
                     + " " +
                    "InputFreq=" + InputFreq.ToString()
                     + " " +
                    "InputPWM=" + InputPWM.ToString()
                     + " " +
                    "Demand=" + Demand.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimEngineInputsStatus; }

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

                InputmA.PackInto( packer );

                InputVolts.PackInto( packer );

                InputFreq.PackInto( packer );

                InputPWM.PackInto( packer );

                //
                // Extension. 2026-PLEv2

                Demand.PackInto( packer );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            InputmA.UnpackFrom( unpacker );

            InputVolts.UnpackFrom( unpacker );

            InputFreq.UnpackFrom( unpacker );

            InputPWM.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. 2026-PLEv2
            //

            Demand.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.InputmA):
                    value = this.InputmA;
                    break;
                case nameof(this.InputVolts):
                    value = this.InputVolts;
                    break;
                case nameof(this.InputFreq):
                    value = this.InputFreq;
                    break;
                case nameof(this.InputPWM):
                    value = this.InputPWM;
                    break;
                case nameof(this.Demand):
                    value = this.Demand;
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
                    this.InputmA = (HamJet.Types.HJTypes.Current)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.InputVolts = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.InputFreq = (HamJet.Types.HJTypes.Frequency)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InputPWM = (HamJet.Types.HJTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Demand = (HamJet.Types.HJTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff8b
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimBearingStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.Volume Level = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.VoltageLowShort LevelVoltage = new HamJet.Types.PLETypes.VoltageLowShort();
        public HamJet.Types.HJTypes.PressureShort Pressure = new HamJet.Types.HJTypes.PressureShort();
        public HamJet.Types.PLETypes.VoltageLowShort PressureVoltage = new HamJet.Types.PLETypes.VoltageLowShort();
        public HamJet.Types.HJTypes.TemperatureBipolarShortish Temperature = new HamJet.Types.HJTypes.TemperatureBipolarShortish();
        public HamJet.Types.PLETypes.VoltageLowShort TemperatureVoltage = new HamJet.Types.PLETypes.VoltageLowShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LevelMetadata = new FieldMetadata(nameof(Level), 1, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata LevelVoltageMetadata = new FieldMetadata(nameof(LevelVoltage), 2, 1, 8, typeof(HamJet.Types.PLETypes.VoltageLowShort));
        public static FieldMetadata PressureMetadata = new FieldMetadata(nameof(Pressure), 3, 1, 8, typeof(HamJet.Types.HJTypes.PressureShort));
        public static FieldMetadata PressureVoltageMetadata = new FieldMetadata(nameof(PressureVoltage), 4, 1, 8, typeof(HamJet.Types.PLETypes.VoltageLowShort));
        public static FieldMetadata TemperatureMetadata = new FieldMetadata(nameof(Temperature), 5, 1, 9, typeof(HamJet.Types.HJTypes.TemperatureBipolarShortish));
        public static FieldMetadata TemperatureVoltageMetadata = new FieldMetadata(nameof(TemperatureVoltage), 6, 1, 8, typeof(HamJet.Types.PLETypes.VoltageLowShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LevelMetadata,
            LevelVoltageMetadata,
            PressureMetadata,
            PressureVoltageMetadata,
            TemperatureMetadata,
            TemperatureVoltageMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimBearingStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimBearingStatus(HamJet.Types.PLETypes.Volume level, HamJet.Types.PLETypes.VoltageLowShort levelvoltage, HamJet.Types.HJTypes.PressureShort pressure, HamJet.Types.PLETypes.VoltageLowShort pressurevoltage, HamJet.Types.HJTypes.TemperatureBipolarShortish temperature, HamJet.Types.PLETypes.VoltageLowShort temperaturevoltage)
        {
            
            this.Level = level;
            this.LevelVoltage = levelvoltage;
            this.Pressure = pressure;
            this.PressureVoltage = pressurevoltage;
            this.Temperature = temperature;
            this.TemperatureVoltage = temperaturevoltage;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Level=" + Level.ToString()
                     + " " +
                    "LevelVoltage=" + LevelVoltage.ToString()
                     + " " +
                    "Pressure=" + Pressure.ToString()
                     + " " +
                    "PressureVoltage=" + PressureVoltage.ToString()
                     + " " +
                    "Temperature=" + Temperature.ToString()
                     + " " +
                    "TemperatureVoltage=" + TemperatureVoltage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimBearingStatus; }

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

                Level.PackInto( packer );

                LevelVoltage.PackInto( packer );

                Pressure.PackInto( packer );

                PressureVoltage.PackInto( packer );

                Temperature.PackInto( packer );

                TemperatureVoltage.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            Level.UnpackFrom( unpacker );

            LevelVoltage.UnpackFrom( unpacker );

            Pressure.UnpackFrom( unpacker );

            PressureVoltage.UnpackFrom( unpacker );

            Temperature.UnpackFrom( unpacker );

            TemperatureVoltage.UnpackFrom( unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Level):
                    value = this.Level;
                    break;
                case nameof(this.LevelVoltage):
                    value = this.LevelVoltage;
                    break;
                case nameof(this.Pressure):
                    value = this.Pressure;
                    break;
                case nameof(this.PressureVoltage):
                    value = this.PressureVoltage;
                    break;
                case nameof(this.Temperature):
                    value = this.Temperature;
                    break;
                case nameof(this.TemperatureVoltage):
                    value = this.TemperatureVoltage;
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
                    this.Level = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LevelVoltage = (HamJet.Types.PLETypes.VoltageLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Pressure = (HamJet.Types.HJTypes.PressureShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PressureVoltage = (HamJet.Types.PLETypes.VoltageLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Temperature = (HamJet.Types.HJTypes.TemperatureBipolarShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.TemperatureVoltage = (HamJet.Types.PLETypes.VoltageLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff8c
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimJHPUStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.Volume Level = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.VoltageLowShort LevelVoltage = new HamJet.Types.PLETypes.VoltageLowShort();
        public HamJet.Types.HJTypes.PressureShort Pressure = new HamJet.Types.HJTypes.PressureShort();
        public HamJet.Types.PLETypes.Current4to20mAShort PressureCurrent = new HamJet.Types.PLETypes.Current4to20mAShort();
        public HamJet.Types.HJTypes.TemperatureBipolarShortish Temperature = new HamJet.Types.HJTypes.TemperatureBipolarShortish();
        public HamJet.Types.PLETypes.VoltageLowShort TemperatureVoltage = new HamJet.Types.PLETypes.VoltageLowShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LevelMetadata = new FieldMetadata(nameof(Level), 1, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata LevelVoltageMetadata = new FieldMetadata(nameof(LevelVoltage), 2, 1, 8, typeof(HamJet.Types.PLETypes.VoltageLowShort));
        public static FieldMetadata PressureMetadata = new FieldMetadata(nameof(Pressure), 3, 1, 8, typeof(HamJet.Types.HJTypes.PressureShort));
        public static FieldMetadata PressureCurrentMetadata = new FieldMetadata(nameof(PressureCurrent), 4, 1, 8, typeof(HamJet.Types.PLETypes.Current4to20mAShort));
        public static FieldMetadata TemperatureMetadata = new FieldMetadata(nameof(Temperature), 5, 1, 9, typeof(HamJet.Types.HJTypes.TemperatureBipolarShortish));
        public static FieldMetadata TemperatureVoltageMetadata = new FieldMetadata(nameof(TemperatureVoltage), 6, 1, 8, typeof(HamJet.Types.PLETypes.VoltageLowShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LevelMetadata,
            LevelVoltageMetadata,
            PressureMetadata,
            PressureCurrentMetadata,
            TemperatureMetadata,
            TemperatureVoltageMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimJHPUStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimJHPUStatus(HamJet.Types.PLETypes.Volume level, HamJet.Types.PLETypes.VoltageLowShort levelvoltage, HamJet.Types.HJTypes.PressureShort pressure, HamJet.Types.PLETypes.Current4to20mAShort pressurecurrent, HamJet.Types.HJTypes.TemperatureBipolarShortish temperature, HamJet.Types.PLETypes.VoltageLowShort temperaturevoltage)
        {
            
            this.Level = level;
            this.LevelVoltage = levelvoltage;
            this.Pressure = pressure;
            this.PressureCurrent = pressurecurrent;
            this.Temperature = temperature;
            this.TemperatureVoltage = temperaturevoltage;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Level=" + Level.ToString()
                     + " " +
                    "LevelVoltage=" + LevelVoltage.ToString()
                     + " " +
                    "Pressure=" + Pressure.ToString()
                     + " " +
                    "PressureCurrent=" + PressureCurrent.ToString()
                     + " " +
                    "Temperature=" + Temperature.ToString()
                     + " " +
                    "TemperatureVoltage=" + TemperatureVoltage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimJHPUStatus; }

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

                Level.PackInto( packer );

                LevelVoltage.PackInto( packer );

                Pressure.PackInto( packer );

                PressureCurrent.PackInto( packer );

                Temperature.PackInto( packer );

                TemperatureVoltage.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            Level.UnpackFrom( unpacker );

            LevelVoltage.UnpackFrom( unpacker );

            Pressure.UnpackFrom( unpacker );

            PressureCurrent.UnpackFrom( unpacker );

            Temperature.UnpackFrom( unpacker );

            TemperatureVoltage.UnpackFrom( unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Level):
                    value = this.Level;
                    break;
                case nameof(this.LevelVoltage):
                    value = this.LevelVoltage;
                    break;
                case nameof(this.Pressure):
                    value = this.Pressure;
                    break;
                case nameof(this.PressureCurrent):
                    value = this.PressureCurrent;
                    break;
                case nameof(this.Temperature):
                    value = this.Temperature;
                    break;
                case nameof(this.TemperatureVoltage):
                    value = this.TemperatureVoltage;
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
                    this.Level = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LevelVoltage = (HamJet.Types.PLETypes.VoltageLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Pressure = (HamJet.Types.HJTypes.PressureShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PressureCurrent = (HamJet.Types.PLETypes.Current4to20mAShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Temperature = (HamJet.Types.HJTypes.TemperatureBipolarShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.TemperatureVoltage = (HamJet.Types.PLETypes.VoltageLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xffb0
    //////////////////////////////////////////////////////////////////////////////
    public class IdentifyUnit : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte TargetLocation = new byte();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetLocationMetadata = new FieldMetadata(nameof(TargetLocation), 1, 1, 8, typeof(byte));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetLocationMetadata,
        };


        /// Create a new, unfilled parameter group
        public IdentifyUnit()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public IdentifyUnit(byte targetlocation)
        {
            
            this.TargetLocation = targetlocation;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "TargetLocation=" + TargetLocation.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNIdentifyUnit; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1); }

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

                TargetLocation.PackInto( 8, packer );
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

            TargetLocation.UnpackFrom( 8, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.TargetLocation):
                    value = this.TargetLocation;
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
                    this.TargetLocation = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff68
    //////////////////////////////////////////////////////////////////////////////
    public class ECUSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool IsEnabled = new bool();
        public bool RPMInterlockOnly = new bool();
        public HamJet.Types.PLETypes.RPM MaxShiftRPM = new HamJet.Types.PLETypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata IsEnabledMetadata = new FieldMetadata(nameof(IsEnabled), 1, 1, 1, typeof(bool));
        public static FieldMetadata RPMInterlockOnlyMetadata = new FieldMetadata(nameof(RPMInterlockOnly), 2, 1, 1, typeof(bool));
        public static FieldMetadata MaxShiftRPMMetadata = new FieldMetadata(nameof(MaxShiftRPM), 4, 1, 16, typeof(HamJet.Types.PLETypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            IsEnabledMetadata,
            RPMInterlockOnlyMetadata,
            MaxShiftRPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public ECUSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ECUSettings(bool isenabled, bool rpminterlockonly, HamJet.Types.PLETypes.RPM maxshiftrpm)
        {
            
            this.IsEnabled = isenabled;
            this.RPMInterlockOnly = rpminterlockonly;
            this.MaxShiftRPM = maxshiftrpm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "IsEnabled=" + IsEnabled.ToString()
                     + " " +
                    "RPMInterlockOnly=" + RPMInterlockOnly.ToString()
                     + " " +
                    "MaxShiftRPM=" + MaxShiftRPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNECUSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                IsEnabled.PackInto( 1, packer );

                RPMInterlockOnly.PackInto( 1, packer );

                // 6 bit fill
                packer.Add( 0xFFFFFFFFu, 6 );

                MaxShiftRPM.PackInto( packer );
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

            IsEnabled.UnpackFrom( 1, unpacker );

            RPMInterlockOnly.UnpackFrom( 1, unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            MaxShiftRPM.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.IsEnabled):
                    value = this.IsEnabled;
                    break;
                case nameof(this.RPMInterlockOnly):
                    value = this.RPMInterlockOnly;
                    break;
                case nameof(this.MaxShiftRPM):
                    value = this.MaxShiftRPM;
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
                    this.IsEnabled = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.RPMInterlockOnly = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MaxShiftRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff69
    //////////////////////////////////////////////////////////////////////////////
    public class EngineModel : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool AlwaysOn = new bool();
        public HamJet.Types.PLETypes.ThrottleDemandType DemandType = new HamJet.Types.PLETypes.ThrottleDemandType();
        public HamJet.Types.HJTypes.PercentageShortBipolar Deadband = new HamJet.Types.HJTypes.PercentageShortBipolar();
        public HamJet.Types.HJTypes.PercentageShortBipolar Saturation = new HamJet.Types.HJTypes.PercentageShortBipolar();
        public HamJet.Types.PLETypes.RPM StallRPM = new HamJet.Types.PLETypes.RPM();
        public HamJet.Types.PLETypes.RPM IdleRPM = new HamJet.Types.PLETypes.RPM();
        public HamJet.Types.PLETypes.RPM FullRPM = new HamJet.Types.PLETypes.RPM();
        public ushort Tau = new ushort();
        public HamJet.Types.PLETypes.RPMSlewRate SlewRateLimit = new HamJet.Types.PLETypes.RPMSlewRate();
        public HamJet.Types.PLETypes.PercentageFine LocalSetThrottle = new HamJet.Types.PLETypes.PercentageFine();
        public HamJet.Types.HJTypes.Voltage VoltageThrottleMin = 500;
        public HamJet.Types.HJTypes.Voltage VoltageThrottleMax = 4500;
        public HamJet.Types.HJTypes.PercentageUnipolar PWMThrottleMin = new HamJet.Types.HJTypes.PercentageUnipolar( HamJet.Types.HJTypes.PercentageUnipolar.Values.NotFitted );
        public HamJet.Types.HJTypes.PercentageUnipolar PWMThrottleMax = new HamJet.Types.HJTypes.PercentageUnipolar( HamJet.Types.HJTypes.PercentageUnipolar.Values.NotFitted );
        public HamJet.Types.HJTypes.Frequency FrequencyThrottleMin = new HamJet.Types.HJTypes.Frequency( HamJet.Types.HJTypes.Frequency.Values.NotFitted );
        public HamJet.Types.HJTypes.Frequency FrequencyThrottleMax = new HamJet.Types.HJTypes.Frequency( HamJet.Types.HJTypes.Frequency.Values.NotFitted );

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AlwaysOnMetadata = new FieldMetadata(nameof(AlwaysOn), 1, 1, 1, typeof(bool));
        public static FieldMetadata DemandTypeMetadata = new FieldMetadata(nameof(DemandType), 2, 1, 4, typeof(HamJet.Types.PLETypes.ThrottleDemandType));
        public static FieldMetadata DeadbandMetadata = new FieldMetadata(nameof(Deadband), 4, 1, 8, typeof(HamJet.Types.HJTypes.PercentageShortBipolar));
        public static FieldMetadata SaturationMetadata = new FieldMetadata(nameof(Saturation), 5, 1, 8, typeof(HamJet.Types.HJTypes.PercentageShortBipolar));
        public static FieldMetadata StallRPMMetadata = new FieldMetadata(nameof(StallRPM), 6, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata IdleRPMMetadata = new FieldMetadata(nameof(IdleRPM), 7, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata FullRPMMetadata = new FieldMetadata(nameof(FullRPM), 8, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata TauMetadata = new FieldMetadata(nameof(Tau), 9, 1, 16, typeof(ushort));
        public static FieldMetadata SlewRateLimitMetadata = new FieldMetadata(nameof(SlewRateLimit), 10, 1, 16, typeof(HamJet.Types.PLETypes.RPMSlewRate));
        public static FieldMetadata LocalSetThrottleMetadata = new FieldMetadata(nameof(LocalSetThrottle), 11, 1, 16, typeof(HamJet.Types.PLETypes.PercentageFine));
        public static FieldMetadata VoltageThrottleMinMetadata = new FieldMetadata(nameof(VoltageThrottleMin), 12, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata VoltageThrottleMaxMetadata = new FieldMetadata(nameof(VoltageThrottleMax), 13, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata PWMThrottleMinMetadata = new FieldMetadata(nameof(PWMThrottleMin), 14, 1, 15, typeof(HamJet.Types.HJTypes.PercentageUnipolar));
        public static FieldMetadata PWMThrottleMaxMetadata = new FieldMetadata(nameof(PWMThrottleMax), 16, 1, 15, typeof(HamJet.Types.HJTypes.PercentageUnipolar));
        public static FieldMetadata FrequencyThrottleMinMetadata = new FieldMetadata(nameof(FrequencyThrottleMin), 18, 1, 16, typeof(HamJet.Types.HJTypes.Frequency));
        public static FieldMetadata FrequencyThrottleMaxMetadata = new FieldMetadata(nameof(FrequencyThrottleMax), 19, 1, 16, typeof(HamJet.Types.HJTypes.Frequency));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AlwaysOnMetadata,
            DemandTypeMetadata,
            DeadbandMetadata,
            SaturationMetadata,
            StallRPMMetadata,
            IdleRPMMetadata,
            FullRPMMetadata,
            TauMetadata,
            SlewRateLimitMetadata,
            LocalSetThrottleMetadata,
            VoltageThrottleMinMetadata,
            VoltageThrottleMaxMetadata,
            PWMThrottleMinMetadata,
            PWMThrottleMaxMetadata,
            FrequencyThrottleMinMetadata,
            FrequencyThrottleMaxMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineModel()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineModel(bool alwayson, HamJet.Types.PLETypes.ThrottleDemandType demandtype, HamJet.Types.HJTypes.PercentageShortBipolar deadband, HamJet.Types.HJTypes.PercentageShortBipolar saturation, HamJet.Types.PLETypes.RPM stallrpm, HamJet.Types.PLETypes.RPM idlerpm, HamJet.Types.PLETypes.RPM fullrpm, ushort tau, HamJet.Types.PLETypes.RPMSlewRate slewratelimit, HamJet.Types.PLETypes.PercentageFine localsetthrottle, HamJet.Types.HJTypes.Voltage voltagethrottlemin, HamJet.Types.HJTypes.Voltage voltagethrottlemax, HamJet.Types.HJTypes.PercentageUnipolar pwmthrottlemin, HamJet.Types.HJTypes.PercentageUnipolar pwmthrottlemax, HamJet.Types.HJTypes.Frequency frequencythrottlemin, HamJet.Types.HJTypes.Frequency frequencythrottlemax)
        {
            
            this.AlwaysOn = alwayson;
            this.DemandType = demandtype;
            this.Deadband = deadband;
            this.Saturation = saturation;
            this.StallRPM = stallrpm;
            this.IdleRPM = idlerpm;
            this.FullRPM = fullrpm;
            this.Tau = tau;
            this.SlewRateLimit = slewratelimit;
            this.LocalSetThrottle = localsetthrottle;
            this.VoltageThrottleMin = voltagethrottlemin;
            this.VoltageThrottleMax = voltagethrottlemax;
            this.PWMThrottleMin = pwmthrottlemin;
            this.PWMThrottleMax = pwmthrottlemax;
            this.FrequencyThrottleMin = frequencythrottlemin;
            this.FrequencyThrottleMax = frequencythrottlemax;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "AlwaysOn=" + AlwaysOn.ToString()
                     + " " +
                    "DemandType=" + DemandType.ToString()
                     + " " +
                    "Deadband=" + Deadband.ToString()
                     + " " +
                    "Saturation=" + Saturation.ToString()
                     + " " +
                    "StallRPM=" + StallRPM.ToString()
                     + " " +
                    "IdleRPM=" + IdleRPM.ToString()
                     + " " +
                    "FullRPM=" + FullRPM.ToString()
                     + " " +
                    "Tau=" + Tau.ToString()
                     + " " +
                    "SlewRateLimit=" + SlewRateLimit.ToString()
                     + " " +
                    "LocalSetThrottle=" + LocalSetThrottle.ToString()
                     + " " +
                    "VoltageThrottleMin=" + VoltageThrottleMin.ToString()
                     + " " +
                    "VoltageThrottleMax=" + VoltageThrottleMax.ToString()
                     + " " +
                    "PWMThrottleMin=" + PWMThrottleMin.ToString()
                     + " " +
                    "PWMThrottleMax=" + PWMThrottleMax.ToString()
                     + " " +
                    "FrequencyThrottleMin=" + FrequencyThrottleMin.ToString()
                     + " " +
                    "FrequencyThrottleMax=" + FrequencyThrottleMax.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineModel; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (27); }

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

                AlwaysOn.PackInto( 1, packer );

                DemandType.PackInto( packer );

                // 3 bit fill
                packer.Add( 0xFFFFFFFFu, 3 );

                Deadband.PackInto( packer );

                Saturation.PackInto( packer );

                StallRPM.PackInto( packer );

                IdleRPM.PackInto( packer );

                FullRPM.PackInto( packer );

                Tau.PackInto( 16, packer );

                SlewRateLimit.PackInto( packer );

                LocalSetThrottle.PackInto( packer );

                VoltageThrottleMin.PackInto( packer );

                VoltageThrottleMax.PackInto( packer );

                //
                // Extension. 2026-PLEv2

                PWMThrottleMin.PackInto( packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );

                PWMThrottleMax.PackInto( packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );

                FrequencyThrottleMin.PackInto( packer );

                FrequencyThrottleMax.PackInto( packer );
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
            if ( bufferLength < 19 )
            {
                // Fail - message too small!
                return false;
            }

            AlwaysOn.UnpackFrom( 1, unpacker );

            DemandType.UnpackFrom( unpacker );

            // 3 bit fill
            unpacker.Skip(3);

            Deadband.UnpackFrom( unpacker );

            Saturation.UnpackFrom( unpacker );

            StallRPM.UnpackFrom( unpacker );

            IdleRPM.UnpackFrom( unpacker );

            FullRPM.UnpackFrom( unpacker );

            Tau.UnpackFrom( 16, unpacker );

            SlewRateLimit.UnpackFrom( unpacker );

            LocalSetThrottle.UnpackFrom( unpacker );

            VoltageThrottleMin.UnpackFrom( unpacker );

            VoltageThrottleMax.UnpackFrom( unpacker );

            if ( bufferLength < 27 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. 2026-PLEv2
            //

            PWMThrottleMin.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            PWMThrottleMax.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            FrequencyThrottleMin.UnpackFrom( unpacker );

            FrequencyThrottleMax.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.AlwaysOn):
                    value = this.AlwaysOn;
                    break;
                case nameof(this.DemandType):
                    value = this.DemandType;
                    break;
                case nameof(this.Deadband):
                    value = this.Deadband;
                    break;
                case nameof(this.Saturation):
                    value = this.Saturation;
                    break;
                case nameof(this.StallRPM):
                    value = this.StallRPM;
                    break;
                case nameof(this.IdleRPM):
                    value = this.IdleRPM;
                    break;
                case nameof(this.FullRPM):
                    value = this.FullRPM;
                    break;
                case nameof(this.Tau):
                    value = this.Tau;
                    break;
                case nameof(this.SlewRateLimit):
                    value = this.SlewRateLimit;
                    break;
                case nameof(this.LocalSetThrottle):
                    value = this.LocalSetThrottle;
                    break;
                case nameof(this.VoltageThrottleMin):
                    value = this.VoltageThrottleMin;
                    break;
                case nameof(this.VoltageThrottleMax):
                    value = this.VoltageThrottleMax;
                    break;
                case nameof(this.PWMThrottleMin):
                    value = this.PWMThrottleMin;
                    break;
                case nameof(this.PWMThrottleMax):
                    value = this.PWMThrottleMax;
                    break;
                case nameof(this.FrequencyThrottleMin):
                    value = this.FrequencyThrottleMin;
                    break;
                case nameof(this.FrequencyThrottleMax):
                    value = this.FrequencyThrottleMax;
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
                    this.AlwaysOn = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DemandType = (HamJet.Types.PLETypes.ThrottleDemandType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Deadband = (HamJet.Types.HJTypes.PercentageShortBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Saturation = (HamJet.Types.HJTypes.PercentageShortBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.StallRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.IdleRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.FullRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.Tau = (ushort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.SlewRateLimit = (HamJet.Types.PLETypes.RPMSlewRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.LocalSetThrottle = (HamJet.Types.PLETypes.PercentageFine)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.VoltageThrottleMin = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.VoltageThrottleMax = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.PWMThrottleMin = (HamJet.Types.HJTypes.PercentageUnipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 16:
                    this.PWMThrottleMax = (HamJet.Types.HJTypes.PercentageUnipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 18:
                    this.FrequencyThrottleMin = (HamJet.Types.HJTypes.Frequency)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 19:
                    this.FrequencyThrottleMax = (HamJet.Types.HJTypes.Frequency)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff6a
    //////////////////////////////////////////////////////////////////////////////
    public class GearboxRatios : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.GearRatio Drive = new HamJet.Types.PLETypes.GearRatio();
        public HamJet.Types.PLETypes.GearRatio Backflush = new HamJet.Types.PLETypes.GearRatio();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DriveMetadata = new FieldMetadata(nameof(Drive), 1, 1, 16, typeof(HamJet.Types.PLETypes.GearRatio));
        public static FieldMetadata BackflushMetadata = new FieldMetadata(nameof(Backflush), 2, 1, 16, typeof(HamJet.Types.PLETypes.GearRatio));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DriveMetadata,
            BackflushMetadata,
        };


        /// Create a new, unfilled parameter group
        public GearboxRatios()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GearboxRatios(HamJet.Types.PLETypes.GearRatio drive, HamJet.Types.PLETypes.GearRatio backflush)
        {
            
            this.Drive = drive;
            this.Backflush = backflush;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Drive=" + Drive.ToString()
                     + " " +
                    "Backflush=" + Backflush.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGearboxRatios; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (4); }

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

                Drive.PackInto( packer );

                Backflush.PackInto( packer );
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
            if ( bufferLength < 4 )
            {
                // Fail - message too small!
                return false;
            }

            Drive.UnpackFrom( unpacker );

            Backflush.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Drive):
                    value = this.Drive;
                    break;
                case nameof(this.Backflush):
                    value = this.Backflush;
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
                    this.Drive = (HamJet.Types.PLETypes.GearRatio)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Backflush = (HamJet.Types.PLETypes.GearRatio)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff6b
    //////////////////////////////////////////////////////////////////////////////
    public class GearboxOverrides : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool RPMSelect = new bool();
        public bool LockGear = new bool();
        public HamJet.Types.PLETypes.RPM RPMValue = new HamJet.Types.PLETypes.RPM();
        public HamJet.Types.PLETypes.RPM WindmillRPM = new HamJet.Types.PLETypes.RPM();
        public HamJet.Types.PLETypes.GearboxFeedbackOverride DriveFeedbackSelect = new HamJet.Types.PLETypes.GearboxFeedbackOverride();
        public HamJet.Types.PLETypes.GearboxFeedbackOverride NeutralFeedbackSelect = new HamJet.Types.PLETypes.GearboxFeedbackOverride();
        public HamJet.Types.PLETypes.GearboxFeedbackOverride BackflushFeedbackSelect = new HamJet.Types.PLETypes.GearboxFeedbackOverride();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata RPMSelectMetadata = new FieldMetadata(nameof(RPMSelect), 1, 1, 1, typeof(bool));
        public static FieldMetadata LockGearMetadata = new FieldMetadata(nameof(LockGear), 2, 1, 1, typeof(bool));
        public static FieldMetadata RPMValueMetadata = new FieldMetadata(nameof(RPMValue), 4, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata WindmillRPMMetadata = new FieldMetadata(nameof(WindmillRPM), 5, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata DriveFeedbackSelectMetadata = new FieldMetadata(nameof(DriveFeedbackSelect), 6, 1, 4, typeof(HamJet.Types.PLETypes.GearboxFeedbackOverride));
        public static FieldMetadata NeutralFeedbackSelectMetadata = new FieldMetadata(nameof(NeutralFeedbackSelect), 7, 1, 4, typeof(HamJet.Types.PLETypes.GearboxFeedbackOverride));
        public static FieldMetadata BackflushFeedbackSelectMetadata = new FieldMetadata(nameof(BackflushFeedbackSelect), 8, 1, 4, typeof(HamJet.Types.PLETypes.GearboxFeedbackOverride));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            RPMSelectMetadata,
            LockGearMetadata,
            RPMValueMetadata,
            WindmillRPMMetadata,
            DriveFeedbackSelectMetadata,
            NeutralFeedbackSelectMetadata,
            BackflushFeedbackSelectMetadata,
        };


        /// Create a new, unfilled parameter group
        public GearboxOverrides()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GearboxOverrides(bool rpmselect, bool lockgear, HamJet.Types.PLETypes.RPM rpmvalue, HamJet.Types.PLETypes.RPM windmillrpm, HamJet.Types.PLETypes.GearboxFeedbackOverride drivefeedbackselect, HamJet.Types.PLETypes.GearboxFeedbackOverride neutralfeedbackselect, HamJet.Types.PLETypes.GearboxFeedbackOverride backflushfeedbackselect)
        {
            
            this.RPMSelect = rpmselect;
            this.LockGear = lockgear;
            this.RPMValue = rpmvalue;
            this.WindmillRPM = windmillrpm;
            this.DriveFeedbackSelect = drivefeedbackselect;
            this.NeutralFeedbackSelect = neutralfeedbackselect;
            this.BackflushFeedbackSelect = backflushfeedbackselect;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "RPMSelect=" + RPMSelect.ToString()
                     + " " +
                    "LockGear=" + LockGear.ToString()
                     + " " +
                    "RPMValue=" + RPMValue.ToString()
                     + " " +
                    "WindmillRPM=" + WindmillRPM.ToString()
                     + " " +
                    "DriveFeedbackSelect=" + DriveFeedbackSelect.ToString()
                     + " " +
                    "NeutralFeedbackSelect=" + NeutralFeedbackSelect.ToString()
                     + " " +
                    "BackflushFeedbackSelect=" + BackflushFeedbackSelect.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGearboxOverrides; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                RPMSelect.PackInto( 1, packer );

                LockGear.PackInto( 1, packer );

                // 6 bit fill
                packer.Add( 0xFFFFFFFFu, 6 );

                RPMValue.PackInto( packer );

                WindmillRPM.PackInto( packer );

                DriveFeedbackSelect.PackInto( packer );

                NeutralFeedbackSelect.PackInto( packer );

                BackflushFeedbackSelect.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            RPMSelect.UnpackFrom( 1, unpacker );

            LockGear.UnpackFrom( 1, unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            RPMValue.UnpackFrom( unpacker );

            WindmillRPM.UnpackFrom( unpacker );

            DriveFeedbackSelect.UnpackFrom( unpacker );

            NeutralFeedbackSelect.UnpackFrom( unpacker );

            BackflushFeedbackSelect.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.RPMSelect):
                    value = this.RPMSelect;
                    break;
                case nameof(this.LockGear):
                    value = this.LockGear;
                    break;
                case nameof(this.RPMValue):
                    value = this.RPMValue;
                    break;
                case nameof(this.WindmillRPM):
                    value = this.WindmillRPM;
                    break;
                case nameof(this.DriveFeedbackSelect):
                    value = this.DriveFeedbackSelect;
                    break;
                case nameof(this.NeutralFeedbackSelect):
                    value = this.NeutralFeedbackSelect;
                    break;
                case nameof(this.BackflushFeedbackSelect):
                    value = this.BackflushFeedbackSelect;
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
                    this.RPMSelect = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LockGear = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.RPMValue = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.WindmillRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.DriveFeedbackSelect = (HamJet.Types.PLETypes.GearboxFeedbackOverride)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.NeutralFeedbackSelect = (HamJet.Types.PLETypes.GearboxFeedbackOverride)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.BackflushFeedbackSelect = (HamJet.Types.PLETypes.GearboxFeedbackOverride)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff6c
    //////////////////////////////////////////////////////////////////////////////
    public class GearboxDynamics : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.TimeInterval EngageTime = new HamJet.Types.HJTypes.TimeInterval();
        public HamJet.Types.HJTypes.TimeInterval DisengageTime = new HamJet.Types.HJTypes.TimeInterval();
        public HamJet.Types.HJTypes.TimeInterval FalloutTime = new HamJet.Types.HJTypes.TimeInterval();
        public HamJet.Types.PLETypes.RPM MinimumGearboxRPM = new HamJet.Types.PLETypes.RPM();
        public bool FeedbackMakeBeforeBreak = new bool();
        public HamJet.Types.HJTypes.CurrentBipolar CurrentThreshold = new HamJet.Types.HJTypes.CurrentBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EngageTimeMetadata = new FieldMetadata(nameof(EngageTime), 1, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata DisengageTimeMetadata = new FieldMetadata(nameof(DisengageTime), 2, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata FalloutTimeMetadata = new FieldMetadata(nameof(FalloutTime), 3, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata MinimumGearboxRPMMetadata = new FieldMetadata(nameof(MinimumGearboxRPM), 4, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata FeedbackMakeBeforeBreakMetadata = new FieldMetadata(nameof(FeedbackMakeBeforeBreak), 5, 1, 1, typeof(bool));
        public static FieldMetadata CurrentThresholdMetadata = new FieldMetadata(nameof(CurrentThreshold), 6, 1, 16, typeof(HamJet.Types.HJTypes.CurrentBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EngageTimeMetadata,
            DisengageTimeMetadata,
            FalloutTimeMetadata,
            MinimumGearboxRPMMetadata,
            FeedbackMakeBeforeBreakMetadata,
            CurrentThresholdMetadata,
        };


        /// Create a new, unfilled parameter group
        public GearboxDynamics()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GearboxDynamics(HamJet.Types.HJTypes.TimeInterval engagetime, HamJet.Types.HJTypes.TimeInterval disengagetime, HamJet.Types.HJTypes.TimeInterval fallouttime, HamJet.Types.PLETypes.RPM minimumgearboxrpm, bool feedbackmakebeforebreak, HamJet.Types.HJTypes.CurrentBipolar currentthreshold)
        {
            
            this.EngageTime = engagetime;
            this.DisengageTime = disengagetime;
            this.FalloutTime = fallouttime;
            this.MinimumGearboxRPM = minimumgearboxrpm;
            this.FeedbackMakeBeforeBreak = feedbackmakebeforebreak;
            this.CurrentThreshold = currentthreshold;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EngageTime=" + EngageTime.ToString()
                     + " " +
                    "DisengageTime=" + DisengageTime.ToString()
                     + " " +
                    "FalloutTime=" + FalloutTime.ToString()
                     + " " +
                    "MinimumGearboxRPM=" + MinimumGearboxRPM.ToString()
                     + " " +
                    "FeedbackMakeBeforeBreak=" + FeedbackMakeBeforeBreak.ToString()
                     + " " +
                    "CurrentThreshold=" + CurrentThreshold.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGearboxDynamics; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                EngageTime.PackInto( packer );

                DisengageTime.PackInto( packer );

                FalloutTime.PackInto( packer );

                MinimumGearboxRPM.PackInto( packer );

                FeedbackMakeBeforeBreak.PackInto( 1, packer );

                CurrentThreshold.PackInto( packer );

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

            EngageTime.UnpackFrom( unpacker );

            DisengageTime.UnpackFrom( unpacker );

            FalloutTime.UnpackFrom( unpacker );

            MinimumGearboxRPM.UnpackFrom( unpacker );

            FeedbackMakeBeforeBreak.UnpackFrom( 1, unpacker );

            CurrentThreshold.UnpackFrom( unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EngageTime):
                    value = this.EngageTime;
                    break;
                case nameof(this.DisengageTime):
                    value = this.DisengageTime;
                    break;
                case nameof(this.FalloutTime):
                    value = this.FalloutTime;
                    break;
                case nameof(this.MinimumGearboxRPM):
                    value = this.MinimumGearboxRPM;
                    break;
                case nameof(this.FeedbackMakeBeforeBreak):
                    value = this.FeedbackMakeBeforeBreak;
                    break;
                case nameof(this.CurrentThreshold):
                    value = this.CurrentThreshold;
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
                    this.EngageTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DisengageTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.FalloutTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MinimumGearboxRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.FeedbackMakeBeforeBreak = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.CurrentThreshold = (HamJet.Types.HJTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff6d
    //////////////////////////////////////////////////////////////////////////////
    public class AxisCylinderSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AxisID Instance = new HamJet.Types.PLETypes.AxisID();
        public HamJet.Types.PLETypes.StrokeLength Stroke = new HamJet.Types.PLETypes.StrokeLength();
        public HamJet.Types.PLETypes.AreaSmall Area = new HamJet.Types.PLETypes.AreaSmall();
        public HamJet.Types.HJTypes.Voltage SpanVoltage = new HamJet.Types.HJTypes.Voltage();
        public HamJet.Types.HJTypes.Voltage OffsetVoltage = new HamJet.Types.HJTypes.Voltage();
        public HamJet.Types.HJTypes.VoltageBipolar DiffABVoltage = new HamJet.Types.HJTypes.VoltageBipolar();
        public HamJet.Types.PLETypes.PositionFeedbackOverride PositionFeedbackOverride = new HamJet.Types.PLETypes.PositionFeedbackOverride();
        public bool InvertPositionFeedback = false;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InstanceMetadata = new FieldMetadata(nameof(Instance), 1, 1, 8, typeof(HamJet.Types.PLETypes.AxisID));
        public static FieldMetadata StrokeMetadata = new FieldMetadata(nameof(Stroke), 2, 1, 16, typeof(HamJet.Types.PLETypes.StrokeLength));
        public static FieldMetadata AreaMetadata = new FieldMetadata(nameof(Area), 3, 1, 16, typeof(HamJet.Types.PLETypes.AreaSmall));
        public static FieldMetadata SpanVoltageMetadata = new FieldMetadata(nameof(SpanVoltage), 4, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata OffsetVoltageMetadata = new FieldMetadata(nameof(OffsetVoltage), 5, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata DiffABVoltageMetadata = new FieldMetadata(nameof(DiffABVoltage), 6, 1, 16, typeof(HamJet.Types.HJTypes.VoltageBipolar));
        public static FieldMetadata PositionFeedbackOverrideMetadata = new FieldMetadata(nameof(PositionFeedbackOverride), 7, 1, 8, typeof(HamJet.Types.PLETypes.PositionFeedbackOverride));
        public static FieldMetadata InvertPositionFeedbackMetadata = new FieldMetadata(nameof(InvertPositionFeedback), 8, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InstanceMetadata,
            StrokeMetadata,
            AreaMetadata,
            SpanVoltageMetadata,
            OffsetVoltageMetadata,
            DiffABVoltageMetadata,
            PositionFeedbackOverrideMetadata,
            InvertPositionFeedbackMetadata,
        };


        /// Create a new, unfilled parameter group
        public AxisCylinderSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AxisCylinderSettings(HamJet.Types.PLETypes.AxisID instance, HamJet.Types.PLETypes.StrokeLength stroke, HamJet.Types.PLETypes.AreaSmall area, HamJet.Types.HJTypes.Voltage spanvoltage, HamJet.Types.HJTypes.Voltage offsetvoltage, HamJet.Types.HJTypes.VoltageBipolar diffabvoltage, HamJet.Types.PLETypes.PositionFeedbackOverride positionfeedbackoverride, bool invertpositionfeedback)
        {
            
            this.Instance = instance;
            this.Stroke = stroke;
            this.Area = area;
            this.SpanVoltage = spanvoltage;
            this.OffsetVoltage = offsetvoltage;
            this.DiffABVoltage = diffabvoltage;
            this.PositionFeedbackOverride = positionfeedbackoverride;
            this.InvertPositionFeedback = invertpositionfeedback;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Instance=" + Instance.ToString()
                     + " " +
                    "Stroke=" + Stroke.ToString()
                     + " " +
                    "Area=" + Area.ToString()
                     + " " +
                    "SpanVoltage=" + SpanVoltage.ToString()
                     + " " +
                    "OffsetVoltage=" + OffsetVoltage.ToString()
                     + " " +
                    "DiffABVoltage=" + DiffABVoltage.ToString()
                     + " " +
                    "PositionFeedbackOverride=" + PositionFeedbackOverride.ToString()
                     + " " +
                    "InvertPositionFeedback=" + InvertPositionFeedback.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAxisCylinderSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                Instance.PackInto( packer );

                Stroke.PackInto( packer );

                Area.PackInto( packer );

                SpanVoltage.PackInto( packer );

                OffsetVoltage.PackInto( packer );

                DiffABVoltage.PackInto( packer );

                PositionFeedbackOverride.PackInto( packer );

                InvertPositionFeedback.PackInto( 1, packer );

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

            Instance.UnpackFrom( unpacker );

            Stroke.UnpackFrom( unpacker );

            Area.UnpackFrom( unpacker );

            SpanVoltage.UnpackFrom( unpacker );

            OffsetVoltage.UnpackFrom( unpacker );

            DiffABVoltage.UnpackFrom( unpacker );

            PositionFeedbackOverride.UnpackFrom( unpacker );

            InvertPositionFeedback.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Instance):
                    value = this.Instance;
                    break;
                case nameof(this.Stroke):
                    value = this.Stroke;
                    break;
                case nameof(this.Area):
                    value = this.Area;
                    break;
                case nameof(this.SpanVoltage):
                    value = this.SpanVoltage;
                    break;
                case nameof(this.OffsetVoltage):
                    value = this.OffsetVoltage;
                    break;
                case nameof(this.DiffABVoltage):
                    value = this.DiffABVoltage;
                    break;
                case nameof(this.PositionFeedbackOverride):
                    value = this.PositionFeedbackOverride;
                    break;
                case nameof(this.InvertPositionFeedback):
                    value = this.InvertPositionFeedback;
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
                    this.Instance = (HamJet.Types.PLETypes.AxisID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Stroke = (HamJet.Types.PLETypes.StrokeLength)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Area = (HamJet.Types.PLETypes.AreaSmall)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.SpanVoltage = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.OffsetVoltage = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.DiffABVoltage = (HamJet.Types.HJTypes.VoltageBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.PositionFeedbackOverride = (HamJet.Types.PLETypes.PositionFeedbackOverride)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.InvertPositionFeedback = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff6e
    //////////////////////////////////////////////////////////////////////////////
    public class AxisValveSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AxisID Instance = new HamJet.Types.PLETypes.AxisID();
        public HamJet.Types.HJTypes.CurrentBipolar Deadband = new HamJet.Types.HJTypes.CurrentBipolar();
        public HamJet.Types.HJTypes.CurrentBipolar SaturationBand = new HamJet.Types.HJTypes.CurrentBipolar();
        public HamJet.Types.PLETypes.FlowRate NominalMaxFlow = new HamJet.Types.PLETypes.FlowRate();
        public HamJet.Types.PLETypes.Pressure NominalPressure = new HamJet.Types.PLETypes.Pressure();
        public HamJet.Types.HJTypes.PercentageLowShort NonLinearity = new HamJet.Types.HJTypes.PercentageLowShort();
        public bool SolenoidSwap = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InstanceMetadata = new FieldMetadata(nameof(Instance), 1, 1, 8, typeof(HamJet.Types.PLETypes.AxisID));
        public static FieldMetadata DeadbandMetadata = new FieldMetadata(nameof(Deadband), 2, 1, 16, typeof(HamJet.Types.HJTypes.CurrentBipolar));
        public static FieldMetadata SaturationBandMetadata = new FieldMetadata(nameof(SaturationBand), 3, 1, 16, typeof(HamJet.Types.HJTypes.CurrentBipolar));
        public static FieldMetadata NominalMaxFlowMetadata = new FieldMetadata(nameof(NominalMaxFlow), 4, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));
        public static FieldMetadata NominalPressureMetadata = new FieldMetadata(nameof(NominalPressure), 5, 1, 16, typeof(HamJet.Types.PLETypes.Pressure));
        public static FieldMetadata NonLinearityMetadata = new FieldMetadata(nameof(NonLinearity), 6, 1, 8, typeof(HamJet.Types.HJTypes.PercentageLowShort));
        public static FieldMetadata SolenoidSwapMetadata = new FieldMetadata(nameof(SolenoidSwap), 7, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InstanceMetadata,
            DeadbandMetadata,
            SaturationBandMetadata,
            NominalMaxFlowMetadata,
            NominalPressureMetadata,
            NonLinearityMetadata,
            SolenoidSwapMetadata,
        };


        /// Create a new, unfilled parameter group
        public AxisValveSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AxisValveSettings(HamJet.Types.PLETypes.AxisID instance, HamJet.Types.HJTypes.CurrentBipolar deadband, HamJet.Types.HJTypes.CurrentBipolar saturationband, HamJet.Types.PLETypes.FlowRate nominalmaxflow, HamJet.Types.PLETypes.Pressure nominalpressure, HamJet.Types.HJTypes.PercentageLowShort nonlinearity, bool solenoidswap)
        {
            
            this.Instance = instance;
            this.Deadband = deadband;
            this.SaturationBand = saturationband;
            this.NominalMaxFlow = nominalmaxflow;
            this.NominalPressure = nominalpressure;
            this.NonLinearity = nonlinearity;
            this.SolenoidSwap = solenoidswap;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Instance=" + Instance.ToString()
                     + " " +
                    "Deadband=" + Deadband.ToString()
                     + " " +
                    "SaturationBand=" + SaturationBand.ToString()
                     + " " +
                    "NominalMaxFlow=" + NominalMaxFlow.ToString()
                     + " " +
                    "NominalPressure=" + NominalPressure.ToString()
                     + " " +
                    "NonLinearity=" + NonLinearity.ToString()
                     + " " +
                    "SolenoidSwap=" + SolenoidSwap.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAxisValveSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                Instance.PackInto( packer );

                Deadband.PackInto( packer );

                SaturationBand.PackInto( packer );

                NominalMaxFlow.PackInto( packer );

                NominalPressure.PackInto( packer );

                NonLinearity.PackInto( packer );

                SolenoidSwap.PackInto( 1, packer );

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

            Instance.UnpackFrom( unpacker );

            Deadband.UnpackFrom( unpacker );

            SaturationBand.UnpackFrom( unpacker );

            NominalMaxFlow.UnpackFrom( unpacker );

            NominalPressure.UnpackFrom( unpacker );

            NonLinearity.UnpackFrom( unpacker );

            SolenoidSwap.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Instance):
                    value = this.Instance;
                    break;
                case nameof(this.Deadband):
                    value = this.Deadband;
                    break;
                case nameof(this.SaturationBand):
                    value = this.SaturationBand;
                    break;
                case nameof(this.NominalMaxFlow):
                    value = this.NominalMaxFlow;
                    break;
                case nameof(this.NominalPressure):
                    value = this.NominalPressure;
                    break;
                case nameof(this.NonLinearity):
                    value = this.NonLinearity;
                    break;
                case nameof(this.SolenoidSwap):
                    value = this.SolenoidSwap;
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
                    this.Instance = (HamJet.Types.PLETypes.AxisID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Deadband = (HamJet.Types.HJTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.SaturationBand = (HamJet.Types.HJTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.NominalMaxFlow = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.NominalPressure = (HamJet.Types.PLETypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.NonLinearity = (HamJet.Types.HJTypes.PercentageLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.SolenoidSwap = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff6f
    //////////////////////////////////////////////////////////////////////////////
    public class AxisLoadingSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AxisID Instance = new HamJet.Types.PLETypes.AxisID();
        public HamJet.Types.PLETypes.AxisLoadingType LoadingType = new HamJet.Types.PLETypes.AxisLoadingType();
        public HamJet.Types.PLETypes.DisplacementLow LoadingLeverArm = new HamJet.Types.PLETypes.DisplacementLow();
        public HamJet.Types.PLETypes.Pressure LoadingYOffset = new HamJet.Types.PLETypes.Pressure();
        public HamJet.Types.PLETypes.RatioShort CounterBalancePortRatio = new HamJet.Types.PLETypes.RatioShort();
        public HamJet.Types.PLETypes.Pressure CounterBalancePressure = new HamJet.Types.PLETypes.Pressure();
        public HamJet.Types.PLETypes.FlowRate FlowLimiter = new HamJet.Types.PLETypes.FlowRate();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InstanceMetadata = new FieldMetadata(nameof(Instance), 1, 1, 8, typeof(HamJet.Types.PLETypes.AxisID));
        public static FieldMetadata LoadingTypeMetadata = new FieldMetadata(nameof(LoadingType), 2, 1, 4, typeof(HamJet.Types.PLETypes.AxisLoadingType));
        public static FieldMetadata LoadingLeverArmMetadata = new FieldMetadata(nameof(LoadingLeverArm), 3, 1, 16, typeof(HamJet.Types.PLETypes.DisplacementLow));
        public static FieldMetadata LoadingYOffsetMetadata = new FieldMetadata(nameof(LoadingYOffset), 4, 1, 16, typeof(HamJet.Types.PLETypes.Pressure));
        public static FieldMetadata CounterBalancePortRatioMetadata = new FieldMetadata(nameof(CounterBalancePortRatio), 5, 1, 8, typeof(HamJet.Types.PLETypes.RatioShort));
        public static FieldMetadata CounterBalancePressureMetadata = new FieldMetadata(nameof(CounterBalancePressure), 6, 1, 16, typeof(HamJet.Types.PLETypes.Pressure));
        public static FieldMetadata FlowLimiterMetadata = new FieldMetadata(nameof(FlowLimiter), 7, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InstanceMetadata,
            LoadingTypeMetadata,
            LoadingLeverArmMetadata,
            LoadingYOffsetMetadata,
            CounterBalancePortRatioMetadata,
            CounterBalancePressureMetadata,
            FlowLimiterMetadata,
        };


        /// Create a new, unfilled parameter group
        public AxisLoadingSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AxisLoadingSettings(HamJet.Types.PLETypes.AxisID instance, HamJet.Types.PLETypes.AxisLoadingType loadingtype, HamJet.Types.PLETypes.DisplacementLow loadingleverarm, HamJet.Types.PLETypes.Pressure loadingyoffset, HamJet.Types.PLETypes.RatioShort counterbalanceportratio, HamJet.Types.PLETypes.Pressure counterbalancepressure, HamJet.Types.PLETypes.FlowRate flowlimiter)
        {
            
            this.Instance = instance;
            this.LoadingType = loadingtype;
            this.LoadingLeverArm = loadingleverarm;
            this.LoadingYOffset = loadingyoffset;
            this.CounterBalancePortRatio = counterbalanceportratio;
            this.CounterBalancePressure = counterbalancepressure;
            this.FlowLimiter = flowlimiter;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Instance=" + Instance.ToString()
                     + " " +
                    "LoadingType=" + LoadingType.ToString()
                     + " " +
                    "LoadingLeverArm=" + LoadingLeverArm.ToString()
                     + " " +
                    "LoadingYOffset=" + LoadingYOffset.ToString()
                     + " " +
                    "CounterBalancePortRatio=" + CounterBalancePortRatio.ToString()
                     + " " +
                    "CounterBalancePressure=" + CounterBalancePressure.ToString()
                     + " " +
                    "FlowLimiter=" + FlowLimiter.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAxisLoadingSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                Instance.PackInto( packer );

                LoadingType.PackInto( packer );

                LoadingLeverArm.PackInto( packer );

                LoadingYOffset.PackInto( packer );

                CounterBalancePortRatio.PackInto( packer );

                CounterBalancePressure.PackInto( packer );

                FlowLimiter.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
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

            Instance.UnpackFrom( unpacker );

            LoadingType.UnpackFrom( unpacker );

            LoadingLeverArm.UnpackFrom( unpacker );

            LoadingYOffset.UnpackFrom( unpacker );

            CounterBalancePortRatio.UnpackFrom( unpacker );

            CounterBalancePressure.UnpackFrom( unpacker );

            FlowLimiter.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Instance):
                    value = this.Instance;
                    break;
                case nameof(this.LoadingType):
                    value = this.LoadingType;
                    break;
                case nameof(this.LoadingLeverArm):
                    value = this.LoadingLeverArm;
                    break;
                case nameof(this.LoadingYOffset):
                    value = this.LoadingYOffset;
                    break;
                case nameof(this.CounterBalancePortRatio):
                    value = this.CounterBalancePortRatio;
                    break;
                case nameof(this.CounterBalancePressure):
                    value = this.CounterBalancePressure;
                    break;
                case nameof(this.FlowLimiter):
                    value = this.FlowLimiter;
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
                    this.Instance = (HamJet.Types.PLETypes.AxisID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LoadingType = (HamJet.Types.PLETypes.AxisLoadingType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.LoadingLeverArm = (HamJet.Types.PLETypes.DisplacementLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.LoadingYOffset = (HamJet.Types.PLETypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.CounterBalancePortRatio = (HamJet.Types.PLETypes.RatioShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.CounterBalancePressure = (HamJet.Types.PLETypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.FlowLimiter = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff70
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimJHPUSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.GearRatio ShaftRatio = new HamJet.Types.PLETypes.GearRatio();
        public HamJet.Types.PLETypes.Volume PumpCapacity = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.Pressure MaximumPressure = new HamJet.Types.PLETypes.Pressure();
        public HamJet.Types.PLETypes.FlowRate AuxPumpFlowRate = new HamJet.Types.PLETypes.FlowRate();
        public HamJet.Types.PLETypes.Volume ReservoirCapacity = new HamJet.Types.PLETypes.Volume();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ShaftRatioMetadata = new FieldMetadata(nameof(ShaftRatio), 1, 1, 16, typeof(HamJet.Types.PLETypes.GearRatio));
        public static FieldMetadata PumpCapacityMetadata = new FieldMetadata(nameof(PumpCapacity), 2, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata MaximumPressureMetadata = new FieldMetadata(nameof(MaximumPressure), 3, 1, 16, typeof(HamJet.Types.PLETypes.Pressure));
        public static FieldMetadata AuxPumpFlowRateMetadata = new FieldMetadata(nameof(AuxPumpFlowRate), 4, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));
        public static FieldMetadata ReservoirCapacityMetadata = new FieldMetadata(nameof(ReservoirCapacity), 5, 1, 16, typeof(HamJet.Types.PLETypes.Volume));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ShaftRatioMetadata,
            PumpCapacityMetadata,
            MaximumPressureMetadata,
            AuxPumpFlowRateMetadata,
            ReservoirCapacityMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimJHPUSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimJHPUSettings(HamJet.Types.PLETypes.GearRatio shaftratio, HamJet.Types.PLETypes.Volume pumpcapacity, HamJet.Types.PLETypes.Pressure maximumpressure, HamJet.Types.PLETypes.FlowRate auxpumpflowrate, HamJet.Types.PLETypes.Volume reservoircapacity)
        {
            
            this.ShaftRatio = shaftratio;
            this.PumpCapacity = pumpcapacity;
            this.MaximumPressure = maximumpressure;
            this.AuxPumpFlowRate = auxpumpflowrate;
            this.ReservoirCapacity = reservoircapacity;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ShaftRatio=" + ShaftRatio.ToString()
                     + " " +
                    "PumpCapacity=" + PumpCapacity.ToString()
                     + " " +
                    "MaximumPressure=" + MaximumPressure.ToString()
                     + " " +
                    "AuxPumpFlowRate=" + AuxPumpFlowRate.ToString()
                     + " " +
                    "ReservoirCapacity=" + ReservoirCapacity.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimJHPUSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (10); }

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

                ShaftRatio.PackInto( packer );

                PumpCapacity.PackInto( packer );

                MaximumPressure.PackInto( packer );

                AuxPumpFlowRate.PackInto( packer );

                ReservoirCapacity.PackInto( packer );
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
            if ( bufferLength < 10 )
            {
                // Fail - message too small!
                return false;
            }

            ShaftRatio.UnpackFrom( unpacker );

            PumpCapacity.UnpackFrom( unpacker );

            MaximumPressure.UnpackFrom( unpacker );

            AuxPumpFlowRate.UnpackFrom( unpacker );

            ReservoirCapacity.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ShaftRatio):
                    value = this.ShaftRatio;
                    break;
                case nameof(this.PumpCapacity):
                    value = this.PumpCapacity;
                    break;
                case nameof(this.MaximumPressure):
                    value = this.MaximumPressure;
                    break;
                case nameof(this.AuxPumpFlowRate):
                    value = this.AuxPumpFlowRate;
                    break;
                case nameof(this.ReservoirCapacity):
                    value = this.ReservoirCapacity;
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
                    this.ShaftRatio = (HamJet.Types.PLETypes.GearRatio)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PumpCapacity = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MaximumPressure = (HamJet.Types.PLETypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.AuxPumpFlowRate = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ReservoirCapacity = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff71
    //////////////////////////////////////////////////////////////////////////////
    public class JHPUOverrides : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.FluidLevelSelect LevelSelect = new HamJet.Types.PLETypes.FluidLevelSelect();
        public HamJet.Types.PLETypes.FlowRate LevelLeak = new HamJet.Types.PLETypes.FlowRate();
        public HamJet.Types.PLETypes.Volume LevelOscillationAmplitude = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.FlowRate LevelOscillationSlewRate = new HamJet.Types.PLETypes.FlowRate();
        public HamJet.Types.PLETypes.Volume LevelOverrideValue = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.HJTypes.Voltage LevelOverrideVoltageValue = new HamJet.Types.HJTypes.Voltage();
        public HamJet.Types.PLETypes.HydraulicFluidPressureSelect PressureSelect = new HamJet.Types.PLETypes.HydraulicFluidPressureSelect();
        public HamJet.Types.PLETypes.Pressure PressureOverrideValue = new HamJet.Types.PLETypes.Pressure();
        public HamJet.Types.HJTypes.Current PressureOverrideCurrentValue = new HamJet.Types.HJTypes.Current();
        public HamJet.Types.PLETypes.FluidTemperatureSelect TemperatureSelect = new HamJet.Types.PLETypes.FluidTemperatureSelect();
        public HamJet.Types.PLETypes.TemperatureLow TemperatureOverrideValue = new HamJet.Types.PLETypes.TemperatureLow();
        public HamJet.Types.HJTypes.Voltage TemperatureOverrideVoltageValue = new HamJet.Types.HJTypes.Voltage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LevelSelectMetadata = new FieldMetadata(nameof(LevelSelect), 1, 1, 4, typeof(HamJet.Types.PLETypes.FluidLevelSelect));
        public static FieldMetadata LevelLeakMetadata = new FieldMetadata(nameof(LevelLeak), 2, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));
        public static FieldMetadata LevelOscillationAmplitudeMetadata = new FieldMetadata(nameof(LevelOscillationAmplitude), 3, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata LevelOscillationSlewRateMetadata = new FieldMetadata(nameof(LevelOscillationSlewRate), 4, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));
        public static FieldMetadata LevelOverrideValueMetadata = new FieldMetadata(nameof(LevelOverrideValue), 5, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata LevelOverrideVoltageValueMetadata = new FieldMetadata(nameof(LevelOverrideVoltageValue), 6, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata PressureSelectMetadata = new FieldMetadata(nameof(PressureSelect), 7, 1, 4, typeof(HamJet.Types.PLETypes.HydraulicFluidPressureSelect));
        public static FieldMetadata PressureOverrideValueMetadata = new FieldMetadata(nameof(PressureOverrideValue), 8, 1, 16, typeof(HamJet.Types.PLETypes.Pressure));
        public static FieldMetadata PressureOverrideCurrentValueMetadata = new FieldMetadata(nameof(PressureOverrideCurrentValue), 9, 1, 16, typeof(HamJet.Types.HJTypes.Current));
        public static FieldMetadata TemperatureSelectMetadata = new FieldMetadata(nameof(TemperatureSelect), 10, 1, 4, typeof(HamJet.Types.PLETypes.FluidTemperatureSelect));
        public static FieldMetadata TemperatureOverrideValueMetadata = new FieldMetadata(nameof(TemperatureOverrideValue), 11, 1, 16, typeof(HamJet.Types.PLETypes.TemperatureLow));
        public static FieldMetadata TemperatureOverrideVoltageValueMetadata = new FieldMetadata(nameof(TemperatureOverrideVoltageValue), 12, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LevelSelectMetadata,
            LevelLeakMetadata,
            LevelOscillationAmplitudeMetadata,
            LevelOscillationSlewRateMetadata,
            LevelOverrideValueMetadata,
            LevelOverrideVoltageValueMetadata,
            PressureSelectMetadata,
            PressureOverrideValueMetadata,
            PressureOverrideCurrentValueMetadata,
            TemperatureSelectMetadata,
            TemperatureOverrideValueMetadata,
            TemperatureOverrideVoltageValueMetadata,
        };


        /// Create a new, unfilled parameter group
        public JHPUOverrides()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JHPUOverrides(HamJet.Types.PLETypes.FluidLevelSelect levelselect, HamJet.Types.PLETypes.FlowRate levelleak, HamJet.Types.PLETypes.Volume leveloscillationamplitude, HamJet.Types.PLETypes.FlowRate leveloscillationslewrate, HamJet.Types.PLETypes.Volume leveloverridevalue, HamJet.Types.HJTypes.Voltage leveloverridevoltagevalue, HamJet.Types.PLETypes.HydraulicFluidPressureSelect pressureselect, HamJet.Types.PLETypes.Pressure pressureoverridevalue, HamJet.Types.HJTypes.Current pressureoverridecurrentvalue, HamJet.Types.PLETypes.FluidTemperatureSelect temperatureselect, HamJet.Types.PLETypes.TemperatureLow temperatureoverridevalue, HamJet.Types.HJTypes.Voltage temperatureoverridevoltagevalue)
        {
            
            this.LevelSelect = levelselect;
            this.LevelLeak = levelleak;
            this.LevelOscillationAmplitude = leveloscillationamplitude;
            this.LevelOscillationSlewRate = leveloscillationslewrate;
            this.LevelOverrideValue = leveloverridevalue;
            this.LevelOverrideVoltageValue = leveloverridevoltagevalue;
            this.PressureSelect = pressureselect;
            this.PressureOverrideValue = pressureoverridevalue;
            this.PressureOverrideCurrentValue = pressureoverridecurrentvalue;
            this.TemperatureSelect = temperatureselect;
            this.TemperatureOverrideValue = temperatureoverridevalue;
            this.TemperatureOverrideVoltageValue = temperatureoverridevoltagevalue;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "LevelSelect=" + LevelSelect.ToString()
                     + " " +
                    "LevelLeak=" + LevelLeak.ToString()
                     + " " +
                    "LevelOscillationAmplitude=" + LevelOscillationAmplitude.ToString()
                     + " " +
                    "LevelOscillationSlewRate=" + LevelOscillationSlewRate.ToString()
                     + " " +
                    "LevelOverrideValue=" + LevelOverrideValue.ToString()
                     + " " +
                    "LevelOverrideVoltageValue=" + LevelOverrideVoltageValue.ToString()
                     + " " +
                    "PressureSelect=" + PressureSelect.ToString()
                     + " " +
                    "PressureOverrideValue=" + PressureOverrideValue.ToString()
                     + " " +
                    "PressureOverrideCurrentValue=" + PressureOverrideCurrentValue.ToString()
                     + " " +
                    "TemperatureSelect=" + TemperatureSelect.ToString()
                     + " " +
                    "TemperatureOverrideValue=" + TemperatureOverrideValue.ToString()
                     + " " +
                    "TemperatureOverrideVoltageValue=" + TemperatureOverrideVoltageValue.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJHPUOverrides; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (20); }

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

                LevelSelect.PackInto( packer );

                LevelLeak.PackInto( packer );

                LevelOscillationAmplitude.PackInto( packer );

                LevelOscillationSlewRate.PackInto( packer );

                LevelOverrideValue.PackInto( packer );

                LevelOverrideVoltageValue.PackInto( packer );

                PressureSelect.PackInto( packer );

                PressureOverrideValue.PackInto( packer );

                PressureOverrideCurrentValue.PackInto( packer );

                TemperatureSelect.PackInto( packer );

                TemperatureOverrideValue.PackInto( packer );

                TemperatureOverrideVoltageValue.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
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
            if ( bufferLength < 20 )
            {
                // Fail - message too small!
                return false;
            }

            LevelSelect.UnpackFrom( unpacker );

            LevelLeak.UnpackFrom( unpacker );

            LevelOscillationAmplitude.UnpackFrom( unpacker );

            LevelOscillationSlewRate.UnpackFrom( unpacker );

            LevelOverrideValue.UnpackFrom( unpacker );

            LevelOverrideVoltageValue.UnpackFrom( unpacker );

            PressureSelect.UnpackFrom( unpacker );

            PressureOverrideValue.UnpackFrom( unpacker );

            PressureOverrideCurrentValue.UnpackFrom( unpacker );

            TemperatureSelect.UnpackFrom( unpacker );

            TemperatureOverrideValue.UnpackFrom( unpacker );

            TemperatureOverrideVoltageValue.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.LevelSelect):
                    value = this.LevelSelect;
                    break;
                case nameof(this.LevelLeak):
                    value = this.LevelLeak;
                    break;
                case nameof(this.LevelOscillationAmplitude):
                    value = this.LevelOscillationAmplitude;
                    break;
                case nameof(this.LevelOscillationSlewRate):
                    value = this.LevelOscillationSlewRate;
                    break;
                case nameof(this.LevelOverrideValue):
                    value = this.LevelOverrideValue;
                    break;
                case nameof(this.LevelOverrideVoltageValue):
                    value = this.LevelOverrideVoltageValue;
                    break;
                case nameof(this.PressureSelect):
                    value = this.PressureSelect;
                    break;
                case nameof(this.PressureOverrideValue):
                    value = this.PressureOverrideValue;
                    break;
                case nameof(this.PressureOverrideCurrentValue):
                    value = this.PressureOverrideCurrentValue;
                    break;
                case nameof(this.TemperatureSelect):
                    value = this.TemperatureSelect;
                    break;
                case nameof(this.TemperatureOverrideValue):
                    value = this.TemperatureOverrideValue;
                    break;
                case nameof(this.TemperatureOverrideVoltageValue):
                    value = this.TemperatureOverrideVoltageValue;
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
                    this.LevelSelect = (HamJet.Types.PLETypes.FluidLevelSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LevelLeak = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.LevelOscillationAmplitude = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.LevelOscillationSlewRate = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.LevelOverrideValue = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.LevelOverrideVoltageValue = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.PressureSelect = (HamJet.Types.PLETypes.HydraulicFluidPressureSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.PressureOverrideValue = (HamJet.Types.PLETypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.PressureOverrideCurrentValue = (HamJet.Types.HJTypes.Current)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.TemperatureSelect = (HamJet.Types.PLETypes.FluidTemperatureSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.TemperatureOverrideValue = (HamJet.Types.PLETypes.TemperatureLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.TemperatureOverrideVoltageValue = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff72
    //////////////////////////////////////////////////////////////////////////////
    public class JetSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.DisplacementLow JetNozzleDiameter = new HamJet.Types.PLETypes.DisplacementLow();
        public HamJet.Types.PLETypes.Volume PumpCapacity = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.Volume ReservoirCapacity = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.PowerTremendouslyHighLong ImpellerRating = new HamJet.Types.PLETypes.PowerTremendouslyHighLong( HamJet.Types.PLETypes.PowerTremendouslyHighLong.Values.Error );

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata JetNozzleDiameterMetadata = new FieldMetadata(nameof(JetNozzleDiameter), 1, 1, 16, typeof(HamJet.Types.PLETypes.DisplacementLow));
        public static FieldMetadata PumpCapacityMetadata = new FieldMetadata(nameof(PumpCapacity), 2, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata ReservoirCapacityMetadata = new FieldMetadata(nameof(ReservoirCapacity), 3, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata ImpellerRatingMetadata = new FieldMetadata(nameof(ImpellerRating), 4, 1, 32, typeof(HamJet.Types.PLETypes.PowerTremendouslyHighLong));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            JetNozzleDiameterMetadata,
            PumpCapacityMetadata,
            ReservoirCapacityMetadata,
            ImpellerRatingMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSettings(HamJet.Types.PLETypes.DisplacementLow jetnozzlediameter, HamJet.Types.PLETypes.Volume pumpcapacity, HamJet.Types.PLETypes.Volume reservoircapacity, HamJet.Types.PLETypes.PowerTremendouslyHighLong impellerrating)
        {
            
            this.JetNozzleDiameter = jetnozzlediameter;
            this.PumpCapacity = pumpcapacity;
            this.ReservoirCapacity = reservoircapacity;
            this.ImpellerRating = impellerrating;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "JetNozzleDiameter=" + JetNozzleDiameter.ToString()
                     + " " +
                    "PumpCapacity=" + PumpCapacity.ToString()
                     + " " +
                    "ReservoirCapacity=" + ReservoirCapacity.ToString()
                     + " " +
                    "ImpellerRating=" + ImpellerRating.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (10); }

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

                JetNozzleDiameter.PackInto( packer );

                PumpCapacity.PackInto( packer );

                ReservoirCapacity.PackInto( packer );

                ImpellerRating.PackInto( packer );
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
            if ( bufferLength < 10 )
            {
                // Fail - message too small!
                return false;
            }

            JetNozzleDiameter.UnpackFrom( unpacker );

            PumpCapacity.UnpackFrom( unpacker );

            ReservoirCapacity.UnpackFrom( unpacker );

            ImpellerRating.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.JetNozzleDiameter):
                    value = this.JetNozzleDiameter;
                    break;
                case nameof(this.PumpCapacity):
                    value = this.PumpCapacity;
                    break;
                case nameof(this.ReservoirCapacity):
                    value = this.ReservoirCapacity;
                    break;
                case nameof(this.ImpellerRating):
                    value = this.ImpellerRating;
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
                    this.JetNozzleDiameter = (HamJet.Types.PLETypes.DisplacementLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PumpCapacity = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ReservoirCapacity = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.ImpellerRating = (HamJet.Types.PLETypes.PowerTremendouslyHighLong)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff73
    //////////////////////////////////////////////////////////////////////////////
    public class JetOverrides : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.RPMSensorSelect RPMSelect = new HamJet.Types.PLETypes.RPMSensorSelect();
        public HamJet.Types.PLETypes.FluidLevelSelect LevelSelect = new HamJet.Types.PLETypes.FluidLevelSelect();
        public HamJet.Types.PLETypes.FlowRate LevelLeak = new HamJet.Types.PLETypes.FlowRate();
        public HamJet.Types.PLETypes.Volume LevelOscillationAmplitude = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.PLETypes.FlowRate LevelOscillationSlewRate = new HamJet.Types.PLETypes.FlowRate();
        public HamJet.Types.PLETypes.Volume LevelOverrideValue = new HamJet.Types.PLETypes.Volume();
        public HamJet.Types.HJTypes.Voltage LevelOverrideVoltageValue = new HamJet.Types.HJTypes.Voltage();
        public HamJet.Types.PLETypes.FluidPressureSelect PressureSelect = new HamJet.Types.PLETypes.FluidPressureSelect();
        public HamJet.Types.PLETypes.Pressure PressureOverrideValue = new HamJet.Types.PLETypes.Pressure();
        public HamJet.Types.HJTypes.Voltage PressureOverrideVoltageValue = new HamJet.Types.HJTypes.Voltage();
        public HamJet.Types.PLETypes.FluidTemperatureSelect TemperatureSelect = new HamJet.Types.PLETypes.FluidTemperatureSelect();
        public HamJet.Types.PLETypes.TemperatureLow TemperatureOverrideValue = new HamJet.Types.PLETypes.TemperatureLow();
        public HamJet.Types.HJTypes.Voltage TemperatureOverrideVoltageValue = new HamJet.Types.HJTypes.Voltage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata RPMSelectMetadata = new FieldMetadata(nameof(RPMSelect), 1, 1, 4, typeof(HamJet.Types.PLETypes.RPMSensorSelect));
        public static FieldMetadata LevelSelectMetadata = new FieldMetadata(nameof(LevelSelect), 2, 1, 4, typeof(HamJet.Types.PLETypes.FluidLevelSelect));
        public static FieldMetadata LevelLeakMetadata = new FieldMetadata(nameof(LevelLeak), 3, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));
        public static FieldMetadata LevelOscillationAmplitudeMetadata = new FieldMetadata(nameof(LevelOscillationAmplitude), 4, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata LevelOscillationSlewRateMetadata = new FieldMetadata(nameof(LevelOscillationSlewRate), 5, 1, 16, typeof(HamJet.Types.PLETypes.FlowRate));
        public static FieldMetadata LevelOverrideValueMetadata = new FieldMetadata(nameof(LevelOverrideValue), 6, 1, 16, typeof(HamJet.Types.PLETypes.Volume));
        public static FieldMetadata LevelOverrideVoltageValueMetadata = new FieldMetadata(nameof(LevelOverrideVoltageValue), 7, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata PressureSelectMetadata = new FieldMetadata(nameof(PressureSelect), 8, 1, 4, typeof(HamJet.Types.PLETypes.FluidPressureSelect));
        public static FieldMetadata PressureOverrideValueMetadata = new FieldMetadata(nameof(PressureOverrideValue), 9, 1, 16, typeof(HamJet.Types.PLETypes.Pressure));
        public static FieldMetadata PressureOverrideVoltageValueMetadata = new FieldMetadata(nameof(PressureOverrideVoltageValue), 10, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));
        public static FieldMetadata TemperatureSelectMetadata = new FieldMetadata(nameof(TemperatureSelect), 11, 1, 4, typeof(HamJet.Types.PLETypes.FluidTemperatureSelect));
        public static FieldMetadata TemperatureOverrideValueMetadata = new FieldMetadata(nameof(TemperatureOverrideValue), 12, 1, 16, typeof(HamJet.Types.PLETypes.TemperatureLow));
        public static FieldMetadata TemperatureOverrideVoltageValueMetadata = new FieldMetadata(nameof(TemperatureOverrideVoltageValue), 13, 1, 16, typeof(HamJet.Types.HJTypes.Voltage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            RPMSelectMetadata,
            LevelSelectMetadata,
            LevelLeakMetadata,
            LevelOscillationAmplitudeMetadata,
            LevelOscillationSlewRateMetadata,
            LevelOverrideValueMetadata,
            LevelOverrideVoltageValueMetadata,
            PressureSelectMetadata,
            PressureOverrideValueMetadata,
            PressureOverrideVoltageValueMetadata,
            TemperatureSelectMetadata,
            TemperatureOverrideValueMetadata,
            TemperatureOverrideVoltageValueMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetOverrides()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetOverrides(HamJet.Types.PLETypes.RPMSensorSelect rpmselect, HamJet.Types.PLETypes.FluidLevelSelect levelselect, HamJet.Types.PLETypes.FlowRate levelleak, HamJet.Types.PLETypes.Volume leveloscillationamplitude, HamJet.Types.PLETypes.FlowRate leveloscillationslewrate, HamJet.Types.PLETypes.Volume leveloverridevalue, HamJet.Types.HJTypes.Voltage leveloverridevoltagevalue, HamJet.Types.PLETypes.FluidPressureSelect pressureselect, HamJet.Types.PLETypes.Pressure pressureoverridevalue, HamJet.Types.HJTypes.Voltage pressureoverridevoltagevalue, HamJet.Types.PLETypes.FluidTemperatureSelect temperatureselect, HamJet.Types.PLETypes.TemperatureLow temperatureoverridevalue, HamJet.Types.HJTypes.Voltage temperatureoverridevoltagevalue)
        {
            
            this.RPMSelect = rpmselect;
            this.LevelSelect = levelselect;
            this.LevelLeak = levelleak;
            this.LevelOscillationAmplitude = leveloscillationamplitude;
            this.LevelOscillationSlewRate = leveloscillationslewrate;
            this.LevelOverrideValue = leveloverridevalue;
            this.LevelOverrideVoltageValue = leveloverridevoltagevalue;
            this.PressureSelect = pressureselect;
            this.PressureOverrideValue = pressureoverridevalue;
            this.PressureOverrideVoltageValue = pressureoverridevoltagevalue;
            this.TemperatureSelect = temperatureselect;
            this.TemperatureOverrideValue = temperatureoverridevalue;
            this.TemperatureOverrideVoltageValue = temperatureoverridevoltagevalue;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "RPMSelect=" + RPMSelect.ToString()
                     + " " +
                    "LevelSelect=" + LevelSelect.ToString()
                     + " " +
                    "LevelLeak=" + LevelLeak.ToString()
                     + " " +
                    "LevelOscillationAmplitude=" + LevelOscillationAmplitude.ToString()
                     + " " +
                    "LevelOscillationSlewRate=" + LevelOscillationSlewRate.ToString()
                     + " " +
                    "LevelOverrideValue=" + LevelOverrideValue.ToString()
                     + " " +
                    "LevelOverrideVoltageValue=" + LevelOverrideVoltageValue.ToString()
                     + " " +
                    "PressureSelect=" + PressureSelect.ToString()
                     + " " +
                    "PressureOverrideValue=" + PressureOverrideValue.ToString()
                     + " " +
                    "PressureOverrideVoltageValue=" + PressureOverrideVoltageValue.ToString()
                     + " " +
                    "TemperatureSelect=" + TemperatureSelect.ToString()
                     + " " +
                    "TemperatureOverrideValue=" + TemperatureOverrideValue.ToString()
                     + " " +
                    "TemperatureOverrideVoltageValue=" + TemperatureOverrideVoltageValue.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetOverrides; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (20); }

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

                RPMSelect.PackInto( packer );

                LevelSelect.PackInto( packer );

                LevelLeak.PackInto( packer );

                LevelOscillationAmplitude.PackInto( packer );

                LevelOscillationSlewRate.PackInto( packer );

                LevelOverrideValue.PackInto( packer );

                LevelOverrideVoltageValue.PackInto( packer );

                PressureSelect.PackInto( packer );

                PressureOverrideValue.PackInto( packer );

                PressureOverrideVoltageValue.PackInto( packer );

                TemperatureSelect.PackInto( packer );

                TemperatureOverrideValue.PackInto( packer );

                TemperatureOverrideVoltageValue.PackInto( packer );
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
            if ( bufferLength < 20 )
            {
                // Fail - message too small!
                return false;
            }

            RPMSelect.UnpackFrom( unpacker );

            LevelSelect.UnpackFrom( unpacker );

            LevelLeak.UnpackFrom( unpacker );

            LevelOscillationAmplitude.UnpackFrom( unpacker );

            LevelOscillationSlewRate.UnpackFrom( unpacker );

            LevelOverrideValue.UnpackFrom( unpacker );

            LevelOverrideVoltageValue.UnpackFrom( unpacker );

            PressureSelect.UnpackFrom( unpacker );

            PressureOverrideValue.UnpackFrom( unpacker );

            PressureOverrideVoltageValue.UnpackFrom( unpacker );

            TemperatureSelect.UnpackFrom( unpacker );

            TemperatureOverrideValue.UnpackFrom( unpacker );

            TemperatureOverrideVoltageValue.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.RPMSelect):
                    value = this.RPMSelect;
                    break;
                case nameof(this.LevelSelect):
                    value = this.LevelSelect;
                    break;
                case nameof(this.LevelLeak):
                    value = this.LevelLeak;
                    break;
                case nameof(this.LevelOscillationAmplitude):
                    value = this.LevelOscillationAmplitude;
                    break;
                case nameof(this.LevelOscillationSlewRate):
                    value = this.LevelOscillationSlewRate;
                    break;
                case nameof(this.LevelOverrideValue):
                    value = this.LevelOverrideValue;
                    break;
                case nameof(this.LevelOverrideVoltageValue):
                    value = this.LevelOverrideVoltageValue;
                    break;
                case nameof(this.PressureSelect):
                    value = this.PressureSelect;
                    break;
                case nameof(this.PressureOverrideValue):
                    value = this.PressureOverrideValue;
                    break;
                case nameof(this.PressureOverrideVoltageValue):
                    value = this.PressureOverrideVoltageValue;
                    break;
                case nameof(this.TemperatureSelect):
                    value = this.TemperatureSelect;
                    break;
                case nameof(this.TemperatureOverrideValue):
                    value = this.TemperatureOverrideValue;
                    break;
                case nameof(this.TemperatureOverrideVoltageValue):
                    value = this.TemperatureOverrideVoltageValue;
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
                    this.RPMSelect = (HamJet.Types.PLETypes.RPMSensorSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LevelSelect = (HamJet.Types.PLETypes.FluidLevelSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.LevelLeak = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.LevelOscillationAmplitude = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.LevelOscillationSlewRate = (HamJet.Types.PLETypes.FlowRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.LevelOverrideValue = (HamJet.Types.PLETypes.Volume)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.LevelOverrideVoltageValue = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.PressureSelect = (HamJet.Types.PLETypes.FluidPressureSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.PressureOverrideValue = (HamJet.Types.PLETypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.PressureOverrideVoltageValue = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.TemperatureSelect = (HamJet.Types.PLETypes.FluidTemperatureSelect)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.TemperatureOverrideValue = (HamJet.Types.PLETypes.TemperatureLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.TemperatureOverrideVoltageValue = (HamJet.Types.HJTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff74
    //////////////////////////////////////////////////////////////////////////////
    public class EngineDynamics : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.PercentageShortBipolar Droop = new HamJet.Types.HJTypes.PercentageShortBipolar();
        public HamJet.Types.HJTypes.PowerUltraHigh IdlePower = new HamJet.Types.HJTypes.PowerUltraHigh();
        public HamJet.Types.HJTypes.PowerUltraHigh PeakPower = new HamJet.Types.HJTypes.PowerUltraHigh();
        public HamJet.Types.PLETypes.RPM PeakRPM = new HamJet.Types.PLETypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DroopMetadata = new FieldMetadata(nameof(Droop), 1, 1, 8, typeof(HamJet.Types.HJTypes.PercentageShortBipolar));
        public static FieldMetadata IdlePowerMetadata = new FieldMetadata(nameof(IdlePower), 2, 1, 16, typeof(HamJet.Types.HJTypes.PowerUltraHigh));
        public static FieldMetadata PeakPowerMetadata = new FieldMetadata(nameof(PeakPower), 3, 1, 16, typeof(HamJet.Types.HJTypes.PowerUltraHigh));
        public static FieldMetadata PeakRPMMetadata = new FieldMetadata(nameof(PeakRPM), 4, 1, 16, typeof(HamJet.Types.PLETypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DroopMetadata,
            IdlePowerMetadata,
            PeakPowerMetadata,
            PeakRPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineDynamics()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineDynamics(HamJet.Types.HJTypes.PercentageShortBipolar droop, HamJet.Types.HJTypes.PowerUltraHigh idlepower, HamJet.Types.HJTypes.PowerUltraHigh peakpower, HamJet.Types.PLETypes.RPM peakrpm)
        {
            
            this.Droop = droop;
            this.IdlePower = idlepower;
            this.PeakPower = peakpower;
            this.PeakRPM = peakrpm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Droop=" + Droop.ToString()
                     + " " +
                    "IdlePower=" + IdlePower.ToString()
                     + " " +
                    "PeakPower=" + PeakPower.ToString()
                     + " " +
                    "PeakRPM=" + PeakRPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineDynamics; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                Droop.PackInto( packer );

                IdlePower.PackInto( packer );

                PeakPower.PackInto( packer );

                PeakRPM.PackInto( packer );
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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            Droop.UnpackFrom( unpacker );

            IdlePower.UnpackFrom( unpacker );

            PeakPower.UnpackFrom( unpacker );

            PeakRPM.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Droop):
                    value = this.Droop;
                    break;
                case nameof(this.IdlePower):
                    value = this.IdlePower;
                    break;
                case nameof(this.PeakPower):
                    value = this.PeakPower;
                    break;
                case nameof(this.PeakRPM):
                    value = this.PeakRPM;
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
                    this.Droop = (HamJet.Types.HJTypes.PercentageShortBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.IdlePower = (HamJet.Types.HJTypes.PowerUltraHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.PeakPower = (HamJet.Types.HJTypes.PowerUltraHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PeakRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff75
    //////////////////////////////////////////////////////////////////////////////
    public class GearboxAuxiliary : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AuxiliaryDevice Device = new HamJet.Types.PLETypes.AuxiliaryDevice();
        public HamJet.Types.PLETypes.GearRatio Ratio = new HamJet.Types.PLETypes.GearRatio();
        public HamJet.Types.HJTypes.TimeInterval EngageTime = new HamJet.Types.HJTypes.TimeInterval();
        public HamJet.Types.HJTypes.TimeInterval DisengageTime = new HamJet.Types.HJTypes.TimeInterval();
        public HamJet.Types.HJTypes.TimeInterval FalloutTime = new HamJet.Types.HJTypes.TimeInterval();
        public HamJet.Types.PLETypes.RPM MinimumGearboxRPM = new HamJet.Types.PLETypes.RPM();
        public HamJet.Types.HJTypes.CurrentBipolar CurrentThreshold = new HamJet.Types.HJTypes.CurrentBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DeviceMetadata = new FieldMetadata(nameof(Device), 1, 1, 8, typeof(HamJet.Types.PLETypes.AuxiliaryDevice));
        public static FieldMetadata RatioMetadata = new FieldMetadata(nameof(Ratio), 2, 1, 16, typeof(HamJet.Types.PLETypes.GearRatio));
        public static FieldMetadata EngageTimeMetadata = new FieldMetadata(nameof(EngageTime), 3, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata DisengageTimeMetadata = new FieldMetadata(nameof(DisengageTime), 4, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata FalloutTimeMetadata = new FieldMetadata(nameof(FalloutTime), 5, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata MinimumGearboxRPMMetadata = new FieldMetadata(nameof(MinimumGearboxRPM), 6, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata CurrentThresholdMetadata = new FieldMetadata(nameof(CurrentThreshold), 7, 1, 16, typeof(HamJet.Types.HJTypes.CurrentBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DeviceMetadata,
            RatioMetadata,
            EngageTimeMetadata,
            DisengageTimeMetadata,
            FalloutTimeMetadata,
            MinimumGearboxRPMMetadata,
            CurrentThresholdMetadata,
        };


        /// Create a new, unfilled parameter group
        public GearboxAuxiliary()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GearboxAuxiliary(HamJet.Types.PLETypes.AuxiliaryDevice device, HamJet.Types.PLETypes.GearRatio ratio, HamJet.Types.HJTypes.TimeInterval engagetime, HamJet.Types.HJTypes.TimeInterval disengagetime, HamJet.Types.HJTypes.TimeInterval fallouttime, HamJet.Types.PLETypes.RPM minimumgearboxrpm, HamJet.Types.HJTypes.CurrentBipolar currentthreshold)
        {
            
            this.Device = device;
            this.Ratio = ratio;
            this.EngageTime = engagetime;
            this.DisengageTime = disengagetime;
            this.FalloutTime = fallouttime;
            this.MinimumGearboxRPM = minimumgearboxrpm;
            this.CurrentThreshold = currentthreshold;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Device=" + Device.ToString()
                     + " " +
                    "Ratio=" + Ratio.ToString()
                     + " " +
                    "EngageTime=" + EngageTime.ToString()
                     + " " +
                    "DisengageTime=" + DisengageTime.ToString()
                     + " " +
                    "FalloutTime=" + FalloutTime.ToString()
                     + " " +
                    "MinimumGearboxRPM=" + MinimumGearboxRPM.ToString()
                     + " " +
                    "CurrentThreshold=" + CurrentThreshold.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGearboxAuxiliary; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                Device.PackInto( packer );

                Ratio.PackInto( packer );

                EngageTime.PackInto( packer );

                DisengageTime.PackInto( packer );

                FalloutTime.PackInto( packer );

                MinimumGearboxRPM.PackInto( packer );

                CurrentThreshold.PackInto( packer );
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

            Device.UnpackFrom( unpacker );

            Ratio.UnpackFrom( unpacker );

            EngageTime.UnpackFrom( unpacker );

            DisengageTime.UnpackFrom( unpacker );

            FalloutTime.UnpackFrom( unpacker );

            MinimumGearboxRPM.UnpackFrom( unpacker );

            CurrentThreshold.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Device):
                    value = this.Device;
                    break;
                case nameof(this.Ratio):
                    value = this.Ratio;
                    break;
                case nameof(this.EngageTime):
                    value = this.EngageTime;
                    break;
                case nameof(this.DisengageTime):
                    value = this.DisengageTime;
                    break;
                case nameof(this.FalloutTime):
                    value = this.FalloutTime;
                    break;
                case nameof(this.MinimumGearboxRPM):
                    value = this.MinimumGearboxRPM;
                    break;
                case nameof(this.CurrentThreshold):
                    value = this.CurrentThreshold;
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
                    this.Device = (HamJet.Types.PLETypes.AuxiliaryDevice)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Ratio = (HamJet.Types.PLETypes.GearRatio)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EngageTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.DisengageTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.FalloutTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.MinimumGearboxRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.CurrentThreshold = (HamJet.Types.HJTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff76
    //////////////////////////////////////////////////////////////////////////////
    public class PowertrainSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.InputShaftDevice InputShaft = new HamJet.Types.PLETypes.InputShaftDevice();
        public bool ShaftBrakeIsFitted = false;
        public HamJet.Types.HJTypes.CurrentBipolar ShaftBrakeEngageCurrentThreshold = 200;
        public HamJet.Types.PLETypes.RPM ShaftBrakeMaximumEngageRPM = 50;
        public HamJet.Types.PLETypes.RPM ShaftBrakeMaximumHoldRPM = 200;
        public HamJet.Types.HJTypes.TimeInterval ShaftBrakeEngageTime = 3;
        public HamJet.Types.HJTypes.TimeInterval ShaftBrakeDisengageTime = 3;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InputShaftMetadata = new FieldMetadata(nameof(InputShaft), 1, 1, 8, typeof(HamJet.Types.PLETypes.InputShaftDevice));
        public static FieldMetadata ShaftBrakeIsFittedMetadata = new FieldMetadata(nameof(ShaftBrakeIsFitted), 2, 1, 1, typeof(bool));
        public static FieldMetadata ShaftBrakeEngageCurrentThresholdMetadata = new FieldMetadata(nameof(ShaftBrakeEngageCurrentThreshold), 3, 1, 16, typeof(HamJet.Types.HJTypes.CurrentBipolar));
        public static FieldMetadata ShaftBrakeMaximumEngageRPMMetadata = new FieldMetadata(nameof(ShaftBrakeMaximumEngageRPM), 4, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata ShaftBrakeMaximumHoldRPMMetadata = new FieldMetadata(nameof(ShaftBrakeMaximumHoldRPM), 5, 1, 16, typeof(HamJet.Types.PLETypes.RPM));
        public static FieldMetadata ShaftBrakeEngageTimeMetadata = new FieldMetadata(nameof(ShaftBrakeEngageTime), 6, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));
        public static FieldMetadata ShaftBrakeDisengageTimeMetadata = new FieldMetadata(nameof(ShaftBrakeDisengageTime), 7, 1, 16, typeof(HamJet.Types.HJTypes.TimeInterval));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InputShaftMetadata,
            ShaftBrakeIsFittedMetadata,
            ShaftBrakeEngageCurrentThresholdMetadata,
            ShaftBrakeMaximumEngageRPMMetadata,
            ShaftBrakeMaximumHoldRPMMetadata,
            ShaftBrakeEngageTimeMetadata,
            ShaftBrakeDisengageTimeMetadata,
        };


        /// Create a new, unfilled parameter group
        public PowertrainSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PowertrainSettings(HamJet.Types.PLETypes.InputShaftDevice inputshaft, bool shaftbrakeisfitted, HamJet.Types.HJTypes.CurrentBipolar shaftbrakeengagecurrentthreshold, HamJet.Types.PLETypes.RPM shaftbrakemaximumengagerpm, HamJet.Types.PLETypes.RPM shaftbrakemaximumholdrpm, HamJet.Types.HJTypes.TimeInterval shaftbrakeengagetime, HamJet.Types.HJTypes.TimeInterval shaftbrakedisengagetime)
        {
            
            this.InputShaft = inputshaft;
            this.ShaftBrakeIsFitted = shaftbrakeisfitted;
            this.ShaftBrakeEngageCurrentThreshold = shaftbrakeengagecurrentthreshold;
            this.ShaftBrakeMaximumEngageRPM = shaftbrakemaximumengagerpm;
            this.ShaftBrakeMaximumHoldRPM = shaftbrakemaximumholdrpm;
            this.ShaftBrakeEngageTime = shaftbrakeengagetime;
            this.ShaftBrakeDisengageTime = shaftbrakedisengagetime;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InputShaft=" + InputShaft.ToString()
                     + " " +
                    "ShaftBrakeIsFitted=" + ShaftBrakeIsFitted.ToString()
                     + " " +
                    "ShaftBrakeEngageCurrentThreshold=" + ShaftBrakeEngageCurrentThreshold.ToString()
                     + " " +
                    "ShaftBrakeMaximumEngageRPM=" + ShaftBrakeMaximumEngageRPM.ToString()
                     + " " +
                    "ShaftBrakeMaximumHoldRPM=" + ShaftBrakeMaximumHoldRPM.ToString()
                     + " " +
                    "ShaftBrakeEngageTime=" + ShaftBrakeEngageTime.ToString()
                     + " " +
                    "ShaftBrakeDisengageTime=" + ShaftBrakeDisengageTime.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPowertrainSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                InputShaft.PackInto( packer );

                //
                // Extension. 2024-ShaftBrake

                ShaftBrakeIsFitted.PackInto( 1, packer );

                ShaftBrakeEngageCurrentThreshold.PackInto( packer );

                ShaftBrakeMaximumEngageRPM.PackInto( packer );

                ShaftBrakeMaximumHoldRPM.PackInto( packer );

                ShaftBrakeEngageTime.PackInto( packer );

                ShaftBrakeDisengageTime.PackInto( packer );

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
            if ( bufferLength < 1 )
            {
                // Fail - message too small!
                return false;
            }

            InputShaft.UnpackFrom( unpacker );

            if ( bufferLength < 12 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. 2024-ShaftBrake
            //

            ShaftBrakeIsFitted.UnpackFrom( 1, unpacker );

            ShaftBrakeEngageCurrentThreshold.UnpackFrom( unpacker );

            ShaftBrakeMaximumEngageRPM.UnpackFrom( unpacker );

            ShaftBrakeMaximumHoldRPM.UnpackFrom( unpacker );

            ShaftBrakeEngageTime.UnpackFrom( unpacker );

            ShaftBrakeDisengageTime.UnpackFrom( unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.InputShaft):
                    value = this.InputShaft;
                    break;
                case nameof(this.ShaftBrakeIsFitted):
                    value = this.ShaftBrakeIsFitted;
                    break;
                case nameof(this.ShaftBrakeEngageCurrentThreshold):
                    value = this.ShaftBrakeEngageCurrentThreshold;
                    break;
                case nameof(this.ShaftBrakeMaximumEngageRPM):
                    value = this.ShaftBrakeMaximumEngageRPM;
                    break;
                case nameof(this.ShaftBrakeMaximumHoldRPM):
                    value = this.ShaftBrakeMaximumHoldRPM;
                    break;
                case nameof(this.ShaftBrakeEngageTime):
                    value = this.ShaftBrakeEngageTime;
                    break;
                case nameof(this.ShaftBrakeDisengageTime):
                    value = this.ShaftBrakeDisengageTime;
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
                    this.InputShaft = (HamJet.Types.PLETypes.InputShaftDevice)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ShaftBrakeIsFitted = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ShaftBrakeEngageCurrentThreshold = (HamJet.Types.HJTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.ShaftBrakeMaximumEngageRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ShaftBrakeMaximumHoldRPM = (HamJet.Types.PLETypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.ShaftBrakeEngageTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.ShaftBrakeDisengageTime = (HamJet.Types.HJTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ff77
    //////////////////////////////////////////////////////////////////////////////
    public class PowertrainOverrides : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.ShaftBrakeStateOverride ShaftBrakeStateOverride = new HamJet.Types.PLETypes.ShaftBrakeStateOverride();
        public bool ShaftBrakeInhibit = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ShaftBrakeStateOverrideMetadata = new FieldMetadata(nameof(ShaftBrakeStateOverride), 1, 1, 3, typeof(HamJet.Types.PLETypes.ShaftBrakeStateOverride));
        public static FieldMetadata ShaftBrakeInhibitMetadata = new FieldMetadata(nameof(ShaftBrakeInhibit), 2, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ShaftBrakeStateOverrideMetadata,
            ShaftBrakeInhibitMetadata,
        };


        /// Create a new, unfilled parameter group
        public PowertrainOverrides()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public PowertrainOverrides(HamJet.Types.PLETypes.ShaftBrakeStateOverride shaftbrakestateoverride, bool shaftbrakeinhibit)
        {
            
            this.ShaftBrakeStateOverride = shaftbrakestateoverride;
            this.ShaftBrakeInhibit = shaftbrakeinhibit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ShaftBrakeStateOverride=" + ShaftBrakeStateOverride.ToString()
                     + " " +
                    "ShaftBrakeInhibit=" + ShaftBrakeInhibit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNPowertrainOverrides; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1); }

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

                ShaftBrakeStateOverride.PackInto( packer );

                ShaftBrakeInhibit.PackInto( 1, packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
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

            ShaftBrakeStateOverride.UnpackFrom( unpacker );

            ShaftBrakeInhibit.UnpackFrom( 1, unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ShaftBrakeStateOverride):
                    value = this.ShaftBrakeStateOverride;
                    break;
                case nameof(this.ShaftBrakeInhibit):
                    value = this.ShaftBrakeInhibit;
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
                    this.ShaftBrakeStateOverride = (HamJet.Types.PLETypes.ShaftBrakeStateOverride)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ShaftBrakeInhibit = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffca
    //////////////////////////////////////////////////////////////////////////////
    public class JetSimSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool GearboxFitted = new bool();
        public HamJet.Types.PLETypes.TemperatureLow AmbientTemperature = new HamJet.Types.PLETypes.TemperatureLow();
        public HamJet.Types.PLETypes.DD176 FixedAddress = new HamJet.Types.PLETypes.DD176();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GearboxFittedMetadata = new FieldMetadata(nameof(GearboxFitted), 1, 1, 1, typeof(bool));
        public static FieldMetadata AmbientTemperatureMetadata = new FieldMetadata(nameof(AmbientTemperature), 3, 1, 16, typeof(HamJet.Types.PLETypes.TemperatureLow));
        public static FieldMetadata FixedAddressMetadata = new FieldMetadata(nameof(FixedAddress), 4, 1, 8, typeof(HamJet.Types.PLETypes.DD176));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GearboxFittedMetadata,
            AmbientTemperatureMetadata,
            FixedAddressMetadata,
        };


        /// Create a new, unfilled parameter group
        public JetSimSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public JetSimSettings(bool gearboxfitted, HamJet.Types.PLETypes.TemperatureLow ambienttemperature, HamJet.Types.PLETypes.DD176 fixedaddress)
        {
            
            this.GearboxFitted = gearboxfitted;
            this.AmbientTemperature = ambienttemperature;
            this.FixedAddress = fixedaddress;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "GearboxFitted=" + GearboxFitted.ToString()
                     + " " +
                    "AmbientTemperature=" + AmbientTemperature.ToString()
                     + " " +
                    "FixedAddress=" + FixedAddress.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNJetSimSettings; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (4); }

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

                GearboxFitted.PackInto( 1, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );

                AmbientTemperature.PackInto( packer );

                FixedAddress.PackInto( packer );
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
            if ( bufferLength < 4 )
            {
                // Fail - message too small!
                return false;
            }

            GearboxFitted.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);

            AmbientTemperature.UnpackFrom( unpacker );

            FixedAddress.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.GearboxFitted):
                    value = this.GearboxFitted;
                    break;
                case nameof(this.AmbientTemperature):
                    value = this.AmbientTemperature;
                    break;
                case nameof(this.FixedAddress):
                    value = this.FixedAddress;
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
                    this.GearboxFitted = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.AmbientTemperature = (HamJet.Types.PLETypes.TemperatureLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.FixedAddress = (HamJet.Types.PLETypes.DD176)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffcb
    //////////////////////////////////////////////////////////////////////////////
    public class XCPToDanfossECSAdapter : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.ElectricalSystemScope ECSScope = HamJet.Types.HJTypes.ElectricalSystemScope.Vessel;
        public HamJet.Types.HJTypes.ElectricalSystemScope ESSScope = HamJet.Types.HJTypes.ElectricalSystemScope.Unknown;
        public bool UseFlagBasedPGs = false;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ECSScopeMetadata = new FieldMetadata(nameof(ECSScope), 1, 1, 4, typeof(HamJet.Types.HJTypes.ElectricalSystemScope));
        public static FieldMetadata ESSScopeMetadata = new FieldMetadata(nameof(ESSScope), 2, 1, 4, typeof(HamJet.Types.HJTypes.ElectricalSystemScope));
        public static FieldMetadata UseFlagBasedPGsMetadata = new FieldMetadata(nameof(UseFlagBasedPGs), 3, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ECSScopeMetadata,
            ESSScopeMetadata,
            UseFlagBasedPGsMetadata,
        };


        /// Create a new, unfilled parameter group
        public XCPToDanfossECSAdapter()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public XCPToDanfossECSAdapter(HamJet.Types.HJTypes.ElectricalSystemScope ecsscope, HamJet.Types.HJTypes.ElectricalSystemScope essscope, bool useflagbasedpgs)
        {
            
            this.ECSScope = ecsscope;
            this.ESSScope = essscope;
            this.UseFlagBasedPGs = useflagbasedpgs;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ECSScope=" + ECSScope.ToString()
                     + " " +
                    "ESSScope=" + ESSScope.ToString()
                     + " " +
                    "UseFlagBasedPGs=" + UseFlagBasedPGs.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNXCPToDanfossECSAdapter; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (2); }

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

                ECSScope.PackInto( packer );

                ESSScope.PackInto( packer );

                UseFlagBasedPGs.PackInto( 1, packer );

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
            if ( bufferLength < 2 )
            {
                // Fail - message too small!
                return false;
            }

            ECSScope.UnpackFrom( unpacker );

            ESSScope.UnpackFrom( unpacker );

            UseFlagBasedPGs.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ECSScope):
                    value = this.ECSScope;
                    break;
                case nameof(this.ESSScope):
                    value = this.ESSScope;
                    break;
                case nameof(this.UseFlagBasedPGs):
                    value = this.UseFlagBasedPGs;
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
                    this.ECSScope = (HamJet.Types.HJTypes.ElectricalSystemScope)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ESSScope = (HamJet.Types.HJTypes.ElectricalSystemScope)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.UseFlagBasedPGs = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffcc
    //////////////////////////////////////////////////////////////////////////////
    public class EthernetInterface : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.Discrete UseAutonegotiation = HamJet.Types.HJTypes.Discrete.On;
        public HamJet.Types.HJTypes.DuplexMode DuplexMode = HamJet.Types.HJTypes.DuplexMode.Full;
        public HamJet.Types.HJTypes.EthernetSpeed Speed = HamJet.Types.HJTypes.EthernetSpeed.Speed100M;
        public byte[] IPAddress = new byte[4] { 192,  168,  1,  20 };
        public byte[] NetworkMask = new byte[4] { 255,  255,  255,  0 };
        public byte[] Gateway = new byte[4] { 192,  168,  1,  1 };

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata UseAutonegotiationMetadata = new FieldMetadata(nameof(UseAutonegotiation), 1, 1, 2, typeof(HamJet.Types.HJTypes.Discrete));
        public static FieldMetadata DuplexModeMetadata = new FieldMetadata(nameof(DuplexMode), 2, 1, 2, typeof(HamJet.Types.HJTypes.DuplexMode));
        public static FieldMetadata SpeedMetadata = new FieldMetadata(nameof(Speed), 3, 1, 3, typeof(HamJet.Types.HJTypes.EthernetSpeed));
        public static FieldMetadata IPAddressMetadata = new FieldMetadata(nameof(IPAddress), 4, 4, 8, typeof(byte[]));
        public static FieldMetadata NetworkMaskMetadata = new FieldMetadata(nameof(NetworkMask), 5, 4, 8, typeof(byte[]));
        public static FieldMetadata GatewayMetadata = new FieldMetadata(nameof(Gateway), 6, 4, 8, typeof(byte[]));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            UseAutonegotiationMetadata,
            DuplexModeMetadata,
            SpeedMetadata,
            IPAddressMetadata,
            NetworkMaskMetadata,
            GatewayMetadata,
        };


        /// Create a new, unfilled parameter group
        public EthernetInterface()
        {
            
        for (uint i=0; i< 4; i++)
        {
            IPAddress[i] = new byte();
        }
        for (uint i=0; i< 4; i++)
        {
            NetworkMask[i] = new byte();
        }
        for (uint i=0; i< 4; i++)
        {
            Gateway[i] = new byte();
        }
        }
        /// Create a new parameter group filled with the given values
        public EthernetInterface(HamJet.Types.HJTypes.Discrete useautonegotiation, HamJet.Types.HJTypes.DuplexMode duplexmode, HamJet.Types.HJTypes.EthernetSpeed speed, byte[] ipaddress, uint numIPAddress, byte[] networkmask, uint numNetworkMask, byte[] gateway, uint numGateway)
        {
            
            uint toCopy;
            this.UseAutonegotiation = useautonegotiation;
            this.DuplexMode = duplexmode;
            this.Speed = speed;
            toCopy = numIPAddress;
            if (numIPAddress > 4)
            {
                toCopy = 4;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.IPAddress[i] = ipaddress[i];
            }
            toCopy = numNetworkMask;
            if (numNetworkMask > 4)
            {
                toCopy = 4;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.NetworkMask[i] = networkmask[i];
            }
            toCopy = numGateway;
            if (numGateway > 4)
            {
                toCopy = 4;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.Gateway[i] = gateway[i];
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
                    "UseAutonegotiation=" + UseAutonegotiation.ToString()
                     + " " +
                    "DuplexMode=" + DuplexMode.ToString()
                     + " " +
                    "Speed=" + Speed.ToString()
                     + " " +
                    "IPAddress=" + "["+IPAddress[0].ToString()+"]" + "["+IPAddress[1].ToString()+"]" + "["+IPAddress[2].ToString()+"]" + "["+IPAddress[3].ToString()+"]"
                     + " " +
                    "NetworkMask=" + "["+NetworkMask[0].ToString()+"]" + "["+NetworkMask[1].ToString()+"]" + "["+NetworkMask[2].ToString()+"]" + "["+NetworkMask[3].ToString()+"]"
                     + " " +
                    "Gateway=" + "["+Gateway[0].ToString()+"]" + "["+Gateway[1].ToString()+"]" + "["+Gateway[2].ToString()+"]" + "["+Gateway[3].ToString()+"]"
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEthernetInterface; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                UseAutonegotiation.PackInto( packer );

                DuplexMode.PackInto( packer );

                Speed.PackInto( packer );

                for (uint i = 0; i < 4; i++)
                {
                    IPAddress[i].PackInto( 8, packer );
                }

                for (uint i = 0; i < 4; i++)
                {
                    NetworkMask[i].PackInto( 8, packer );
                }

                for (uint i = 0; i < 4; i++)
                {
                    Gateway[i].PackInto( 8, packer );
                }

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );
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

            UseAutonegotiation.UnpackFrom( unpacker );

            DuplexMode.UnpackFrom( unpacker );

            Speed.UnpackFrom( unpacker );

            for (uint i = 0; i < 4; i++)
            {
                IPAddress[i].UnpackFrom( 8, unpacker );
            }

            for (uint i = 0; i < 4; i++)
            {
                NetworkMask[i].UnpackFrom( 8, unpacker );
            }

            for (uint i = 0; i < 4; i++)
            {
                Gateway[i].UnpackFrom( 8, unpacker );
            }

            // 1 bit fill
            unpacker.Skip(1);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.UseAutonegotiation):
                    value = this.UseAutonegotiation;
                    break;
                case nameof(this.DuplexMode):
                    value = this.DuplexMode;
                    break;
                case nameof(this.Speed):
                    value = this.Speed;
                    break;
                case nameof(this.IPAddress):
                    value = this.IPAddress;
                    break;
                case nameof(this.NetworkMask):
                    value = this.NetworkMask;
                    break;
                case nameof(this.Gateway):
                    value = this.Gateway;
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
                    this.UseAutonegotiation = (HamJet.Types.HJTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DuplexMode = (HamJet.Types.HJTypes.DuplexMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Speed = (HamJet.Types.HJTypes.EthernetSpeed)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.IPAddress[arrayIndex] = (byte)value;
                    break;
                case 5:
                    this.NetworkMask[arrayIndex] = (byte)value;
                    break;
                case 6:
                    this.Gateway[arrayIndex] = (byte)value;
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffcd
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricalControlSystem : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte[] IPAddress = new byte[4] { 127,  0,  0,  1 };
        public HamJet.Types.HJTypes.InternetPort ModbusTCPPort = 5020;
        public HamJet.Types.HJTypes.PercentageBipolar SOCFullLimit = 16000;
        public HamJet.Types.HJTypes.PercentageBipolar SOCLowLimit = 6000;
        public HamJet.Types.HJTypes.PercentageBipolar SOCLowLowLimit = 4000;
        public HamJet.Types.HJTypes.BatteryConnectionMode BatteryConnectionMode = HamJet.Types.HJTypes.BatteryConnectionMode.Discharge;
        public HamJet.Types.HJTypes.VoltageVeryHigh DCLinkLowVoltageWarningLimit = new HamJet.Types.HJTypes.VoltageVeryHigh( HamJet.Types.HJTypes.VoltageVeryHigh.Values.NotFitted );
        public HamJet.Types.HJTypes.VoltageVeryHigh DCLinkLowVoltageLimit = new HamJet.Types.HJTypes.VoltageVeryHigh( HamJet.Types.HJTypes.VoltageVeryHigh.Values.NotFitted );
        public HamJet.Types.HJTypes.VoltageVeryHigh DCLinkHighVoltageWarningLimit = new HamJet.Types.HJTypes.VoltageVeryHigh( HamJet.Types.HJTypes.VoltageVeryHigh.Values.NotFitted );
        public HamJet.Types.HJTypes.VoltageVeryHigh DCLinkHighVoltageLimit = new HamJet.Types.HJTypes.VoltageVeryHigh( HamJet.Types.HJTypes.VoltageVeryHigh.Values.NotFitted );
        public HamJet.Types.HJTypes.TimeIntervalUltraHigh DCLinkVoltageRiseTime = new HamJet.Types.HJTypes.TimeIntervalUltraHigh( HamJet.Types.HJTypes.TimeIntervalUltraHigh.Values.NotFitted );

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata IPAddressMetadata = new FieldMetadata(nameof(IPAddress), 1, 4, 8, typeof(byte[]));
        public static FieldMetadata ModbusTCPPortMetadata = new FieldMetadata(nameof(ModbusTCPPort), 2, 1, 17, typeof(HamJet.Types.HJTypes.InternetPort));
        public static FieldMetadata SOCFullLimitMetadata = new FieldMetadata(nameof(SOCFullLimit), 3, 1, 16, typeof(HamJet.Types.HJTypes.PercentageBipolar));
        public static FieldMetadata SOCLowLimitMetadata = new FieldMetadata(nameof(SOCLowLimit), 4, 1, 16, typeof(HamJet.Types.HJTypes.PercentageBipolar));
        public static FieldMetadata SOCLowLowLimitMetadata = new FieldMetadata(nameof(SOCLowLowLimit), 5, 1, 16, typeof(HamJet.Types.HJTypes.PercentageBipolar));
        public static FieldMetadata BatteryConnectionModeMetadata = new FieldMetadata(nameof(BatteryConnectionMode), 6, 1, 3, typeof(HamJet.Types.HJTypes.BatteryConnectionMode));
        public static FieldMetadata DCLinkLowVoltageWarningLimitMetadata = new FieldMetadata(nameof(DCLinkLowVoltageWarningLimit), 7, 1, 16, typeof(HamJet.Types.HJTypes.VoltageVeryHigh));
        public static FieldMetadata DCLinkLowVoltageLimitMetadata = new FieldMetadata(nameof(DCLinkLowVoltageLimit), 8, 1, 16, typeof(HamJet.Types.HJTypes.VoltageVeryHigh));
        public static FieldMetadata DCLinkHighVoltageWarningLimitMetadata = new FieldMetadata(nameof(DCLinkHighVoltageWarningLimit), 9, 1, 16, typeof(HamJet.Types.HJTypes.VoltageVeryHigh));
        public static FieldMetadata DCLinkHighVoltageLimitMetadata = new FieldMetadata(nameof(DCLinkHighVoltageLimit), 10, 1, 16, typeof(HamJet.Types.HJTypes.VoltageVeryHigh));
        public static FieldMetadata DCLinkVoltageRiseTimeMetadata = new FieldMetadata(nameof(DCLinkVoltageRiseTime), 11, 1, 16, typeof(HamJet.Types.HJTypes.TimeIntervalUltraHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            IPAddressMetadata,
            ModbusTCPPortMetadata,
            SOCFullLimitMetadata,
            SOCLowLimitMetadata,
            SOCLowLowLimitMetadata,
            BatteryConnectionModeMetadata,
            DCLinkLowVoltageWarningLimitMetadata,
            DCLinkLowVoltageLimitMetadata,
            DCLinkHighVoltageWarningLimitMetadata,
            DCLinkHighVoltageLimitMetadata,
            DCLinkVoltageRiseTimeMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricalControlSystem()
        {
            
        for (uint i=0; i< 4; i++)
        {
            IPAddress[i] = new byte();
        }
        }
        /// Create a new parameter group filled with the given values
        public ElectricalControlSystem(byte[] ipaddress, uint numIPAddress, HamJet.Types.HJTypes.InternetPort modbustcpport, HamJet.Types.HJTypes.PercentageBipolar socfulllimit, HamJet.Types.HJTypes.PercentageBipolar soclowlimit, HamJet.Types.HJTypes.PercentageBipolar soclowlowlimit, HamJet.Types.HJTypes.BatteryConnectionMode batteryconnectionmode, HamJet.Types.HJTypes.VoltageVeryHigh dclinklowvoltagewarninglimit, HamJet.Types.HJTypes.VoltageVeryHigh dclinklowvoltagelimit, HamJet.Types.HJTypes.VoltageVeryHigh dclinkhighvoltagewarninglimit, HamJet.Types.HJTypes.VoltageVeryHigh dclinkhighvoltagelimit, HamJet.Types.HJTypes.TimeIntervalUltraHigh dclinkvoltagerisetime)
        {
            
            uint toCopy;
            toCopy = numIPAddress;
            if (numIPAddress > 4)
            {
                toCopy = 4;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.IPAddress[i] = ipaddress[i];
            }
            this.ModbusTCPPort = modbustcpport;
            this.SOCFullLimit = socfulllimit;
            this.SOCLowLimit = soclowlimit;
            this.SOCLowLowLimit = soclowlowlimit;
            this.BatteryConnectionMode = batteryconnectionmode;
            this.DCLinkLowVoltageWarningLimit = dclinklowvoltagewarninglimit;
            this.DCLinkLowVoltageLimit = dclinklowvoltagelimit;
            this.DCLinkHighVoltageWarningLimit = dclinkhighvoltagewarninglimit;
            this.DCLinkHighVoltageLimit = dclinkhighvoltagelimit;
            this.DCLinkVoltageRiseTime = dclinkvoltagerisetime;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "IPAddress=" + "["+IPAddress[0].ToString()+"]" + "["+IPAddress[1].ToString()+"]" + "["+IPAddress[2].ToString()+"]" + "["+IPAddress[3].ToString()+"]"
                     + " " +
                    "ModbusTCPPort=" + ModbusTCPPort.ToString()
                     + " " +
                    "SOCFullLimit=" + SOCFullLimit.ToString()
                     + " " +
                    "SOCLowLimit=" + SOCLowLimit.ToString()
                     + " " +
                    "SOCLowLowLimit=" + SOCLowLowLimit.ToString()
                     + " " +
                    "BatteryConnectionMode=" + BatteryConnectionMode.ToString()
                     + " " +
                    "DCLinkLowVoltageWarningLimit=" + DCLinkLowVoltageWarningLimit.ToString()
                     + " " +
                    "DCLinkLowVoltageLimit=" + DCLinkLowVoltageLimit.ToString()
                     + " " +
                    "DCLinkHighVoltageWarningLimit=" + DCLinkHighVoltageWarningLimit.ToString()
                     + " " +
                    "DCLinkHighVoltageLimit=" + DCLinkHighVoltageLimit.ToString()
                     + " " +
                    "DCLinkVoltageRiseTime=" + DCLinkVoltageRiseTime.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricalControlSystem; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (23); }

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

                for (uint i = 0; i < 4; i++)
                {
                    IPAddress[i].PackInto( 8, packer );
                }

                ModbusTCPPort.PackInto( packer );

                SOCFullLimit.PackInto( packer );

                SOCLowLimit.PackInto( packer );

                SOCLowLowLimit.PackInto( packer );

                BatteryConnectionMode.PackInto( packer );

                DCLinkLowVoltageWarningLimit.PackInto( packer );

                DCLinkLowVoltageLimit.PackInto( packer );

                DCLinkHighVoltageWarningLimit.PackInto( packer );

                DCLinkHighVoltageLimit.PackInto( packer );

                DCLinkVoltageRiseTime.PackInto( packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );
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
            if ( bufferLength < 23 )
            {
                // Fail - message too small!
                return false;
            }

            for (uint i = 0; i < 4; i++)
            {
                IPAddress[i].UnpackFrom( 8, unpacker );
            }

            ModbusTCPPort.UnpackFrom( unpacker );

            SOCFullLimit.UnpackFrom( unpacker );

            SOCLowLimit.UnpackFrom( unpacker );

            SOCLowLowLimit.UnpackFrom( unpacker );

            BatteryConnectionMode.UnpackFrom( unpacker );

            DCLinkLowVoltageWarningLimit.UnpackFrom( unpacker );

            DCLinkLowVoltageLimit.UnpackFrom( unpacker );

            DCLinkHighVoltageWarningLimit.UnpackFrom( unpacker );

            DCLinkHighVoltageLimit.UnpackFrom( unpacker );

            DCLinkVoltageRiseTime.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.IPAddress):
                    value = this.IPAddress;
                    break;
                case nameof(this.ModbusTCPPort):
                    value = this.ModbusTCPPort;
                    break;
                case nameof(this.SOCFullLimit):
                    value = this.SOCFullLimit;
                    break;
                case nameof(this.SOCLowLimit):
                    value = this.SOCLowLimit;
                    break;
                case nameof(this.SOCLowLowLimit):
                    value = this.SOCLowLowLimit;
                    break;
                case nameof(this.BatteryConnectionMode):
                    value = this.BatteryConnectionMode;
                    break;
                case nameof(this.DCLinkLowVoltageWarningLimit):
                    value = this.DCLinkLowVoltageWarningLimit;
                    break;
                case nameof(this.DCLinkLowVoltageLimit):
                    value = this.DCLinkLowVoltageLimit;
                    break;
                case nameof(this.DCLinkHighVoltageWarningLimit):
                    value = this.DCLinkHighVoltageWarningLimit;
                    break;
                case nameof(this.DCLinkHighVoltageLimit):
                    value = this.DCLinkHighVoltageLimit;
                    break;
                case nameof(this.DCLinkVoltageRiseTime):
                    value = this.DCLinkVoltageRiseTime;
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
                    this.IPAddress[arrayIndex] = (byte)value;
                    break;
                case 2:
                    this.ModbusTCPPort = (HamJet.Types.HJTypes.InternetPort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.SOCFullLimit = (HamJet.Types.HJTypes.PercentageBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.SOCLowLimit = (HamJet.Types.HJTypes.PercentageBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.SOCLowLowLimit = (HamJet.Types.HJTypes.PercentageBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.BatteryConnectionMode = (HamJet.Types.HJTypes.BatteryConnectionMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DCLinkLowVoltageWarningLimit = (HamJet.Types.HJTypes.VoltageVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.DCLinkLowVoltageLimit = (HamJet.Types.HJTypes.VoltageVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.DCLinkHighVoltageWarningLimit = (HamJet.Types.HJTypes.VoltageVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.DCLinkHighVoltageLimit = (HamJet.Types.HJTypes.VoltageVeryHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.DCLinkVoltageRiseTime = (HamJet.Types.HJTypes.TimeIntervalUltraHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffce
    //////////////////////////////////////////////////////////////////////////////
    public class EnergyStorageSystem : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte[] IPAddress = new byte[4] { 127,  0,  0,  1 };
        public HamJet.Types.HJTypes.InternetPort ModbusTCPPort = 5021;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata IPAddressMetadata = new FieldMetadata(nameof(IPAddress), 1, 4, 8, typeof(byte[]));
        public static FieldMetadata ModbusTCPPortMetadata = new FieldMetadata(nameof(ModbusTCPPort), 2, 1, 17, typeof(HamJet.Types.HJTypes.InternetPort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            IPAddressMetadata,
            ModbusTCPPortMetadata,
        };


        /// Create a new, unfilled parameter group
        public EnergyStorageSystem()
        {
            
        for (uint i=0; i< 4; i++)
        {
            IPAddress[i] = new byte();
        }
        }
        /// Create a new parameter group filled with the given values
        public EnergyStorageSystem(byte[] ipaddress, uint numIPAddress, HamJet.Types.HJTypes.InternetPort modbustcpport)
        {
            
            uint toCopy;
            toCopy = numIPAddress;
            if (numIPAddress > 4)
            {
                toCopy = 4;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.IPAddress[i] = ipaddress[i];
            }
            this.ModbusTCPPort = modbustcpport;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "IPAddress=" + "["+IPAddress[0].ToString()+"]" + "["+IPAddress[1].ToString()+"]" + "["+IPAddress[2].ToString()+"]" + "["+IPAddress[3].ToString()+"]"
                     + " " +
                    "ModbusTCPPort=" + ModbusTCPPort.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEnergyStorageSystem; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (7); }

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

                for (uint i = 0; i < 4; i++)
                {
                    IPAddress[i].PackInto( 8, packer );
                }

                ModbusTCPPort.PackInto( packer );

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
            if ( bufferLength < 7 )
            {
                // Fail - message too small!
                return false;
            }

            for (uint i = 0; i < 4; i++)
            {
                IPAddress[i].UnpackFrom( 8, unpacker );
            }

            ModbusTCPPort.UnpackFrom( unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.IPAddress):
                    value = this.IPAddress;
                    break;
                case nameof(this.ModbusTCPPort):
                    value = this.ModbusTCPPort;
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
                    this.IPAddress[arrayIndex] = (byte)value;
                    break;
                case 2:
                    this.ModbusTCPPort = (HamJet.Types.HJTypes.InternetPort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffcf
    //////////////////////////////////////////////////////////////////////////////
    public class BasicUnitConfiguration : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.HJTypes.PropulsionLineLocation Location = HamJet.Types.HJTypes.PropulsionLineLocation.Unknown;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 3, typeof(HamJet.Types.HJTypes.PropulsionLineLocation));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
        };


        /// Create a new, unfilled parameter group
        public BasicUnitConfiguration()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BasicUnitConfiguration(HamJet.Types.HJTypes.PropulsionLineLocation location)
        {
            
            this.Location = location;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Location=" + Location.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBasicUnitConfiguration; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (1); }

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

                Location.PackInto( packer );

                // 5 bit fill
                packer.Add( 0xFFFFFFFFu, 5 );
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

            Location.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Location):
                    value = this.Location;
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
                    this.Location = (HamJet.Types.HJTypes.PropulsionLineLocation)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffd0
    //////////////////////////////////////////////////////////////////////////////
    public class DigitalInputConfiguration : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.InputFunction DIN1Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction DIN2Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction DIN3Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction DIN4Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction DIN5Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction DIN6Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN1Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN2Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN3Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN4Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN5Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN6Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN7Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction XDIN8Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN1Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN2Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN3Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN4Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN5Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN6Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN7Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction X2DIN8Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO9Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO10Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO11Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO12Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO13Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO14Function = new HamJet.Types.PLETypes.InputFunction();
        public HamJet.Types.PLETypes.InputFunction GPIO15Function = new HamJet.Types.PLETypes.InputFunction();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DIN1FunctionMetadata = new FieldMetadata(nameof(DIN1Function), 1, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata DIN2FunctionMetadata = new FieldMetadata(nameof(DIN2Function), 2, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata DIN3FunctionMetadata = new FieldMetadata(nameof(DIN3Function), 3, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata DIN4FunctionMetadata = new FieldMetadata(nameof(DIN4Function), 4, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata DIN5FunctionMetadata = new FieldMetadata(nameof(DIN5Function), 5, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata DIN6FunctionMetadata = new FieldMetadata(nameof(DIN6Function), 6, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN1FunctionMetadata = new FieldMetadata(nameof(XDIN1Function), 7, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN2FunctionMetadata = new FieldMetadata(nameof(XDIN2Function), 8, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN3FunctionMetadata = new FieldMetadata(nameof(XDIN3Function), 9, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN4FunctionMetadata = new FieldMetadata(nameof(XDIN4Function), 10, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN5FunctionMetadata = new FieldMetadata(nameof(XDIN5Function), 11, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN6FunctionMetadata = new FieldMetadata(nameof(XDIN6Function), 12, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN7FunctionMetadata = new FieldMetadata(nameof(XDIN7Function), 13, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata XDIN8FunctionMetadata = new FieldMetadata(nameof(XDIN8Function), 14, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN1FunctionMetadata = new FieldMetadata(nameof(X2DIN1Function), 15, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN2FunctionMetadata = new FieldMetadata(nameof(X2DIN2Function), 16, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN3FunctionMetadata = new FieldMetadata(nameof(X2DIN3Function), 17, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN4FunctionMetadata = new FieldMetadata(nameof(X2DIN4Function), 18, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN5FunctionMetadata = new FieldMetadata(nameof(X2DIN5Function), 19, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN6FunctionMetadata = new FieldMetadata(nameof(X2DIN6Function), 20, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN7FunctionMetadata = new FieldMetadata(nameof(X2DIN7Function), 21, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata X2DIN8FunctionMetadata = new FieldMetadata(nameof(X2DIN8Function), 22, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO9FunctionMetadata = new FieldMetadata(nameof(GPIO9Function), 23, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO10FunctionMetadata = new FieldMetadata(nameof(GPIO10Function), 24, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO11FunctionMetadata = new FieldMetadata(nameof(GPIO11Function), 25, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO12FunctionMetadata = new FieldMetadata(nameof(GPIO12Function), 26, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO13FunctionMetadata = new FieldMetadata(nameof(GPIO13Function), 27, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO14FunctionMetadata = new FieldMetadata(nameof(GPIO14Function), 28, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));
        public static FieldMetadata GPIO15FunctionMetadata = new FieldMetadata(nameof(GPIO15Function), 29, 1, 8, typeof(HamJet.Types.PLETypes.InputFunction));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DIN1FunctionMetadata,
            DIN2FunctionMetadata,
            DIN3FunctionMetadata,
            DIN4FunctionMetadata,
            DIN5FunctionMetadata,
            DIN6FunctionMetadata,
            XDIN1FunctionMetadata,
            XDIN2FunctionMetadata,
            XDIN3FunctionMetadata,
            XDIN4FunctionMetadata,
            XDIN5FunctionMetadata,
            XDIN6FunctionMetadata,
            XDIN7FunctionMetadata,
            XDIN8FunctionMetadata,
            X2DIN1FunctionMetadata,
            X2DIN2FunctionMetadata,
            X2DIN3FunctionMetadata,
            X2DIN4FunctionMetadata,
            X2DIN5FunctionMetadata,
            X2DIN6FunctionMetadata,
            X2DIN7FunctionMetadata,
            X2DIN8FunctionMetadata,
            GPIO9FunctionMetadata,
            GPIO10FunctionMetadata,
            GPIO11FunctionMetadata,
            GPIO12FunctionMetadata,
            GPIO13FunctionMetadata,
            GPIO14FunctionMetadata,
            GPIO15FunctionMetadata,
        };


        /// Create a new, unfilled parameter group
        public DigitalInputConfiguration()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DigitalInputConfiguration(HamJet.Types.PLETypes.InputFunction din1function, HamJet.Types.PLETypes.InputFunction din2function, HamJet.Types.PLETypes.InputFunction din3function, HamJet.Types.PLETypes.InputFunction din4function, HamJet.Types.PLETypes.InputFunction din5function, HamJet.Types.PLETypes.InputFunction din6function, HamJet.Types.PLETypes.InputFunction xdin1function, HamJet.Types.PLETypes.InputFunction xdin2function, HamJet.Types.PLETypes.InputFunction xdin3function, HamJet.Types.PLETypes.InputFunction xdin4function, HamJet.Types.PLETypes.InputFunction xdin5function, HamJet.Types.PLETypes.InputFunction xdin6function, HamJet.Types.PLETypes.InputFunction xdin7function, HamJet.Types.PLETypes.InputFunction xdin8function, HamJet.Types.PLETypes.InputFunction x2din1function, HamJet.Types.PLETypes.InputFunction x2din2function, HamJet.Types.PLETypes.InputFunction x2din3function, HamJet.Types.PLETypes.InputFunction x2din4function, HamJet.Types.PLETypes.InputFunction x2din5function, HamJet.Types.PLETypes.InputFunction x2din6function, HamJet.Types.PLETypes.InputFunction x2din7function, HamJet.Types.PLETypes.InputFunction x2din8function, HamJet.Types.PLETypes.InputFunction gpio9function, HamJet.Types.PLETypes.InputFunction gpio10function, HamJet.Types.PLETypes.InputFunction gpio11function, HamJet.Types.PLETypes.InputFunction gpio12function, HamJet.Types.PLETypes.InputFunction gpio13function, HamJet.Types.PLETypes.InputFunction gpio14function, HamJet.Types.PLETypes.InputFunction gpio15function)
        {
            
            this.DIN1Function = din1function;
            this.DIN2Function = din2function;
            this.DIN3Function = din3function;
            this.DIN4Function = din4function;
            this.DIN5Function = din5function;
            this.DIN6Function = din6function;
            this.XDIN1Function = xdin1function;
            this.XDIN2Function = xdin2function;
            this.XDIN3Function = xdin3function;
            this.XDIN4Function = xdin4function;
            this.XDIN5Function = xdin5function;
            this.XDIN6Function = xdin6function;
            this.XDIN7Function = xdin7function;
            this.XDIN8Function = xdin8function;
            this.X2DIN1Function = x2din1function;
            this.X2DIN2Function = x2din2function;
            this.X2DIN3Function = x2din3function;
            this.X2DIN4Function = x2din4function;
            this.X2DIN5Function = x2din5function;
            this.X2DIN6Function = x2din6function;
            this.X2DIN7Function = x2din7function;
            this.X2DIN8Function = x2din8function;
            this.GPIO9Function = gpio9function;
            this.GPIO10Function = gpio10function;
            this.GPIO11Function = gpio11function;
            this.GPIO12Function = gpio12function;
            this.GPIO13Function = gpio13function;
            this.GPIO14Function = gpio14function;
            this.GPIO15Function = gpio15function;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DIN1Function=" + DIN1Function.ToString()
                     + " " +
                    "DIN2Function=" + DIN2Function.ToString()
                     + " " +
                    "DIN3Function=" + DIN3Function.ToString()
                     + " " +
                    "DIN4Function=" + DIN4Function.ToString()
                     + " " +
                    "DIN5Function=" + DIN5Function.ToString()
                     + " " +
                    "DIN6Function=" + DIN6Function.ToString()
                     + " " +
                    "XDIN1Function=" + XDIN1Function.ToString()
                     + " " +
                    "XDIN2Function=" + XDIN2Function.ToString()
                     + " " +
                    "XDIN3Function=" + XDIN3Function.ToString()
                     + " " +
                    "XDIN4Function=" + XDIN4Function.ToString()
                     + " " +
                    "XDIN5Function=" + XDIN5Function.ToString()
                     + " " +
                    "XDIN6Function=" + XDIN6Function.ToString()
                     + " " +
                    "XDIN7Function=" + XDIN7Function.ToString()
                     + " " +
                    "XDIN8Function=" + XDIN8Function.ToString()
                     + " " +
                    "X2DIN1Function=" + X2DIN1Function.ToString()
                     + " " +
                    "X2DIN2Function=" + X2DIN2Function.ToString()
                     + " " +
                    "X2DIN3Function=" + X2DIN3Function.ToString()
                     + " " +
                    "X2DIN4Function=" + X2DIN4Function.ToString()
                     + " " +
                    "X2DIN5Function=" + X2DIN5Function.ToString()
                     + " " +
                    "X2DIN6Function=" + X2DIN6Function.ToString()
                     + " " +
                    "X2DIN7Function=" + X2DIN7Function.ToString()
                     + " " +
                    "X2DIN8Function=" + X2DIN8Function.ToString()
                     + " " +
                    "GPIO9Function=" + GPIO9Function.ToString()
                     + " " +
                    "GPIO10Function=" + GPIO10Function.ToString()
                     + " " +
                    "GPIO11Function=" + GPIO11Function.ToString()
                     + " " +
                    "GPIO12Function=" + GPIO12Function.ToString()
                     + " " +
                    "GPIO13Function=" + GPIO13Function.ToString()
                     + " " +
                    "GPIO14Function=" + GPIO14Function.ToString()
                     + " " +
                    "GPIO15Function=" + GPIO15Function.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDigitalInputConfiguration; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                DIN1Function.PackInto( packer );

                DIN2Function.PackInto( packer );

                DIN3Function.PackInto( packer );

                DIN4Function.PackInto( packer );

                DIN5Function.PackInto( packer );

                DIN6Function.PackInto( packer );

                XDIN1Function.PackInto( packer );

                XDIN2Function.PackInto( packer );

                XDIN3Function.PackInto( packer );

                XDIN4Function.PackInto( packer );

                XDIN5Function.PackInto( packer );

                XDIN6Function.PackInto( packer );

                XDIN7Function.PackInto( packer );

                XDIN8Function.PackInto( packer );

                X2DIN1Function.PackInto( packer );

                X2DIN2Function.PackInto( packer );

                X2DIN3Function.PackInto( packer );

                X2DIN4Function.PackInto( packer );

                X2DIN5Function.PackInto( packer );

                X2DIN6Function.PackInto( packer );

                X2DIN7Function.PackInto( packer );

                X2DIN8Function.PackInto( packer );

                GPIO9Function.PackInto( packer );

                GPIO10Function.PackInto( packer );

                GPIO11Function.PackInto( packer );

                GPIO12Function.PackInto( packer );

                GPIO13Function.PackInto( packer );

                GPIO14Function.PackInto( packer );

                GPIO15Function.PackInto( packer );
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

            DIN1Function.UnpackFrom( unpacker );

            DIN2Function.UnpackFrom( unpacker );

            DIN3Function.UnpackFrom( unpacker );

            DIN4Function.UnpackFrom( unpacker );

            DIN5Function.UnpackFrom( unpacker );

            DIN6Function.UnpackFrom( unpacker );

            XDIN1Function.UnpackFrom( unpacker );

            XDIN2Function.UnpackFrom( unpacker );

            XDIN3Function.UnpackFrom( unpacker );

            XDIN4Function.UnpackFrom( unpacker );

            XDIN5Function.UnpackFrom( unpacker );

            XDIN6Function.UnpackFrom( unpacker );

            XDIN7Function.UnpackFrom( unpacker );

            XDIN8Function.UnpackFrom( unpacker );

            X2DIN1Function.UnpackFrom( unpacker );

            X2DIN2Function.UnpackFrom( unpacker );

            X2DIN3Function.UnpackFrom( unpacker );

            X2DIN4Function.UnpackFrom( unpacker );

            X2DIN5Function.UnpackFrom( unpacker );

            X2DIN6Function.UnpackFrom( unpacker );

            X2DIN7Function.UnpackFrom( unpacker );

            X2DIN8Function.UnpackFrom( unpacker );

            GPIO9Function.UnpackFrom( unpacker );

            GPIO10Function.UnpackFrom( unpacker );

            GPIO11Function.UnpackFrom( unpacker );

            GPIO12Function.UnpackFrom( unpacker );

            GPIO13Function.UnpackFrom( unpacker );

            GPIO14Function.UnpackFrom( unpacker );

            GPIO15Function.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.DIN1Function):
                    value = this.DIN1Function;
                    break;
                case nameof(this.DIN2Function):
                    value = this.DIN2Function;
                    break;
                case nameof(this.DIN3Function):
                    value = this.DIN3Function;
                    break;
                case nameof(this.DIN4Function):
                    value = this.DIN4Function;
                    break;
                case nameof(this.DIN5Function):
                    value = this.DIN5Function;
                    break;
                case nameof(this.DIN6Function):
                    value = this.DIN6Function;
                    break;
                case nameof(this.XDIN1Function):
                    value = this.XDIN1Function;
                    break;
                case nameof(this.XDIN2Function):
                    value = this.XDIN2Function;
                    break;
                case nameof(this.XDIN3Function):
                    value = this.XDIN3Function;
                    break;
                case nameof(this.XDIN4Function):
                    value = this.XDIN4Function;
                    break;
                case nameof(this.XDIN5Function):
                    value = this.XDIN5Function;
                    break;
                case nameof(this.XDIN6Function):
                    value = this.XDIN6Function;
                    break;
                case nameof(this.XDIN7Function):
                    value = this.XDIN7Function;
                    break;
                case nameof(this.XDIN8Function):
                    value = this.XDIN8Function;
                    break;
                case nameof(this.X2DIN1Function):
                    value = this.X2DIN1Function;
                    break;
                case nameof(this.X2DIN2Function):
                    value = this.X2DIN2Function;
                    break;
                case nameof(this.X2DIN3Function):
                    value = this.X2DIN3Function;
                    break;
                case nameof(this.X2DIN4Function):
                    value = this.X2DIN4Function;
                    break;
                case nameof(this.X2DIN5Function):
                    value = this.X2DIN5Function;
                    break;
                case nameof(this.X2DIN6Function):
                    value = this.X2DIN6Function;
                    break;
                case nameof(this.X2DIN7Function):
                    value = this.X2DIN7Function;
                    break;
                case nameof(this.X2DIN8Function):
                    value = this.X2DIN8Function;
                    break;
                case nameof(this.GPIO9Function):
                    value = this.GPIO9Function;
                    break;
                case nameof(this.GPIO10Function):
                    value = this.GPIO10Function;
                    break;
                case nameof(this.GPIO11Function):
                    value = this.GPIO11Function;
                    break;
                case nameof(this.GPIO12Function):
                    value = this.GPIO12Function;
                    break;
                case nameof(this.GPIO13Function):
                    value = this.GPIO13Function;
                    break;
                case nameof(this.GPIO14Function):
                    value = this.GPIO14Function;
                    break;
                case nameof(this.GPIO15Function):
                    value = this.GPIO15Function;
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
                    this.DIN1Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DIN2Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.DIN3Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.DIN4Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.DIN5Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.DIN6Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.XDIN1Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.XDIN2Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.XDIN3Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.XDIN4Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.XDIN5Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.XDIN6Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.XDIN7Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.XDIN8Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 15:
                    this.X2DIN1Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 16:
                    this.X2DIN2Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 17:
                    this.X2DIN3Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 18:
                    this.X2DIN4Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 19:
                    this.X2DIN5Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 20:
                    this.X2DIN6Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 21:
                    this.X2DIN7Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 22:
                    this.X2DIN8Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 23:
                    this.GPIO9Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 24:
                    this.GPIO10Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 25:
                    this.GPIO11Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 26:
                    this.GPIO12Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 27:
                    this.GPIO13Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 28:
                    this.GPIO14Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 29:
                    this.GPIO15Function = (HamJet.Types.PLETypes.InputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffd1
    //////////////////////////////////////////////////////////////////////////////
    public class DigitalOutputConfiguration : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.OutputFunction DOUT1Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT2Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT3Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT4Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT5Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT6Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT7Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction DOUT8Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT1Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT2Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT3Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT4Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT5Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT6Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT7Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction XDOUT8Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT1Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT2Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT3Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT4Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT5Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT6Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT7Function = new HamJet.Types.PLETypes.OutputFunction();
        public HamJet.Types.PLETypes.OutputFunction X2DOUT8Function = new HamJet.Types.PLETypes.OutputFunction();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DOUT1FunctionMetadata = new FieldMetadata(nameof(DOUT1Function), 1, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT2FunctionMetadata = new FieldMetadata(nameof(DOUT2Function), 2, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT3FunctionMetadata = new FieldMetadata(nameof(DOUT3Function), 3, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT4FunctionMetadata = new FieldMetadata(nameof(DOUT4Function), 4, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT5FunctionMetadata = new FieldMetadata(nameof(DOUT5Function), 5, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT6FunctionMetadata = new FieldMetadata(nameof(DOUT6Function), 6, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT7FunctionMetadata = new FieldMetadata(nameof(DOUT7Function), 7, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata DOUT8FunctionMetadata = new FieldMetadata(nameof(DOUT8Function), 8, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT1FunctionMetadata = new FieldMetadata(nameof(XDOUT1Function), 9, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT2FunctionMetadata = new FieldMetadata(nameof(XDOUT2Function), 10, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT3FunctionMetadata = new FieldMetadata(nameof(XDOUT3Function), 11, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT4FunctionMetadata = new FieldMetadata(nameof(XDOUT4Function), 12, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT5FunctionMetadata = new FieldMetadata(nameof(XDOUT5Function), 13, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT6FunctionMetadata = new FieldMetadata(nameof(XDOUT6Function), 14, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT7FunctionMetadata = new FieldMetadata(nameof(XDOUT7Function), 15, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata XDOUT8FunctionMetadata = new FieldMetadata(nameof(XDOUT8Function), 16, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT1FunctionMetadata = new FieldMetadata(nameof(X2DOUT1Function), 17, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT2FunctionMetadata = new FieldMetadata(nameof(X2DOUT2Function), 18, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT3FunctionMetadata = new FieldMetadata(nameof(X2DOUT3Function), 19, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT4FunctionMetadata = new FieldMetadata(nameof(X2DOUT4Function), 20, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT5FunctionMetadata = new FieldMetadata(nameof(X2DOUT5Function), 21, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT6FunctionMetadata = new FieldMetadata(nameof(X2DOUT6Function), 22, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT7FunctionMetadata = new FieldMetadata(nameof(X2DOUT7Function), 23, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));
        public static FieldMetadata X2DOUT8FunctionMetadata = new FieldMetadata(nameof(X2DOUT8Function), 24, 1, 8, typeof(HamJet.Types.PLETypes.OutputFunction));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DOUT1FunctionMetadata,
            DOUT2FunctionMetadata,
            DOUT3FunctionMetadata,
            DOUT4FunctionMetadata,
            DOUT5FunctionMetadata,
            DOUT6FunctionMetadata,
            DOUT7FunctionMetadata,
            DOUT8FunctionMetadata,
            XDOUT1FunctionMetadata,
            XDOUT2FunctionMetadata,
            XDOUT3FunctionMetadata,
            XDOUT4FunctionMetadata,
            XDOUT5FunctionMetadata,
            XDOUT6FunctionMetadata,
            XDOUT7FunctionMetadata,
            XDOUT8FunctionMetadata,
            X2DOUT1FunctionMetadata,
            X2DOUT2FunctionMetadata,
            X2DOUT3FunctionMetadata,
            X2DOUT4FunctionMetadata,
            X2DOUT5FunctionMetadata,
            X2DOUT6FunctionMetadata,
            X2DOUT7FunctionMetadata,
            X2DOUT8FunctionMetadata,
        };


        /// Create a new, unfilled parameter group
        public DigitalOutputConfiguration()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DigitalOutputConfiguration(HamJet.Types.PLETypes.OutputFunction dout1function, HamJet.Types.PLETypes.OutputFunction dout2function, HamJet.Types.PLETypes.OutputFunction dout3function, HamJet.Types.PLETypes.OutputFunction dout4function, HamJet.Types.PLETypes.OutputFunction dout5function, HamJet.Types.PLETypes.OutputFunction dout6function, HamJet.Types.PLETypes.OutputFunction dout7function, HamJet.Types.PLETypes.OutputFunction dout8function, HamJet.Types.PLETypes.OutputFunction xdout1function, HamJet.Types.PLETypes.OutputFunction xdout2function, HamJet.Types.PLETypes.OutputFunction xdout3function, HamJet.Types.PLETypes.OutputFunction xdout4function, HamJet.Types.PLETypes.OutputFunction xdout5function, HamJet.Types.PLETypes.OutputFunction xdout6function, HamJet.Types.PLETypes.OutputFunction xdout7function, HamJet.Types.PLETypes.OutputFunction xdout8function, HamJet.Types.PLETypes.OutputFunction x2dout1function, HamJet.Types.PLETypes.OutputFunction x2dout2function, HamJet.Types.PLETypes.OutputFunction x2dout3function, HamJet.Types.PLETypes.OutputFunction x2dout4function, HamJet.Types.PLETypes.OutputFunction x2dout5function, HamJet.Types.PLETypes.OutputFunction x2dout6function, HamJet.Types.PLETypes.OutputFunction x2dout7function, HamJet.Types.PLETypes.OutputFunction x2dout8function)
        {
            
            this.DOUT1Function = dout1function;
            this.DOUT2Function = dout2function;
            this.DOUT3Function = dout3function;
            this.DOUT4Function = dout4function;
            this.DOUT5Function = dout5function;
            this.DOUT6Function = dout6function;
            this.DOUT7Function = dout7function;
            this.DOUT8Function = dout8function;
            this.XDOUT1Function = xdout1function;
            this.XDOUT2Function = xdout2function;
            this.XDOUT3Function = xdout3function;
            this.XDOUT4Function = xdout4function;
            this.XDOUT5Function = xdout5function;
            this.XDOUT6Function = xdout6function;
            this.XDOUT7Function = xdout7function;
            this.XDOUT8Function = xdout8function;
            this.X2DOUT1Function = x2dout1function;
            this.X2DOUT2Function = x2dout2function;
            this.X2DOUT3Function = x2dout3function;
            this.X2DOUT4Function = x2dout4function;
            this.X2DOUT5Function = x2dout5function;
            this.X2DOUT6Function = x2dout6function;
            this.X2DOUT7Function = x2dout7function;
            this.X2DOUT8Function = x2dout8function;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DOUT1Function=" + DOUT1Function.ToString()
                     + " " +
                    "DOUT2Function=" + DOUT2Function.ToString()
                     + " " +
                    "DOUT3Function=" + DOUT3Function.ToString()
                     + " " +
                    "DOUT4Function=" + DOUT4Function.ToString()
                     + " " +
                    "DOUT5Function=" + DOUT5Function.ToString()
                     + " " +
                    "DOUT6Function=" + DOUT6Function.ToString()
                     + " " +
                    "DOUT7Function=" + DOUT7Function.ToString()
                     + " " +
                    "DOUT8Function=" + DOUT8Function.ToString()
                     + " " +
                    "XDOUT1Function=" + XDOUT1Function.ToString()
                     + " " +
                    "XDOUT2Function=" + XDOUT2Function.ToString()
                     + " " +
                    "XDOUT3Function=" + XDOUT3Function.ToString()
                     + " " +
                    "XDOUT4Function=" + XDOUT4Function.ToString()
                     + " " +
                    "XDOUT5Function=" + XDOUT5Function.ToString()
                     + " " +
                    "XDOUT6Function=" + XDOUT6Function.ToString()
                     + " " +
                    "XDOUT7Function=" + XDOUT7Function.ToString()
                     + " " +
                    "XDOUT8Function=" + XDOUT8Function.ToString()
                     + " " +
                    "X2DOUT1Function=" + X2DOUT1Function.ToString()
                     + " " +
                    "X2DOUT2Function=" + X2DOUT2Function.ToString()
                     + " " +
                    "X2DOUT3Function=" + X2DOUT3Function.ToString()
                     + " " +
                    "X2DOUT4Function=" + X2DOUT4Function.ToString()
                     + " " +
                    "X2DOUT5Function=" + X2DOUT5Function.ToString()
                     + " " +
                    "X2DOUT6Function=" + X2DOUT6Function.ToString()
                     + " " +
                    "X2DOUT7Function=" + X2DOUT7Function.ToString()
                     + " " +
                    "X2DOUT8Function=" + X2DOUT8Function.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDigitalOutputConfiguration; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (24); }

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

                DOUT1Function.PackInto( packer );

                DOUT2Function.PackInto( packer );

                DOUT3Function.PackInto( packer );

                DOUT4Function.PackInto( packer );

                DOUT5Function.PackInto( packer );

                DOUT6Function.PackInto( packer );

                DOUT7Function.PackInto( packer );

                DOUT8Function.PackInto( packer );

                XDOUT1Function.PackInto( packer );

                XDOUT2Function.PackInto( packer );

                XDOUT3Function.PackInto( packer );

                XDOUT4Function.PackInto( packer );

                XDOUT5Function.PackInto( packer );

                XDOUT6Function.PackInto( packer );

                XDOUT7Function.PackInto( packer );

                XDOUT8Function.PackInto( packer );

                X2DOUT1Function.PackInto( packer );

                X2DOUT2Function.PackInto( packer );

                X2DOUT3Function.PackInto( packer );

                X2DOUT4Function.PackInto( packer );

                X2DOUT5Function.PackInto( packer );

                X2DOUT6Function.PackInto( packer );

                X2DOUT7Function.PackInto( packer );

                X2DOUT8Function.PackInto( packer );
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
            if ( bufferLength < 24 )
            {
                // Fail - message too small!
                return false;
            }

            DOUT1Function.UnpackFrom( unpacker );

            DOUT2Function.UnpackFrom( unpacker );

            DOUT3Function.UnpackFrom( unpacker );

            DOUT4Function.UnpackFrom( unpacker );

            DOUT5Function.UnpackFrom( unpacker );

            DOUT6Function.UnpackFrom( unpacker );

            DOUT7Function.UnpackFrom( unpacker );

            DOUT8Function.UnpackFrom( unpacker );

            XDOUT1Function.UnpackFrom( unpacker );

            XDOUT2Function.UnpackFrom( unpacker );

            XDOUT3Function.UnpackFrom( unpacker );

            XDOUT4Function.UnpackFrom( unpacker );

            XDOUT5Function.UnpackFrom( unpacker );

            XDOUT6Function.UnpackFrom( unpacker );

            XDOUT7Function.UnpackFrom( unpacker );

            XDOUT8Function.UnpackFrom( unpacker );

            X2DOUT1Function.UnpackFrom( unpacker );

            X2DOUT2Function.UnpackFrom( unpacker );

            X2DOUT3Function.UnpackFrom( unpacker );

            X2DOUT4Function.UnpackFrom( unpacker );

            X2DOUT5Function.UnpackFrom( unpacker );

            X2DOUT6Function.UnpackFrom( unpacker );

            X2DOUT7Function.UnpackFrom( unpacker );

            X2DOUT8Function.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.DOUT1Function):
                    value = this.DOUT1Function;
                    break;
                case nameof(this.DOUT2Function):
                    value = this.DOUT2Function;
                    break;
                case nameof(this.DOUT3Function):
                    value = this.DOUT3Function;
                    break;
                case nameof(this.DOUT4Function):
                    value = this.DOUT4Function;
                    break;
                case nameof(this.DOUT5Function):
                    value = this.DOUT5Function;
                    break;
                case nameof(this.DOUT6Function):
                    value = this.DOUT6Function;
                    break;
                case nameof(this.DOUT7Function):
                    value = this.DOUT7Function;
                    break;
                case nameof(this.DOUT8Function):
                    value = this.DOUT8Function;
                    break;
                case nameof(this.XDOUT1Function):
                    value = this.XDOUT1Function;
                    break;
                case nameof(this.XDOUT2Function):
                    value = this.XDOUT2Function;
                    break;
                case nameof(this.XDOUT3Function):
                    value = this.XDOUT3Function;
                    break;
                case nameof(this.XDOUT4Function):
                    value = this.XDOUT4Function;
                    break;
                case nameof(this.XDOUT5Function):
                    value = this.XDOUT5Function;
                    break;
                case nameof(this.XDOUT6Function):
                    value = this.XDOUT6Function;
                    break;
                case nameof(this.XDOUT7Function):
                    value = this.XDOUT7Function;
                    break;
                case nameof(this.XDOUT8Function):
                    value = this.XDOUT8Function;
                    break;
                case nameof(this.X2DOUT1Function):
                    value = this.X2DOUT1Function;
                    break;
                case nameof(this.X2DOUT2Function):
                    value = this.X2DOUT2Function;
                    break;
                case nameof(this.X2DOUT3Function):
                    value = this.X2DOUT3Function;
                    break;
                case nameof(this.X2DOUT4Function):
                    value = this.X2DOUT4Function;
                    break;
                case nameof(this.X2DOUT5Function):
                    value = this.X2DOUT5Function;
                    break;
                case nameof(this.X2DOUT6Function):
                    value = this.X2DOUT6Function;
                    break;
                case nameof(this.X2DOUT7Function):
                    value = this.X2DOUT7Function;
                    break;
                case nameof(this.X2DOUT8Function):
                    value = this.X2DOUT8Function;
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
                    this.DOUT1Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DOUT2Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.DOUT3Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.DOUT4Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.DOUT5Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.DOUT6Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DOUT7Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.DOUT8Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.XDOUT1Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.XDOUT2Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.XDOUT3Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.XDOUT4Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.XDOUT5Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.XDOUT6Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 15:
                    this.XDOUT7Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 16:
                    this.XDOUT8Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 17:
                    this.X2DOUT1Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 18:
                    this.X2DOUT2Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 19:
                    this.X2DOUT3Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 20:
                    this.X2DOUT4Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 21:
                    this.X2DOUT5Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 22:
                    this.X2DOUT6Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 23:
                    this.X2DOUT7Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 24:
                    this.X2DOUT8Function = (HamJet.Types.PLETypes.OutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffd2
    //////////////////////////////////////////////////////////////////////////////
    public class AnalogInputConfiguration : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AnalogInputFunction MON_IN1Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction MON_IN2Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction MON_IN3Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction MON_IN4Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction XMON_IN1Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction XMON_IN2Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction XMON_IN3Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction XMON_IN4Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction X2MON_IN1Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction X2MON_IN2Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction X2MON_IN3Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction X2MON_IN4Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR1Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR2Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR3Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR4Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR5Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR6Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR7Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR8Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR9Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction SOLENOID_CUR10Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction DIN7Function = new HamJet.Types.PLETypes.AnalogInputFunction();
        public HamJet.Types.PLETypes.AnalogInputFunction DIN8Function = new HamJet.Types.PLETypes.AnalogInputFunction();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata MON_IN1FunctionMetadata = new FieldMetadata(nameof(MON_IN1Function), 1, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata MON_IN2FunctionMetadata = new FieldMetadata(nameof(MON_IN2Function), 2, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata MON_IN3FunctionMetadata = new FieldMetadata(nameof(MON_IN3Function), 3, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata MON_IN4FunctionMetadata = new FieldMetadata(nameof(MON_IN4Function), 4, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata XMON_IN1FunctionMetadata = new FieldMetadata(nameof(XMON_IN1Function), 5, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata XMON_IN2FunctionMetadata = new FieldMetadata(nameof(XMON_IN2Function), 6, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata XMON_IN3FunctionMetadata = new FieldMetadata(nameof(XMON_IN3Function), 7, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata XMON_IN4FunctionMetadata = new FieldMetadata(nameof(XMON_IN4Function), 8, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata X2MON_IN1FunctionMetadata = new FieldMetadata(nameof(X2MON_IN1Function), 9, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata X2MON_IN2FunctionMetadata = new FieldMetadata(nameof(X2MON_IN2Function), 10, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata X2MON_IN3FunctionMetadata = new FieldMetadata(nameof(X2MON_IN3Function), 11, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata X2MON_IN4FunctionMetadata = new FieldMetadata(nameof(X2MON_IN4Function), 12, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR1FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR1Function), 13, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR2FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR2Function), 14, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR3FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR3Function), 15, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR4FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR4Function), 16, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR5FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR5Function), 17, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR6FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR6Function), 18, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR7FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR7Function), 19, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR8FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR8Function), 20, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR9FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR9Function), 21, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata SOLENOID_CUR10FunctionMetadata = new FieldMetadata(nameof(SOLENOID_CUR10Function), 22, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata DIN7FunctionMetadata = new FieldMetadata(nameof(DIN7Function), 23, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));
        public static FieldMetadata DIN8FunctionMetadata = new FieldMetadata(nameof(DIN8Function), 24, 1, 8, typeof(HamJet.Types.PLETypes.AnalogInputFunction));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MON_IN1FunctionMetadata,
            MON_IN2FunctionMetadata,
            MON_IN3FunctionMetadata,
            MON_IN4FunctionMetadata,
            XMON_IN1FunctionMetadata,
            XMON_IN2FunctionMetadata,
            XMON_IN3FunctionMetadata,
            XMON_IN4FunctionMetadata,
            X2MON_IN1FunctionMetadata,
            X2MON_IN2FunctionMetadata,
            X2MON_IN3FunctionMetadata,
            X2MON_IN4FunctionMetadata,
            SOLENOID_CUR1FunctionMetadata,
            SOLENOID_CUR2FunctionMetadata,
            SOLENOID_CUR3FunctionMetadata,
            SOLENOID_CUR4FunctionMetadata,
            SOLENOID_CUR5FunctionMetadata,
            SOLENOID_CUR6FunctionMetadata,
            SOLENOID_CUR7FunctionMetadata,
            SOLENOID_CUR8FunctionMetadata,
            SOLENOID_CUR9FunctionMetadata,
            SOLENOID_CUR10FunctionMetadata,
            DIN7FunctionMetadata,
            DIN8FunctionMetadata,
        };


        /// Create a new, unfilled parameter group
        public AnalogInputConfiguration()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AnalogInputConfiguration(HamJet.Types.PLETypes.AnalogInputFunction mon_in1function, HamJet.Types.PLETypes.AnalogInputFunction mon_in2function, HamJet.Types.PLETypes.AnalogInputFunction mon_in3function, HamJet.Types.PLETypes.AnalogInputFunction mon_in4function, HamJet.Types.PLETypes.AnalogInputFunction xmon_in1function, HamJet.Types.PLETypes.AnalogInputFunction xmon_in2function, HamJet.Types.PLETypes.AnalogInputFunction xmon_in3function, HamJet.Types.PLETypes.AnalogInputFunction xmon_in4function, HamJet.Types.PLETypes.AnalogInputFunction x2mon_in1function, HamJet.Types.PLETypes.AnalogInputFunction x2mon_in2function, HamJet.Types.PLETypes.AnalogInputFunction x2mon_in3function, HamJet.Types.PLETypes.AnalogInputFunction x2mon_in4function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur1function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur2function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur3function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur4function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur5function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur6function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur7function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur8function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur9function, HamJet.Types.PLETypes.AnalogInputFunction solenoid_cur10function, HamJet.Types.PLETypes.AnalogInputFunction din7function, HamJet.Types.PLETypes.AnalogInputFunction din8function)
        {
            
            this.MON_IN1Function = mon_in1function;
            this.MON_IN2Function = mon_in2function;
            this.MON_IN3Function = mon_in3function;
            this.MON_IN4Function = mon_in4function;
            this.XMON_IN1Function = xmon_in1function;
            this.XMON_IN2Function = xmon_in2function;
            this.XMON_IN3Function = xmon_in3function;
            this.XMON_IN4Function = xmon_in4function;
            this.X2MON_IN1Function = x2mon_in1function;
            this.X2MON_IN2Function = x2mon_in2function;
            this.X2MON_IN3Function = x2mon_in3function;
            this.X2MON_IN4Function = x2mon_in4function;
            this.SOLENOID_CUR1Function = solenoid_cur1function;
            this.SOLENOID_CUR2Function = solenoid_cur2function;
            this.SOLENOID_CUR3Function = solenoid_cur3function;
            this.SOLENOID_CUR4Function = solenoid_cur4function;
            this.SOLENOID_CUR5Function = solenoid_cur5function;
            this.SOLENOID_CUR6Function = solenoid_cur6function;
            this.SOLENOID_CUR7Function = solenoid_cur7function;
            this.SOLENOID_CUR8Function = solenoid_cur8function;
            this.SOLENOID_CUR9Function = solenoid_cur9function;
            this.SOLENOID_CUR10Function = solenoid_cur10function;
            this.DIN7Function = din7function;
            this.DIN8Function = din8function;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "MON_IN1Function=" + MON_IN1Function.ToString()
                     + " " +
                    "MON_IN2Function=" + MON_IN2Function.ToString()
                     + " " +
                    "MON_IN3Function=" + MON_IN3Function.ToString()
                     + " " +
                    "MON_IN4Function=" + MON_IN4Function.ToString()
                     + " " +
                    "XMON_IN1Function=" + XMON_IN1Function.ToString()
                     + " " +
                    "XMON_IN2Function=" + XMON_IN2Function.ToString()
                     + " " +
                    "XMON_IN3Function=" + XMON_IN3Function.ToString()
                     + " " +
                    "XMON_IN4Function=" + XMON_IN4Function.ToString()
                     + " " +
                    "X2MON_IN1Function=" + X2MON_IN1Function.ToString()
                     + " " +
                    "X2MON_IN2Function=" + X2MON_IN2Function.ToString()
                     + " " +
                    "X2MON_IN3Function=" + X2MON_IN3Function.ToString()
                     + " " +
                    "X2MON_IN4Function=" + X2MON_IN4Function.ToString()
                     + " " +
                    "SOLENOID_CUR1Function=" + SOLENOID_CUR1Function.ToString()
                     + " " +
                    "SOLENOID_CUR2Function=" + SOLENOID_CUR2Function.ToString()
                     + " " +
                    "SOLENOID_CUR3Function=" + SOLENOID_CUR3Function.ToString()
                     + " " +
                    "SOLENOID_CUR4Function=" + SOLENOID_CUR4Function.ToString()
                     + " " +
                    "SOLENOID_CUR5Function=" + SOLENOID_CUR5Function.ToString()
                     + " " +
                    "SOLENOID_CUR6Function=" + SOLENOID_CUR6Function.ToString()
                     + " " +
                    "SOLENOID_CUR7Function=" + SOLENOID_CUR7Function.ToString()
                     + " " +
                    "SOLENOID_CUR8Function=" + SOLENOID_CUR8Function.ToString()
                     + " " +
                    "SOLENOID_CUR9Function=" + SOLENOID_CUR9Function.ToString()
                     + " " +
                    "SOLENOID_CUR10Function=" + SOLENOID_CUR10Function.ToString()
                     + " " +
                    "DIN7Function=" + DIN7Function.ToString()
                     + " " +
                    "DIN8Function=" + DIN8Function.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAnalogInputConfiguration; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (24); }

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

                MON_IN1Function.PackInto( packer );

                MON_IN2Function.PackInto( packer );

                MON_IN3Function.PackInto( packer );

                MON_IN4Function.PackInto( packer );

                XMON_IN1Function.PackInto( packer );

                XMON_IN2Function.PackInto( packer );

                XMON_IN3Function.PackInto( packer );

                XMON_IN4Function.PackInto( packer );

                X2MON_IN1Function.PackInto( packer );

                X2MON_IN2Function.PackInto( packer );

                X2MON_IN3Function.PackInto( packer );

                X2MON_IN4Function.PackInto( packer );

                SOLENOID_CUR1Function.PackInto( packer );

                SOLENOID_CUR2Function.PackInto( packer );

                SOLENOID_CUR3Function.PackInto( packer );

                SOLENOID_CUR4Function.PackInto( packer );

                SOLENOID_CUR5Function.PackInto( packer );

                SOLENOID_CUR6Function.PackInto( packer );

                SOLENOID_CUR7Function.PackInto( packer );

                SOLENOID_CUR8Function.PackInto( packer );

                SOLENOID_CUR9Function.PackInto( packer );

                SOLENOID_CUR10Function.PackInto( packer );

                DIN7Function.PackInto( packer );

                DIN8Function.PackInto( packer );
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
            if ( bufferLength < 24 )
            {
                // Fail - message too small!
                return false;
            }

            MON_IN1Function.UnpackFrom( unpacker );

            MON_IN2Function.UnpackFrom( unpacker );

            MON_IN3Function.UnpackFrom( unpacker );

            MON_IN4Function.UnpackFrom( unpacker );

            XMON_IN1Function.UnpackFrom( unpacker );

            XMON_IN2Function.UnpackFrom( unpacker );

            XMON_IN3Function.UnpackFrom( unpacker );

            XMON_IN4Function.UnpackFrom( unpacker );

            X2MON_IN1Function.UnpackFrom( unpacker );

            X2MON_IN2Function.UnpackFrom( unpacker );

            X2MON_IN3Function.UnpackFrom( unpacker );

            X2MON_IN4Function.UnpackFrom( unpacker );

            SOLENOID_CUR1Function.UnpackFrom( unpacker );

            SOLENOID_CUR2Function.UnpackFrom( unpacker );

            SOLENOID_CUR3Function.UnpackFrom( unpacker );

            SOLENOID_CUR4Function.UnpackFrom( unpacker );

            SOLENOID_CUR5Function.UnpackFrom( unpacker );

            SOLENOID_CUR6Function.UnpackFrom( unpacker );

            SOLENOID_CUR7Function.UnpackFrom( unpacker );

            SOLENOID_CUR8Function.UnpackFrom( unpacker );

            SOLENOID_CUR9Function.UnpackFrom( unpacker );

            SOLENOID_CUR10Function.UnpackFrom( unpacker );

            DIN7Function.UnpackFrom( unpacker );

            DIN8Function.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.MON_IN1Function):
                    value = this.MON_IN1Function;
                    break;
                case nameof(this.MON_IN2Function):
                    value = this.MON_IN2Function;
                    break;
                case nameof(this.MON_IN3Function):
                    value = this.MON_IN3Function;
                    break;
                case nameof(this.MON_IN4Function):
                    value = this.MON_IN4Function;
                    break;
                case nameof(this.XMON_IN1Function):
                    value = this.XMON_IN1Function;
                    break;
                case nameof(this.XMON_IN2Function):
                    value = this.XMON_IN2Function;
                    break;
                case nameof(this.XMON_IN3Function):
                    value = this.XMON_IN3Function;
                    break;
                case nameof(this.XMON_IN4Function):
                    value = this.XMON_IN4Function;
                    break;
                case nameof(this.X2MON_IN1Function):
                    value = this.X2MON_IN1Function;
                    break;
                case nameof(this.X2MON_IN2Function):
                    value = this.X2MON_IN2Function;
                    break;
                case nameof(this.X2MON_IN3Function):
                    value = this.X2MON_IN3Function;
                    break;
                case nameof(this.X2MON_IN4Function):
                    value = this.X2MON_IN4Function;
                    break;
                case nameof(this.SOLENOID_CUR1Function):
                    value = this.SOLENOID_CUR1Function;
                    break;
                case nameof(this.SOLENOID_CUR2Function):
                    value = this.SOLENOID_CUR2Function;
                    break;
                case nameof(this.SOLENOID_CUR3Function):
                    value = this.SOLENOID_CUR3Function;
                    break;
                case nameof(this.SOLENOID_CUR4Function):
                    value = this.SOLENOID_CUR4Function;
                    break;
                case nameof(this.SOLENOID_CUR5Function):
                    value = this.SOLENOID_CUR5Function;
                    break;
                case nameof(this.SOLENOID_CUR6Function):
                    value = this.SOLENOID_CUR6Function;
                    break;
                case nameof(this.SOLENOID_CUR7Function):
                    value = this.SOLENOID_CUR7Function;
                    break;
                case nameof(this.SOLENOID_CUR8Function):
                    value = this.SOLENOID_CUR8Function;
                    break;
                case nameof(this.SOLENOID_CUR9Function):
                    value = this.SOLENOID_CUR9Function;
                    break;
                case nameof(this.SOLENOID_CUR10Function):
                    value = this.SOLENOID_CUR10Function;
                    break;
                case nameof(this.DIN7Function):
                    value = this.DIN7Function;
                    break;
                case nameof(this.DIN8Function):
                    value = this.DIN8Function;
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
                    this.MON_IN1Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.MON_IN2Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MON_IN3Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MON_IN4Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.XMON_IN1Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.XMON_IN2Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.XMON_IN3Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.XMON_IN4Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.X2MON_IN1Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.X2MON_IN2Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.X2MON_IN3Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.X2MON_IN4Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 13:
                    this.SOLENOID_CUR1Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.SOLENOID_CUR2Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 15:
                    this.SOLENOID_CUR3Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 16:
                    this.SOLENOID_CUR4Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 17:
                    this.SOLENOID_CUR5Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 18:
                    this.SOLENOID_CUR6Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 19:
                    this.SOLENOID_CUR7Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 20:
                    this.SOLENOID_CUR8Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 21:
                    this.SOLENOID_CUR9Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 22:
                    this.SOLENOID_CUR10Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 23:
                    this.DIN7Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 24:
                    this.DIN8Function = (HamJet.Types.PLETypes.AnalogInputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x1ffd3
    //////////////////////////////////////////////////////////////////////////////
    public class AnalogOutputConfiguration : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT1Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT2Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT3Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT4Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT5Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT6Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT7Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT8Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT9Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT10Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT11Function = new HamJet.Types.PLETypes.AnalogOutputFunction();
        public HamJet.Types.PLETypes.AnalogOutputFunction DACOUT12Function = new HamJet.Types.PLETypes.AnalogOutputFunction();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DACOUT1FunctionMetadata = new FieldMetadata(nameof(DACOUT1Function), 1, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT2FunctionMetadata = new FieldMetadata(nameof(DACOUT2Function), 2, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT3FunctionMetadata = new FieldMetadata(nameof(DACOUT3Function), 3, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT4FunctionMetadata = new FieldMetadata(nameof(DACOUT4Function), 4, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT5FunctionMetadata = new FieldMetadata(nameof(DACOUT5Function), 5, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT6FunctionMetadata = new FieldMetadata(nameof(DACOUT6Function), 6, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT7FunctionMetadata = new FieldMetadata(nameof(DACOUT7Function), 7, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT8FunctionMetadata = new FieldMetadata(nameof(DACOUT8Function), 8, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT9FunctionMetadata = new FieldMetadata(nameof(DACOUT9Function), 9, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT10FunctionMetadata = new FieldMetadata(nameof(DACOUT10Function), 10, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT11FunctionMetadata = new FieldMetadata(nameof(DACOUT11Function), 11, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));
        public static FieldMetadata DACOUT12FunctionMetadata = new FieldMetadata(nameof(DACOUT12Function), 12, 1, 8, typeof(HamJet.Types.PLETypes.AnalogOutputFunction));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DACOUT1FunctionMetadata,
            DACOUT2FunctionMetadata,
            DACOUT3FunctionMetadata,
            DACOUT4FunctionMetadata,
            DACOUT5FunctionMetadata,
            DACOUT6FunctionMetadata,
            DACOUT7FunctionMetadata,
            DACOUT8FunctionMetadata,
            DACOUT9FunctionMetadata,
            DACOUT10FunctionMetadata,
            DACOUT11FunctionMetadata,
            DACOUT12FunctionMetadata,
        };


        /// Create a new, unfilled parameter group
        public AnalogOutputConfiguration()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AnalogOutputConfiguration(HamJet.Types.PLETypes.AnalogOutputFunction dacout1function, HamJet.Types.PLETypes.AnalogOutputFunction dacout2function, HamJet.Types.PLETypes.AnalogOutputFunction dacout3function, HamJet.Types.PLETypes.AnalogOutputFunction dacout4function, HamJet.Types.PLETypes.AnalogOutputFunction dacout5function, HamJet.Types.PLETypes.AnalogOutputFunction dacout6function, HamJet.Types.PLETypes.AnalogOutputFunction dacout7function, HamJet.Types.PLETypes.AnalogOutputFunction dacout8function, HamJet.Types.PLETypes.AnalogOutputFunction dacout9function, HamJet.Types.PLETypes.AnalogOutputFunction dacout10function, HamJet.Types.PLETypes.AnalogOutputFunction dacout11function, HamJet.Types.PLETypes.AnalogOutputFunction dacout12function)
        {
            
            this.DACOUT1Function = dacout1function;
            this.DACOUT2Function = dacout2function;
            this.DACOUT3Function = dacout3function;
            this.DACOUT4Function = dacout4function;
            this.DACOUT5Function = dacout5function;
            this.DACOUT6Function = dacout6function;
            this.DACOUT7Function = dacout7function;
            this.DACOUT8Function = dacout8function;
            this.DACOUT9Function = dacout9function;
            this.DACOUT10Function = dacout10function;
            this.DACOUT11Function = dacout11function;
            this.DACOUT12Function = dacout12function;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DACOUT1Function=" + DACOUT1Function.ToString()
                     + " " +
                    "DACOUT2Function=" + DACOUT2Function.ToString()
                     + " " +
                    "DACOUT3Function=" + DACOUT3Function.ToString()
                     + " " +
                    "DACOUT4Function=" + DACOUT4Function.ToString()
                     + " " +
                    "DACOUT5Function=" + DACOUT5Function.ToString()
                     + " " +
                    "DACOUT6Function=" + DACOUT6Function.ToString()
                     + " " +
                    "DACOUT7Function=" + DACOUT7Function.ToString()
                     + " " +
                    "DACOUT8Function=" + DACOUT8Function.ToString()
                     + " " +
                    "DACOUT9Function=" + DACOUT9Function.ToString()
                     + " " +
                    "DACOUT10Function=" + DACOUT10Function.ToString()
                     + " " +
                    "DACOUT11Function=" + DACOUT11Function.ToString()
                     + " " +
                    "DACOUT12Function=" + DACOUT12Function.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAnalogOutputConfiguration; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return true; }
        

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

                DACOUT1Function.PackInto( packer );

                DACOUT2Function.PackInto( packer );

                DACOUT3Function.PackInto( packer );

                DACOUT4Function.PackInto( packer );

                DACOUT5Function.PackInto( packer );

                DACOUT6Function.PackInto( packer );

                DACOUT7Function.PackInto( packer );

                DACOUT8Function.PackInto( packer );

                DACOUT9Function.PackInto( packer );

                DACOUT10Function.PackInto( packer );

                DACOUT11Function.PackInto( packer );

                DACOUT12Function.PackInto( packer );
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

            DACOUT1Function.UnpackFrom( unpacker );

            DACOUT2Function.UnpackFrom( unpacker );

            DACOUT3Function.UnpackFrom( unpacker );

            DACOUT4Function.UnpackFrom( unpacker );

            DACOUT5Function.UnpackFrom( unpacker );

            DACOUT6Function.UnpackFrom( unpacker );

            DACOUT7Function.UnpackFrom( unpacker );

            DACOUT8Function.UnpackFrom( unpacker );

            DACOUT9Function.UnpackFrom( unpacker );

            DACOUT10Function.UnpackFrom( unpacker );

            DACOUT11Function.UnpackFrom( unpacker );

            DACOUT12Function.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.DACOUT1Function):
                    value = this.DACOUT1Function;
                    break;
                case nameof(this.DACOUT2Function):
                    value = this.DACOUT2Function;
                    break;
                case nameof(this.DACOUT3Function):
                    value = this.DACOUT3Function;
                    break;
                case nameof(this.DACOUT4Function):
                    value = this.DACOUT4Function;
                    break;
                case nameof(this.DACOUT5Function):
                    value = this.DACOUT5Function;
                    break;
                case nameof(this.DACOUT6Function):
                    value = this.DACOUT6Function;
                    break;
                case nameof(this.DACOUT7Function):
                    value = this.DACOUT7Function;
                    break;
                case nameof(this.DACOUT8Function):
                    value = this.DACOUT8Function;
                    break;
                case nameof(this.DACOUT9Function):
                    value = this.DACOUT9Function;
                    break;
                case nameof(this.DACOUT10Function):
                    value = this.DACOUT10Function;
                    break;
                case nameof(this.DACOUT11Function):
                    value = this.DACOUT11Function;
                    break;
                case nameof(this.DACOUT12Function):
                    value = this.DACOUT12Function;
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
                    this.DACOUT1Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DACOUT2Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.DACOUT3Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.DACOUT4Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.DACOUT5Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.DACOUT6Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DACOUT7Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.DACOUT8Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.DACOUT9Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.DACOUT10Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.DACOUT11Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.DACOUT12Function = (HamJet.Types.PLETypes.AnalogOutputFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };



    public class PLEProtocolMap
    {
        private static List<(string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _lookup = new List<(string, PGNumber, Type, FieldMetadata[])>()
        {
                ( "ECUSettings", PGNumber.PGNECUSettings, typeof(ECUSettings),  ECUSettings.FieldMetadata ),
                ( "EngineModel", PGNumber.PGNEngineModel, typeof(EngineModel),  EngineModel.FieldMetadata ),
                ( "GearboxRatios", PGNumber.PGNGearboxRatios, typeof(GearboxRatios),  GearboxRatios.FieldMetadata ),
                ( "GearboxOverrides", PGNumber.PGNGearboxOverrides, typeof(GearboxOverrides),  GearboxOverrides.FieldMetadata ),
                ( "GearboxDynamics", PGNumber.PGNGearboxDynamics, typeof(GearboxDynamics),  GearboxDynamics.FieldMetadata ),
                ( "AxisCylinderSettings", PGNumber.PGNAxisCylinderSettings, typeof(AxisCylinderSettings),  AxisCylinderSettings.FieldMetadata ),
                ( "AxisValveSettings", PGNumber.PGNAxisValveSettings, typeof(AxisValveSettings),  AxisValveSettings.FieldMetadata ),
                ( "AxisLoadingSettings", PGNumber.PGNAxisLoadingSettings, typeof(AxisLoadingSettings),  AxisLoadingSettings.FieldMetadata ),
                ( "JetSimJHPUSettings", PGNumber.PGNJetSimJHPUSettings, typeof(JetSimJHPUSettings),  JetSimJHPUSettings.FieldMetadata ),
                ( "JHPUOverrides", PGNumber.PGNJHPUOverrides, typeof(JHPUOverrides),  JHPUOverrides.FieldMetadata ),
                ( "JetSettings", PGNumber.PGNJetSettings, typeof(JetSettings),  JetSettings.FieldMetadata ),
                ( "JetOverrides", PGNumber.PGNJetOverrides, typeof(JetOverrides),  JetOverrides.FieldMetadata ),
                ( "EngineDynamics", PGNumber.PGNEngineDynamics, typeof(EngineDynamics),  EngineDynamics.FieldMetadata ),
                ( "GearboxAuxiliary", PGNumber.PGNGearboxAuxiliary, typeof(GearboxAuxiliary),  GearboxAuxiliary.FieldMetadata ),
                ( "PowertrainSettings", PGNumber.PGNPowertrainSettings, typeof(PowertrainSettings),  PowertrainSettings.FieldMetadata ),
                ( "PowertrainOverrides", PGNumber.PGNPowertrainOverrides, typeof(PowertrainOverrides),  PowertrainOverrides.FieldMetadata ),
                ( "Heartbeat", PGNumber.PGNHeartbeat, typeof(Heartbeat),  Heartbeat.FieldMetadata ),
                ( "ElectricMachineFeedback", PGNumber.PGNElectricMachineFeedback, typeof(ElectricMachineFeedback),  ElectricMachineFeedback.FieldMetadata ),
                ( "ElectricMachineDemand", PGNumber.PGNElectricMachineDemand, typeof(ElectricMachineDemand),  ElectricMachineDemand.FieldMetadata ),
                ( "EngineFeedback", PGNumber.PGNEngineFeedback, typeof(EngineFeedback),  EngineFeedback.FieldMetadata ),
                ( "BatteryStatus", PGNumber.PGNBatteryStatus, typeof(BatteryStatus),  BatteryStatus.FieldMetadata ),
                ( "JetFeedback", PGNumber.PGNJetFeedback, typeof(JetFeedback),  JetFeedback.FieldMetadata ),
                ( "JetSimAxisStatus", PGNumber.PGNJetSimAxisStatus, typeof(JetSimAxisStatus),  JetSimAxisStatus.FieldMetadata ),
                ( "JetSimTransmissionStatus", PGNumber.PGNJetSimTransmissionStatus, typeof(JetSimTransmissionStatus),  JetSimTransmissionStatus.FieldMetadata ),
                ( "JetSimEngineStatus", PGNumber.PGNJetSimEngineStatus, typeof(JetSimEngineStatus),  JetSimEngineStatus.FieldMetadata ),
                ( "JetSimEngineInputsStatus", PGNumber.PGNJetSimEngineInputsStatus, typeof(JetSimEngineInputsStatus),  JetSimEngineInputsStatus.FieldMetadata ),
                ( "JetSimBearingStatus", PGNumber.PGNJetSimBearingStatus, typeof(JetSimBearingStatus),  JetSimBearingStatus.FieldMetadata ),
                ( "JetSimJHPUStatus", PGNumber.PGNJetSimJHPUStatus, typeof(JetSimJHPUStatus),  JetSimJHPUStatus.FieldMetadata ),
                ( "IdentifyUnit", PGNumber.PGNIdentifyUnit, typeof(IdentifyUnit),  IdentifyUnit.FieldMetadata ),
                ( "JetSimSettings", PGNumber.PGNJetSimSettings, typeof(JetSimSettings),  JetSimSettings.FieldMetadata ),
                ( "XCPToDanfossECSAdapter", PGNumber.PGNXCPToDanfossECSAdapter, typeof(XCPToDanfossECSAdapter),  XCPToDanfossECSAdapter.FieldMetadata ),
                ( "EthernetInterface", PGNumber.PGNEthernetInterface, typeof(EthernetInterface),  EthernetInterface.FieldMetadata ),
                ( "ElectricalControlSystem", PGNumber.PGNElectricalControlSystem, typeof(ElectricalControlSystem),  ElectricalControlSystem.FieldMetadata ),
                ( "EnergyStorageSystem", PGNumber.PGNEnergyStorageSystem, typeof(EnergyStorageSystem),  EnergyStorageSystem.FieldMetadata ),
                ( "BasicUnitConfiguration", PGNumber.PGNBasicUnitConfiguration, typeof(BasicUnitConfiguration),  BasicUnitConfiguration.FieldMetadata ),
                ( "DigitalInputConfiguration", PGNumber.PGNDigitalInputConfiguration, typeof(DigitalInputConfiguration),  DigitalInputConfiguration.FieldMetadata ),
                ( "DigitalOutputConfiguration", PGNumber.PGNDigitalOutputConfiguration, typeof(DigitalOutputConfiguration),  DigitalOutputConfiguration.FieldMetadata ),
                ( "AnalogInputConfiguration", PGNumber.PGNAnalogInputConfiguration, typeof(AnalogInputConfiguration),  AnalogInputConfiguration.FieldMetadata ),
                ( "AnalogOutputConfiguration", PGNumber.PGNAnalogOutputConfiguration, typeof(AnalogOutputConfiguration),  AnalogOutputConfiguration.FieldMetadata ),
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
// namespace HamJet.Protocols.PLEProtocol











































