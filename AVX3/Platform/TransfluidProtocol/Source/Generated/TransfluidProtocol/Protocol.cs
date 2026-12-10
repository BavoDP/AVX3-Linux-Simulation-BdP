/// Packable struct declaration for Transfluid Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o ./Source/Generated/TransfluidProtocol/Protocol.cs -d ../../Platform/TransfluidTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.TransfluidProtocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  : 0x181
    //////////////////////////////////////////////////////////////////////////////
    public class DrivetrainControlRequestTF : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool StationCommand = new bool();
        public bool StationWarm = new bool();
        public bool StationCommandRequest = new bool();
        public bool Synchronised = new bool();
        public bool StationActive = new bool();
        public HamJet.Types.TransfluidTypes.GearState PortGear = new HamJet.Types.TransfluidTypes.GearState();
        public HamJet.Types.TransfluidTypes.Percent PortThrottle = new HamJet.Types.TransfluidTypes.Percent();
        public HamJet.Types.TransfluidTypes.GearState StarboardGear = new HamJet.Types.TransfluidTypes.GearState();
        public HamJet.Types.TransfluidTypes.Percent StarboardThrottle = new HamJet.Types.TransfluidTypes.Percent();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StationCommandMetadata = new FieldMetadata(nameof(StationCommand), 1, 1, 1, typeof(bool));
        public static FieldMetadata StationWarmMetadata = new FieldMetadata(nameof(StationWarm), 2, 1, 1, typeof(bool));
        public static FieldMetadata StationCommandRequestMetadata = new FieldMetadata(nameof(StationCommandRequest), 3, 1, 1, typeof(bool));
        public static FieldMetadata SynchronisedMetadata = new FieldMetadata(nameof(Synchronised), 4, 1, 1, typeof(bool));
        public static FieldMetadata StationActiveMetadata = new FieldMetadata(nameof(StationActive), 6, 1, 1, typeof(bool));
        public static FieldMetadata PortGearMetadata = new FieldMetadata(nameof(PortGear), 8, 1, 8, typeof(HamJet.Types.TransfluidTypes.GearState));
        public static FieldMetadata PortThrottleMetadata = new FieldMetadata(nameof(PortThrottle), 9, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));
        public static FieldMetadata StarboardGearMetadata = new FieldMetadata(nameof(StarboardGear), 11, 1, 8, typeof(HamJet.Types.TransfluidTypes.GearState));
        public static FieldMetadata StarboardThrottleMetadata = new FieldMetadata(nameof(StarboardThrottle), 12, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StationCommandMetadata,
            StationWarmMetadata,
            StationCommandRequestMetadata,
            SynchronisedMetadata,
            StationActiveMetadata,
            PortGearMetadata,
            PortThrottleMetadata,
            StarboardGearMetadata,
            StarboardThrottleMetadata,
        };


        /// Create a new, unfilled parameter group
        public DrivetrainControlRequestTF()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DrivetrainControlRequestTF(bool stationcommand, bool stationwarm, bool stationcommandrequest, bool synchronised, bool stationactive, HamJet.Types.TransfluidTypes.GearState portgear, HamJet.Types.TransfluidTypes.Percent portthrottle, HamJet.Types.TransfluidTypes.GearState starboardgear, HamJet.Types.TransfluidTypes.Percent starboardthrottle)
        {
            
            this.StationCommand = stationcommand;
            this.StationWarm = stationwarm;
            this.StationCommandRequest = stationcommandrequest;
            this.Synchronised = synchronised;
            this.StationActive = stationactive;
            this.PortGear = portgear;
            this.PortThrottle = portthrottle;
            this.StarboardGear = starboardgear;
            this.StarboardThrottle = starboardthrottle;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "StationCommand=" + StationCommand.ToString()
                     + " " +
                    "StationWarm=" + StationWarm.ToString()
                     + " " +
                    "StationCommandRequest=" + StationCommandRequest.ToString()
                     + " " +
                    "Synchronised=" + Synchronised.ToString()
                     + " " +
                    "StationActive=" + StationActive.ToString()
                     + " " +
                    "PortGear=" + PortGear.ToString()
                     + " " +
                    "PortThrottle=" + PortThrottle.ToString()
                     + " " +
                    "StarboardGear=" + StarboardGear.ToString()
                     + " " +
                    "StarboardThrottle=" + StarboardThrottle.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDrivetrainControlRequestTF; }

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

                StationCommand.PackInto( 1, packer );

                StationWarm.PackInto( 1, packer );

                StationCommandRequest.PackInto( 1, packer );

                Synchronised.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                StationActive.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                PortGear.PackInto( packer );

                PortThrottle.PackInto( packer );

                // 8 bit fill
                packer.Add( 0, 8 );

                StarboardGear.PackInto( packer );

                StarboardThrottle.PackInto( packer );

                // 8 bit fill
                packer.Add( 0, 8 );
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

            StationCommand.UnpackFrom( 1, unpacker );

            StationWarm.UnpackFrom( 1, unpacker );

            StationCommandRequest.UnpackFrom( 1, unpacker );

            Synchronised.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            StationActive.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            PortGear.UnpackFrom( unpacker );

            PortThrottle.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);

            StarboardGear.UnpackFrom( unpacker );

            StarboardThrottle.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.StationCommand):
                    value = this.StationCommand;
                    break;
                case nameof(this.StationWarm):
                    value = this.StationWarm;
                    break;
                case nameof(this.StationCommandRequest):
                    value = this.StationCommandRequest;
                    break;
                case nameof(this.Synchronised):
                    value = this.Synchronised;
                    break;
                case nameof(this.StationActive):
                    value = this.StationActive;
                    break;
                case nameof(this.PortGear):
                    value = this.PortGear;
                    break;
                case nameof(this.PortThrottle):
                    value = this.PortThrottle;
                    break;
                case nameof(this.StarboardGear):
                    value = this.StarboardGear;
                    break;
                case nameof(this.StarboardThrottle):
                    value = this.StarboardThrottle;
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
                    this.StationCommand = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.StationWarm = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.StationCommandRequest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Synchronised = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.StationActive = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.PortGear = (HamJet.Types.TransfluidTypes.GearState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.PortThrottle = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.StarboardGear = (HamJet.Types.TransfluidTypes.GearState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.StarboardThrottle = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x282
    //////////////////////////////////////////////////////////////////////////////
    public class DrivetrainControlRequestHJ : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool StationCommand = new bool();
        public bool StationWarm = new bool();
        public bool StationCommandRequest = new bool();
        public bool Synchronised = new bool();
        public bool StationActive = new bool();
        public HamJet.Types.TransfluidTypes.GearState PortGear = new HamJet.Types.TransfluidTypes.GearState();
        public HamJet.Types.TransfluidTypes.Percent PortThrottle = new HamJet.Types.TransfluidTypes.Percent();
        public HamJet.Types.TransfluidTypes.GearState StarboardGear = new HamJet.Types.TransfluidTypes.GearState();
        public HamJet.Types.TransfluidTypes.Percent StarboardThrottle = new HamJet.Types.TransfluidTypes.Percent();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StationCommandMetadata = new FieldMetadata(nameof(StationCommand), 1, 1, 1, typeof(bool));
        public static FieldMetadata StationWarmMetadata = new FieldMetadata(nameof(StationWarm), 2, 1, 1, typeof(bool));
        public static FieldMetadata StationCommandRequestMetadata = new FieldMetadata(nameof(StationCommandRequest), 3, 1, 1, typeof(bool));
        public static FieldMetadata SynchronisedMetadata = new FieldMetadata(nameof(Synchronised), 4, 1, 1, typeof(bool));
        public static FieldMetadata StationActiveMetadata = new FieldMetadata(nameof(StationActive), 6, 1, 1, typeof(bool));
        public static FieldMetadata PortGearMetadata = new FieldMetadata(nameof(PortGear), 8, 1, 8, typeof(HamJet.Types.TransfluidTypes.GearState));
        public static FieldMetadata PortThrottleMetadata = new FieldMetadata(nameof(PortThrottle), 9, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));
        public static FieldMetadata StarboardGearMetadata = new FieldMetadata(nameof(StarboardGear), 11, 1, 8, typeof(HamJet.Types.TransfluidTypes.GearState));
        public static FieldMetadata StarboardThrottleMetadata = new FieldMetadata(nameof(StarboardThrottle), 12, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StationCommandMetadata,
            StationWarmMetadata,
            StationCommandRequestMetadata,
            SynchronisedMetadata,
            StationActiveMetadata,
            PortGearMetadata,
            PortThrottleMetadata,
            StarboardGearMetadata,
            StarboardThrottleMetadata,
        };


        /// Create a new, unfilled parameter group
        public DrivetrainControlRequestHJ()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DrivetrainControlRequestHJ(bool stationcommand, bool stationwarm, bool stationcommandrequest, bool synchronised, bool stationactive, HamJet.Types.TransfluidTypes.GearState portgear, HamJet.Types.TransfluidTypes.Percent portthrottle, HamJet.Types.TransfluidTypes.GearState starboardgear, HamJet.Types.TransfluidTypes.Percent starboardthrottle)
        {
            
            this.StationCommand = stationcommand;
            this.StationWarm = stationwarm;
            this.StationCommandRequest = stationcommandrequest;
            this.Synchronised = synchronised;
            this.StationActive = stationactive;
            this.PortGear = portgear;
            this.PortThrottle = portthrottle;
            this.StarboardGear = starboardgear;
            this.StarboardThrottle = starboardthrottle;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "StationCommand=" + StationCommand.ToString()
                     + " " +
                    "StationWarm=" + StationWarm.ToString()
                     + " " +
                    "StationCommandRequest=" + StationCommandRequest.ToString()
                     + " " +
                    "Synchronised=" + Synchronised.ToString()
                     + " " +
                    "StationActive=" + StationActive.ToString()
                     + " " +
                    "PortGear=" + PortGear.ToString()
                     + " " +
                    "PortThrottle=" + PortThrottle.ToString()
                     + " " +
                    "StarboardGear=" + StarboardGear.ToString()
                     + " " +
                    "StarboardThrottle=" + StarboardThrottle.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDrivetrainControlRequestHJ; }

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

                StationCommand.PackInto( 1, packer );

                StationWarm.PackInto( 1, packer );

                StationCommandRequest.PackInto( 1, packer );

                Synchronised.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                StationActive.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                PortGear.PackInto( packer );

                PortThrottle.PackInto( packer );

                // 8 bit fill
                packer.Add( 0, 8 );

                StarboardGear.PackInto( packer );

                StarboardThrottle.PackInto( packer );

                // 8 bit fill
                packer.Add( 0, 8 );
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

            StationCommand.UnpackFrom( 1, unpacker );

            StationWarm.UnpackFrom( 1, unpacker );

            StationCommandRequest.UnpackFrom( 1, unpacker );

            Synchronised.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            StationActive.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            PortGear.UnpackFrom( unpacker );

            PortThrottle.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);

            StarboardGear.UnpackFrom( unpacker );

            StarboardThrottle.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.StationCommand):
                    value = this.StationCommand;
                    break;
                case nameof(this.StationWarm):
                    value = this.StationWarm;
                    break;
                case nameof(this.StationCommandRequest):
                    value = this.StationCommandRequest;
                    break;
                case nameof(this.Synchronised):
                    value = this.Synchronised;
                    break;
                case nameof(this.StationActive):
                    value = this.StationActive;
                    break;
                case nameof(this.PortGear):
                    value = this.PortGear;
                    break;
                case nameof(this.PortThrottle):
                    value = this.PortThrottle;
                    break;
                case nameof(this.StarboardGear):
                    value = this.StarboardGear;
                    break;
                case nameof(this.StarboardThrottle):
                    value = this.StarboardThrottle;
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
                    this.StationCommand = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.StationWarm = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.StationCommandRequest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Synchronised = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.StationActive = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.PortGear = (HamJet.Types.TransfluidTypes.GearState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.PortThrottle = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.StarboardGear = (HamJet.Types.TransfluidTypes.GearState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.StarboardThrottle = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x182
    //////////////////////////////////////////////////////////////////////////////
    public class DrivetrainControl : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool StationCommand = new bool();
        public bool StationWarm = new bool();
        public bool Synchronised = new bool();
        public bool StationActive = new bool();
        public HamJet.Types.TransfluidTypes.GearState PortGear = new HamJet.Types.TransfluidTypes.GearState();
        public HamJet.Types.TransfluidTypes.Percent PortThrottle = new HamJet.Types.TransfluidTypes.Percent();
        public bool GenerationMode = new bool();
        public bool BoostMode = new bool();
        public HamJet.Types.TransfluidTypes.GearState StarboardGear = new HamJet.Types.TransfluidTypes.GearState();
        public HamJet.Types.TransfluidTypes.Percent StarboardThrottle = new HamJet.Types.TransfluidTypes.Percent();
        public bool ElectricMode = new bool();
        public bool DieselMode = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StationCommandMetadata = new FieldMetadata(nameof(StationCommand), 1, 1, 1, typeof(bool));
        public static FieldMetadata StationWarmMetadata = new FieldMetadata(nameof(StationWarm), 2, 1, 1, typeof(bool));
        public static FieldMetadata SynchronisedMetadata = new FieldMetadata(nameof(Synchronised), 4, 1, 1, typeof(bool));
        public static FieldMetadata StationActiveMetadata = new FieldMetadata(nameof(StationActive), 6, 1, 1, typeof(bool));
        public static FieldMetadata PortGearMetadata = new FieldMetadata(nameof(PortGear), 8, 1, 8, typeof(HamJet.Types.TransfluidTypes.GearState));
        public static FieldMetadata PortThrottleMetadata = new FieldMetadata(nameof(PortThrottle), 9, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));
        public static FieldMetadata GenerationModeMetadata = new FieldMetadata(nameof(GenerationMode), 11, 1, 1, typeof(bool));
        public static FieldMetadata BoostModeMetadata = new FieldMetadata(nameof(BoostMode), 12, 1, 1, typeof(bool));
        public static FieldMetadata StarboardGearMetadata = new FieldMetadata(nameof(StarboardGear), 14, 1, 8, typeof(HamJet.Types.TransfluidTypes.GearState));
        public static FieldMetadata StarboardThrottleMetadata = new FieldMetadata(nameof(StarboardThrottle), 15, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));
        public static FieldMetadata ElectricModeMetadata = new FieldMetadata(nameof(ElectricMode), 18, 1, 1, typeof(bool));
        public static FieldMetadata DieselModeMetadata = new FieldMetadata(nameof(DieselMode), 19, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StationCommandMetadata,
            StationWarmMetadata,
            SynchronisedMetadata,
            StationActiveMetadata,
            PortGearMetadata,
            PortThrottleMetadata,
            GenerationModeMetadata,
            BoostModeMetadata,
            StarboardGearMetadata,
            StarboardThrottleMetadata,
            ElectricModeMetadata,
            DieselModeMetadata,
        };


        /// Create a new, unfilled parameter group
        public DrivetrainControl()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DrivetrainControl(bool stationcommand, bool stationwarm, bool synchronised, bool stationactive, HamJet.Types.TransfluidTypes.GearState portgear, HamJet.Types.TransfluidTypes.Percent portthrottle, bool generationmode, bool boostmode, HamJet.Types.TransfluidTypes.GearState starboardgear, HamJet.Types.TransfluidTypes.Percent starboardthrottle, bool electricmode, bool dieselmode)
        {
            
            this.StationCommand = stationcommand;
            this.StationWarm = stationwarm;
            this.Synchronised = synchronised;
            this.StationActive = stationactive;
            this.PortGear = portgear;
            this.PortThrottle = portthrottle;
            this.GenerationMode = generationmode;
            this.BoostMode = boostmode;
            this.StarboardGear = starboardgear;
            this.StarboardThrottle = starboardthrottle;
            this.ElectricMode = electricmode;
            this.DieselMode = dieselmode;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "StationCommand=" + StationCommand.ToString()
                     + " " +
                    "StationWarm=" + StationWarm.ToString()
                     + " " +
                    "Synchronised=" + Synchronised.ToString()
                     + " " +
                    "StationActive=" + StationActive.ToString()
                     + " " +
                    "PortGear=" + PortGear.ToString()
                     + " " +
                    "PortThrottle=" + PortThrottle.ToString()
                     + " " +
                    "GenerationMode=" + GenerationMode.ToString()
                     + " " +
                    "BoostMode=" + BoostMode.ToString()
                     + " " +
                    "StarboardGear=" + StarboardGear.ToString()
                     + " " +
                    "StarboardThrottle=" + StarboardThrottle.ToString()
                     + " " +
                    "ElectricMode=" + ElectricMode.ToString()
                     + " " +
                    "DieselMode=" + DieselMode.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDrivetrainControl; }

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

                StationCommand.PackInto( 1, packer );

                StationWarm.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                Synchronised.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                StationActive.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                PortGear.PackInto( packer );

                PortThrottle.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                GenerationMode.PackInto( 1, packer );

                BoostMode.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                StarboardGear.PackInto( packer );

                StarboardThrottle.PackInto( packer );

                // 8 bit fill
                packer.Add( 0, 8 );

                // 4 bit fill
                packer.Add( 0, 4 );

                ElectricMode.PackInto( 1, packer );

                DieselMode.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0, 2 );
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

            StationCommand.UnpackFrom( 1, unpacker );

            StationWarm.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            Synchronised.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            StationActive.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            PortGear.UnpackFrom( unpacker );

            PortThrottle.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            GenerationMode.UnpackFrom( 1, unpacker );

            BoostMode.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            StarboardGear.UnpackFrom( unpacker );

            StarboardThrottle.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);

            // 4 bit fill
            unpacker.Skip(4);

            ElectricMode.UnpackFrom( 1, unpacker );

            DieselMode.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.StationCommand):
                    value = this.StationCommand;
                    break;
                case nameof(this.StationWarm):
                    value = this.StationWarm;
                    break;
                case nameof(this.Synchronised):
                    value = this.Synchronised;
                    break;
                case nameof(this.StationActive):
                    value = this.StationActive;
                    break;
                case nameof(this.PortGear):
                    value = this.PortGear;
                    break;
                case nameof(this.PortThrottle):
                    value = this.PortThrottle;
                    break;
                case nameof(this.GenerationMode):
                    value = this.GenerationMode;
                    break;
                case nameof(this.BoostMode):
                    value = this.BoostMode;
                    break;
                case nameof(this.StarboardGear):
                    value = this.StarboardGear;
                    break;
                case nameof(this.StarboardThrottle):
                    value = this.StarboardThrottle;
                    break;
                case nameof(this.ElectricMode):
                    value = this.ElectricMode;
                    break;
                case nameof(this.DieselMode):
                    value = this.DieselMode;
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
                    this.StationCommand = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.StationWarm = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Synchronised = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.StationActive = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.PortGear = (HamJet.Types.TransfluidTypes.GearState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.PortThrottle = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.GenerationMode = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.BoostMode = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 14:
                    this.StarboardGear = (HamJet.Types.TransfluidTypes.GearState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 15:
                    this.StarboardThrottle = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 18:
                    this.ElectricMode = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 19:
                    this.DieselMode = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x702
    //////////////////////////////////////////////////////////////////////////////
    public class Heartbeat : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.TransfluidTypes.HeartbeatStatus Status = new HamJet.Types.TransfluidTypes.HeartbeatStatus();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 1, 1, 8, typeof(HamJet.Types.TransfluidTypes.HeartbeatStatus));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StatusMetadata,
        };


        /// Create a new, unfilled parameter group
        public Heartbeat()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public Heartbeat(HamJet.Types.TransfluidTypes.HeartbeatStatus status)
        {
            
            this.Status = status;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Status=" + Status.ToString()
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

                Status.PackInto( packer );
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

            Status.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Status):
                    value = this.Status;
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
                    this.Status = (HamJet.Types.TransfluidTypes.HeartbeatStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x387
    //////////////////////////////////////////////////////////////////////////////
    public class ControlFeedbackPort : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.TransfluidTypes.DriveMode DriveMode = new HamJet.Types.TransfluidTypes.DriveMode();
        public bool DieselModeAvailable = new bool();
        public bool ElectricModeAvailable = new bool();
        public bool BoostModeAvailable = new bool();
        public bool GenerationModeAvailable = new bool();
        public HamJet.Types.TransfluidTypes.RPM RPMOutput = new HamJet.Types.TransfluidTypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DriveModeMetadata = new FieldMetadata(nameof(DriveMode), 1, 1, 8, typeof(HamJet.Types.TransfluidTypes.DriveMode));
        public static FieldMetadata DieselModeAvailableMetadata = new FieldMetadata(nameof(DieselModeAvailable), 2, 1, 1, typeof(bool));
        public static FieldMetadata ElectricModeAvailableMetadata = new FieldMetadata(nameof(ElectricModeAvailable), 3, 1, 1, typeof(bool));
        public static FieldMetadata BoostModeAvailableMetadata = new FieldMetadata(nameof(BoostModeAvailable), 4, 1, 1, typeof(bool));
        public static FieldMetadata GenerationModeAvailableMetadata = new FieldMetadata(nameof(GenerationModeAvailable), 5, 1, 1, typeof(bool));
        public static FieldMetadata RPMOutputMetadata = new FieldMetadata(nameof(RPMOutput), 7, 1, 16, typeof(HamJet.Types.TransfluidTypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DriveModeMetadata,
            DieselModeAvailableMetadata,
            ElectricModeAvailableMetadata,
            BoostModeAvailableMetadata,
            GenerationModeAvailableMetadata,
            RPMOutputMetadata,
        };


        /// Create a new, unfilled parameter group
        public ControlFeedbackPort()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ControlFeedbackPort(HamJet.Types.TransfluidTypes.DriveMode drivemode, bool dieselmodeavailable, bool electricmodeavailable, bool boostmodeavailable, bool generationmodeavailable, HamJet.Types.TransfluidTypes.RPM rpmoutput)
        {
            
            this.DriveMode = drivemode;
            this.DieselModeAvailable = dieselmodeavailable;
            this.ElectricModeAvailable = electricmodeavailable;
            this.BoostModeAvailable = boostmodeavailable;
            this.GenerationModeAvailable = generationmodeavailable;
            this.RPMOutput = rpmoutput;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DriveMode=" + DriveMode.ToString()
                     + " " +
                    "DieselModeAvailable=" + DieselModeAvailable.ToString()
                     + " " +
                    "ElectricModeAvailable=" + ElectricModeAvailable.ToString()
                     + " " +
                    "BoostModeAvailable=" + BoostModeAvailable.ToString()
                     + " " +
                    "GenerationModeAvailable=" + GenerationModeAvailable.ToString()
                     + " " +
                    "RPMOutput=" + RPMOutput.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNControlFeedbackPort; }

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

                DriveMode.PackInto( packer );

                DieselModeAvailable.PackInto( 1, packer );

                ElectricModeAvailable.PackInto( 1, packer );

                BoostModeAvailable.PackInto( 1, packer );

                GenerationModeAvailable.PackInto( 1, packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                RPMOutput.PackInto( packer );

                // 32 bit fill
                packer.Add( 0, 32 );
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

            DriveMode.UnpackFrom( unpacker );

            DieselModeAvailable.UnpackFrom( 1, unpacker );

            ElectricModeAvailable.UnpackFrom( 1, unpacker );

            BoostModeAvailable.UnpackFrom( 1, unpacker );

            GenerationModeAvailable.UnpackFrom( 1, unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            RPMOutput.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.DriveMode):
                    value = this.DriveMode;
                    break;
                case nameof(this.DieselModeAvailable):
                    value = this.DieselModeAvailable;
                    break;
                case nameof(this.ElectricModeAvailable):
                    value = this.ElectricModeAvailable;
                    break;
                case nameof(this.BoostModeAvailable):
                    value = this.BoostModeAvailable;
                    break;
                case nameof(this.GenerationModeAvailable):
                    value = this.GenerationModeAvailable;
                    break;
                case nameof(this.RPMOutput):
                    value = this.RPMOutput;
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
                    this.DriveMode = (HamJet.Types.TransfluidTypes.DriveMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DieselModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ElectricModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.BoostModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.GenerationModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.RPMOutput = (HamJet.Types.TransfluidTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x388
    //////////////////////////////////////////////////////////////////////////////
    public class ControlFeedbackStarboard : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.TransfluidTypes.DriveMode DriveMode = new HamJet.Types.TransfluidTypes.DriveMode();
        public bool DieselModeAvailable = new bool();
        public bool ElectricModeAvailable = new bool();
        public bool BoostModeAvailable = new bool();
        public bool GenerationModeAvailable = new bool();
        public HamJet.Types.TransfluidTypes.RPM RPMOutput = new HamJet.Types.TransfluidTypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DriveModeMetadata = new FieldMetadata(nameof(DriveMode), 1, 1, 8, typeof(HamJet.Types.TransfluidTypes.DriveMode));
        public static FieldMetadata DieselModeAvailableMetadata = new FieldMetadata(nameof(DieselModeAvailable), 2, 1, 1, typeof(bool));
        public static FieldMetadata ElectricModeAvailableMetadata = new FieldMetadata(nameof(ElectricModeAvailable), 3, 1, 1, typeof(bool));
        public static FieldMetadata BoostModeAvailableMetadata = new FieldMetadata(nameof(BoostModeAvailable), 4, 1, 1, typeof(bool));
        public static FieldMetadata GenerationModeAvailableMetadata = new FieldMetadata(nameof(GenerationModeAvailable), 5, 1, 1, typeof(bool));
        public static FieldMetadata RPMOutputMetadata = new FieldMetadata(nameof(RPMOutput), 7, 1, 16, typeof(HamJet.Types.TransfluidTypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DriveModeMetadata,
            DieselModeAvailableMetadata,
            ElectricModeAvailableMetadata,
            BoostModeAvailableMetadata,
            GenerationModeAvailableMetadata,
            RPMOutputMetadata,
        };


        /// Create a new, unfilled parameter group
        public ControlFeedbackStarboard()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ControlFeedbackStarboard(HamJet.Types.TransfluidTypes.DriveMode drivemode, bool dieselmodeavailable, bool electricmodeavailable, bool boostmodeavailable, bool generationmodeavailable, HamJet.Types.TransfluidTypes.RPM rpmoutput)
        {
            
            this.DriveMode = drivemode;
            this.DieselModeAvailable = dieselmodeavailable;
            this.ElectricModeAvailable = electricmodeavailable;
            this.BoostModeAvailable = boostmodeavailable;
            this.GenerationModeAvailable = generationmodeavailable;
            this.RPMOutput = rpmoutput;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DriveMode=" + DriveMode.ToString()
                     + " " +
                    "DieselModeAvailable=" + DieselModeAvailable.ToString()
                     + " " +
                    "ElectricModeAvailable=" + ElectricModeAvailable.ToString()
                     + " " +
                    "BoostModeAvailable=" + BoostModeAvailable.ToString()
                     + " " +
                    "GenerationModeAvailable=" + GenerationModeAvailable.ToString()
                     + " " +
                    "RPMOutput=" + RPMOutput.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNControlFeedbackStarboard; }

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

                DriveMode.PackInto( packer );

                DieselModeAvailable.PackInto( 1, packer );

                ElectricModeAvailable.PackInto( 1, packer );

                BoostModeAvailable.PackInto( 1, packer );

                GenerationModeAvailable.PackInto( 1, packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                RPMOutput.PackInto( packer );

                // 32 bit fill
                packer.Add( 0, 32 );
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

            DriveMode.UnpackFrom( unpacker );

            DieselModeAvailable.UnpackFrom( 1, unpacker );

            ElectricModeAvailable.UnpackFrom( 1, unpacker );

            BoostModeAvailable.UnpackFrom( 1, unpacker );

            GenerationModeAvailable.UnpackFrom( 1, unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            RPMOutput.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.DriveMode):
                    value = this.DriveMode;
                    break;
                case nameof(this.DieselModeAvailable):
                    value = this.DieselModeAvailable;
                    break;
                case nameof(this.ElectricModeAvailable):
                    value = this.ElectricModeAvailable;
                    break;
                case nameof(this.BoostModeAvailable):
                    value = this.BoostModeAvailable;
                    break;
                case nameof(this.GenerationModeAvailable):
                    value = this.GenerationModeAvailable;
                    break;
                case nameof(this.RPMOutput):
                    value = this.RPMOutput;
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
                    this.DriveMode = (HamJet.Types.TransfluidTypes.DriveMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.DieselModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ElectricModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.BoostModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.GenerationModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.RPMOutput = (HamJet.Types.TransfluidTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x183
    //////////////////////////////////////////////////////////////////////////////
    public class ThrottleAttenuationPort : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.TransfluidTypes.Percent Attenuation = new HamJet.Types.TransfluidTypes.Percent();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AttenuationMetadata = new FieldMetadata(nameof(Attenuation), 1, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AttenuationMetadata,
        };


        /// Create a new, unfilled parameter group
        public ThrottleAttenuationPort()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ThrottleAttenuationPort(HamJet.Types.TransfluidTypes.Percent attenuation)
        {
            
            this.Attenuation = attenuation;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Attenuation=" + Attenuation.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNThrottleAttenuationPort; }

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

                Attenuation.PackInto( packer );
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

            Attenuation.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Attenuation):
                    value = this.Attenuation;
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
                    this.Attenuation = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0x184
    //////////////////////////////////////////////////////////////////////////////
    public class ThrottleAttenuationStarboard : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.TransfluidTypes.Percent Attenuation = new HamJet.Types.TransfluidTypes.Percent();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AttenuationMetadata = new FieldMetadata(nameof(Attenuation), 1, 1, 8, typeof(HamJet.Types.TransfluidTypes.Percent));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AttenuationMetadata,
        };


        /// Create a new, unfilled parameter group
        public ThrottleAttenuationStarboard()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ThrottleAttenuationStarboard(HamJet.Types.TransfluidTypes.Percent attenuation)
        {
            
            this.Attenuation = attenuation;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Attenuation=" + Attenuation.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNThrottleAttenuationStarboard; }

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

                Attenuation.PackInto( packer );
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

            Attenuation.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Attenuation):
                    value = this.Attenuation;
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
                    this.Attenuation = (HamJet.Types.TransfluidTypes.Percent)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };



    public class TransfluidProtocolMap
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
// namespace HamJet.Protocols.TransfluidProtocol











































