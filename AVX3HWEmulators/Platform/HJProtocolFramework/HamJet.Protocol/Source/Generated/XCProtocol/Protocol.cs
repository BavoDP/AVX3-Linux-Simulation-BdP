/// Packable struct declaration for XC Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/XCProtocol/Protocol.cs -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.XCProtocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff00
    //////////////////////////////////////////////////////////////////////////////
    public class SystemStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address InControl = new HamJet.Types.XCTypes.Address();
        public bool Locked = new bool();
        public bool InBackup = new bool();
        public bool InSetup = new bool();
        public bool AlarmPresent = new bool();
        public bool WarningPresent = new bool();
        public bool CautionPresent = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InControlMetadata = new FieldMetadata(nameof(InControl), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata LockedMetadata = new FieldMetadata(nameof(Locked), 2, 1, 1, typeof(bool));
        public static FieldMetadata InBackupMetadata = new FieldMetadata(nameof(InBackup), 3, 1, 1, typeof(bool));
        public static FieldMetadata InSetupMetadata = new FieldMetadata(nameof(InSetup), 4, 1, 1, typeof(bool));
        public static FieldMetadata AlarmPresentMetadata = new FieldMetadata(nameof(AlarmPresent), 5, 1, 1, typeof(bool));
        public static FieldMetadata WarningPresentMetadata = new FieldMetadata(nameof(WarningPresent), 6, 1, 1, typeof(bool));
        public static FieldMetadata CautionPresentMetadata = new FieldMetadata(nameof(CautionPresent), 7, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InControlMetadata,
            LockedMetadata,
            InBackupMetadata,
            InSetupMetadata,
            AlarmPresentMetadata,
            WarningPresentMetadata,
            CautionPresentMetadata,
        };


        /// Create a new, unfilled parameter group
        public SystemStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public SystemStatus(HamJet.Types.XCTypes.Address incontrol, bool locked, bool inbackup, bool insetup, bool alarmpresent, bool warningpresent, bool cautionpresent)
        {
            
            this.InControl = incontrol;
            this.Locked = locked;
            this.InBackup = inbackup;
            this.InSetup = insetup;
            this.AlarmPresent = alarmpresent;
            this.WarningPresent = warningpresent;
            this.CautionPresent = cautionpresent;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InControl=" + InControl.ToString()
                     + " " +
                    "Locked=" + Locked.ToString()
                     + " " +
                    "InBackup=" + InBackup.ToString()
                     + " " +
                    "InSetup=" + InSetup.ToString()
                     + " " +
                    "AlarmPresent=" + AlarmPresent.ToString()
                     + " " +
                    "WarningPresent=" + WarningPresent.ToString()
                     + " " +
                    "CautionPresent=" + CautionPresent.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNSystemStatus; }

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

                InControl.PackInto( packer );

                Locked.PackInto( 1, packer );

                InBackup.PackInto( 1, packer );

                InSetup.PackInto( 1, packer );

                AlarmPresent.PackInto( 1, packer );

                WarningPresent.PackInto( 1, packer );

                CautionPresent.PackInto( 1, packer );

                // 50 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 50 );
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

            InControl.UnpackFrom( unpacker );

            Locked.UnpackFrom( 1, unpacker );

            InBackup.UnpackFrom( 1, unpacker );

            InSetup.UnpackFrom( 1, unpacker );

            AlarmPresent.UnpackFrom( 1, unpacker );

            WarningPresent.UnpackFrom( 1, unpacker );

            CautionPresent.UnpackFrom( 1, unpacker );

            // 50 bit fill
            unpacker.Skip(50);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.InControl):
                    value = this.InControl;
                    break;
                case nameof(this.Locked):
                    value = this.Locked;
                    break;
                case nameof(this.InBackup):
                    value = this.InBackup;
                    break;
                case nameof(this.InSetup):
                    value = this.InSetup;
                    break;
                case nameof(this.AlarmPresent):
                    value = this.AlarmPresent;
                    break;
                case nameof(this.WarningPresent):
                    value = this.WarningPresent;
                    break;
                case nameof(this.CautionPresent):
                    value = this.CautionPresent;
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
                    this.InControl = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Locked = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.InBackup = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InSetup = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.AlarmPresent = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.WarningPresent = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.CautionPresent = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This message represents the state of an External Control Interface.
    //  This message is used by an external controller to detect the current control state and to help during transfer.: 0xff01
    //////////////////////////////////////////////////////////////////////////////
    public class ExternalControlInterface : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool InControl = new bool();
        public bool Locked = new bool();
        public bool OnAutopilot = new bool();
        public bool TransferOK = new bool();
        public bool OnAdvancedControl = new bool();
        public bool OnTest = new bool();
        public bool OnForcedLocal = new bool();
        public bool DemandTimeout = new bool();
        public HamJet.Types.XCTypes.TransferDetail TransferDetail = new HamJet.Types.XCTypes.TransferDetail();
        public bool OnDPI = new bool();
        public bool OnOverride = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InControlMetadata = new FieldMetadata(nameof(InControl), 1, 1, 1, typeof(bool));
        public static FieldMetadata LockedMetadata = new FieldMetadata(nameof(Locked), 2, 1, 1, typeof(bool));
        public static FieldMetadata OnAutopilotMetadata = new FieldMetadata(nameof(OnAutopilot), 3, 1, 1, typeof(bool));
        public static FieldMetadata TransferOKMetadata = new FieldMetadata(nameof(TransferOK), 4, 1, 1, typeof(bool));
        public static FieldMetadata OnAdvancedControlMetadata = new FieldMetadata(nameof(OnAdvancedControl), 5, 1, 1, typeof(bool));
        public static FieldMetadata OnTestMetadata = new FieldMetadata(nameof(OnTest), 6, 1, 1, typeof(bool));
        public static FieldMetadata OnForcedLocalMetadata = new FieldMetadata(nameof(OnForcedLocal), 7, 1, 1, typeof(bool));
        public static FieldMetadata DemandTimeoutMetadata = new FieldMetadata(nameof(DemandTimeout), 8, 1, 1, typeof(bool));
        public static FieldMetadata TransferDetailMetadata = new FieldMetadata(nameof(TransferDetail), 9, 1, 8, typeof(HamJet.Types.XCTypes.TransferDetail));
        public static FieldMetadata OnDPIMetadata = new FieldMetadata(nameof(OnDPI), 10, 1, 1, typeof(bool));
        public static FieldMetadata OnOverrideMetadata = new FieldMetadata(nameof(OnOverride), 11, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InControlMetadata,
            LockedMetadata,
            OnAutopilotMetadata,
            TransferOKMetadata,
            OnAdvancedControlMetadata,
            OnTestMetadata,
            OnForcedLocalMetadata,
            DemandTimeoutMetadata,
            TransferDetailMetadata,
            OnDPIMetadata,
            OnOverrideMetadata,
        };


        /// Create a new, unfilled parameter group
        public ExternalControlInterface()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ExternalControlInterface(bool incontrol, bool locked, bool onautopilot, bool transferok, bool onadvancedcontrol, bool ontest, bool onforcedlocal, bool demandtimeout, HamJet.Types.XCTypes.TransferDetail transferdetail, bool ondpi, bool onoverride)
        {
            
            this.InControl = incontrol;
            this.Locked = locked;
            this.OnAutopilot = onautopilot;
            this.TransferOK = transferok;
            this.OnAdvancedControl = onadvancedcontrol;
            this.OnTest = ontest;
            this.OnForcedLocal = onforcedlocal;
            this.DemandTimeout = demandtimeout;
            this.TransferDetail = transferdetail;
            this.OnDPI = ondpi;
            this.OnOverride = onoverride;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InControl=" + InControl.ToString()
                     + " " +
                    "Locked=" + Locked.ToString()
                     + " " +
                    "OnAutopilot=" + OnAutopilot.ToString()
                     + " " +
                    "TransferOK=" + TransferOK.ToString()
                     + " " +
                    "OnAdvancedControl=" + OnAdvancedControl.ToString()
                     + " " +
                    "OnTest=" + OnTest.ToString()
                     + " " +
                    "OnForcedLocal=" + OnForcedLocal.ToString()
                     + " " +
                    "DemandTimeout=" + DemandTimeout.ToString()
                     + " " +
                    "TransferDetail=" + TransferDetail.ToString()
                     + " " +
                    "OnDPI=" + OnDPI.ToString()
                     + " " +
                    "OnOverride=" + OnOverride.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNExternalControlInterface; }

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

                InControl.PackInto( 1, packer );

                Locked.PackInto( 1, packer );

                OnAutopilot.PackInto( 1, packer );

                TransferOK.PackInto( 1, packer );

                OnAdvancedControl.PackInto( 1, packer );

                OnTest.PackInto( 1, packer );

                OnForcedLocal.PackInto( 1, packer );

                DemandTimeout.PackInto( 1, packer );

                TransferDetail.PackInto( packer );

                OnDPI.PackInto( 1, packer );

                OnOverride.PackInto( 1, packer );

                // 46 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 46 );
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

            InControl.UnpackFrom( 1, unpacker );

            Locked.UnpackFrom( 1, unpacker );

            OnAutopilot.UnpackFrom( 1, unpacker );

            TransferOK.UnpackFrom( 1, unpacker );

            OnAdvancedControl.UnpackFrom( 1, unpacker );

            OnTest.UnpackFrom( 1, unpacker );

            OnForcedLocal.UnpackFrom( 1, unpacker );

            DemandTimeout.UnpackFrom( 1, unpacker );

            TransferDetail.UnpackFrom( unpacker );

            OnDPI.UnpackFrom( 1, unpacker );

            OnOverride.UnpackFrom( 1, unpacker );

            // 46 bit fill
            unpacker.Skip(46);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.InControl):
                    value = this.InControl;
                    break;
                case nameof(this.Locked):
                    value = this.Locked;
                    break;
                case nameof(this.OnAutopilot):
                    value = this.OnAutopilot;
                    break;
                case nameof(this.TransferOK):
                    value = this.TransferOK;
                    break;
                case nameof(this.OnAdvancedControl):
                    value = this.OnAdvancedControl;
                    break;
                case nameof(this.OnTest):
                    value = this.OnTest;
                    break;
                case nameof(this.OnForcedLocal):
                    value = this.OnForcedLocal;
                    break;
                case nameof(this.DemandTimeout):
                    value = this.DemandTimeout;
                    break;
                case nameof(this.TransferDetail):
                    value = this.TransferDetail;
                    break;
                case nameof(this.OnDPI):
                    value = this.OnDPI;
                    break;
                case nameof(this.OnOverride):
                    value = this.OnOverride;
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
                    this.InControl = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Locked = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.OnAutopilot = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.TransferOK = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.OnAdvancedControl = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.OnTest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.OnForcedLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.DemandTimeout = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.TransferDetail = (HamJet.Types.XCTypes.TransferDetail)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.OnDPI = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.OnOverride = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Describes the state of the autopilot. Does not describe if the autopilot is currently in control.: 0xff02
    //////////////////////////////////////////////////////////////////////////////
    public class AutopilotStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Percentage Order = new HamJet.Types.XCTypes.Percentage();
        public HamJet.Types.XCTypes.Discrete Engaged = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata OrderMetadata = new FieldMetadata(nameof(Order), 1, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));
        public static FieldMetadata EngagedMetadata = new FieldMetadata(nameof(Engaged), 2, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            OrderMetadata,
            EngagedMetadata,
        };


        /// Create a new, unfilled parameter group
        public AutopilotStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AutopilotStatus(HamJet.Types.XCTypes.Percentage order, HamJet.Types.XCTypes.Discrete engaged)
        {
            
            this.Order = order;
            this.Engaged = engaged;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Order=" + Order.ToString()
                     + " " +
                    "Engaged=" + Engaged.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAutopilotStatus; }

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

                Order.PackInto( packer );

                Engaged.PackInto( packer );

                // 46 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 46 );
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

            Order.UnpackFrom( unpacker );

            Engaged.UnpackFrom( unpacker );

            // 46 bit fill
            unpacker.Skip(46);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Order):
                    value = this.Order;
                    break;
                case nameof(this.Engaged):
                    value = this.Engaged;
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
                    this.Order = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Engaged = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff03
    //////////////////////////////////////////////////////////////////////////////
    public class WaterjetSteeringStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Percentage Position = new HamJet.Types.XCTypes.Percentage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PositionMetadata = new FieldMetadata(nameof(Position), 1, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PositionMetadata,
        };


        /// Create a new, unfilled parameter group
        public WaterjetSteeringStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public WaterjetSteeringStatus(HamJet.Types.XCTypes.Percentage position)
        {
            
            this.Position = position;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Position=" + Position.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNWaterjetSteeringStatus; }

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

                Position.PackInto( packer );

                // 48 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 48 );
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

            Position.UnpackFrom( unpacker );

            // 48 bit fill
            unpacker.Skip(48);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Position):
                    value = this.Position;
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
                    this.Position = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff04
    //////////////////////////////////////////////////////////////////////////////
    public class WaterjetReverseStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Percentage Position = new HamJet.Types.XCTypes.Percentage();
        public HamJet.Types.XCTypes.PercentageSingleSided LinearPosition = new HamJet.Types.XCTypes.PercentageSingleSided();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PositionMetadata = new FieldMetadata(nameof(Position), 1, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));
        public static FieldMetadata LinearPositionMetadata = new FieldMetadata(nameof(LinearPosition), 2, 1, 16, typeof(HamJet.Types.XCTypes.PercentageSingleSided));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PositionMetadata,
            LinearPositionMetadata,
        };


        /// Create a new, unfilled parameter group
        public WaterjetReverseStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public WaterjetReverseStatus(HamJet.Types.XCTypes.Percentage position, HamJet.Types.XCTypes.PercentageSingleSided linearposition)
        {
            
            this.Position = position;
            this.LinearPosition = linearposition;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Position=" + Position.ToString()
                     + " " +
                    "LinearPosition=" + LinearPosition.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNWaterjetReverseStatus; }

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

                Position.PackInto( packer );

                LinearPosition.PackInto( packer );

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

            Position.UnpackFrom( unpacker );

            LinearPosition.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Position):
                    value = this.Position;
                    break;
                case nameof(this.LinearPosition):
                    value = this.LinearPosition;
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
                    this.Position = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LinearPosition = (HamJet.Types.XCTypes.PercentageSingleSided)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Represents the state of the thrust bearing on the waterjet.: 0xff05
    //////////////////////////////////////////////////////////////////////////////
    public class ThrustBearing : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.PercentageShort OilLevel = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.Temperature OilTemperature = new HamJet.Types.XCTypes.Temperature();
        public HamJet.Types.XCTypes.Discrete OilLevelOK = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete OilTemperatureOK = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete FlowOK = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata OilLevelMetadata = new FieldMetadata(nameof(OilLevel), 1, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata OilTemperatureMetadata = new FieldMetadata(nameof(OilTemperature), 2, 1, 8, typeof(HamJet.Types.XCTypes.Temperature));
        public static FieldMetadata OilLevelOKMetadata = new FieldMetadata(nameof(OilLevelOK), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata OilTemperatureOKMetadata = new FieldMetadata(nameof(OilTemperatureOK), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata FlowOKMetadata = new FieldMetadata(nameof(FlowOK), 5, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            OilLevelMetadata,
            OilTemperatureMetadata,
            OilLevelOKMetadata,
            OilTemperatureOKMetadata,
            FlowOKMetadata,
        };


        /// Create a new, unfilled parameter group
        public ThrustBearing()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ThrustBearing(HamJet.Types.XCTypes.PercentageShort oillevel, HamJet.Types.XCTypes.Temperature oiltemperature, HamJet.Types.XCTypes.Discrete oillevelok, HamJet.Types.XCTypes.Discrete oiltemperatureok, HamJet.Types.XCTypes.Discrete flowok)
        {
            
            this.OilLevel = oillevel;
            this.OilTemperature = oiltemperature;
            this.OilLevelOK = oillevelok;
            this.OilTemperatureOK = oiltemperatureok;
            this.FlowOK = flowok;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "OilLevel=" + OilLevel.ToString()
                     + " " +
                    "OilTemperature=" + OilTemperature.ToString()
                     + " " +
                    "OilLevelOK=" + OilLevelOK.ToString()
                     + " " +
                    "OilTemperatureOK=" + OilTemperatureOK.ToString()
                     + " " +
                    "FlowOK=" + FlowOK.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNThrustBearing; }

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

                OilLevel.PackInto( packer );

                OilTemperature.PackInto( packer );

                OilLevelOK.PackInto( packer );

                OilTemperatureOK.PackInto( packer );

                FlowOK.PackInto( packer );

                // 42 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 42 );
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

            OilLevel.UnpackFrom( unpacker );

            OilTemperature.UnpackFrom( unpacker );

            OilLevelOK.UnpackFrom( unpacker );

            OilTemperatureOK.UnpackFrom( unpacker );

            FlowOK.UnpackFrom( unpacker );

            // 42 bit fill
            unpacker.Skip(42);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.OilLevel):
                    value = this.OilLevel;
                    break;
                case nameof(this.OilTemperature):
                    value = this.OilTemperature;
                    break;
                case nameof(this.OilLevelOK):
                    value = this.OilLevelOK;
                    break;
                case nameof(this.OilTemperatureOK):
                    value = this.OilTemperatureOK;
                    break;
                case nameof(this.FlowOK):
                    value = this.FlowOK;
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
                    this.OilLevel = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.OilTemperature = (HamJet.Types.XCTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.OilLevelOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.OilTemperatureOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.FlowOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff06
    //////////////////////////////////////////////////////////////////////////////
    public class HydraulicPowerUnit : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.PercentageShort OilLevel = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.Temperature OilTemperature = new HamJet.Types.XCTypes.Temperature();
        public HamJet.Types.XCTypes.Pressure OilPressure = new HamJet.Types.XCTypes.Pressure();
        public HamJet.Types.XCTypes.Discrete OilLevelOK = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete OilTemperatureOK = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete OilPressureOK = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete PowerPresent = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata OilLevelMetadata = new FieldMetadata(nameof(OilLevel), 1, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata OilTemperatureMetadata = new FieldMetadata(nameof(OilTemperature), 2, 1, 8, typeof(HamJet.Types.XCTypes.Temperature));
        public static FieldMetadata OilPressureMetadata = new FieldMetadata(nameof(OilPressure), 3, 1, 8, typeof(HamJet.Types.XCTypes.Pressure));
        public static FieldMetadata OilLevelOKMetadata = new FieldMetadata(nameof(OilLevelOK), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata OilTemperatureOKMetadata = new FieldMetadata(nameof(OilTemperatureOK), 5, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata OilPressureOKMetadata = new FieldMetadata(nameof(OilPressureOK), 6, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata PowerPresentMetadata = new FieldMetadata(nameof(PowerPresent), 7, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            OilLevelMetadata,
            OilTemperatureMetadata,
            OilPressureMetadata,
            OilLevelOKMetadata,
            OilTemperatureOKMetadata,
            OilPressureOKMetadata,
            PowerPresentMetadata,
        };


        /// Create a new, unfilled parameter group
        public HydraulicPowerUnit()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HydraulicPowerUnit(HamJet.Types.XCTypes.PercentageShort oillevel, HamJet.Types.XCTypes.Temperature oiltemperature, HamJet.Types.XCTypes.Pressure oilpressure, HamJet.Types.XCTypes.Discrete oillevelok, HamJet.Types.XCTypes.Discrete oiltemperatureok, HamJet.Types.XCTypes.Discrete oilpressureok, HamJet.Types.XCTypes.Discrete powerpresent)
        {
            
            this.OilLevel = oillevel;
            this.OilTemperature = oiltemperature;
            this.OilPressure = oilpressure;
            this.OilLevelOK = oillevelok;
            this.OilTemperatureOK = oiltemperatureok;
            this.OilPressureOK = oilpressureok;
            this.PowerPresent = powerpresent;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "OilLevel=" + OilLevel.ToString()
                     + " " +
                    "OilTemperature=" + OilTemperature.ToString()
                     + " " +
                    "OilPressure=" + OilPressure.ToString()
                     + " " +
                    "OilLevelOK=" + OilLevelOK.ToString()
                     + " " +
                    "OilTemperatureOK=" + OilTemperatureOK.ToString()
                     + " " +
                    "OilPressureOK=" + OilPressureOK.ToString()
                     + " " +
                    "PowerPresent=" + PowerPresent.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHydraulicPowerUnit; }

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

                OilLevel.PackInto( packer );

                OilTemperature.PackInto( packer );

                OilPressure.PackInto( packer );

                OilLevelOK.PackInto( packer );

                OilTemperatureOK.PackInto( packer );

                OilPressureOK.PackInto( packer );

                PowerPresent.PackInto( packer );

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

            OilLevel.UnpackFrom( unpacker );

            OilTemperature.UnpackFrom( unpacker );

            OilPressure.UnpackFrom( unpacker );

            OilLevelOK.UnpackFrom( unpacker );

            OilTemperatureOK.UnpackFrom( unpacker );

            OilPressureOK.UnpackFrom( unpacker );

            PowerPresent.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.OilLevel):
                    value = this.OilLevel;
                    break;
                case nameof(this.OilTemperature):
                    value = this.OilTemperature;
                    break;
                case nameof(this.OilPressure):
                    value = this.OilPressure;
                    break;
                case nameof(this.OilLevelOK):
                    value = this.OilLevelOK;
                    break;
                case nameof(this.OilTemperatureOK):
                    value = this.OilTemperatureOK;
                    break;
                case nameof(this.OilPressureOK):
                    value = this.OilPressureOK;
                    break;
                case nameof(this.PowerPresent):
                    value = this.PowerPresent;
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
                    this.OilLevel = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.OilTemperature = (HamJet.Types.XCTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.OilPressure = (HamJet.Types.XCTypes.Pressure)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.OilLevelOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.OilTemperatureOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.OilPressureOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.PowerPresent = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Represents the state of the module controlling the waterjet.: 0xff07
    //////////////////////////////////////////////////////////////////////////////
    public class WaterjetControllerStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool InBackup = new bool();
        public bool JetAvailable = new bool();
        public HamJet.Types.XCTypes.Discrete UnderLocalControl = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete WaterjetHasFault = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InBackupMetadata = new FieldMetadata(nameof(InBackup), 1, 1, 1, typeof(bool));
        public static FieldMetadata JetAvailableMetadata = new FieldMetadata(nameof(JetAvailable), 2, 1, 1, typeof(bool));
        public static FieldMetadata UnderLocalControlMetadata = new FieldMetadata(nameof(UnderLocalControl), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata WaterjetHasFaultMetadata = new FieldMetadata(nameof(WaterjetHasFault), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InBackupMetadata,
            JetAvailableMetadata,
            UnderLocalControlMetadata,
            WaterjetHasFaultMetadata,
        };


        /// Create a new, unfilled parameter group
        public WaterjetControllerStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public WaterjetControllerStatus(bool inbackup, bool jetavailable, HamJet.Types.XCTypes.Discrete underlocalcontrol, HamJet.Types.XCTypes.Discrete waterjethasfault)
        {
            
            this.InBackup = inbackup;
            this.JetAvailable = jetavailable;
            this.UnderLocalControl = underlocalcontrol;
            this.WaterjetHasFault = waterjethasfault;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InBackup=" + InBackup.ToString()
                     + " " +
                    "JetAvailable=" + JetAvailable.ToString()
                     + " " +
                    "UnderLocalControl=" + UnderLocalControl.ToString()
                     + " " +
                    "WaterjetHasFault=" + WaterjetHasFault.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNWaterjetControllerStatus; }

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

                InBackup.PackInto( 1, packer );

                JetAvailable.PackInto( 1, packer );

                UnderLocalControl.PackInto( packer );

                WaterjetHasFault.PackInto( packer );

                // 58 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 58 );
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

            InBackup.UnpackFrom( 1, unpacker );

            JetAvailable.UnpackFrom( 1, unpacker );

            UnderLocalControl.UnpackFrom( unpacker );

            WaterjetHasFault.UnpackFrom( unpacker );

            // 58 bit fill
            unpacker.Skip(58);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.InBackup):
                    value = this.InBackup;
                    break;
                case nameof(this.JetAvailable):
                    value = this.JetAvailable;
                    break;
                case nameof(this.UnderLocalControl):
                    value = this.UnderLocalControl;
                    break;
                case nameof(this.WaterjetHasFault):
                    value = this.WaterjetHasFault;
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
                    this.InBackup = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.JetAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.UnderLocalControl = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.WaterjetHasFault = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class TransmissionStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.TransmissionGear Gear = new HamJet.Types.XCTypes.TransmissionGear();
        public HamJet.Types.XCTypes.Discrete ShiftInhibit = new HamJet.Types.XCTypes.Discrete();
        public bool ShiftOK = new bool();
        public HamJet.Types.XCTypes.ShiftDetail ShiftDetail = new HamJet.Types.XCTypes.ShiftDetail();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GearMetadata = new FieldMetadata(nameof(Gear), 1, 1, 4, typeof(HamJet.Types.XCTypes.TransmissionGear));
        public static FieldMetadata ShiftInhibitMetadata = new FieldMetadata(nameof(ShiftInhibit), 2, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata ShiftOKMetadata = new FieldMetadata(nameof(ShiftOK), 3, 1, 1, typeof(bool));
        public static FieldMetadata ShiftDetailMetadata = new FieldMetadata(nameof(ShiftDetail), 5, 1, 8, typeof(HamJet.Types.XCTypes.ShiftDetail));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GearMetadata,
            ShiftInhibitMetadata,
            ShiftOKMetadata,
            ShiftDetailMetadata,
        };


        /// Create a new, unfilled parameter group
        public TransmissionStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public TransmissionStatus(HamJet.Types.XCTypes.TransmissionGear gear, HamJet.Types.XCTypes.Discrete shiftinhibit, bool shiftok, HamJet.Types.XCTypes.ShiftDetail shiftdetail)
        {
            
            this.Gear = gear;
            this.ShiftInhibit = shiftinhibit;
            this.ShiftOK = shiftok;
            this.ShiftDetail = shiftdetail;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Gear=" + Gear.ToString()
                     + " " +
                    "ShiftInhibit=" + ShiftInhibit.ToString()
                     + " " +
                    "ShiftOK=" + ShiftOK.ToString()
                     + " " +
                    "ShiftDetail=" + ShiftDetail.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNTransmissionStatus; }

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

                Gear.PackInto( packer );

                ShiftInhibit.PackInto( packer );

                ShiftOK.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0xFFFFFFFFu, 1 );

                ShiftDetail.PackInto( packer );

                // 48 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 48 );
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

            Gear.UnpackFrom( unpacker );

            ShiftInhibit.UnpackFrom( unpacker );

            ShiftOK.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            ShiftDetail.UnpackFrom( unpacker );

            // 48 bit fill
            unpacker.Skip(48);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Gear):
                    value = this.Gear;
                    break;
                case nameof(this.ShiftInhibit):
                    value = this.ShiftInhibit;
                    break;
                case nameof(this.ShiftOK):
                    value = this.ShiftOK;
                    break;
                case nameof(this.ShiftDetail):
                    value = this.ShiftDetail;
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
                    this.Gear = (HamJet.Types.XCTypes.TransmissionGear)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ShiftInhibit = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ShiftOK = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ShiftDetail = (HamJet.Types.XCTypes.ShiftDetail)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff09
    //////////////////////////////////////////////////////////////////////////////
    public class ShaftStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.RPM Speed = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.ShaftDirection Direction = new HamJet.Types.XCTypes.ShaftDirection();
        public HamJet.Types.XCTypes.ShaftBrakeStatus ShaftBrakeState = new HamJet.Types.XCTypes.ShaftBrakeStatus();
        public HamJet.Types.XCTypes.Discrete PowerLimitIsActive = HamJet.Types.XCTypes.Discrete.NotFitted;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SpeedMetadata = new FieldMetadata(nameof(Speed), 1, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata DirectionMetadata = new FieldMetadata(nameof(Direction), 2, 1, 4, typeof(HamJet.Types.XCTypes.ShaftDirection));
        public static FieldMetadata ShaftBrakeStateMetadata = new FieldMetadata(nameof(ShaftBrakeState), 3, 1, 3, typeof(HamJet.Types.XCTypes.ShaftBrakeStatus));
        public static FieldMetadata PowerLimitIsActiveMetadata = new FieldMetadata(nameof(PowerLimitIsActive), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SpeedMetadata,
            DirectionMetadata,
            ShaftBrakeStateMetadata,
            PowerLimitIsActiveMetadata,
        };


        /// Create a new, unfilled parameter group
        public ShaftStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ShaftStatus(HamJet.Types.XCTypes.RPM speed, HamJet.Types.XCTypes.ShaftDirection direction, HamJet.Types.XCTypes.ShaftBrakeStatus shaftbrakestate, HamJet.Types.XCTypes.Discrete powerlimitisactive)
        {
            
            this.Speed = speed;
            this.Direction = direction;
            this.ShaftBrakeState = shaftbrakestate;
            this.PowerLimitIsActive = powerlimitisactive;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Speed=" + Speed.ToString()
                     + " " +
                    "Direction=" + Direction.ToString()
                     + " " +
                    "ShaftBrakeState=" + ShaftBrakeState.ToString()
                     + " " +
                    "PowerLimitIsActive=" + PowerLimitIsActive.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNShaftStatus; }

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

                Speed.PackInto( packer );

                Direction.PackInto( packer );

                ShaftBrakeState.PackInto( packer );

                PowerLimitIsActive.PackInto( packer );

                // 39 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 39 );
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

            Speed.UnpackFrom( unpacker );

            Direction.UnpackFrom( unpacker );

            ShaftBrakeState.UnpackFrom( unpacker );

            PowerLimitIsActive.UnpackFrom( unpacker );

            // 39 bit fill
            unpacker.Skip(39);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Speed):
                    value = this.Speed;
                    break;
                case nameof(this.Direction):
                    value = this.Direction;
                    break;
                case nameof(this.ShaftBrakeState):
                    value = this.ShaftBrakeState;
                    break;
                case nameof(this.PowerLimitIsActive):
                    value = this.PowerLimitIsActive;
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
                    this.Speed = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Direction = (HamJet.Types.XCTypes.ShaftDirection)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ShaftBrakeState = (HamJet.Types.XCTypes.ShaftBrakeStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PowerLimitIsActive = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Describes the state of an engine.: 0xff0a
    //////////////////////////////////////////////////////////////////////////////
    public class EngineStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.RPM Speed = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.Discrete Running = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete Warmup = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete UnderLocalControl = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SpeedMetadata = new FieldMetadata(nameof(Speed), 1, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata RunningMetadata = new FieldMetadata(nameof(Running), 2, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata WarmupMetadata = new FieldMetadata(nameof(Warmup), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata UnderLocalControlMetadata = new FieldMetadata(nameof(UnderLocalControl), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SpeedMetadata,
            RunningMetadata,
            WarmupMetadata,
            UnderLocalControlMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineStatus(HamJet.Types.XCTypes.RPM speed, HamJet.Types.XCTypes.Discrete running, HamJet.Types.XCTypes.Discrete warmup, HamJet.Types.XCTypes.Discrete underlocalcontrol)
        {
            
            this.Speed = speed;
            this.Running = running;
            this.Warmup = warmup;
            this.UnderLocalControl = underlocalcontrol;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Speed=" + Speed.ToString()
                     + " " +
                    "Running=" + Running.ToString()
                     + " " +
                    "Warmup=" + Warmup.ToString()
                     + " " +
                    "UnderLocalControl=" + UnderLocalControl.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineStatus; }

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

                Speed.PackInto( packer );

                Running.PackInto( packer );

                Warmup.PackInto( packer );

                UnderLocalControl.PackInto( packer );

                // 42 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 42 );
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

            Speed.UnpackFrom( unpacker );

            Running.UnpackFrom( unpacker );

            Warmup.UnpackFrom( unpacker );

            UnderLocalControl.UnpackFrom( unpacker );

            // 42 bit fill
            unpacker.Skip(42);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Speed):
                    value = this.Speed;
                    break;
                case nameof(this.Running):
                    value = this.Running;
                    break;
                case nameof(this.Warmup):
                    value = this.Warmup;
                    break;
                case nameof(this.UnderLocalControl):
                    value = this.UnderLocalControl;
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
                    this.Speed = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Running = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Warmup = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.UnderLocalControl = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Describes the state of the module controlling the engine.: 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class EngineControllerStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool InShutdown = new bool();
        public bool InBackup = new bool();
        public HamJet.Types.XCTypes.Discrete StartAllowed = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InShutdownMetadata = new FieldMetadata(nameof(InShutdown), 1, 1, 1, typeof(bool));
        public static FieldMetadata InBackupMetadata = new FieldMetadata(nameof(InBackup), 2, 1, 1, typeof(bool));
        public static FieldMetadata StartAllowedMetadata = new FieldMetadata(nameof(StartAllowed), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InShutdownMetadata,
            InBackupMetadata,
            StartAllowedMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineControllerStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineControllerStatus(bool inshutdown, bool inbackup, HamJet.Types.XCTypes.Discrete startallowed)
        {
            
            this.InShutdown = inshutdown;
            this.InBackup = inbackup;
            this.StartAllowed = startallowed;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "InShutdown=" + InShutdown.ToString()
                     + " " +
                    "InBackup=" + InBackup.ToString()
                     + " " +
                    "StartAllowed=" + StartAllowed.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineControllerStatus; }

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

                InShutdown.PackInto( 1, packer );

                InBackup.PackInto( 1, packer );

                StartAllowed.PackInto( packer );

                // 60 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 60 );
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

            InShutdown.UnpackFrom( 1, unpacker );

            InBackup.UnpackFrom( 1, unpacker );

            StartAllowed.UnpackFrom( unpacker );

            // 60 bit fill
            unpacker.Skip(60);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.InShutdown):
                    value = this.InShutdown;
                    break;
                case nameof(this.InBackup):
                    value = this.InBackup;
                    break;
                case nameof(this.StartAllowed):
                    value = this.StartAllowed;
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
                    this.InShutdown = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.InBackup = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.StartAllowed = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Describes the state of a power supply into one module.: 0xff0c
    //////////////////////////////////////////////////////////////////////////////
    public class SupplyStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Voltage Voltage = new HamJet.Types.XCTypes.Voltage();
        public HamJet.Types.XCTypes.SupplySource Source = new HamJet.Types.XCTypes.SupplySource();
        public HamJet.Types.XCTypes.Discrete VoltageOK = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VoltageMetadata = new FieldMetadata(nameof(Voltage), 1, 1, 16, typeof(HamJet.Types.XCTypes.Voltage));
        public static FieldMetadata SourceMetadata = new FieldMetadata(nameof(Source), 2, 1, 4, typeof(HamJet.Types.XCTypes.SupplySource));
        public static FieldMetadata VoltageOKMetadata = new FieldMetadata(nameof(VoltageOK), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VoltageMetadata,
            SourceMetadata,
            VoltageOKMetadata,
        };


        /// Create a new, unfilled parameter group
        public SupplyStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public SupplyStatus(HamJet.Types.XCTypes.Voltage voltage, HamJet.Types.XCTypes.SupplySource source, HamJet.Types.XCTypes.Discrete voltageok)
        {
            
            this.Voltage = voltage;
            this.Source = source;
            this.VoltageOK = voltageok;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Voltage=" + Voltage.ToString()
                     + " " +
                    "Source=" + Source.ToString()
                     + " " +
                    "VoltageOK=" + VoltageOK.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNSupplyStatus; }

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

                Voltage.PackInto( packer );

                Source.PackInto( packer );

                VoltageOK.PackInto( packer );

                // 42 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 42 );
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

            Voltage.UnpackFrom( unpacker );

            Source.UnpackFrom( unpacker );

            VoltageOK.UnpackFrom( unpacker );

            // 42 bit fill
            unpacker.Skip(42);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Voltage):
                    value = this.Voltage;
                    break;
                case nameof(this.Source):
                    value = this.Source;
                    break;
                case nameof(this.VoltageOK):
                    value = this.VoltageOK;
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
                    this.Voltage = (HamJet.Types.XCTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Source = (HamJet.Types.XCTypes.SupplySource)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VoltageOK = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  The alarm message represents one alarm on one module. An alarm is uniquely identified by the combination
    //  of source module, code, sub-code, and origin.
    //  Only one alarm with that combination may exist at any one time.: 0xff0d
    //////////////////////////////////////////////////////////////////////////////
    public class Alarm : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.AlarmCode Code = new HamJet.Types.XCTypes.AlarmCode();
        public HamJet.Types.XCTypes.AlarmSubcode Subcode = new HamJet.Types.XCTypes.AlarmSubcode();
        public HamJet.Types.XCTypes.AlarmOrigin Origin = new HamJet.Types.XCTypes.AlarmOrigin();
        public HamJet.Types.XCTypes.AlarmSeverity Severity = new HamJet.Types.XCTypes.AlarmSeverity();
        public bool Acknowledged = new bool();
        public bool Cleared = new bool();
        public bool Silenced = new bool();
        public bool Retriggered = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CodeMetadata = new FieldMetadata(nameof(Code), 1, 1, 16, typeof(HamJet.Types.XCTypes.AlarmCode));
        public static FieldMetadata SubcodeMetadata = new FieldMetadata(nameof(Subcode), 2, 1, 16, typeof(HamJet.Types.XCTypes.AlarmSubcode));
        public static FieldMetadata OriginMetadata = new FieldMetadata(nameof(Origin), 3, 1, 8, typeof(HamJet.Types.XCTypes.AlarmOrigin));
        public static FieldMetadata SeverityMetadata = new FieldMetadata(nameof(Severity), 4, 1, 4, typeof(HamJet.Types.XCTypes.AlarmSeverity));
        public static FieldMetadata AcknowledgedMetadata = new FieldMetadata(nameof(Acknowledged), 5, 1, 1, typeof(bool));
        public static FieldMetadata ClearedMetadata = new FieldMetadata(nameof(Cleared), 6, 1, 1, typeof(bool));
        public static FieldMetadata SilencedMetadata = new FieldMetadata(nameof(Silenced), 7, 1, 1, typeof(bool));
        public static FieldMetadata RetriggeredMetadata = new FieldMetadata(nameof(Retriggered), 8, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CodeMetadata,
            SubcodeMetadata,
            OriginMetadata,
            SeverityMetadata,
            AcknowledgedMetadata,
            ClearedMetadata,
            SilencedMetadata,
            RetriggeredMetadata,
        };


        /// Create a new, unfilled parameter group
        public Alarm()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public Alarm(HamJet.Types.XCTypes.AlarmCode code, HamJet.Types.XCTypes.AlarmSubcode subcode, HamJet.Types.XCTypes.AlarmOrigin origin, HamJet.Types.XCTypes.AlarmSeverity severity, bool acknowledged, bool cleared, bool silenced, bool retriggered)
        {
            
            this.Code = code;
            this.Subcode = subcode;
            this.Origin = origin;
            this.Severity = severity;
            this.Acknowledged = acknowledged;
            this.Cleared = cleared;
            this.Silenced = silenced;
            this.Retriggered = retriggered;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Code=" + Code.ToString()
                     + " " +
                    "Subcode=" + Subcode.ToString()
                     + " " +
                    "Origin=" + Origin.ToString()
                     + " " +
                    "Severity=" + Severity.ToString()
                     + " " +
                    "Acknowledged=" + Acknowledged.ToString()
                     + " " +
                    "Cleared=" + Cleared.ToString()
                     + " " +
                    "Silenced=" + Silenced.ToString()
                     + " " +
                    "Retriggered=" + Retriggered.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAlarm; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 4; }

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

                Code.PackInto( packer );

                Subcode.PackInto( packer );

                Origin.PackInto( packer );

                Severity.PackInto( packer );

                Acknowledged.PackInto( 1, packer );

                Cleared.PackInto( 1, packer );

                Silenced.PackInto( 1, packer );

                Retriggered.PackInto( 1, packer );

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

            Code.UnpackFrom( unpacker );

            Subcode.UnpackFrom( unpacker );

            Origin.UnpackFrom( unpacker );

            Severity.UnpackFrom( unpacker );

            Acknowledged.UnpackFrom( 1, unpacker );

            Cleared.UnpackFrom( 1, unpacker );

            Silenced.UnpackFrom( 1, unpacker );

            Retriggered.UnpackFrom( 1, unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Code):
                    value = this.Code;
                    break;
                case nameof(this.Subcode):
                    value = this.Subcode;
                    break;
                case nameof(this.Origin):
                    value = this.Origin;
                    break;
                case nameof(this.Severity):
                    value = this.Severity;
                    break;
                case nameof(this.Acknowledged):
                    value = this.Acknowledged;
                    break;
                case nameof(this.Cleared):
                    value = this.Cleared;
                    break;
                case nameof(this.Silenced):
                    value = this.Silenced;
                    break;
                case nameof(this.Retriggered):
                    value = this.Retriggered;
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
                    this.Code = (HamJet.Types.XCTypes.AlarmCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Subcode = (HamJet.Types.XCTypes.AlarmSubcode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Origin = (HamJet.Types.XCTypes.AlarmOrigin)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Severity = (HamJet.Types.XCTypes.AlarmSeverity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Acknowledged = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Cleared = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.Silenced = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.Retriggered = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  The text of the alarm in an appropriate form to show the operator.
    //  The text may be different for a different code, sub-code, source address, or origin.
    //  The module will provide text in only one language. It is the responsibility of the external
    //  controller to translate this into the appropriate language for the operator.: 0xff0e
    //////////////////////////////////////////////////////////////////////////////
    public class AlarmText : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.AlarmCode Code = new HamJet.Types.XCTypes.AlarmCode();
        public HamJet.Types.XCTypes.AlarmSubcode Subcode = new HamJet.Types.XCTypes.AlarmSubcode();
        public HamJet.Types.XCTypes.AlarmOrigin Origin = new HamJet.Types.XCTypes.AlarmOrigin();
        public HamJet.Data.Utilities.Blob Text = new HamJet.Data.Utilities.Blob();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CodeMetadata = new FieldMetadata(nameof(Code), 1, 1, 16, typeof(HamJet.Types.XCTypes.AlarmCode));
        public static FieldMetadata SubcodeMetadata = new FieldMetadata(nameof(Subcode), 2, 1, 16, typeof(HamJet.Types.XCTypes.AlarmSubcode));
        public static FieldMetadata OriginMetadata = new FieldMetadata(nameof(Origin), 3, 1, 8, typeof(HamJet.Types.XCTypes.AlarmOrigin));
        public static FieldMetadata TextMetadata = new FieldMetadata(nameof(Text), 4, 0, 8, typeof(HamJet.Data.Utilities.Blob));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CodeMetadata,
            SubcodeMetadata,
            OriginMetadata,
            TextMetadata,
        };


        /// Create a new, unfilled parameter group
        public AlarmText()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AlarmText(HamJet.Types.XCTypes.AlarmCode code, HamJet.Types.XCTypes.AlarmSubcode subcode, HamJet.Types.XCTypes.AlarmOrigin origin, HamJet.Data.Utilities.Blob text)
        {
            
            this.Code = code;
            this.Subcode = subcode;
            this.Origin = origin;
            this.Text = text;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Code=" + Code.ToString()
                     + " " +
                    "Subcode=" + Subcode.ToString()
                     + " " +
                    "Origin=" + Origin.ToString()
                     + " " +
                    "Text=" + HamJet.Data.Utilities.DataHelpers.DataToString(Text.Data())
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAlarmText; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

        /// @return  The total encoded size of this packet in bytes.
        ///
        public uint EncodedSize() { return (5 + Text.Count()); }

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

                Code.PackInto( packer );

                Subcode.PackInto( packer );

                Origin.PackInto( packer );

                for (uint i = 0; i < Text.Count(); i++)
                {
                    packer.Add(Text.Byte(i), 8);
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
            if ( bufferLength < 5 )
            {
                // Fail - message too small!
                return false;
            }
            // Figure out size of the blob and allocate some memory for it
            // The byte[] will be uninitialised, but we are about to fill it
            uint blobSize = (uint) unpacker.Remaining() - this.EncodedSize();
            Text.Allocate( blobSize );

            Code.UnpackFrom( unpacker );

            Subcode.UnpackFrom( unpacker );

            Origin.UnpackFrom( unpacker );

            for (uint i = 0; i < Text.Count(); i++)
            {
                Text.SetByte(i, (byte)unpacker.Get(8));
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Code):
                    value = this.Code;
                    break;
                case nameof(this.Subcode):
                    value = this.Subcode;
                    break;
                case nameof(this.Origin):
                    value = this.Origin;
                    break;
                case nameof(this.Text):
                    value = this.Text;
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
                    this.Code = (HamJet.Types.XCTypes.AlarmCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Subcode = (HamJet.Types.XCTypes.AlarmSubcode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Origin = (HamJet.Types.XCTypes.AlarmOrigin)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    // setFieldValue for blobs (Text) not implemented
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the steering nozzle position.: 0xff0f
    //////////////////////////////////////////////////////////////////////////////
    public class WaterjetSteeringDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Target = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.Percentage Position = new HamJet.Types.XCTypes.Percentage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetMetadata = new FieldMetadata(nameof(Target), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata PositionMetadata = new FieldMetadata(nameof(Position), 2, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetMetadata,
            PositionMetadata,
        };


        /// Create a new, unfilled parameter group
        public WaterjetSteeringDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public WaterjetSteeringDemand(HamJet.Types.XCTypes.Address target, HamJet.Types.XCTypes.Percentage position)
        {
            
            this.Target = target;
            this.Position = position;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Target=" + Target.ToString()
                     + " " +
                    "Position=" + Position.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNWaterjetSteeringDemand; }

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

                Target.PackInto( packer );

                Position.PackInto( packer );

                // 40 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 40 );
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

            Target.UnpackFrom( unpacker );

            Position.UnpackFrom( unpacker );

            // 40 bit fill
            unpacker.Skip(40);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Target):
                    value = this.Target;
                    break;
                case nameof(this.Position):
                    value = this.Position;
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
                    this.Target = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Position = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the reverse duct position.: 0xff10
    //////////////////////////////////////////////////////////////////////////////
    public class WaterjetReverseDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Target = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.Percentage Position = new HamJet.Types.XCTypes.Percentage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetMetadata = new FieldMetadata(nameof(Target), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata PositionMetadata = new FieldMetadata(nameof(Position), 2, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetMetadata,
            PositionMetadata,
        };


        /// Create a new, unfilled parameter group
        public WaterjetReverseDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public WaterjetReverseDemand(HamJet.Types.XCTypes.Address target, HamJet.Types.XCTypes.Percentage position)
        {
            
            this.Target = target;
            this.Position = position;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Target=" + Target.ToString()
                     + " " +
                    "Position=" + Position.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNWaterjetReverseDemand; }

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

                Target.PackInto( packer );

                Position.PackInto( packer );

                // 40 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 40 );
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

            Target.UnpackFrom( unpacker );

            Position.UnpackFrom( unpacker );

            // 40 bit fill
            unpacker.Skip(40);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Target):
                    value = this.Target;
                    break;
                case nameof(this.Position):
                    value = this.Position;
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
                    this.Target = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Position = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the engine throttle.: 0xff11
    //////////////////////////////////////////////////////////////////////////////
    public class EngineDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Target = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.PercentageSingleSided Position = new HamJet.Types.XCTypes.PercentageSingleSided();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetMetadata = new FieldMetadata(nameof(Target), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata PositionMetadata = new FieldMetadata(nameof(Position), 2, 1, 16, typeof(HamJet.Types.XCTypes.PercentageSingleSided));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetMetadata,
            PositionMetadata,
        };


        /// Create a new, unfilled parameter group
        public EngineDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EngineDemand(HamJet.Types.XCTypes.Address target, HamJet.Types.XCTypes.PercentageSingleSided position)
        {
            
            this.Target = target;
            this.Position = position;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Target=" + Target.ToString()
                     + " " +
                    "Position=" + Position.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEngineDemand; }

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

                Target.PackInto( packer );

                Position.PackInto( packer );

                // 40 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 40 );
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

            Target.UnpackFrom( unpacker );

            Position.UnpackFrom( unpacker );

            // 40 bit fill
            unpacker.Skip(40);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Target):
                    value = this.Target;
                    break;
                case nameof(this.Position):
                    value = this.Position;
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
                    this.Target = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Position = (HamJet.Types.XCTypes.PercentageSingleSided)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the Idle RPM for all Engines.: 0xff1c
    //////////////////////////////////////////////////////////////////////////////
    public class IdleRPMDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.PercentageSingleSided Idle = new HamJet.Types.XCTypes.PercentageSingleSided();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata IdleMetadata = new FieldMetadata(nameof(Idle), 1, 1, 16, typeof(HamJet.Types.XCTypes.PercentageSingleSided));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            IdleMetadata,
        };


        /// Create a new, unfilled parameter group
        public IdleRPMDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public IdleRPMDemand(HamJet.Types.XCTypes.PercentageSingleSided idle)
        {
            
            this.Idle = idle;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Idle=" + Idle.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNIdleRPMDemand; }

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

                Idle.PackInto( packer );

                // 48 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 48 );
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

            Idle.UnpackFrom( unpacker );

            // 48 bit fill
            unpacker.Skip(48);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Idle):
                    value = this.Idle;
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
                    this.Idle = (HamJet.Types.XCTypes.PercentageSingleSided)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the overall thrust on the boat by appropriately setting the
    //  steering, reverse, and throttle positions on all engines and waterjets.
    //  
    //  The vessel thrust demand is limited to the manoeuvring thrust envelope intended
    //  for low speed manoeuvring of the vessel.
    //  
    //  This thrust may be an approximation, may be non-linear, and may require
    //  calibration of the vessel at commissioning time. Contact your HamiltonJet
    //  representative for details on the implementation and your vessel.: 0xff12
    //////////////////////////////////////////////////////////////////////////////
    public class VesselThrustDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Percentage Surge = new HamJet.Types.XCTypes.Percentage();
        public HamJet.Types.XCTypes.Percentage Sway = new HamJet.Types.XCTypes.Percentage();
        public HamJet.Types.XCTypes.Percentage Yaw = new HamJet.Types.XCTypes.Percentage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata SurgeMetadata = new FieldMetadata(nameof(Surge), 1, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));
        public static FieldMetadata SwayMetadata = new FieldMetadata(nameof(Sway), 2, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));
        public static FieldMetadata YawMetadata = new FieldMetadata(nameof(Yaw), 3, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            SurgeMetadata,
            SwayMetadata,
            YawMetadata,
        };


        /// Create a new, unfilled parameter group
        public VesselThrustDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VesselThrustDemand(HamJet.Types.XCTypes.Percentage surge, HamJet.Types.XCTypes.Percentage sway, HamJet.Types.XCTypes.Percentage yaw)
        {
            
            this.Surge = surge;
            this.Sway = sway;
            this.Yaw = yaw;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Surge=" + Surge.ToString()
                     + " " +
                    "Sway=" + Sway.ToString()
                     + " " +
                    "Yaw=" + Yaw.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVesselThrustDemand; }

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

                Surge.PackInto( packer );

                Sway.PackInto( packer );

                Yaw.PackInto( packer );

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

            Surge.UnpackFrom( unpacker );

            Sway.UnpackFrom( unpacker );

            Yaw.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Surge):
                    value = this.Surge;
                    break;
                case nameof(this.Sway):
                    value = this.Sway;
                    break;
                case nameof(this.Yaw):
                    value = this.Yaw;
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
                    this.Surge = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Sway = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Yaw = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the gear on a transmission. The gear may not change if the interlocks are present.: 0xff13
    //////////////////////////////////////////////////////////////////////////////
    public class TransmissionDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Target = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.TransmissionGear Position = new HamJet.Types.XCTypes.TransmissionGear();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetMetadata = new FieldMetadata(nameof(Target), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata PositionMetadata = new FieldMetadata(nameof(Position), 2, 1, 4, typeof(HamJet.Types.XCTypes.TransmissionGear));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetMetadata,
            PositionMetadata,
        };


        /// Create a new, unfilled parameter group
        public TransmissionDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public TransmissionDemand(HamJet.Types.XCTypes.Address target, HamJet.Types.XCTypes.TransmissionGear position)
        {
            
            this.Target = target;
            this.Position = position;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Target=" + Target.ToString()
                     + " " +
                    "Position=" + Position.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNTransmissionDemand; }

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

                Target.PackInto( packer );

                Position.PackInto( packer );

                // 52 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 52 );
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

            Target.UnpackFrom( unpacker );

            Position.UnpackFrom( unpacker );

            // 52 bit fill
            unpacker.Skip(52);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Target):
                    value = this.Target;
                    break;
                case nameof(this.Position):
                    value = this.Position;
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
                    this.Target = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Position = (HamJet.Types.XCTypes.TransmissionGear)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Represents the requested state of transfer and the intended control
    //  location. Sent by the external controller to take control, lock, and to engage and
    //  disengage the autopilot.
    //  
    //  An interlock may stop control from transferring. The external system should monitor
    //  the `Transfer detail` field in the External Control Interface message for the deny
    //  reason.: 0xff14
    //////////////////////////////////////////////////////////////////////////////
    public class TransferDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool TakeControl = new bool();
        public bool LockControl = new bool();
        public bool AutopilotAllowed = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TakeControlMetadata = new FieldMetadata(nameof(TakeControl), 1, 1, 1, typeof(bool));
        public static FieldMetadata LockControlMetadata = new FieldMetadata(nameof(LockControl), 2, 1, 1, typeof(bool));
        public static FieldMetadata AutopilotAllowedMetadata = new FieldMetadata(nameof(AutopilotAllowed), 3, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TakeControlMetadata,
            LockControlMetadata,
            AutopilotAllowedMetadata,
        };


        /// Create a new, unfilled parameter group
        public TransferDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public TransferDemand(bool takecontrol, bool lockcontrol, bool autopilotallowed)
        {
            
            this.TakeControl = takecontrol;
            this.LockControl = lockcontrol;
            this.AutopilotAllowed = autopilotallowed;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "TakeControl=" + TakeControl.ToString()
                     + " " +
                    "LockControl=" + LockControl.ToString()
                     + " " +
                    "AutopilotAllowed=" + AutopilotAllowed.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNTransferDemand; }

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

                TakeControl.PackInto( 1, packer );

                LockControl.PackInto( 1, packer );

                AutopilotAllowed.PackInto( 1, packer );

                // 61 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 61 );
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

            TakeControl.UnpackFrom( 1, unpacker );

            LockControl.UnpackFrom( 1, unpacker );

            AutopilotAllowed.UnpackFrom( 1, unpacker );

            // 61 bit fill
            unpacker.Skip(61);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.TakeControl):
                    value = this.TakeControl;
                    break;
                case nameof(this.LockControl):
                    value = this.LockControl;
                    break;
                case nameof(this.AutopilotAllowed):
                    value = this.AutopilotAllowed;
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
                    this.TakeControl = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.LockControl = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.AutopilotAllowed = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Acknowledges an alarm. Sent by the external controller.
    //  If sent to the global address, acknowledges all alarms of this code and sub code.: 0xff15
    //////////////////////////////////////////////////////////////////////////////
    public class AlarmAcknowledge : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Target = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.AlarmCode Code = new HamJet.Types.XCTypes.AlarmCode();
        public HamJet.Types.XCTypes.AlarmSubcode Subcode = new HamJet.Types.XCTypes.AlarmSubcode();
        public HamJet.Types.XCTypes.AlarmOrigin Origin = new HamJet.Types.XCTypes.AlarmOrigin();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetMetadata = new FieldMetadata(nameof(Target), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata CodeMetadata = new FieldMetadata(nameof(Code), 2, 1, 16, typeof(HamJet.Types.XCTypes.AlarmCode));
        public static FieldMetadata SubcodeMetadata = new FieldMetadata(nameof(Subcode), 3, 1, 16, typeof(HamJet.Types.XCTypes.AlarmSubcode));
        public static FieldMetadata OriginMetadata = new FieldMetadata(nameof(Origin), 4, 1, 8, typeof(HamJet.Types.XCTypes.AlarmOrigin));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetMetadata,
            CodeMetadata,
            SubcodeMetadata,
            OriginMetadata,
        };


        /// Create a new, unfilled parameter group
        public AlarmAcknowledge()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AlarmAcknowledge(HamJet.Types.XCTypes.Address target, HamJet.Types.XCTypes.AlarmCode code, HamJet.Types.XCTypes.AlarmSubcode subcode, HamJet.Types.XCTypes.AlarmOrigin origin)
        {
            
            this.Target = target;
            this.Code = code;
            this.Subcode = subcode;
            this.Origin = origin;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Target=" + Target.ToString()
                     + " " +
                    "Code=" + Code.ToString()
                     + " " +
                    "Subcode=" + Subcode.ToString()
                     + " " +
                    "Origin=" + Origin.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAlarmAcknowledge; }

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

                Target.PackInto( packer );

                Code.PackInto( packer );

                Subcode.PackInto( packer );

                Origin.PackInto( packer );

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

            Target.UnpackFrom( unpacker );

            Code.UnpackFrom( unpacker );

            Subcode.UnpackFrom( unpacker );

            Origin.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Target):
                    value = this.Target;
                    break;
                case nameof(this.Code):
                    value = this.Code;
                    break;
                case nameof(this.Subcode):
                    value = this.Subcode;
                    break;
                case nameof(this.Origin):
                    value = this.Origin;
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
                    this.Target = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Code = (HamJet.Types.XCTypes.AlarmCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Subcode = (HamJet.Types.XCTypes.AlarmSubcode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Origin = (HamJet.Types.XCTypes.AlarmOrigin)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Represents the current state of a control set from a defined operating position.: 0xff3c
    //////////////////////////////////////////////////////////////////////////////
    public class ControlSetFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ControlStation ControlStation = new HamJet.Types.XCTypes.ControlStation();
        public HamJet.Types.XCTypes.OperatorPosition OperatorPosition = new HamJet.Types.XCTypes.OperatorPosition();
        public HamJet.Types.XCTypes.ControlSet ControlSet = new HamJet.Types.XCTypes.ControlSet();
        public bool InControl = new bool();
        public bool Locked = new bool();
        public bool ThreeAxis = new bool();
        public HamJet.Types.XCTypes.PercentageShortish Position0 = new HamJet.Types.XCTypes.PercentageShortish();
        public HamJet.Types.XCTypes.PercentageShortish Position1 = new HamJet.Types.XCTypes.PercentageShortish();
        public HamJet.Types.XCTypes.PercentageShortish Position2 = new HamJet.Types.XCTypes.PercentageShortish();
        public HamJet.Types.XCTypes.PercentageShortish Position3 = new HamJet.Types.XCTypes.PercentageShortish();
        public HamJet.Types.XCTypes.PercentageShortish Position4 = new HamJet.Types.XCTypes.PercentageShortish();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlStationMetadata = new FieldMetadata(nameof(ControlStation), 1, 1, 3, typeof(HamJet.Types.XCTypes.ControlStation));
        public static FieldMetadata OperatorPositionMetadata = new FieldMetadata(nameof(OperatorPosition), 2, 1, 3, typeof(HamJet.Types.XCTypes.OperatorPosition));
        public static FieldMetadata ControlSetMetadata = new FieldMetadata(nameof(ControlSet), 3, 1, 3, typeof(HamJet.Types.XCTypes.ControlSet));
        public static FieldMetadata InControlMetadata = new FieldMetadata(nameof(InControl), 4, 1, 1, typeof(bool));
        public static FieldMetadata LockedMetadata = new FieldMetadata(nameof(Locked), 5, 1, 1, typeof(bool));
        public static FieldMetadata ThreeAxisMetadata = new FieldMetadata(nameof(ThreeAxis), 6, 1, 1, typeof(bool));
        public static FieldMetadata Position0Metadata = new FieldMetadata(nameof(Position0), 8, 1, 10, typeof(HamJet.Types.XCTypes.PercentageShortish));
        public static FieldMetadata Position1Metadata = new FieldMetadata(nameof(Position1), 9, 1, 10, typeof(HamJet.Types.XCTypes.PercentageShortish));
        public static FieldMetadata Position2Metadata = new FieldMetadata(nameof(Position2), 10, 1, 10, typeof(HamJet.Types.XCTypes.PercentageShortish));
        public static FieldMetadata Position3Metadata = new FieldMetadata(nameof(Position3), 11, 1, 10, typeof(HamJet.Types.XCTypes.PercentageShortish));
        public static FieldMetadata Position4Metadata = new FieldMetadata(nameof(Position4), 12, 1, 10, typeof(HamJet.Types.XCTypes.PercentageShortish));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlStationMetadata,
            OperatorPositionMetadata,
            ControlSetMetadata,
            InControlMetadata,
            LockedMetadata,
            ThreeAxisMetadata,
            Position0Metadata,
            Position1Metadata,
            Position2Metadata,
            Position3Metadata,
            Position4Metadata,
        };


        /// Create a new, unfilled parameter group
        public ControlSetFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ControlSetFeedback(HamJet.Types.XCTypes.ControlStation controlstation, HamJet.Types.XCTypes.OperatorPosition operatorposition, HamJet.Types.XCTypes.ControlSet controlset, bool incontrol, bool locked, bool threeaxis, HamJet.Types.XCTypes.PercentageShortish position0, HamJet.Types.XCTypes.PercentageShortish position1, HamJet.Types.XCTypes.PercentageShortish position2, HamJet.Types.XCTypes.PercentageShortish position3, HamJet.Types.XCTypes.PercentageShortish position4)
        {
            
            this.ControlStation = controlstation;
            this.OperatorPosition = operatorposition;
            this.ControlSet = controlset;
            this.InControl = incontrol;
            this.Locked = locked;
            this.ThreeAxis = threeaxis;
            this.Position0 = position0;
            this.Position1 = position1;
            this.Position2 = position2;
            this.Position3 = position3;
            this.Position4 = position4;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlStation=" + ControlStation.ToString()
                     + " " +
                    "OperatorPosition=" + OperatorPosition.ToString()
                     + " " +
                    "ControlSet=" + ControlSet.ToString()
                     + " " +
                    "InControl=" + InControl.ToString()
                     + " " +
                    "Locked=" + Locked.ToString()
                     + " " +
                    "ThreeAxis=" + ThreeAxis.ToString()
                     + " " +
                    "Position0=" + Position0.ToString()
                     + " " +
                    "Position1=" + Position1.ToString()
                     + " " +
                    "Position2=" + Position2.ToString()
                     + " " +
                    "Position3=" + Position3.ToString()
                     + " " +
                    "Position4=" + Position4.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNControlSetFeedback; }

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

                ControlStation.PackInto( packer );

                OperatorPosition.PackInto( packer );

                ControlSet.PackInto( packer );

                InControl.PackInto( 1, packer );

                Locked.PackInto( 1, packer );

                ThreeAxis.PackInto( 1, packer );

                // 2 bit fill
                packer.Add( 0xFFFFFFFFu, 2 );

                Position0.PackInto( packer );

                Position1.PackInto( packer );

                Position2.PackInto( packer );

                Position3.PackInto( packer );

                Position4.PackInto( packer );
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

            ControlStation.UnpackFrom( unpacker );

            OperatorPosition.UnpackFrom( unpacker );

            ControlSet.UnpackFrom( unpacker );

            InControl.UnpackFrom( 1, unpacker );

            Locked.UnpackFrom( 1, unpacker );

            ThreeAxis.UnpackFrom( 1, unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            Position0.UnpackFrom( unpacker );

            Position1.UnpackFrom( unpacker );

            Position2.UnpackFrom( unpacker );

            Position3.UnpackFrom( unpacker );

            Position4.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlStation):
                    value = this.ControlStation;
                    break;
                case nameof(this.OperatorPosition):
                    value = this.OperatorPosition;
                    break;
                case nameof(this.ControlSet):
                    value = this.ControlSet;
                    break;
                case nameof(this.InControl):
                    value = this.InControl;
                    break;
                case nameof(this.Locked):
                    value = this.Locked;
                    break;
                case nameof(this.ThreeAxis):
                    value = this.ThreeAxis;
                    break;
                case nameof(this.Position0):
                    value = this.Position0;
                    break;
                case nameof(this.Position1):
                    value = this.Position1;
                    break;
                case nameof(this.Position2):
                    value = this.Position2;
                    break;
                case nameof(this.Position3):
                    value = this.Position3;
                    break;
                case nameof(this.Position4):
                    value = this.Position4;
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
                    this.ControlStation = (HamJet.Types.XCTypes.ControlStation)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.OperatorPosition = (HamJet.Types.XCTypes.OperatorPosition)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ControlSet = (HamJet.Types.XCTypes.ControlSet)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InControl = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Locked = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.ThreeAxis = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.Position0 = (HamJet.Types.XCTypes.PercentageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.Position1 = (HamJet.Types.XCTypes.PercentageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.Position2 = (HamJet.Types.XCTypes.PercentageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.Position3 = (HamJet.Types.XCTypes.PercentageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 12:
                    this.Position4 = (HamJet.Types.XCTypes.PercentageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This message describes the state of the Advanced Control.: 0xff17
    //////////////////////////////////////////////////////////////////////////////
    public class AdvancedControlStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool AdvancedControlOK = new bool();
        public HamJet.Types.XCTypes.AdvancedControlMode AdvancedControlMode = new HamJet.Types.XCTypes.AdvancedControlMode();
        public HamJet.Types.XCTypes.SensorStatus SensorStatus = new HamJet.Types.XCTypes.SensorStatus();
        public HamJet.Types.XCTypes.ControlStatus ControlStatus = new HamJet.Types.XCTypes.ControlStatus();
        public HamJet.Types.XCTypes.AdvancedControlDetail AdvancedControlDetail = new HamJet.Types.XCTypes.AdvancedControlDetail();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AdvancedControlOKMetadata = new FieldMetadata(nameof(AdvancedControlOK), 1, 1, 1, typeof(bool));
        public static FieldMetadata AdvancedControlModeMetadata = new FieldMetadata(nameof(AdvancedControlMode), 3, 1, 8, typeof(HamJet.Types.XCTypes.AdvancedControlMode));
        public static FieldMetadata SensorStatusMetadata = new FieldMetadata(nameof(SensorStatus), 4, 1, 8, typeof(HamJet.Types.XCTypes.SensorStatus));
        public static FieldMetadata ControlStatusMetadata = new FieldMetadata(nameof(ControlStatus), 5, 1, 8, typeof(HamJet.Types.XCTypes.ControlStatus));
        public static FieldMetadata AdvancedControlDetailMetadata = new FieldMetadata(nameof(AdvancedControlDetail), 6, 1, 8, typeof(HamJet.Types.XCTypes.AdvancedControlDetail));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AdvancedControlOKMetadata,
            AdvancedControlModeMetadata,
            SensorStatusMetadata,
            ControlStatusMetadata,
            AdvancedControlDetailMetadata,
        };


        /// Create a new, unfilled parameter group
        public AdvancedControlStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AdvancedControlStatus(bool advancedcontrolok, HamJet.Types.XCTypes.AdvancedControlMode advancedcontrolmode, HamJet.Types.XCTypes.SensorStatus sensorstatus, HamJet.Types.XCTypes.ControlStatus controlstatus, HamJet.Types.XCTypes.AdvancedControlDetail advancedcontroldetail)
        {
            
            this.AdvancedControlOK = advancedcontrolok;
            this.AdvancedControlMode = advancedcontrolmode;
            this.SensorStatus = sensorstatus;
            this.ControlStatus = controlstatus;
            this.AdvancedControlDetail = advancedcontroldetail;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "AdvancedControlOK=" + AdvancedControlOK.ToString()
                     + " " +
                    "AdvancedControlMode=" + AdvancedControlMode.ToString()
                     + " " +
                    "SensorStatus=" + SensorStatus.ToString()
                     + " " +
                    "ControlStatus=" + ControlStatus.ToString()
                     + " " +
                    "AdvancedControlDetail=" + AdvancedControlDetail.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAdvancedControlStatus; }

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

                AdvancedControlOK.PackInto( 1, packer );

                // 7 bit fill
                packer.Add( 0xFFFFFFFFu, 7 );

                AdvancedControlMode.PackInto( packer );

                SensorStatus.PackInto( packer );

                ControlStatus.PackInto( packer );

                AdvancedControlDetail.PackInto( packer );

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

            AdvancedControlOK.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);

            AdvancedControlMode.UnpackFrom( unpacker );

            SensorStatus.UnpackFrom( unpacker );

            ControlStatus.UnpackFrom( unpacker );

            AdvancedControlDetail.UnpackFrom( unpacker );

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.AdvancedControlOK):
                    value = this.AdvancedControlOK;
                    break;
                case nameof(this.AdvancedControlMode):
                    value = this.AdvancedControlMode;
                    break;
                case nameof(this.SensorStatus):
                    value = this.SensorStatus;
                    break;
                case nameof(this.ControlStatus):
                    value = this.ControlStatus;
                    break;
                case nameof(this.AdvancedControlDetail):
                    value = this.AdvancedControlDetail;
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
                    this.AdvancedControlOK = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.AdvancedControlMode = (HamJet.Types.XCTypes.AdvancedControlMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.SensorStatus = (HamJet.Types.XCTypes.SensorStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ControlStatus = (HamJet.Types.XCTypes.ControlStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.AdvancedControlDetail = (HamJet.Types.XCTypes.AdvancedControlDetail)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This message outputs the errors in the internal control loop.: 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class AdvancedControlErrors : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ErrorDistance ErrorSurge = new HamJet.Types.XCTypes.ErrorDistance();
        public HamJet.Types.XCTypes.ErrorDistance ErrorSway = new HamJet.Types.XCTypes.ErrorDistance();
        public HamJet.Types.XCTypes.ErrorAngular ErrorYaw = new HamJet.Types.XCTypes.ErrorAngular();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ErrorSurgeMetadata = new FieldMetadata(nameof(ErrorSurge), 1, 1, 16, typeof(HamJet.Types.XCTypes.ErrorDistance));
        public static FieldMetadata ErrorSwayMetadata = new FieldMetadata(nameof(ErrorSway), 2, 1, 16, typeof(HamJet.Types.XCTypes.ErrorDistance));
        public static FieldMetadata ErrorYawMetadata = new FieldMetadata(nameof(ErrorYaw), 3, 1, 16, typeof(HamJet.Types.XCTypes.ErrorAngular));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ErrorSurgeMetadata,
            ErrorSwayMetadata,
            ErrorYawMetadata,
        };


        /// Create a new, unfilled parameter group
        public AdvancedControlErrors()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AdvancedControlErrors(HamJet.Types.XCTypes.ErrorDistance errorsurge, HamJet.Types.XCTypes.ErrorDistance errorsway, HamJet.Types.XCTypes.ErrorAngular erroryaw)
        {
            
            this.ErrorSurge = errorsurge;
            this.ErrorSway = errorsway;
            this.ErrorYaw = erroryaw;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ErrorSurge=" + ErrorSurge.ToString()
                     + " " +
                    "ErrorSway=" + ErrorSway.ToString()
                     + " " +
                    "ErrorYaw=" + ErrorYaw.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAdvancedControlErrors; }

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

                ErrorSurge.PackInto( packer );

                ErrorSway.PackInto( packer );

                ErrorYaw.PackInto( packer );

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

            ErrorSurge.UnpackFrom( unpacker );

            ErrorSway.UnpackFrom( unpacker );

            ErrorYaw.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ErrorSurge):
                    value = this.ErrorSurge;
                    break;
                case nameof(this.ErrorSway):
                    value = this.ErrorSway;
                    break;
                case nameof(this.ErrorYaw):
                    value = this.ErrorYaw;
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
                    this.ErrorSurge = (HamJet.Types.XCTypes.ErrorDistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ErrorSway = (HamJet.Types.XCTypes.ErrorDistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ErrorYaw = (HamJet.Types.XCTypes.ErrorAngular)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This message outputs the dynamic information from the GPS.: 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class AdvancedControlGPSDynamics : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Velocity GPSVelocityNorth = new HamJet.Types.XCTypes.Velocity();
        public HamJet.Types.XCTypes.Velocity GPSVelocityEast = new HamJet.Types.XCTypes.Velocity();
        public HamJet.Types.XCTypes.Heading GPSHeading = new HamJet.Types.XCTypes.Heading();
        public HamJet.Types.XCTypes.RateOfTurn GPSRateOfTurn = new HamJet.Types.XCTypes.RateOfTurn();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GPSVelocityNorthMetadata = new FieldMetadata(nameof(GPSVelocityNorth), 1, 1, 16, typeof(HamJet.Types.XCTypes.Velocity));
        public static FieldMetadata GPSVelocityEastMetadata = new FieldMetadata(nameof(GPSVelocityEast), 2, 1, 16, typeof(HamJet.Types.XCTypes.Velocity));
        public static FieldMetadata GPSHeadingMetadata = new FieldMetadata(nameof(GPSHeading), 3, 1, 16, typeof(HamJet.Types.XCTypes.Heading));
        public static FieldMetadata GPSRateOfTurnMetadata = new FieldMetadata(nameof(GPSRateOfTurn), 4, 1, 16, typeof(HamJet.Types.XCTypes.RateOfTurn));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GPSVelocityNorthMetadata,
            GPSVelocityEastMetadata,
            GPSHeadingMetadata,
            GPSRateOfTurnMetadata,
        };


        /// Create a new, unfilled parameter group
        public AdvancedControlGPSDynamics()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AdvancedControlGPSDynamics(HamJet.Types.XCTypes.Velocity gpsvelocitynorth, HamJet.Types.XCTypes.Velocity gpsvelocityeast, HamJet.Types.XCTypes.Heading gpsheading, HamJet.Types.XCTypes.RateOfTurn gpsrateofturn)
        {
            
            this.GPSVelocityNorth = gpsvelocitynorth;
            this.GPSVelocityEast = gpsvelocityeast;
            this.GPSHeading = gpsheading;
            this.GPSRateOfTurn = gpsrateofturn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "GPSVelocityNorth=" + GPSVelocityNorth.ToString()
                     + " " +
                    "GPSVelocityEast=" + GPSVelocityEast.ToString()
                     + " " +
                    "GPSHeading=" + GPSHeading.ToString()
                     + " " +
                    "GPSRateOfTurn=" + GPSRateOfTurn.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAdvancedControlGPSDynamics; }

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

                GPSVelocityNorth.PackInto( packer );

                GPSVelocityEast.PackInto( packer );

                GPSHeading.PackInto( packer );

                GPSRateOfTurn.PackInto( packer );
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

            GPSVelocityNorth.UnpackFrom( unpacker );

            GPSVelocityEast.UnpackFrom( unpacker );

            GPSHeading.UnpackFrom( unpacker );

            GPSRateOfTurn.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.GPSVelocityNorth):
                    value = this.GPSVelocityNorth;
                    break;
                case nameof(this.GPSVelocityEast):
                    value = this.GPSVelocityEast;
                    break;
                case nameof(this.GPSHeading):
                    value = this.GPSHeading;
                    break;
                case nameof(this.GPSRateOfTurn):
                    value = this.GPSRateOfTurn;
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
                    this.GPSVelocityNorth = (HamJet.Types.XCTypes.Velocity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.GPSVelocityEast = (HamJet.Types.XCTypes.Velocity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.GPSHeading = (HamJet.Types.XCTypes.Heading)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.GPSRateOfTurn = (HamJet.Types.XCTypes.RateOfTurn)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This message outputs the information from the GPS.: 0xff1a
    //////////////////////////////////////////////////////////////////////////////
    public class AdvancedControlGPSPositionAndAccuracy : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.LatitudeDegrees GPSLatitudeDegrees = new HamJet.Types.XCTypes.LatitudeDegrees();
        public HamJet.Types.XCTypes.FractionOfADegree GPSLatitudeFraction = new HamJet.Types.XCTypes.FractionOfADegree();
        public HamJet.Types.XCTypes.LongitudeDegrees GPSLongitudeDegrees = new HamJet.Types.XCTypes.LongitudeDegrees();
        public HamJet.Types.XCTypes.FractionOfADegree GPSLongitudeFraction = new HamJet.Types.XCTypes.FractionOfADegree();
        public HamJet.Types.XCTypes.Satellites GPSNumberOfSatellites = new HamJet.Types.XCTypes.Satellites();
        public HamJet.Types.XCTypes.HDOP GPSHDOP = new HamJet.Types.XCTypes.HDOP();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GPSLatitudeDegreesMetadata = new FieldMetadata(nameof(GPSLatitudeDegrees), 1, 1, 8, typeof(HamJet.Types.XCTypes.LatitudeDegrees));
        public static FieldMetadata GPSLatitudeFractionMetadata = new FieldMetadata(nameof(GPSLatitudeFraction), 2, 1, 32, typeof(HamJet.Types.XCTypes.FractionOfADegree));
        public static FieldMetadata GPSLongitudeDegreesMetadata = new FieldMetadata(nameof(GPSLongitudeDegrees), 3, 1, 16, typeof(HamJet.Types.XCTypes.LongitudeDegrees));
        public static FieldMetadata GPSLongitudeFractionMetadata = new FieldMetadata(nameof(GPSLongitudeFraction), 4, 1, 32, typeof(HamJet.Types.XCTypes.FractionOfADegree));
        public static FieldMetadata GPSNumberOfSatellitesMetadata = new FieldMetadata(nameof(GPSNumberOfSatellites), 5, 1, 8, typeof(HamJet.Types.XCTypes.Satellites));
        public static FieldMetadata GPSHDOPMetadata = new FieldMetadata(nameof(GPSHDOP), 6, 1, 8, typeof(HamJet.Types.XCTypes.HDOP));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GPSLatitudeDegreesMetadata,
            GPSLatitudeFractionMetadata,
            GPSLongitudeDegreesMetadata,
            GPSLongitudeFractionMetadata,
            GPSNumberOfSatellitesMetadata,
            GPSHDOPMetadata,
        };


        /// Create a new, unfilled parameter group
        public AdvancedControlGPSPositionAndAccuracy()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AdvancedControlGPSPositionAndAccuracy(HamJet.Types.XCTypes.LatitudeDegrees gpslatitudedegrees, HamJet.Types.XCTypes.FractionOfADegree gpslatitudefraction, HamJet.Types.XCTypes.LongitudeDegrees gpslongitudedegrees, HamJet.Types.XCTypes.FractionOfADegree gpslongitudefraction, HamJet.Types.XCTypes.Satellites gpsnumberofsatellites, HamJet.Types.XCTypes.HDOP gpshdop)
        {
            
            this.GPSLatitudeDegrees = gpslatitudedegrees;
            this.GPSLatitudeFraction = gpslatitudefraction;
            this.GPSLongitudeDegrees = gpslongitudedegrees;
            this.GPSLongitudeFraction = gpslongitudefraction;
            this.GPSNumberOfSatellites = gpsnumberofsatellites;
            this.GPSHDOP = gpshdop;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "GPSLatitudeDegrees=" + GPSLatitudeDegrees.ToString()
                     + " " +
                    "GPSLatitudeFraction=" + GPSLatitudeFraction.ToString()
                     + " " +
                    "GPSLongitudeDegrees=" + GPSLongitudeDegrees.ToString()
                     + " " +
                    "GPSLongitudeFraction=" + GPSLongitudeFraction.ToString()
                     + " " +
                    "GPSNumberOfSatellites=" + GPSNumberOfSatellites.ToString()
                     + " " +
                    "GPSHDOP=" + GPSHDOP.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAdvancedControlGPSPositionAndAccuracy; }

        /// @return  The prority of this parameter group.
        ///
        public byte Priority() { return 6; }

        /// @return  True if the parameter group should be sent using the
        ///          NMEA2000 fast packet algorithm, False otherwise.
        ///
        public bool IsFastPacket() { return false; }
        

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

                GPSLatitudeDegrees.PackInto( packer );

                GPSLatitudeFraction.PackInto( packer );

                GPSLongitudeDegrees.PackInto( packer );

                GPSLongitudeFraction.PackInto( packer );

                GPSNumberOfSatellites.PackInto( packer );

                GPSHDOP.PackInto( packer );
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

            GPSLatitudeDegrees.UnpackFrom( unpacker );

            GPSLatitudeFraction.UnpackFrom( unpacker );

            GPSLongitudeDegrees.UnpackFrom( unpacker );

            GPSLongitudeFraction.UnpackFrom( unpacker );

            GPSNumberOfSatellites.UnpackFrom( unpacker );

            GPSHDOP.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.GPSLatitudeDegrees):
                    value = this.GPSLatitudeDegrees;
                    break;
                case nameof(this.GPSLatitudeFraction):
                    value = this.GPSLatitudeFraction;
                    break;
                case nameof(this.GPSLongitudeDegrees):
                    value = this.GPSLongitudeDegrees;
                    break;
                case nameof(this.GPSLongitudeFraction):
                    value = this.GPSLongitudeFraction;
                    break;
                case nameof(this.GPSNumberOfSatellites):
                    value = this.GPSNumberOfSatellites;
                    break;
                case nameof(this.GPSHDOP):
                    value = this.GPSHDOP;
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
                    this.GPSLatitudeDegrees = (HamJet.Types.XCTypes.LatitudeDegrees)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.GPSLatitudeFraction = (HamJet.Types.XCTypes.FractionOfADegree)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.GPSLongitudeDegrees = (HamJet.Types.XCTypes.LongitudeDegrees)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.GPSLongitudeFraction = (HamJet.Types.XCTypes.FractionOfADegree)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.GPSNumberOfSatellites = (HamJet.Types.XCTypes.Satellites)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.GPSHDOP = (HamJet.Types.XCTypes.HDOP)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Enable Advanced Control modes.: 0xff1b
    //////////////////////////////////////////////////////////////////////////////
    public class AdvancedControlDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool EnableStationKeeping = new bool();
        public bool EnableVirtualAnchor = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EnableStationKeepingMetadata = new FieldMetadata(nameof(EnableStationKeeping), 1, 1, 1, typeof(bool));
        public static FieldMetadata EnableVirtualAnchorMetadata = new FieldMetadata(nameof(EnableVirtualAnchor), 2, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EnableStationKeepingMetadata,
            EnableVirtualAnchorMetadata,
        };


        /// Create a new, unfilled parameter group
        public AdvancedControlDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public AdvancedControlDemand(bool enablestationkeeping, bool enablevirtualanchor)
        {
            
            this.EnableStationKeeping = enablestationkeeping;
            this.EnableVirtualAnchor = enablevirtualanchor;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EnableStationKeeping=" + EnableStationKeeping.ToString()
                     + " " +
                    "EnableVirtualAnchor=" + EnableVirtualAnchor.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNAdvancedControlDemand; }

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

                EnableStationKeeping.PackInto( 1, packer );

                EnableVirtualAnchor.PackInto( 1, packer );

                // 62 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 62 );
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

            EnableStationKeeping.UnpackFrom( 1, unpacker );

            EnableVirtualAnchor.UnpackFrom( 1, unpacker );

            // 62 bit fill
            unpacker.Skip(62);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EnableStationKeeping):
                    value = this.EnableStationKeeping;
                    break;
                case nameof(this.EnableVirtualAnchor):
                    value = this.EnableVirtualAnchor;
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
                    this.EnableStationKeeping = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EnableVirtualAnchor = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  This message outputs the information from the vessel controller.: 0xff25
    //////////////////////////////////////////////////////////////////////////////
    public class VesselHeadingAndVelocityStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Heading Heading = new HamJet.Types.XCTypes.Heading();
        public HamJet.Types.XCTypes.Velocity Velocity = new HamJet.Types.XCTypes.Velocity();
        public HamJet.Types.XCTypes.RateOfTurn RateOfTurn = new HamJet.Types.XCTypes.RateOfTurn();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HeadingMetadata = new FieldMetadata(nameof(Heading), 1, 1, 16, typeof(HamJet.Types.XCTypes.Heading));
        public static FieldMetadata VelocityMetadata = new FieldMetadata(nameof(Velocity), 2, 1, 16, typeof(HamJet.Types.XCTypes.Velocity));
        public static FieldMetadata RateOfTurnMetadata = new FieldMetadata(nameof(RateOfTurn), 3, 1, 16, typeof(HamJet.Types.XCTypes.RateOfTurn));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HeadingMetadata,
            VelocityMetadata,
            RateOfTurnMetadata,
        };


        /// Create a new, unfilled parameter group
        public VesselHeadingAndVelocityStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VesselHeadingAndVelocityStatus(HamJet.Types.XCTypes.Heading heading, HamJet.Types.XCTypes.Velocity velocity, HamJet.Types.XCTypes.RateOfTurn rateofturn)
        {
            
            this.Heading = heading;
            this.Velocity = velocity;
            this.RateOfTurn = rateofturn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Heading=" + Heading.ToString()
                     + " " +
                    "Velocity=" + Velocity.ToString()
                     + " " +
                    "RateOfTurn=" + RateOfTurn.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVesselHeadingAndVelocityStatus; }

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

                Heading.PackInto( packer );

                Velocity.PackInto( packer );

                RateOfTurn.PackInto( packer );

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

            Heading.UnpackFrom( unpacker );

            Velocity.UnpackFrom( unpacker );

            RateOfTurn.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Heading):
                    value = this.Heading;
                    break;
                case nameof(this.Velocity):
                    value = this.Velocity;
                    break;
                case nameof(this.RateOfTurn):
                    value = this.RateOfTurn;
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
                    this.Heading = (HamJet.Types.XCTypes.Heading)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Velocity = (HamJet.Types.XCTypes.Velocity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.RateOfTurn = (HamJet.Types.XCTypes.RateOfTurn)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the vessel heading and velocity demand.: 0xff39
    //////////////////////////////////////////////////////////////////////////////
    public class VesselHeadingAndVelocityDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Heading Heading = new HamJet.Types.XCTypes.Heading();
        public HamJet.Types.XCTypes.Velocity Velocity = new HamJet.Types.XCTypes.Velocity();
        public HamJet.Types.XCTypes.MaximumRateOfTurn MaximumRateOfTurn = new HamJet.Types.XCTypes.MaximumRateOfTurn();
        public HamJet.Types.XCTypes.MaximumAcceleration MaximumSurgeAcceleration = new HamJet.Types.XCTypes.MaximumAcceleration();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HeadingMetadata = new FieldMetadata(nameof(Heading), 1, 1, 16, typeof(HamJet.Types.XCTypes.Heading));
        public static FieldMetadata VelocityMetadata = new FieldMetadata(nameof(Velocity), 2, 1, 16, typeof(HamJet.Types.XCTypes.Velocity));
        public static FieldMetadata MaximumRateOfTurnMetadata = new FieldMetadata(nameof(MaximumRateOfTurn), 3, 1, 8, typeof(HamJet.Types.XCTypes.MaximumRateOfTurn));
        public static FieldMetadata MaximumSurgeAccelerationMetadata = new FieldMetadata(nameof(MaximumSurgeAcceleration), 4, 1, 8, typeof(HamJet.Types.XCTypes.MaximumAcceleration));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HeadingMetadata,
            VelocityMetadata,
            MaximumRateOfTurnMetadata,
            MaximumSurgeAccelerationMetadata,
        };


        /// Create a new, unfilled parameter group
        public VesselHeadingAndVelocityDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VesselHeadingAndVelocityDemand(HamJet.Types.XCTypes.Heading heading, HamJet.Types.XCTypes.Velocity velocity, HamJet.Types.XCTypes.MaximumRateOfTurn maximumrateofturn, HamJet.Types.XCTypes.MaximumAcceleration maximumsurgeacceleration)
        {
            
            this.Heading = heading;
            this.Velocity = velocity;
            this.MaximumRateOfTurn = maximumrateofturn;
            this.MaximumSurgeAcceleration = maximumsurgeacceleration;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Heading=" + Heading.ToString()
                     + " " +
                    "Velocity=" + Velocity.ToString()
                     + " " +
                    "MaximumRateOfTurn=" + MaximumRateOfTurn.ToString()
                     + " " +
                    "MaximumSurgeAcceleration=" + MaximumSurgeAcceleration.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVesselHeadingAndVelocityDemand; }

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

                Heading.PackInto( packer );

                Velocity.PackInto( packer );

                MaximumRateOfTurn.PackInto( packer );

                MaximumSurgeAcceleration.PackInto( packer );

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

            Heading.UnpackFrom( unpacker );

            Velocity.UnpackFrom( unpacker );

            MaximumRateOfTurn.UnpackFrom( unpacker );

            MaximumSurgeAcceleration.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Heading):
                    value = this.Heading;
                    break;
                case nameof(this.Velocity):
                    value = this.Velocity;
                    break;
                case nameof(this.MaximumRateOfTurn):
                    value = this.MaximumRateOfTurn;
                    break;
                case nameof(this.MaximumSurgeAcceleration):
                    value = this.MaximumSurgeAcceleration;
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
                    this.Heading = (HamJet.Types.XCTypes.Heading)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Velocity = (HamJet.Types.XCTypes.Velocity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MaximumRateOfTurn = (HamJet.Types.XCTypes.MaximumRateOfTurn)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MaximumSurgeAcceleration = (HamJet.Types.XCTypes.MaximumAcceleration)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the vessel heading and surge thrust demand.: 0xff3a
    //////////////////////////////////////////////////////////////////////////////
    public class VesselHeadingAndSurgeThrustDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Heading Heading = new HamJet.Types.XCTypes.Heading();
        public HamJet.Types.XCTypes.Percentage SurgeThrust = new HamJet.Types.XCTypes.Percentage();
        public HamJet.Types.XCTypes.MaximumRateOfTurn MaximumRateOfTurn = new HamJet.Types.XCTypes.MaximumRateOfTurn();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HeadingMetadata = new FieldMetadata(nameof(Heading), 1, 1, 16, typeof(HamJet.Types.XCTypes.Heading));
        public static FieldMetadata SurgeThrustMetadata = new FieldMetadata(nameof(SurgeThrust), 2, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));
        public static FieldMetadata MaximumRateOfTurnMetadata = new FieldMetadata(nameof(MaximumRateOfTurn), 3, 1, 8, typeof(HamJet.Types.XCTypes.MaximumRateOfTurn));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HeadingMetadata,
            SurgeThrustMetadata,
            MaximumRateOfTurnMetadata,
        };


        /// Create a new, unfilled parameter group
        public VesselHeadingAndSurgeThrustDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VesselHeadingAndSurgeThrustDemand(HamJet.Types.XCTypes.Heading heading, HamJet.Types.XCTypes.Percentage surgethrust, HamJet.Types.XCTypes.MaximumRateOfTurn maximumrateofturn)
        {
            
            this.Heading = heading;
            this.SurgeThrust = surgethrust;
            this.MaximumRateOfTurn = maximumrateofturn;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Heading=" + Heading.ToString()
                     + " " +
                    "SurgeThrust=" + SurgeThrust.ToString()
                     + " " +
                    "MaximumRateOfTurn=" + MaximumRateOfTurn.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVesselHeadingAndSurgeThrustDemand; }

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

                Heading.PackInto( packer );

                SurgeThrust.PackInto( packer );

                MaximumRateOfTurn.PackInto( packer );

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

            Heading.UnpackFrom( unpacker );

            SurgeThrust.UnpackFrom( unpacker );

            MaximumRateOfTurn.UnpackFrom( unpacker );

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Heading):
                    value = this.Heading;
                    break;
                case nameof(this.SurgeThrust):
                    value = this.SurgeThrust;
                    break;
                case nameof(this.MaximumRateOfTurn):
                    value = this.MaximumRateOfTurn;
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
                    this.Heading = (HamJet.Types.XCTypes.Heading)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.SurgeThrust = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MaximumRateOfTurn = (HamJet.Types.XCTypes.MaximumRateOfTurn)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Controls the vessel velocity and yaw thrust demand.: 0xff3b
    //////////////////////////////////////////////////////////////////////////////
    public class VesselYawThrustAndVelocityDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Percentage YawThrust = new HamJet.Types.XCTypes.Percentage();
        public HamJet.Types.XCTypes.Velocity Velocity = new HamJet.Types.XCTypes.Velocity();
        public HamJet.Types.XCTypes.MaximumAcceleration MaximumSurgeAcceleration = new HamJet.Types.XCTypes.MaximumAcceleration();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata YawThrustMetadata = new FieldMetadata(nameof(YawThrust), 1, 1, 16, typeof(HamJet.Types.XCTypes.Percentage));
        public static FieldMetadata VelocityMetadata = new FieldMetadata(nameof(Velocity), 2, 1, 16, typeof(HamJet.Types.XCTypes.Velocity));
        public static FieldMetadata MaximumSurgeAccelerationMetadata = new FieldMetadata(nameof(MaximumSurgeAcceleration), 3, 1, 8, typeof(HamJet.Types.XCTypes.MaximumAcceleration));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            YawThrustMetadata,
            VelocityMetadata,
            MaximumSurgeAccelerationMetadata,
        };


        /// Create a new, unfilled parameter group
        public VesselYawThrustAndVelocityDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VesselYawThrustAndVelocityDemand(HamJet.Types.XCTypes.Percentage yawthrust, HamJet.Types.XCTypes.Velocity velocity, HamJet.Types.XCTypes.MaximumAcceleration maximumsurgeacceleration)
        {
            
            this.YawThrust = yawthrust;
            this.Velocity = velocity;
            this.MaximumSurgeAcceleration = maximumsurgeacceleration;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "YawThrust=" + YawThrust.ToString()
                     + " " +
                    "Velocity=" + Velocity.ToString()
                     + " " +
                    "MaximumSurgeAcceleration=" + MaximumSurgeAcceleration.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVesselYawThrustAndVelocityDemand; }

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

                YawThrust.PackInto( packer );

                Velocity.PackInto( packer );

                MaximumSurgeAcceleration.PackInto( packer );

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

            YawThrust.UnpackFrom( unpacker );

            Velocity.UnpackFrom( unpacker );

            MaximumSurgeAcceleration.UnpackFrom( unpacker );

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.YawThrust):
                    value = this.YawThrust;
                    break;
                case nameof(this.Velocity):
                    value = this.Velocity;
                    break;
                case nameof(this.MaximumSurgeAcceleration):
                    value = this.MaximumSurgeAcceleration;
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
                    this.YawThrust = (HamJet.Types.XCTypes.Percentage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Velocity = (HamJet.Types.XCTypes.Velocity)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MaximumSurgeAcceleration = (HamJet.Types.XCTypes.MaximumAcceleration)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Demands for the mode and RPM specific electric machine.: 0xff3d
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.ElectricMachineMode OperatingMode = new HamJet.Types.XCTypes.ElectricMachineMode();
        public HamJet.Types.XCTypes.RPMBipolar RPM = new HamJet.Types.XCTypes.RPMBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata OperatingModeMetadata = new FieldMetadata(nameof(OperatingMode), 2, 1, 3, typeof(HamJet.Types.XCTypes.ElectricMachineMode));
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 4, 1, 16, typeof(HamJet.Types.XCTypes.RPMBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            OperatingModeMetadata,
            RPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineDemand(HamJet.Types.XCTypes.Address location, HamJet.Types.XCTypes.ElectricMachineMode operatingmode, HamJet.Types.XCTypes.RPMBipolar rpm)
        {
            
            this.Location = location;
            this.OperatingMode = operatingmode;
            this.RPM = rpm;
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
                     + " " +
                    "OperatingMode=" + OperatingMode.ToString()
                     + " " +
                    "RPM=" + RPM.ToString()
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

                Location.PackInto( packer );

                OperatingMode.PackInto( packer );

                // 5 bit fill
                packer.Add( 0xFFFFFFFFu, 5 );

                RPM.PackInto( packer );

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

            Location.UnpackFrom( unpacker );

            OperatingMode.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            RPM.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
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
                case nameof(this.OperatingMode):
                    value = this.OperatingMode;
                    break;
                case nameof(this.RPM):
                    value = this.RPM;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.OperatingMode = (HamJet.Types.XCTypes.ElectricMachineMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.RPM = (HamJet.Types.XCTypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Feedback for a specific electric machine.: 0xff3e
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.ElectricMachineMode OperatingMode = new HamJet.Types.XCTypes.ElectricMachineMode();
        public bool GearboxInterlock = new bool();
        public bool ElectricModeAvailable = new bool();
        public bool GenerationModeAvailable = new bool();
        public bool RPMControlIsOK = new bool();
        public bool PowerIsOK = new bool();
        public HamJet.Types.XCTypes.RPMBipolar RPM = new HamJet.Types.XCTypes.RPMBipolar();
        public HamJet.Types.XCTypes.PowerBipolar Power = new HamJet.Types.XCTypes.PowerBipolar();
        public HamJet.Types.XCTypes.TorqueBipolar Torque = new HamJet.Types.XCTypes.TorqueBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata OperatingModeMetadata = new FieldMetadata(nameof(OperatingMode), 2, 1, 3, typeof(HamJet.Types.XCTypes.ElectricMachineMode));
        public static FieldMetadata GearboxInterlockMetadata = new FieldMetadata(nameof(GearboxInterlock), 3, 1, 1, typeof(bool));
        public static FieldMetadata ElectricModeAvailableMetadata = new FieldMetadata(nameof(ElectricModeAvailable), 4, 1, 1, typeof(bool));
        public static FieldMetadata GenerationModeAvailableMetadata = new FieldMetadata(nameof(GenerationModeAvailable), 5, 1, 1, typeof(bool));
        public static FieldMetadata RPMControlIsOKMetadata = new FieldMetadata(nameof(RPMControlIsOK), 6, 1, 1, typeof(bool));
        public static FieldMetadata PowerIsOKMetadata = new FieldMetadata(nameof(PowerIsOK), 7, 1, 1, typeof(bool));
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 8, 1, 16, typeof(HamJet.Types.XCTypes.RPMBipolar));
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 9, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));
        public static FieldMetadata TorqueMetadata = new FieldMetadata(nameof(Torque), 10, 1, 16, typeof(HamJet.Types.XCTypes.TorqueBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            OperatingModeMetadata,
            GearboxInterlockMetadata,
            ElectricModeAvailableMetadata,
            GenerationModeAvailableMetadata,
            RPMControlIsOKMetadata,
            PowerIsOKMetadata,
            RPMMetadata,
            PowerMetadata,
            TorqueMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineFeedback(HamJet.Types.XCTypes.Address location, HamJet.Types.XCTypes.ElectricMachineMode operatingmode, bool gearboxinterlock, bool electricmodeavailable, bool generationmodeavailable, bool rpmcontrolisok, bool powerisok, HamJet.Types.XCTypes.RPMBipolar rpm, HamJet.Types.XCTypes.PowerBipolar power, HamJet.Types.XCTypes.TorqueBipolar torque)
        {
            
            this.Location = location;
            this.OperatingMode = operatingmode;
            this.GearboxInterlock = gearboxinterlock;
            this.ElectricModeAvailable = electricmodeavailable;
            this.GenerationModeAvailable = generationmodeavailable;
            this.RPMControlIsOK = rpmcontrolisok;
            this.PowerIsOK = powerisok;
            this.RPM = rpm;
            this.Power = power;
            this.Torque = torque;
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
                     + " " +
                    "OperatingMode=" + OperatingMode.ToString()
                     + " " +
                    "GearboxInterlock=" + GearboxInterlock.ToString()
                     + " " +
                    "ElectricModeAvailable=" + ElectricModeAvailable.ToString()
                     + " " +
                    "GenerationModeAvailable=" + GenerationModeAvailable.ToString()
                     + " " +
                    "RPMControlIsOK=" + RPMControlIsOK.ToString()
                     + " " +
                    "PowerIsOK=" + PowerIsOK.ToString()
                     + " " +
                    "RPM=" + RPM.ToString()
                     + " " +
                    "Power=" + Power.ToString()
                     + " " +
                    "Torque=" + Torque.ToString()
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

                Location.PackInto( packer );

                OperatingMode.PackInto( packer );

                GearboxInterlock.PackInto( 1, packer );

                ElectricModeAvailable.PackInto( 1, packer );

                GenerationModeAvailable.PackInto( 1, packer );

                RPMControlIsOK.PackInto( 1, packer );

                PowerIsOK.PackInto( 1, packer );

                RPM.PackInto( packer );

                Power.PackInto( packer );

                Torque.PackInto( packer );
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

            Location.UnpackFrom( unpacker );

            OperatingMode.UnpackFrom( unpacker );

            GearboxInterlock.UnpackFrom( 1, unpacker );

            ElectricModeAvailable.UnpackFrom( 1, unpacker );

            GenerationModeAvailable.UnpackFrom( 1, unpacker );

            RPMControlIsOK.UnpackFrom( 1, unpacker );

            PowerIsOK.UnpackFrom( 1, unpacker );

            RPM.UnpackFrom( unpacker );

            Power.UnpackFrom( unpacker );

            Torque.UnpackFrom( unpacker );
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
                case nameof(this.OperatingMode):
                    value = this.OperatingMode;
                    break;
                case nameof(this.GearboxInterlock):
                    value = this.GearboxInterlock;
                    break;
                case nameof(this.ElectricModeAvailable):
                    value = this.ElectricModeAvailable;
                    break;
                case nameof(this.GenerationModeAvailable):
                    value = this.GenerationModeAvailable;
                    break;
                case nameof(this.RPMControlIsOK):
                    value = this.RPMControlIsOK;
                    break;
                case nameof(this.PowerIsOK):
                    value = this.PowerIsOK;
                    break;
                case nameof(this.RPM):
                    value = this.RPM;
                    break;
                case nameof(this.Power):
                    value = this.Power;
                    break;
                case nameof(this.Torque):
                    value = this.Torque;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.OperatingMode = (HamJet.Types.XCTypes.ElectricMachineMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.GearboxInterlock = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.ElectricModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.GenerationModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.RPMControlIsOK = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.PowerIsOK = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.RPM = (HamJet.Types.XCTypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.Power = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.Torque = (HamJet.Types.XCTypes.TorqueBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff3f
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricalSystemFaults : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public ulong Faults = new ulong();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata FaultsMetadata = new FieldMetadata(nameof(Faults), 2, 1, 56, typeof(ulong));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            FaultsMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricalSystemFaults()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricalSystemFaults(HamJet.Types.XCTypes.Address location, ulong faults)
        {
            
            this.Location = location;
            this.Faults = faults;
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
                     + " " +
                    "Faults=" + Faults.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricalSystemFaults; }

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

                Location.PackInto( packer );

                Faults.PackInto( 56, packer );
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

            Location.UnpackFrom( unpacker );

            Faults.UnpackFrom( 56, unpacker );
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
                case nameof(this.Faults):
                    value = this.Faults;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Faults = (ulong)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff40
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricPropulsionFaults : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public ulong Faults = new ulong();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata FaultsMetadata = new FieldMetadata(nameof(Faults), 2, 1, 56, typeof(ulong));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            FaultsMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricPropulsionFaults()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricPropulsionFaults(HamJet.Types.XCTypes.Address location, ulong faults)
        {
            
            this.Location = location;
            this.Faults = faults;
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
                     + " " +
                    "Faults=" + Faults.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricPropulsionFaults; }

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

                Location.PackInto( packer );

                Faults.PackInto( 56, packer );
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

            Location.UnpackFrom( unpacker );

            Faults.UnpackFrom( 56, unpacker );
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
                case nameof(this.Faults):
                    value = this.Faults;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Faults = (ulong)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  : 0xff41
    //////////////////////////////////////////////////////////////////////////////
    public class EnergyStorageSystemStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.PercentageShort StateOfCharge = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.PowerBipolar DischargePower = new HamJet.Types.XCTypes.PowerBipolar();
        public HamJet.Types.XCTypes.EnergyStorageSystemStatus Status = new HamJet.Types.XCTypes.EnergyStorageSystemStatus();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata StateOfChargeMetadata = new FieldMetadata(nameof(StateOfCharge), 2, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata DischargePowerMetadata = new FieldMetadata(nameof(DischargePower), 3, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 4, 1, 4, typeof(HamJet.Types.XCTypes.EnergyStorageSystemStatus));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            StateOfChargeMetadata,
            DischargePowerMetadata,
            StatusMetadata,
        };


        /// Create a new, unfilled parameter group
        public EnergyStorageSystemStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public EnergyStorageSystemStatus(HamJet.Types.XCTypes.Address location, HamJet.Types.XCTypes.PercentageShort stateofcharge, HamJet.Types.XCTypes.PowerBipolar dischargepower, HamJet.Types.XCTypes.EnergyStorageSystemStatus status)
        {
            
            this.Location = location;
            this.StateOfCharge = stateofcharge;
            this.DischargePower = dischargepower;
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
                    "Location=" + Location.ToString()
                     + " " +
                    "StateOfCharge=" + StateOfCharge.ToString()
                     + " " +
                    "DischargePower=" + DischargePower.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNEnergyStorageSystemStatus; }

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

                Location.PackInto( packer );

                StateOfCharge.PackInto( packer );

                DischargePower.PackInto( packer );

                Status.PackInto( packer );

                // 28 bit fill
                packer.Add( 0xFFFFFFFFu, 28 );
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

            Location.UnpackFrom( unpacker );

            StateOfCharge.UnpackFrom( unpacker );

            DischargePower.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            // 28 bit fill
            unpacker.Skip(28);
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
                case nameof(this.StateOfCharge):
                    value = this.StateOfCharge;
                    break;
                case nameof(this.DischargePower):
                    value = this.DischargePower;
                    break;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.StateOfCharge = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.DischargePower = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Status = (HamJet.Types.XCTypes.EnergyStorageSystemStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Demands for the mode and RPM specific electric machine.: 0xff42
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineDemandFlagBased : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public bool PTIModeRequest = new bool();
        public bool PTOModeRequest = new bool();
        public bool PTIModeStop = new bool();
        public bool PTOModeStop = new bool();
        public byte ResetFaultsSequence = new byte();
        public HamJet.Types.XCTypes.RPMBipolar RPM = new HamJet.Types.XCTypes.RPMBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata PTIModeRequestMetadata = new FieldMetadata(nameof(PTIModeRequest), 2, 1, 1, typeof(bool));
        public static FieldMetadata PTOModeRequestMetadata = new FieldMetadata(nameof(PTOModeRequest), 3, 1, 1, typeof(bool));
        public static FieldMetadata PTIModeStopMetadata = new FieldMetadata(nameof(PTIModeStop), 4, 1, 1, typeof(bool));
        public static FieldMetadata PTOModeStopMetadata = new FieldMetadata(nameof(PTOModeStop), 5, 1, 1, typeof(bool));
        public static FieldMetadata ResetFaultsSequenceMetadata = new FieldMetadata(nameof(ResetFaultsSequence), 6, 1, 2, typeof(byte));
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 8, 1, 16, typeof(HamJet.Types.XCTypes.RPMBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            PTIModeRequestMetadata,
            PTOModeRequestMetadata,
            PTIModeStopMetadata,
            PTOModeStopMetadata,
            ResetFaultsSequenceMetadata,
            RPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineDemandFlagBased()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineDemandFlagBased(HamJet.Types.XCTypes.Address location, bool ptimoderequest, bool ptomoderequest, bool ptimodestop, bool ptomodestop, byte resetfaultssequence, HamJet.Types.XCTypes.RPMBipolar rpm)
        {
            
            this.Location = location;
            this.PTIModeRequest = ptimoderequest;
            this.PTOModeRequest = ptomoderequest;
            this.PTIModeStop = ptimodestop;
            this.PTOModeStop = ptomodestop;
            this.ResetFaultsSequence = resetfaultssequence;
            this.RPM = rpm;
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
                     + " " +
                    "PTIModeRequest=" + PTIModeRequest.ToString()
                     + " " +
                    "PTOModeRequest=" + PTOModeRequest.ToString()
                     + " " +
                    "PTIModeStop=" + PTIModeStop.ToString()
                     + " " +
                    "PTOModeStop=" + PTOModeStop.ToString()
                     + " " +
                    "ResetFaultsSequence=" + ResetFaultsSequence.ToString()
                     + " " +
                    "RPM=" + RPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricMachineDemandFlagBased; }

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

                Location.PackInto( packer );

                PTIModeRequest.PackInto( 1, packer );

                PTOModeRequest.PackInto( 1, packer );

                PTIModeStop.PackInto( 1, packer );

                PTOModeStop.PackInto( 1, packer );

                ResetFaultsSequence.PackInto( 2, packer );

                // 2 bit fill
                packer.Add( 0xFFFFFFFFu, 2 );

                RPM.PackInto( packer );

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

            Location.UnpackFrom( unpacker );

            PTIModeRequest.UnpackFrom( 1, unpacker );

            PTOModeRequest.UnpackFrom( 1, unpacker );

            PTIModeStop.UnpackFrom( 1, unpacker );

            PTOModeStop.UnpackFrom( 1, unpacker );

            ResetFaultsSequence.UnpackFrom( 2, unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            RPM.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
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
                case nameof(this.PTIModeRequest):
                    value = this.PTIModeRequest;
                    break;
                case nameof(this.PTOModeRequest):
                    value = this.PTOModeRequest;
                    break;
                case nameof(this.PTIModeStop):
                    value = this.PTIModeStop;
                    break;
                case nameof(this.PTOModeStop):
                    value = this.PTOModeStop;
                    break;
                case nameof(this.ResetFaultsSequence):
                    value = this.ResetFaultsSequence;
                    break;
                case nameof(this.RPM):
                    value = this.RPM;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PTIModeRequest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.PTOModeRequest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PTIModeStop = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PTOModeStop = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.ResetFaultsSequence = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.RPM = (HamJet.Types.XCTypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Feedback for a specific electric machine.: 0xff43
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineFeedbackFlagBased : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Location = new HamJet.Types.XCTypes.Address();
        public bool PTIModeActive = new bool();
        public bool PTOModeActive = new bool();
        public bool PTIModeAvailable = new bool();
        public bool PTOModeAvailable = new bool();
        public HamJet.Types.XCTypes.RPMBipolar RPM = new HamJet.Types.XCTypes.RPMBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata LocationMetadata = new FieldMetadata(nameof(Location), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata PTIModeActiveMetadata = new FieldMetadata(nameof(PTIModeActive), 2, 1, 1, typeof(bool));
        public static FieldMetadata PTOModeActiveMetadata = new FieldMetadata(nameof(PTOModeActive), 3, 1, 1, typeof(bool));
        public static FieldMetadata PTIModeAvailableMetadata = new FieldMetadata(nameof(PTIModeAvailable), 4, 1, 1, typeof(bool));
        public static FieldMetadata PTOModeAvailableMetadata = new FieldMetadata(nameof(PTOModeAvailable), 5, 1, 1, typeof(bool));
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 7, 1, 16, typeof(HamJet.Types.XCTypes.RPMBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            LocationMetadata,
            PTIModeActiveMetadata,
            PTOModeActiveMetadata,
            PTIModeAvailableMetadata,
            PTOModeAvailableMetadata,
            RPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineFeedbackFlagBased()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineFeedbackFlagBased(HamJet.Types.XCTypes.Address location, bool ptimodeactive, bool ptomodeactive, bool ptimodeavailable, bool ptomodeavailable, HamJet.Types.XCTypes.RPMBipolar rpm)
        {
            
            this.Location = location;
            this.PTIModeActive = ptimodeactive;
            this.PTOModeActive = ptomodeactive;
            this.PTIModeAvailable = ptimodeavailable;
            this.PTOModeAvailable = ptomodeavailable;
            this.RPM = rpm;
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
                     + " " +
                    "PTIModeActive=" + PTIModeActive.ToString()
                     + " " +
                    "PTOModeActive=" + PTOModeActive.ToString()
                     + " " +
                    "PTIModeAvailable=" + PTIModeAvailable.ToString()
                     + " " +
                    "PTOModeAvailable=" + PTOModeAvailable.ToString()
                     + " " +
                    "RPM=" + RPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricMachineFeedbackFlagBased; }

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

                Location.PackInto( packer );

                PTIModeActive.PackInto( 1, packer );

                PTOModeActive.PackInto( 1, packer );

                PTIModeAvailable.PackInto( 1, packer );

                PTOModeAvailable.PackInto( 1, packer );

                // 4 bit fill
                packer.Add( 0xFFFFFFFFu, 4 );

                RPM.PackInto( packer );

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

            Location.UnpackFrom( unpacker );

            PTIModeActive.UnpackFrom( 1, unpacker );

            PTOModeActive.UnpackFrom( 1, unpacker );

            PTIModeAvailable.UnpackFrom( 1, unpacker );

            PTOModeAvailable.UnpackFrom( 1, unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            RPM.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);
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
                case nameof(this.PTIModeActive):
                    value = this.PTIModeActive;
                    break;
                case nameof(this.PTOModeActive):
                    value = this.PTOModeActive;
                    break;
                case nameof(this.PTIModeAvailable):
                    value = this.PTIModeAvailable;
                    break;
                case nameof(this.PTOModeAvailable):
                    value = this.PTOModeAvailable;
                    break;
                case nameof(this.RPM):
                    value = this.RPM;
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
                    this.Location = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PTIModeActive = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.PTOModeActive = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PTIModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PTOModeAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.RPM = (HamJet.Types.XCTypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the status of an electrical system's DC-Link. This is reported for each DC-Link on the vessel,
    //  which can be maximum of one per electrical system.: 0xff44
    //////////////////////////////////////////////////////////////////////////////
    public class DCLinkStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public HamJet.Types.XCTypes.MonitoredVoltageShortish Voltage = new HamJet.Types.XCTypes.MonitoredVoltageShortish();
        public bool HasFault = new bool();
        public HamJet.Types.XCTypes.Discrete InsulationFault = new HamJet.Types.XCTypes.Discrete();
        public bool BusFault = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 1, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata VoltageMetadata = new FieldMetadata(nameof(Voltage), 2, 1, 14, typeof(HamJet.Types.XCTypes.MonitoredVoltageShortish));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata InsulationFaultMetadata = new FieldMetadata(nameof(InsulationFault), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata BusFaultMetadata = new FieldMetadata(nameof(BusFault), 5, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StatusMetadata,
            VoltageMetadata,
            HasFaultMetadata,
            InsulationFaultMetadata,
            BusFaultMetadata,
        };


        /// Create a new, unfilled parameter group
        public DCLinkStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public DCLinkStatus(HamJet.Types.XCTypes.OperationalStatus status, HamJet.Types.XCTypes.MonitoredVoltageShortish voltage, bool hasfault, HamJet.Types.XCTypes.Discrete insulationfault, bool busfault)
        {
            
            this.Status = status;
            this.Voltage = voltage;
            this.HasFault = hasfault;
            this.InsulationFault = insulationfault;
            this.BusFault = busfault;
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
                     + " " +
                    "Voltage=" + Voltage.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InsulationFault=" + InsulationFault.ToString()
                     + " " +
                    "BusFault=" + BusFault.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNDCLinkStatus; }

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

                Status.PackInto( packer );

                Voltage.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InsulationFault.PackInto( packer );

                BusFault.PackInto( 1, packer );

                // 42 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 42 );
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

            Status.UnpackFrom( unpacker );

            Voltage.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InsulationFault.UnpackFrom( unpacker );

            BusFault.UnpackFrom( 1, unpacker );

            // 42 bit fill
            unpacker.Skip(42);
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
                case nameof(this.Voltage):
                    value = this.Voltage;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InsulationFault):
                    value = this.InsulationFault;
                    break;
                case nameof(this.BusFault):
                    value = this.BusFault;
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
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Voltage = (HamJet.Types.XCTypes.MonitoredVoltageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InsulationFault = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.BusFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the overall operational status of a Genset (Generator Set), output loading, and faults.
    //  The Genset instance within the electrical system is specified in the "Genset" field.: 0xff45
    //////////////////////////////////////////////////////////////////////////////
    public class GensetStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Genset Genset = new HamJet.Types.XCTypes.Genset();
        public HamJet.Types.XCTypes.GensetStatus Status = new HamJet.Types.XCTypes.GensetStatus();
        public bool HasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.MonitoredPercentageShort LoadPercentage = new HamJet.Types.XCTypes.MonitoredPercentageShort();
        public HamJet.Types.XCTypes.MonitoredPowerBipolar Power = new HamJet.Types.XCTypes.MonitoredPowerBipolar();
        public HamJet.Types.XCTypes.MonitoredTorqueBipolar Torque = new HamJet.Types.XCTypes.MonitoredTorqueBipolar();
        public bool WarmUpInProgress = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GensetMetadata = new FieldMetadata(nameof(Genset), 1, 1, 4, typeof(HamJet.Types.XCTypes.Genset));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 2, 1, 4, typeof(HamJet.Types.XCTypes.GensetStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 4, 1, 1, typeof(bool));
        public static FieldMetadata LoadPercentageMetadata = new FieldMetadata(nameof(LoadPercentage), 5, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredPercentageShort));
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 6, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredPowerBipolar));
        public static FieldMetadata TorqueMetadata = new FieldMetadata(nameof(Torque), 7, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredTorqueBipolar));
        public static FieldMetadata WarmUpInProgressMetadata = new FieldMetadata(nameof(WarmUpInProgress), 8, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GensetMetadata,
            StatusMetadata,
            HasFaultMetadata,
            InLocalMetadata,
            LoadPercentageMetadata,
            PowerMetadata,
            TorqueMetadata,
            WarmUpInProgressMetadata,
        };


        /// Create a new, unfilled parameter group
        public GensetStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GensetStatus(HamJet.Types.XCTypes.Genset genset, HamJet.Types.XCTypes.GensetStatus status, bool hasfault, bool inlocal, HamJet.Types.XCTypes.MonitoredPercentageShort loadpercentage, HamJet.Types.XCTypes.MonitoredPowerBipolar power, HamJet.Types.XCTypes.MonitoredTorqueBipolar torque, bool warmupinprogress)
        {
            
            this.Genset = genset;
            this.Status = status;
            this.HasFault = hasfault;
            this.InLocal = inlocal;
            this.LoadPercentage = loadpercentage;
            this.Power = power;
            this.Torque = torque;
            this.WarmUpInProgress = warmupinprogress;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Genset=" + Genset.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "LoadPercentage=" + LoadPercentage.ToString()
                     + " " +
                    "Power=" + Power.ToString()
                     + " " +
                    "Torque=" + Torque.ToString()
                     + " " +
                    "WarmUpInProgress=" + WarmUpInProgress.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGensetStatus; }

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

                Genset.PackInto( packer );

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                LoadPercentage.PackInto( packer );

                Power.PackInto( packer );

                Torque.PackInto( packer );

                WarmUpInProgress.PackInto( 1, packer );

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

            Genset.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            LoadPercentage.UnpackFrom( unpacker );

            Power.UnpackFrom( unpacker );

            Torque.UnpackFrom( unpacker );

            WarmUpInProgress.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Genset):
                    value = this.Genset;
                    break;
                case nameof(this.Status):
                    value = this.Status;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.LoadPercentage):
                    value = this.LoadPercentage;
                    break;
                case nameof(this.Power):
                    value = this.Power;
                    break;
                case nameof(this.Torque):
                    value = this.Torque;
                    break;
                case nameof(this.WarmUpInProgress):
                    value = this.WarmUpInProgress;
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
                    this.Genset = (HamJet.Types.XCTypes.Genset)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Status = (HamJet.Types.XCTypes.GensetStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.LoadPercentage = (HamJet.Types.XCTypes.MonitoredPercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.Power = (HamJet.Types.XCTypes.MonitoredPowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.Torque = (HamJet.Types.XCTypes.MonitoredTorqueBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.WarmUpInProgress = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the operational status of a Genset's engine, its speed, and faults.: 0xff46
    //////////////////////////////////////////////////////////////////////////////
    public class GensetEngineStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Genset Genset = new HamJet.Types.XCTypes.Genset();
        public HamJet.Types.XCTypes.OperationalStatus EngineStatus = new HamJet.Types.XCTypes.OperationalStatus();
        public bool HasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.RPM RPM = new HamJet.Types.XCTypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GensetMetadata = new FieldMetadata(nameof(Genset), 1, 1, 4, typeof(HamJet.Types.XCTypes.Genset));
        public static FieldMetadata EngineStatusMetadata = new FieldMetadata(nameof(EngineStatus), 2, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 4, 1, 1, typeof(bool));
        public static FieldMetadata RPMMetadata = new FieldMetadata(nameof(RPM), 5, 1, 16, typeof(HamJet.Types.XCTypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GensetMetadata,
            EngineStatusMetadata,
            HasFaultMetadata,
            InLocalMetadata,
            RPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public GensetEngineStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GensetEngineStatus(HamJet.Types.XCTypes.Genset genset, HamJet.Types.XCTypes.OperationalStatus enginestatus, bool hasfault, bool inlocal, HamJet.Types.XCTypes.RPM rpm)
        {
            
            this.Genset = genset;
            this.EngineStatus = enginestatus;
            this.HasFault = hasfault;
            this.InLocal = inlocal;
            this.RPM = rpm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Genset=" + Genset.ToString()
                     + " " +
                    "EngineStatus=" + EngineStatus.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "RPM=" + RPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGensetEngineStatus; }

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

                Genset.PackInto( packer );

                EngineStatus.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                RPM.PackInto( packer );

                // 38 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 38 );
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

            Genset.UnpackFrom( unpacker );

            EngineStatus.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            RPM.UnpackFrom( unpacker );

            // 38 bit fill
            unpacker.Skip(38);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Genset):
                    value = this.Genset;
                    break;
                case nameof(this.EngineStatus):
                    value = this.EngineStatus;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.RPM):
                    value = this.RPM;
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
                    this.Genset = (HamJet.Types.XCTypes.Genset)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EngineStatus = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.RPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the operational status of a Genset's electric machine, its fault status, and temperatures.: 0xff47
    //////////////////////////////////////////////////////////////////////////////
    public class GensetElectricMachineStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Genset Genset = new HamJet.Types.XCTypes.Genset();
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public bool HasFault = new bool();
        public HamJet.Types.XCTypes.MonitoredTemperature UWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature VWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature WWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature DBearingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature NBearingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata GensetMetadata = new FieldMetadata(nameof(Genset), 1, 1, 4, typeof(HamJet.Types.XCTypes.Genset));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 2, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata UWindingTemperatureMetadata = new FieldMetadata(nameof(UWindingTemperature), 4, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata VWindingTemperatureMetadata = new FieldMetadata(nameof(VWindingTemperature), 5, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata WWindingTemperatureMetadata = new FieldMetadata(nameof(WWindingTemperature), 6, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata DBearingTemperatureMetadata = new FieldMetadata(nameof(DBearingTemperature), 7, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata NBearingTemperatureMetadata = new FieldMetadata(nameof(NBearingTemperature), 8, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            GensetMetadata,
            StatusMetadata,
            HasFaultMetadata,
            UWindingTemperatureMetadata,
            VWindingTemperatureMetadata,
            WWindingTemperatureMetadata,
            DBearingTemperatureMetadata,
            NBearingTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public GensetElectricMachineStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public GensetElectricMachineStatus(HamJet.Types.XCTypes.Genset genset, HamJet.Types.XCTypes.OperationalStatus status, bool hasfault, HamJet.Types.XCTypes.MonitoredTemperature uwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature vwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature wwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature dbearingtemperature, HamJet.Types.XCTypes.MonitoredTemperature nbearingtemperature)
        {
            
            this.Genset = genset;
            this.Status = status;
            this.HasFault = hasfault;
            this.UWindingTemperature = uwindingtemperature;
            this.VWindingTemperature = vwindingtemperature;
            this.WWindingTemperature = wwindingtemperature;
            this.DBearingTemperature = dbearingtemperature;
            this.NBearingTemperature = nbearingtemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Genset=" + Genset.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "UWindingTemperature=" + UWindingTemperature.ToString()
                     + " " +
                    "VWindingTemperature=" + VWindingTemperature.ToString()
                     + " " +
                    "WWindingTemperature=" + WWindingTemperature.ToString()
                     + " " +
                    "DBearingTemperature=" + DBearingTemperature.ToString()
                     + " " +
                    "NBearingTemperature=" + NBearingTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNGensetElectricMachineStatus; }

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

                Genset.PackInto( packer );

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                UWindingTemperature.PackInto( packer );

                VWindingTemperature.PackInto( packer );

                WWindingTemperature.PackInto( packer );

                DBearingTemperature.PackInto( packer );

                NBearingTemperature.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            Genset.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            UWindingTemperature.UnpackFrom( unpacker );

            VWindingTemperature.UnpackFrom( unpacker );

            WWindingTemperature.UnpackFrom( unpacker );

            DBearingTemperature.UnpackFrom( unpacker );

            NBearingTemperature.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Genset):
                    value = this.Genset;
                    break;
                case nameof(this.Status):
                    value = this.Status;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.UWindingTemperature):
                    value = this.UWindingTemperature;
                    break;
                case nameof(this.VWindingTemperature):
                    value = this.VWindingTemperature;
                    break;
                case nameof(this.WWindingTemperature):
                    value = this.WWindingTemperature;
                    break;
                case nameof(this.DBearingTemperature):
                    value = this.DBearingTemperature;
                    break;
                case nameof(this.NBearingTemperature):
                    value = this.NBearingTemperature;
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
                    this.Genset = (HamJet.Types.XCTypes.Genset)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.UWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.WWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DBearingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.NBearingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the operational status of an electrical system's Battery System, its fault status, and state of charge.: 0xff48
    //////////////////////////////////////////////////////////////////////////////
    public class BatterySystemStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public bool HasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.PercentageShort StateOfCharge = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.BatteryChargeLevel ChargeLevel = new HamJet.Types.XCTypes.BatteryChargeLevel();
        public HamJet.Types.XCTypes.Voltage PackVoltage = new HamJet.Types.XCTypes.Voltage();
        public HamJet.Types.XCTypes.CurrentBipolarUltraHigh Current = new HamJet.Types.XCTypes.CurrentBipolarUltraHigh();
        public HamJet.Types.XCTypes.EnergyShortish AvailableEnergy = new HamJet.Types.XCTypes.EnergyShortish();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 1, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 2, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 3, 1, 1, typeof(bool));
        public static FieldMetadata StateOfChargeMetadata = new FieldMetadata(nameof(StateOfCharge), 4, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata ChargeLevelMetadata = new FieldMetadata(nameof(ChargeLevel), 5, 1, 4, typeof(HamJet.Types.XCTypes.BatteryChargeLevel));
        public static FieldMetadata PackVoltageMetadata = new FieldMetadata(nameof(PackVoltage), 6, 1, 16, typeof(HamJet.Types.XCTypes.Voltage));
        public static FieldMetadata CurrentMetadata = new FieldMetadata(nameof(Current), 7, 1, 16, typeof(HamJet.Types.XCTypes.CurrentBipolarUltraHigh));
        public static FieldMetadata AvailableEnergyMetadata = new FieldMetadata(nameof(AvailableEnergy), 8, 1, 14, typeof(HamJet.Types.XCTypes.EnergyShortish));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StatusMetadata,
            HasFaultMetadata,
            InLocalMetadata,
            StateOfChargeMetadata,
            ChargeLevelMetadata,
            PackVoltageMetadata,
            CurrentMetadata,
            AvailableEnergyMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatterySystemStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatterySystemStatus(HamJet.Types.XCTypes.OperationalStatus status, bool hasfault, bool inlocal, HamJet.Types.XCTypes.PercentageShort stateofcharge, HamJet.Types.XCTypes.BatteryChargeLevel chargelevel, HamJet.Types.XCTypes.Voltage packvoltage, HamJet.Types.XCTypes.CurrentBipolarUltraHigh current, HamJet.Types.XCTypes.EnergyShortish availableenergy)
        {
            
            this.Status = status;
            this.HasFault = hasfault;
            this.InLocal = inlocal;
            this.StateOfCharge = stateofcharge;
            this.ChargeLevel = chargelevel;
            this.PackVoltage = packvoltage;
            this.Current = current;
            this.AvailableEnergy = availableenergy;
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
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "StateOfCharge=" + StateOfCharge.ToString()
                     + " " +
                    "ChargeLevel=" + ChargeLevel.ToString()
                     + " " +
                    "PackVoltage=" + PackVoltage.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                     + " " +
                    "AvailableEnergy=" + AvailableEnergy.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatterySystemStatus; }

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

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                StateOfCharge.PackInto( packer );

                ChargeLevel.PackInto( packer );

                PackVoltage.PackInto( packer );

                Current.PackInto( packer );

                AvailableEnergy.PackInto( packer );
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

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            StateOfCharge.UnpackFrom( unpacker );

            ChargeLevel.UnpackFrom( unpacker );

            PackVoltage.UnpackFrom( unpacker );

            Current.UnpackFrom( unpacker );

            AvailableEnergy.UnpackFrom( unpacker );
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
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.StateOfCharge):
                    value = this.StateOfCharge;
                    break;
                case nameof(this.ChargeLevel):
                    value = this.ChargeLevel;
                    break;
                case nameof(this.PackVoltage):
                    value = this.PackVoltage;
                    break;
                case nameof(this.Current):
                    value = this.Current;
                    break;
                case nameof(this.AvailableEnergy):
                    value = this.AvailableEnergy;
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
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.StateOfCharge = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ChargeLevel = (HamJet.Types.XCTypes.BatteryChargeLevel)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.PackVoltage = (HamJet.Types.XCTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.Current = (HamJet.Types.XCTypes.CurrentBipolarUltraHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.AvailableEnergy = (HamJet.Types.XCTypes.EnergyShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the power of a Battery System, and also its available charge and discharge powers.: 0xff49
    //////////////////////////////////////////////////////////////////////////////
    public class BatterySystemPowerStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.PowerBipolar Power = new HamJet.Types.XCTypes.PowerBipolar();
        public HamJet.Types.XCTypes.PercentageShort PowerPercentage = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.PowerBipolar AvailableDischargePower = new HamJet.Types.XCTypes.PowerBipolar();
        public HamJet.Types.XCTypes.PowerBipolar AvailableChargePower = new HamJet.Types.XCTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 1, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));
        public static FieldMetadata PowerPercentageMetadata = new FieldMetadata(nameof(PowerPercentage), 2, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata AvailableDischargePowerMetadata = new FieldMetadata(nameof(AvailableDischargePower), 3, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));
        public static FieldMetadata AvailableChargePowerMetadata = new FieldMetadata(nameof(AvailableChargePower), 4, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PowerMetadata,
            PowerPercentageMetadata,
            AvailableDischargePowerMetadata,
            AvailableChargePowerMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatterySystemPowerStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatterySystemPowerStatus(HamJet.Types.XCTypes.PowerBipolar power, HamJet.Types.XCTypes.PercentageShort powerpercentage, HamJet.Types.XCTypes.PowerBipolar availabledischargepower, HamJet.Types.XCTypes.PowerBipolar availablechargepower)
        {
            
            this.Power = power;
            this.PowerPercentage = powerpercentage;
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
                    "Power=" + Power.ToString()
                     + " " +
                    "PowerPercentage=" + PowerPercentage.ToString()
                     + " " +
                    "AvailableDischargePower=" + AvailableDischargePower.ToString()
                     + " " +
                    "AvailableChargePower=" + AvailableChargePower.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatterySystemPowerStatus; }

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

                Power.PackInto( packer );

                PowerPercentage.PackInto( packer );

                AvailableDischargePower.PackInto( packer );

                AvailableChargePower.PackInto( packer );

                // 8 bit fill
                packer.Add( 0xFFFFFFFFu, 8 );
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

            Power.UnpackFrom( unpacker );

            PowerPercentage.UnpackFrom( unpacker );

            AvailableDischargePower.UnpackFrom( unpacker );

            AvailableChargePower.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Power):
                    value = this.Power;
                    break;
                case nameof(this.PowerPercentage):
                    value = this.PowerPercentage;
                    break;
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
                    this.Power = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PowerPercentage = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.AvailableDischargePower = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.AvailableChargePower = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the temperature and humidity of a Battery System's environment, i.e., the battery space.: 0xff4a
    //////////////////////////////////////////////////////////////////////////////
    public class BatterySystemEnvironmentStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.MonitoredTemperature AmbientTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredPercentageShort AmbientHumidity = new HamJet.Types.XCTypes.MonitoredPercentageShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AmbientTemperatureMetadata = new FieldMetadata(nameof(AmbientTemperature), 1, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata AmbientHumidityMetadata = new FieldMetadata(nameof(AmbientHumidity), 2, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredPercentageShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AmbientTemperatureMetadata,
            AmbientHumidityMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatterySystemEnvironmentStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatterySystemEnvironmentStatus(HamJet.Types.XCTypes.MonitoredTemperature ambienttemperature, HamJet.Types.XCTypes.MonitoredPercentageShort ambienthumidity)
        {
            
            this.AmbientTemperature = ambienttemperature;
            this.AmbientHumidity = ambienthumidity;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "AmbientTemperature=" + AmbientTemperature.ToString()
                     + " " +
                    "AmbientHumidity=" + AmbientHumidity.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatterySystemEnvironmentStatus; }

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

                AmbientTemperature.PackInto( packer );

                AmbientHumidity.PackInto( packer );

                // 44 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 44 );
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

            AmbientTemperature.UnpackFrom( unpacker );

            AmbientHumidity.UnpackFrom( unpacker );

            // 44 bit fill
            unpacker.Skip(44);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.AmbientTemperature):
                    value = this.AmbientTemperature;
                    break;
                case nameof(this.AmbientHumidity):
                    value = this.AmbientHumidity;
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
                    this.AmbientTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.AmbientHumidity = (HamJet.Types.XCTypes.MonitoredPercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports a Battery String Group's operational status, fault status, and electrical status.
    //  A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
    //  to connect to the DC-Link.: 0xff4b
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryStringGroupStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryStringGroup BatteryStringGroup = new HamJet.Types.XCTypes.BatteryStringGroup();
        public HamJet.Types.XCTypes.BatteryStringGroupStatus Status = new HamJet.Types.XCTypes.BatteryStringGroupStatus();
        public bool HasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.MonitoredPowerBipolar Power = new HamJet.Types.XCTypes.MonitoredPowerBipolar();
        public HamJet.Types.XCTypes.MonitoredVoltageShortish BatteryBusVoltage = new HamJet.Types.XCTypes.MonitoredVoltageShortish();
        public HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish Current = new HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringGroupMetadata = new FieldMetadata(nameof(BatteryStringGroup), 1, 1, 5, typeof(HamJet.Types.XCTypes.BatteryStringGroup));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 2, 1, 4, typeof(HamJet.Types.XCTypes.BatteryStringGroupStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 4, 1, 1, typeof(bool));
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 5, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredPowerBipolar));
        public static FieldMetadata BatteryBusVoltageMetadata = new FieldMetadata(nameof(BatteryBusVoltage), 6, 1, 14, typeof(HamJet.Types.XCTypes.MonitoredVoltageShortish));
        public static FieldMetadata CurrentMetadata = new FieldMetadata(nameof(Current), 7, 1, 16, typeof(HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringGroupMetadata,
            StatusMetadata,
            HasFaultMetadata,
            InLocalMetadata,
            PowerMetadata,
            BatteryBusVoltageMetadata,
            CurrentMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryStringGroupStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryStringGroupStatus(HamJet.Types.XCTypes.BatteryStringGroup batterystringgroup, HamJet.Types.XCTypes.BatteryStringGroupStatus status, bool hasfault, bool inlocal, HamJet.Types.XCTypes.MonitoredPowerBipolar power, HamJet.Types.XCTypes.MonitoredVoltageShortish batterybusvoltage, HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish current)
        {
            
            this.BatteryStringGroup = batterystringgroup;
            this.Status = status;
            this.HasFault = hasfault;
            this.InLocal = inlocal;
            this.Power = power;
            this.BatteryBusVoltage = batterybusvoltage;
            this.Current = current;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryStringGroup=" + BatteryStringGroup.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "Power=" + Power.ToString()
                     + " " +
                    "BatteryBusVoltage=" + BatteryBusVoltage.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryStringGroupStatus; }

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

                BatteryStringGroup.PackInto( packer );

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                Power.PackInto( packer );

                BatteryBusVoltage.PackInto( packer );

                Current.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            BatteryStringGroup.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            Power.UnpackFrom( unpacker );

            BatteryBusVoltage.UnpackFrom( unpacker );

            Current.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryStringGroup):
                    value = this.BatteryStringGroup;
                    break;
                case nameof(this.Status):
                    value = this.Status;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.Power):
                    value = this.Power;
                    break;
                case nameof(this.BatteryBusVoltage):
                    value = this.BatteryBusVoltage;
                    break;
                case nameof(this.Current):
                    value = this.Current;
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
                    this.BatteryStringGroup = (HamJet.Types.XCTypes.BatteryStringGroup)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Status = (HamJet.Types.XCTypes.BatteryStringGroupStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Power = (HamJet.Types.XCTypes.MonitoredPowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.BatteryBusVoltage = (HamJet.Types.XCTypes.MonitoredVoltageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.Current = (HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the status of the filter attached to the Battery String Group's DC/DC converter.
    //  A Battery String Group's filter typically contains 3 physical windings, named U, V, and W. These are
    //  reported in the associated fields.
    //  A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
    //  to connect to the DC-Link.: 0xff4c
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryStringGroupFilterStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryStringGroup BatteryStringGroup = new HamJet.Types.XCTypes.BatteryStringGroup();
        public bool HasFault = new bool();
        public HamJet.Types.XCTypes.MonitoredTemperature UWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature VWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature WWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringGroupMetadata = new FieldMetadata(nameof(BatteryStringGroup), 1, 1, 5, typeof(HamJet.Types.XCTypes.BatteryStringGroup));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 2, 1, 1, typeof(bool));
        public static FieldMetadata UWindingTemperatureMetadata = new FieldMetadata(nameof(UWindingTemperature), 3, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata VWindingTemperatureMetadata = new FieldMetadata(nameof(VWindingTemperature), 4, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata WWindingTemperatureMetadata = new FieldMetadata(nameof(WWindingTemperature), 5, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringGroupMetadata,
            HasFaultMetadata,
            UWindingTemperatureMetadata,
            VWindingTemperatureMetadata,
            WWindingTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryStringGroupFilterStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryStringGroupFilterStatus(HamJet.Types.XCTypes.BatteryStringGroup batterystringgroup, bool hasfault, HamJet.Types.XCTypes.MonitoredTemperature uwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature vwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature wwindingtemperature)
        {
            
            this.BatteryStringGroup = batterystringgroup;
            this.HasFault = hasfault;
            this.UWindingTemperature = uwindingtemperature;
            this.VWindingTemperature = vwindingtemperature;
            this.WWindingTemperature = wwindingtemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryStringGroup=" + BatteryStringGroup.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "UWindingTemperature=" + UWindingTemperature.ToString()
                     + " " +
                    "VWindingTemperature=" + VWindingTemperature.ToString()
                     + " " +
                    "WWindingTemperature=" + WWindingTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryStringGroupFilterStatus; }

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

                BatteryStringGroup.PackInto( packer );

                HasFault.PackInto( 1, packer );

                UWindingTemperature.PackInto( packer );

                VWindingTemperature.PackInto( packer );

                WWindingTemperature.PackInto( packer );

                // 28 bit fill
                packer.Add( 0xFFFFFFFFu, 28 );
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

            BatteryStringGroup.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            UWindingTemperature.UnpackFrom( unpacker );

            VWindingTemperature.UnpackFrom( unpacker );

            WWindingTemperature.UnpackFrom( unpacker );

            // 28 bit fill
            unpacker.Skip(28);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryStringGroup):
                    value = this.BatteryStringGroup;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.UWindingTemperature):
                    value = this.UWindingTemperature;
                    break;
                case nameof(this.VWindingTemperature):
                    value = this.VWindingTemperature;
                    break;
                case nameof(this.WWindingTemperature):
                    value = this.WWindingTemperature;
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
                    this.BatteryStringGroup = (HamJet.Types.XCTypes.BatteryStringGroup)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.UWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.WWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the status of a Battery String including: operational status, disconnector state, fault status,
    //  local control status, state of charge, and cell balancing state.: 0xff4d
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryStringStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryString BatteryString = new HamJet.Types.XCTypes.BatteryString();
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public HamJet.Types.XCTypes.Discrete DisconnectorState = new HamJet.Types.XCTypes.Discrete();
        public bool StringHasFault = new bool();
        public bool DisconnectorHasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.PercentageShort StateOfCharge = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.BatteryChargeLevel ChargeLevel = new HamJet.Types.XCTypes.BatteryChargeLevel();
        public HamJet.Types.XCTypes.PercentageShort AbsoluteStateOfCharge = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.PercentageShort StateOfHealth = new HamJet.Types.XCTypes.PercentageShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringMetadata = new FieldMetadata(nameof(BatteryString), 1, 1, 8, typeof(HamJet.Types.XCTypes.BatteryString));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 2, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata DisconnectorStateMetadata = new FieldMetadata(nameof(DisconnectorState), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata StringHasFaultMetadata = new FieldMetadata(nameof(StringHasFault), 4, 1, 1, typeof(bool));
        public static FieldMetadata DisconnectorHasFaultMetadata = new FieldMetadata(nameof(DisconnectorHasFault), 5, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 6, 1, 1, typeof(bool));
        public static FieldMetadata StateOfChargeMetadata = new FieldMetadata(nameof(StateOfCharge), 7, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata ChargeLevelMetadata = new FieldMetadata(nameof(ChargeLevel), 8, 1, 4, typeof(HamJet.Types.XCTypes.BatteryChargeLevel));
        public static FieldMetadata AbsoluteStateOfChargeMetadata = new FieldMetadata(nameof(AbsoluteStateOfCharge), 9, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata StateOfHealthMetadata = new FieldMetadata(nameof(StateOfHealth), 10, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringMetadata,
            StatusMetadata,
            DisconnectorStateMetadata,
            StringHasFaultMetadata,
            DisconnectorHasFaultMetadata,
            InLocalMetadata,
            StateOfChargeMetadata,
            ChargeLevelMetadata,
            AbsoluteStateOfChargeMetadata,
            StateOfHealthMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryStringStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryStringStatus(HamJet.Types.XCTypes.BatteryString batterystring, HamJet.Types.XCTypes.OperationalStatus status, HamJet.Types.XCTypes.Discrete disconnectorstate, bool stringhasfault, bool disconnectorhasfault, bool inlocal, HamJet.Types.XCTypes.PercentageShort stateofcharge, HamJet.Types.XCTypes.BatteryChargeLevel chargelevel, HamJet.Types.XCTypes.PercentageShort absolutestateofcharge, HamJet.Types.XCTypes.PercentageShort stateofhealth)
        {
            
            this.BatteryString = batterystring;
            this.Status = status;
            this.DisconnectorState = disconnectorstate;
            this.StringHasFault = stringhasfault;
            this.DisconnectorHasFault = disconnectorhasfault;
            this.InLocal = inlocal;
            this.StateOfCharge = stateofcharge;
            this.ChargeLevel = chargelevel;
            this.AbsoluteStateOfCharge = absolutestateofcharge;
            this.StateOfHealth = stateofhealth;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryString=" + BatteryString.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                     + " " +
                    "DisconnectorState=" + DisconnectorState.ToString()
                     + " " +
                    "StringHasFault=" + StringHasFault.ToString()
                     + " " +
                    "DisconnectorHasFault=" + DisconnectorHasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "StateOfCharge=" + StateOfCharge.ToString()
                     + " " +
                    "ChargeLevel=" + ChargeLevel.ToString()
                     + " " +
                    "AbsoluteStateOfCharge=" + AbsoluteStateOfCharge.ToString()
                     + " " +
                    "StateOfHealth=" + StateOfHealth.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryStringStatus; }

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

                BatteryString.PackInto( packer );

                Status.PackInto( packer );

                DisconnectorState.PackInto( packer );

                StringHasFault.PackInto( 1, packer );

                DisconnectorHasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                StateOfCharge.PackInto( packer );

                ChargeLevel.PackInto( packer );

                AbsoluteStateOfCharge.PackInto( packer );

                StateOfHealth.PackInto( packer );

                // 19 bit fill
                packer.Add( 0xFFFFFFFFu, 19 );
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

            BatteryString.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            DisconnectorState.UnpackFrom( unpacker );

            StringHasFault.UnpackFrom( 1, unpacker );

            DisconnectorHasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            StateOfCharge.UnpackFrom( unpacker );

            ChargeLevel.UnpackFrom( unpacker );

            AbsoluteStateOfCharge.UnpackFrom( unpacker );

            StateOfHealth.UnpackFrom( unpacker );

            // 19 bit fill
            unpacker.Skip(19);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryString):
                    value = this.BatteryString;
                    break;
                case nameof(this.Status):
                    value = this.Status;
                    break;
                case nameof(this.DisconnectorState):
                    value = this.DisconnectorState;
                    break;
                case nameof(this.StringHasFault):
                    value = this.StringHasFault;
                    break;
                case nameof(this.DisconnectorHasFault):
                    value = this.DisconnectorHasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.StateOfCharge):
                    value = this.StateOfCharge;
                    break;
                case nameof(this.ChargeLevel):
                    value = this.ChargeLevel;
                    break;
                case nameof(this.AbsoluteStateOfCharge):
                    value = this.AbsoluteStateOfCharge;
                    break;
                case nameof(this.StateOfHealth):
                    value = this.StateOfHealth;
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
                    this.BatteryString = (HamJet.Types.XCTypes.BatteryString)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.DisconnectorState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.StringHasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.DisconnectorHasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.StateOfCharge = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.ChargeLevel = (HamJet.Types.XCTypes.BatteryChargeLevel)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.AbsoluteStateOfCharge = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.StateOfHealth = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the electrical status of a Battery String including: Voltage, Current, and Power.: 0xff4e
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryStringElectricalStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryString BatteryString = new HamJet.Types.XCTypes.BatteryString();
        public HamJet.Types.XCTypes.MonitoredVoltageShortish Voltage = new HamJet.Types.XCTypes.MonitoredVoltageShortish();
        public HamJet.Types.XCTypes.CurrentBipolarUltraHigh Current = new HamJet.Types.XCTypes.CurrentBipolarUltraHigh();
        public HamJet.Types.XCTypes.PowerBipolar Power = new HamJet.Types.XCTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringMetadata = new FieldMetadata(nameof(BatteryString), 1, 1, 8, typeof(HamJet.Types.XCTypes.BatteryString));
        public static FieldMetadata VoltageMetadata = new FieldMetadata(nameof(Voltage), 2, 1, 14, typeof(HamJet.Types.XCTypes.MonitoredVoltageShortish));
        public static FieldMetadata CurrentMetadata = new FieldMetadata(nameof(Current), 3, 1, 16, typeof(HamJet.Types.XCTypes.CurrentBipolarUltraHigh));
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 4, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringMetadata,
            VoltageMetadata,
            CurrentMetadata,
            PowerMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryStringElectricalStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryStringElectricalStatus(HamJet.Types.XCTypes.BatteryString batterystring, HamJet.Types.XCTypes.MonitoredVoltageShortish voltage, HamJet.Types.XCTypes.CurrentBipolarUltraHigh current, HamJet.Types.XCTypes.PowerBipolar power)
        {
            
            this.BatteryString = batterystring;
            this.Voltage = voltage;
            this.Current = current;
            this.Power = power;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryString=" + BatteryString.ToString()
                     + " " +
                    "Voltage=" + Voltage.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                     + " " +
                    "Power=" + Power.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryStringElectricalStatus; }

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

                BatteryString.PackInto( packer );

                Voltage.PackInto( packer );

                Current.PackInto( packer );

                Power.PackInto( packer );

                // 10 bit fill
                packer.Add( 0xFFFFFFFFu, 10 );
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

            BatteryString.UnpackFrom( unpacker );

            Voltage.UnpackFrom( unpacker );

            Current.UnpackFrom( unpacker );

            Power.UnpackFrom( unpacker );

            // 10 bit fill
            unpacker.Skip(10);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryString):
                    value = this.BatteryString;
                    break;
                case nameof(this.Voltage):
                    value = this.Voltage;
                    break;
                case nameof(this.Current):
                    value = this.Current;
                    break;
                case nameof(this.Power):
                    value = this.Power;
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
                    this.BatteryString = (HamJet.Types.XCTypes.BatteryString)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Voltage = (HamJet.Types.XCTypes.MonitoredVoltageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Current = (HamJet.Types.XCTypes.CurrentBipolarUltraHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Power = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the Battery String's Cell Voltage status.: 0xff4f
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryCellVoltages : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryString BatteryString = new HamJet.Types.XCTypes.BatteryString();
        public HamJet.Types.XCTypes.MonitoredVoltageLow MinimumCellVoltage = new HamJet.Types.XCTypes.MonitoredVoltageLow();
        public HamJet.Types.XCTypes.MonitoredVoltageLow AverageCellVoltage = new HamJet.Types.XCTypes.MonitoredVoltageLow();
        public HamJet.Types.XCTypes.MonitoredVoltageLow MaximumCellVoltage = new HamJet.Types.XCTypes.MonitoredVoltageLow();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringMetadata = new FieldMetadata(nameof(BatteryString), 1, 1, 8, typeof(HamJet.Types.XCTypes.BatteryString));
        public static FieldMetadata MinimumCellVoltageMetadata = new FieldMetadata(nameof(MinimumCellVoltage), 2, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredVoltageLow));
        public static FieldMetadata AverageCellVoltageMetadata = new FieldMetadata(nameof(AverageCellVoltage), 3, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredVoltageLow));
        public static FieldMetadata MaximumCellVoltageMetadata = new FieldMetadata(nameof(MaximumCellVoltage), 4, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredVoltageLow));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringMetadata,
            MinimumCellVoltageMetadata,
            AverageCellVoltageMetadata,
            MaximumCellVoltageMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryCellVoltages()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryCellVoltages(HamJet.Types.XCTypes.BatteryString batterystring, HamJet.Types.XCTypes.MonitoredVoltageLow minimumcellvoltage, HamJet.Types.XCTypes.MonitoredVoltageLow averagecellvoltage, HamJet.Types.XCTypes.MonitoredVoltageLow maximumcellvoltage)
        {
            
            this.BatteryString = batterystring;
            this.MinimumCellVoltage = minimumcellvoltage;
            this.AverageCellVoltage = averagecellvoltage;
            this.MaximumCellVoltage = maximumcellvoltage;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryString=" + BatteryString.ToString()
                     + " " +
                    "MinimumCellVoltage=" + MinimumCellVoltage.ToString()
                     + " " +
                    "AverageCellVoltage=" + AverageCellVoltage.ToString()
                     + " " +
                    "MaximumCellVoltage=" + MaximumCellVoltage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryCellVoltages; }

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

                BatteryString.PackInto( packer );

                MinimumCellVoltage.PackInto( packer );

                AverageCellVoltage.PackInto( packer );

                MaximumCellVoltage.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            BatteryString.UnpackFrom( unpacker );

            MinimumCellVoltage.UnpackFrom( unpacker );

            AverageCellVoltage.UnpackFrom( unpacker );

            MaximumCellVoltage.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryString):
                    value = this.BatteryString;
                    break;
                case nameof(this.MinimumCellVoltage):
                    value = this.MinimumCellVoltage;
                    break;
                case nameof(this.AverageCellVoltage):
                    value = this.AverageCellVoltage;
                    break;
                case nameof(this.MaximumCellVoltage):
                    value = this.MaximumCellVoltage;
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
                    this.BatteryString = (HamJet.Types.XCTypes.BatteryString)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.MinimumCellVoltage = (HamJet.Types.XCTypes.MonitoredVoltageLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.AverageCellVoltage = (HamJet.Types.XCTypes.MonitoredVoltageLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MaximumCellVoltage = (HamJet.Types.XCTypes.MonitoredVoltageLow)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the Battery String's Cell status.: 0xff50
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryCellStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryString BatteryString = new HamJet.Types.XCTypes.BatteryString();
        public HamJet.Types.XCTypes.PercentageShort CellBalanceMinimum = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.PercentageShort CellBalanceMaximum = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.PercentageShort CellBalanceAverage = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.Discrete CellBalancingIsActive = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringMetadata = new FieldMetadata(nameof(BatteryString), 1, 1, 8, typeof(HamJet.Types.XCTypes.BatteryString));
        public static FieldMetadata CellBalanceMinimumMetadata = new FieldMetadata(nameof(CellBalanceMinimum), 2, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata CellBalanceMaximumMetadata = new FieldMetadata(nameof(CellBalanceMaximum), 3, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata CellBalanceAverageMetadata = new FieldMetadata(nameof(CellBalanceAverage), 4, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata CellBalancingIsActiveMetadata = new FieldMetadata(nameof(CellBalancingIsActive), 5, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringMetadata,
            CellBalanceMinimumMetadata,
            CellBalanceMaximumMetadata,
            CellBalanceAverageMetadata,
            CellBalancingIsActiveMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryCellStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryCellStatus(HamJet.Types.XCTypes.BatteryString batterystring, HamJet.Types.XCTypes.PercentageShort cellbalanceminimum, HamJet.Types.XCTypes.PercentageShort cellbalancemaximum, HamJet.Types.XCTypes.PercentageShort cellbalanceaverage, HamJet.Types.XCTypes.Discrete cellbalancingisactive)
        {
            
            this.BatteryString = batterystring;
            this.CellBalanceMinimum = cellbalanceminimum;
            this.CellBalanceMaximum = cellbalancemaximum;
            this.CellBalanceAverage = cellbalanceaverage;
            this.CellBalancingIsActive = cellbalancingisactive;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryString=" + BatteryString.ToString()
                     + " " +
                    "CellBalanceMinimum=" + CellBalanceMinimum.ToString()
                     + " " +
                    "CellBalanceMaximum=" + CellBalanceMaximum.ToString()
                     + " " +
                    "CellBalanceAverage=" + CellBalanceAverage.ToString()
                     + " " +
                    "CellBalancingIsActive=" + CellBalancingIsActive.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryCellStatus; }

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

                BatteryString.PackInto( packer );

                CellBalanceMinimum.PackInto( packer );

                CellBalanceMaximum.PackInto( packer );

                CellBalanceAverage.PackInto( packer );

                CellBalancingIsActive.PackInto( packer );

                // 30 bit fill
                packer.Add( 0xFFFFFFFFu, 30 );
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

            BatteryString.UnpackFrom( unpacker );

            CellBalanceMinimum.UnpackFrom( unpacker );

            CellBalanceMaximum.UnpackFrom( unpacker );

            CellBalanceAverage.UnpackFrom( unpacker );

            CellBalancingIsActive.UnpackFrom( unpacker );

            // 30 bit fill
            unpacker.Skip(30);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryString):
                    value = this.BatteryString;
                    break;
                case nameof(this.CellBalanceMinimum):
                    value = this.CellBalanceMinimum;
                    break;
                case nameof(this.CellBalanceMaximum):
                    value = this.CellBalanceMaximum;
                    break;
                case nameof(this.CellBalanceAverage):
                    value = this.CellBalanceAverage;
                    break;
                case nameof(this.CellBalancingIsActive):
                    value = this.CellBalancingIsActive;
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
                    this.BatteryString = (HamJet.Types.XCTypes.BatteryString)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CellBalanceMinimum = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CellBalanceMaximum = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CellBalanceAverage = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.CellBalancingIsActive = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the operational status of a House Load attached to an electrical system.
    //  Also reports its fault status, local control status, and its input (DC-Link) Voltage.: 0xff51
    //////////////////////////////////////////////////////////////////////////////
    public class HouseLoadStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.HouseLoad HouseLoad = new HamJet.Types.XCTypes.HouseLoad();
        public HamJet.Types.XCTypes.HouseLoadStatus Status = new HamJet.Types.XCTypes.HouseLoadStatus();
        public bool HasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.MonitoredVoltageShortish DCLinkVoltage = new HamJet.Types.XCTypes.MonitoredVoltageShortish();
        public HamJet.Types.XCTypes.BreakerState BreakerState = new HamJet.Types.XCTypes.BreakerState();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HouseLoadMetadata = new FieldMetadata(nameof(HouseLoad), 1, 1, 4, typeof(HamJet.Types.XCTypes.HouseLoad));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 2, 1, 4, typeof(HamJet.Types.XCTypes.HouseLoadStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 4, 1, 1, typeof(bool));
        public static FieldMetadata DCLinkVoltageMetadata = new FieldMetadata(nameof(DCLinkVoltage), 5, 1, 14, typeof(HamJet.Types.XCTypes.MonitoredVoltageShortish));
        public static FieldMetadata BreakerStateMetadata = new FieldMetadata(nameof(BreakerState), 6, 1, 3, typeof(HamJet.Types.XCTypes.BreakerState));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HouseLoadMetadata,
            StatusMetadata,
            HasFaultMetadata,
            InLocalMetadata,
            DCLinkVoltageMetadata,
            BreakerStateMetadata,
        };


        /// Create a new, unfilled parameter group
        public HouseLoadStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HouseLoadStatus(HamJet.Types.XCTypes.HouseLoad houseload, HamJet.Types.XCTypes.HouseLoadStatus status, bool hasfault, bool inlocal, HamJet.Types.XCTypes.MonitoredVoltageShortish dclinkvoltage, HamJet.Types.XCTypes.BreakerState breakerstate)
        {
            
            this.HouseLoad = houseload;
            this.Status = status;
            this.HasFault = hasfault;
            this.InLocal = inlocal;
            this.DCLinkVoltage = dclinkvoltage;
            this.BreakerState = breakerstate;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "HouseLoad=" + HouseLoad.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "DCLinkVoltage=" + DCLinkVoltage.ToString()
                     + " " +
                    "BreakerState=" + BreakerState.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHouseLoadStatus; }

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

                HouseLoad.PackInto( packer );

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                DCLinkVoltage.PackInto( packer );

                BreakerState.PackInto( packer );

                // 37 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 37 );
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

            HouseLoad.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            DCLinkVoltage.UnpackFrom( unpacker );

            BreakerState.UnpackFrom( unpacker );

            // 37 bit fill
            unpacker.Skip(37);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.HouseLoad):
                    value = this.HouseLoad;
                    break;
                case nameof(this.Status):
                    value = this.Status;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.DCLinkVoltage):
                    value = this.DCLinkVoltage;
                    break;
                case nameof(this.BreakerState):
                    value = this.BreakerState;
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
                    this.HouseLoad = (HamJet.Types.XCTypes.HouseLoad)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Status = (HamJet.Types.XCTypes.HouseLoadStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.DCLinkVoltage = (HamJet.Types.XCTypes.MonitoredVoltageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.BreakerState = (HamJet.Types.XCTypes.BreakerState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports a House Load's electrical status including: AC Voltage, Output Power, Output Current, and Frequency.: 0xff52
    //////////////////////////////////////////////////////////////////////////////
    public class HouseLoadFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.HouseLoad HouseLoad = new HamJet.Types.XCTypes.HouseLoad();
        public HamJet.Types.XCTypes.MonitoredVoltageShortish ACVoltage = new HamJet.Types.XCTypes.MonitoredVoltageShortish();
        public HamJet.Types.XCTypes.MonitoredPowerBipolar Power = new HamJet.Types.XCTypes.MonitoredPowerBipolar();
        public HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish Current = new HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish();
        public HamJet.Types.XCTypes.MonitoredFrequencyShort Frequency = new HamJet.Types.XCTypes.MonitoredFrequencyShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HouseLoadMetadata = new FieldMetadata(nameof(HouseLoad), 1, 1, 4, typeof(HamJet.Types.XCTypes.HouseLoad));
        public static FieldMetadata ACVoltageMetadata = new FieldMetadata(nameof(ACVoltage), 2, 1, 14, typeof(HamJet.Types.XCTypes.MonitoredVoltageShortish));
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 3, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredPowerBipolar));
        public static FieldMetadata CurrentMetadata = new FieldMetadata(nameof(Current), 4, 1, 16, typeof(HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish));
        public static FieldMetadata FrequencyMetadata = new FieldMetadata(nameof(Frequency), 5, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredFrequencyShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HouseLoadMetadata,
            ACVoltageMetadata,
            PowerMetadata,
            CurrentMetadata,
            FrequencyMetadata,
        };


        /// Create a new, unfilled parameter group
        public HouseLoadFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HouseLoadFeedback(HamJet.Types.XCTypes.HouseLoad houseload, HamJet.Types.XCTypes.MonitoredVoltageShortish acvoltage, HamJet.Types.XCTypes.MonitoredPowerBipolar power, HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish current, HamJet.Types.XCTypes.MonitoredFrequencyShort frequency)
        {
            
            this.HouseLoad = houseload;
            this.ACVoltage = acvoltage;
            this.Power = power;
            this.Current = current;
            this.Frequency = frequency;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "HouseLoad=" + HouseLoad.ToString()
                     + " " +
                    "ACVoltage=" + ACVoltage.ToString()
                     + " " +
                    "Power=" + Power.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                     + " " +
                    "Frequency=" + Frequency.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHouseLoadFeedback; }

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

                HouseLoad.PackInto( packer );

                ACVoltage.PackInto( packer );

                Power.PackInto( packer );

                Current.PackInto( packer );

                Frequency.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            HouseLoad.UnpackFrom( unpacker );

            ACVoltage.UnpackFrom( unpacker );

            Power.UnpackFrom( unpacker );

            Current.UnpackFrom( unpacker );

            Frequency.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.HouseLoad):
                    value = this.HouseLoad;
                    break;
                case nameof(this.ACVoltage):
                    value = this.ACVoltage;
                    break;
                case nameof(this.Power):
                    value = this.Power;
                    break;
                case nameof(this.Current):
                    value = this.Current;
                    break;
                case nameof(this.Frequency):
                    value = this.Frequency;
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
                    this.HouseLoad = (HamJet.Types.XCTypes.HouseLoad)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ACVoltage = (HamJet.Types.XCTypes.MonitoredVoltageShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Power = (HamJet.Types.XCTypes.MonitoredPowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Current = (HamJet.Types.XCTypes.MonitoredCurrentBipolarVeryHighShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.Frequency = (HamJet.Types.XCTypes.MonitoredFrequencyShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the status of a House Load's transformer and filter, including: fault status, winding temperatures, and filter temperature.
    //  A House transformer typically has 3 windings, named U, V, and W.: 0xff53
    //////////////////////////////////////////////////////////////////////////////
    public class HouseLoadTransformerStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.HouseLoad HouseLoad = new HamJet.Types.XCTypes.HouseLoad();
        public bool FilterHasFault = new bool();
        public bool TransformerHasFault = new bool();
        public HamJet.Types.XCTypes.MonitoredTemperature UWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature VWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature WWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature FilterTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HouseLoadMetadata = new FieldMetadata(nameof(HouseLoad), 1, 1, 4, typeof(HamJet.Types.XCTypes.HouseLoad));
        public static FieldMetadata FilterHasFaultMetadata = new FieldMetadata(nameof(FilterHasFault), 2, 1, 1, typeof(bool));
        public static FieldMetadata TransformerHasFaultMetadata = new FieldMetadata(nameof(TransformerHasFault), 3, 1, 1, typeof(bool));
        public static FieldMetadata UWindingTemperatureMetadata = new FieldMetadata(nameof(UWindingTemperature), 4, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata VWindingTemperatureMetadata = new FieldMetadata(nameof(VWindingTemperature), 5, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata WWindingTemperatureMetadata = new FieldMetadata(nameof(WWindingTemperature), 6, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata FilterTemperatureMetadata = new FieldMetadata(nameof(FilterTemperature), 7, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HouseLoadMetadata,
            FilterHasFaultMetadata,
            TransformerHasFaultMetadata,
            UWindingTemperatureMetadata,
            VWindingTemperatureMetadata,
            WWindingTemperatureMetadata,
            FilterTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public HouseLoadTransformerStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HouseLoadTransformerStatus(HamJet.Types.XCTypes.HouseLoad houseload, bool filterhasfault, bool transformerhasfault, HamJet.Types.XCTypes.MonitoredTemperature uwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature vwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature wwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature filtertemperature)
        {
            
            this.HouseLoad = houseload;
            this.FilterHasFault = filterhasfault;
            this.TransformerHasFault = transformerhasfault;
            this.UWindingTemperature = uwindingtemperature;
            this.VWindingTemperature = vwindingtemperature;
            this.WWindingTemperature = wwindingtemperature;
            this.FilterTemperature = filtertemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "HouseLoad=" + HouseLoad.ToString()
                     + " " +
                    "FilterHasFault=" + FilterHasFault.ToString()
                     + " " +
                    "TransformerHasFault=" + TransformerHasFault.ToString()
                     + " " +
                    "UWindingTemperature=" + UWindingTemperature.ToString()
                     + " " +
                    "VWindingTemperature=" + VWindingTemperature.ToString()
                     + " " +
                    "WWindingTemperature=" + WWindingTemperature.ToString()
                     + " " +
                    "FilterTemperature=" + FilterTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHouseLoadTransformerStatus; }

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

                HouseLoad.PackInto( packer );

                FilterHasFault.PackInto( 1, packer );

                TransformerHasFault.PackInto( 1, packer );

                UWindingTemperature.PackInto( packer );

                VWindingTemperature.PackInto( packer );

                WWindingTemperature.PackInto( packer );

                FilterTemperature.PackInto( packer );

                // 18 bit fill
                packer.Add( 0xFFFFFFFFu, 18 );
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

            HouseLoad.UnpackFrom( unpacker );

            FilterHasFault.UnpackFrom( 1, unpacker );

            TransformerHasFault.UnpackFrom( 1, unpacker );

            UWindingTemperature.UnpackFrom( unpacker );

            VWindingTemperature.UnpackFrom( unpacker );

            WWindingTemperature.UnpackFrom( unpacker );

            FilterTemperature.UnpackFrom( unpacker );

            // 18 bit fill
            unpacker.Skip(18);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.HouseLoad):
                    value = this.HouseLoad;
                    break;
                case nameof(this.FilterHasFault):
                    value = this.FilterHasFault;
                    break;
                case nameof(this.TransformerHasFault):
                    value = this.TransformerHasFault;
                    break;
                case nameof(this.UWindingTemperature):
                    value = this.UWindingTemperature;
                    break;
                case nameof(this.VWindingTemperature):
                    value = this.VWindingTemperature;
                    break;
                case nameof(this.WWindingTemperature):
                    value = this.WWindingTemperature;
                    break;
                case nameof(this.FilterTemperature):
                    value = this.FilterTemperature;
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
                    this.HouseLoad = (HamJet.Types.XCTypes.HouseLoad)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.FilterHasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TransformerHasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.UWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.WWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.FilterTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the overall status of all Shore Charging systems within the electrical system.: 0xff54
    //////////////////////////////////////////////////////////////////////////////
    public class ShoreChargingSystemStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public HamJet.Types.XCTypes.PercentageShort TargetStateOfCharge = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.TimeIntervalCoarse ChargeTimeRemaining = new HamJet.Types.XCTypes.TimeIntervalCoarse();
        public bool HasFault = new bool();
        public bool ChargePermissionIsGranted = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 1, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata TargetStateOfChargeMetadata = new FieldMetadata(nameof(TargetStateOfCharge), 2, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata ChargeTimeRemainingMetadata = new FieldMetadata(nameof(ChargeTimeRemaining), 3, 1, 16, typeof(HamJet.Types.XCTypes.TimeIntervalCoarse));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 4, 1, 1, typeof(bool));
        public static FieldMetadata ChargePermissionIsGrantedMetadata = new FieldMetadata(nameof(ChargePermissionIsGranted), 5, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StatusMetadata,
            TargetStateOfChargeMetadata,
            ChargeTimeRemainingMetadata,
            HasFaultMetadata,
            ChargePermissionIsGrantedMetadata,
        };


        /// Create a new, unfilled parameter group
        public ShoreChargingSystemStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ShoreChargingSystemStatus(HamJet.Types.XCTypes.OperationalStatus status, HamJet.Types.XCTypes.PercentageShort targetstateofcharge, HamJet.Types.XCTypes.TimeIntervalCoarse chargetimeremaining, bool hasfault, bool chargepermissionisgranted)
        {
            
            this.Status = status;
            this.TargetStateOfCharge = targetstateofcharge;
            this.ChargeTimeRemaining = chargetimeremaining;
            this.HasFault = hasfault;
            this.ChargePermissionIsGranted = chargepermissionisgranted;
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
                     + " " +
                    "TargetStateOfCharge=" + TargetStateOfCharge.ToString()
                     + " " +
                    "ChargeTimeRemaining=" + ChargeTimeRemaining.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "ChargePermissionIsGranted=" + ChargePermissionIsGranted.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNShoreChargingSystemStatus; }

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

                Status.PackInto( packer );

                TargetStateOfCharge.PackInto( packer );

                ChargeTimeRemaining.PackInto( packer );

                HasFault.PackInto( 1, packer );

                ChargePermissionIsGranted.PackInto( 1, packer );

                // 34 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 34 );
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

            Status.UnpackFrom( unpacker );

            TargetStateOfCharge.UnpackFrom( unpacker );

            ChargeTimeRemaining.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            ChargePermissionIsGranted.UnpackFrom( 1, unpacker );

            // 34 bit fill
            unpacker.Skip(34);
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
                case nameof(this.TargetStateOfCharge):
                    value = this.TargetStateOfCharge;
                    break;
                case nameof(this.ChargeTimeRemaining):
                    value = this.ChargeTimeRemaining;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.ChargePermissionIsGranted):
                    value = this.ChargePermissionIsGranted;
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
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.TargetStateOfCharge = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ChargeTimeRemaining = (HamJet.Types.XCTypes.TimeIntervalCoarse)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.ChargePermissionIsGranted = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the status of a Shore Charging Inlet within an electrical system. Includes the plug state,
    //  charge state, disconnector state, and fuse state.: 0xff55
    //////////////////////////////////////////////////////////////////////////////
    public class ShoreChargingInletStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ShoreChargingInlet Inlet = new HamJet.Types.XCTypes.ShoreChargingInlet();
        public HamJet.Types.XCTypes.ShoreChargingPlugState PlugState = new HamJet.Types.XCTypes.ShoreChargingPlugState();
        public HamJet.Types.XCTypes.ShoreChargingChargeState ChargeState = new HamJet.Types.XCTypes.ShoreChargingChargeState();
        public byte Faults = new byte();
        public HamJet.Types.XCTypes.Discrete HighSideDisconnectorState = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete LowSideDisconnectorState = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HighSideFuseState = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete LowSideFuseState = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InletMetadata = new FieldMetadata(nameof(Inlet), 1, 1, 4, typeof(HamJet.Types.XCTypes.ShoreChargingInlet));
        public static FieldMetadata PlugStateMetadata = new FieldMetadata(nameof(PlugState), 2, 1, 3, typeof(HamJet.Types.XCTypes.ShoreChargingPlugState));
        public static FieldMetadata ChargeStateMetadata = new FieldMetadata(nameof(ChargeState), 3, 1, 4, typeof(HamJet.Types.XCTypes.ShoreChargingChargeState));
        public static FieldMetadata FaultsMetadata = new FieldMetadata(nameof(Faults), 4, 1, 4, typeof(byte));
        public static FieldMetadata HighSideDisconnectorStateMetadata = new FieldMetadata(nameof(HighSideDisconnectorState), 5, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata LowSideDisconnectorStateMetadata = new FieldMetadata(nameof(LowSideDisconnectorState), 6, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HighSideFuseStateMetadata = new FieldMetadata(nameof(HighSideFuseState), 7, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata LowSideFuseStateMetadata = new FieldMetadata(nameof(LowSideFuseState), 8, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InletMetadata,
            PlugStateMetadata,
            ChargeStateMetadata,
            FaultsMetadata,
            HighSideDisconnectorStateMetadata,
            LowSideDisconnectorStateMetadata,
            HighSideFuseStateMetadata,
            LowSideFuseStateMetadata,
        };


        /// Create a new, unfilled parameter group
        public ShoreChargingInletStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ShoreChargingInletStatus(HamJet.Types.XCTypes.ShoreChargingInlet inlet, HamJet.Types.XCTypes.ShoreChargingPlugState plugstate, HamJet.Types.XCTypes.ShoreChargingChargeState chargestate, byte faults, HamJet.Types.XCTypes.Discrete highsidedisconnectorstate, HamJet.Types.XCTypes.Discrete lowsidedisconnectorstate, HamJet.Types.XCTypes.Discrete highsidefusestate, HamJet.Types.XCTypes.Discrete lowsidefusestate)
        {
            
            this.Inlet = inlet;
            this.PlugState = plugstate;
            this.ChargeState = chargestate;
            this.Faults = faults;
            this.HighSideDisconnectorState = highsidedisconnectorstate;
            this.LowSideDisconnectorState = lowsidedisconnectorstate;
            this.HighSideFuseState = highsidefusestate;
            this.LowSideFuseState = lowsidefusestate;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Inlet=" + Inlet.ToString()
                     + " " +
                    "PlugState=" + PlugState.ToString()
                     + " " +
                    "ChargeState=" + ChargeState.ToString()
                     + " " +
                    "Faults=" + Faults.ToString()
                     + " " +
                    "HighSideDisconnectorState=" + HighSideDisconnectorState.ToString()
                     + " " +
                    "LowSideDisconnectorState=" + LowSideDisconnectorState.ToString()
                     + " " +
                    "HighSideFuseState=" + HighSideFuseState.ToString()
                     + " " +
                    "LowSideFuseState=" + LowSideFuseState.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNShoreChargingInletStatus; }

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

                Inlet.PackInto( packer );

                PlugState.PackInto( packer );

                ChargeState.PackInto( packer );

                Faults.PackInto( 4, packer );

                HighSideDisconnectorState.PackInto( packer );

                LowSideDisconnectorState.PackInto( packer );

                HighSideFuseState.PackInto( packer );

                LowSideFuseState.PackInto( packer );

                // 41 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 41 );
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

            Inlet.UnpackFrom( unpacker );

            PlugState.UnpackFrom( unpacker );

            ChargeState.UnpackFrom( unpacker );

            Faults.UnpackFrom( 4, unpacker );

            HighSideDisconnectorState.UnpackFrom( unpacker );

            LowSideDisconnectorState.UnpackFrom( unpacker );

            HighSideFuseState.UnpackFrom( unpacker );

            LowSideFuseState.UnpackFrom( unpacker );

            // 41 bit fill
            unpacker.Skip(41);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Inlet):
                    value = this.Inlet;
                    break;
                case nameof(this.PlugState):
                    value = this.PlugState;
                    break;
                case nameof(this.ChargeState):
                    value = this.ChargeState;
                    break;
                case nameof(this.Faults):
                    value = this.Faults;
                    break;
                case nameof(this.HighSideDisconnectorState):
                    value = this.HighSideDisconnectorState;
                    break;
                case nameof(this.LowSideDisconnectorState):
                    value = this.LowSideDisconnectorState;
                    break;
                case nameof(this.HighSideFuseState):
                    value = this.HighSideFuseState;
                    break;
                case nameof(this.LowSideFuseState):
                    value = this.LowSideFuseState;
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
                    this.Inlet = (HamJet.Types.XCTypes.ShoreChargingInlet)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PlugState = (HamJet.Types.XCTypes.ShoreChargingPlugState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ChargeState = (HamJet.Types.XCTypes.ShoreChargingChargeState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Faults = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HighSideDisconnectorState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.LowSideDisconnectorState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.HighSideFuseState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.LowSideFuseState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the electrical state of a Shore Charging Inlet within an electrical system.: 0xff56
    //////////////////////////////////////////////////////////////////////////////
    public class ShoreChargingInletElectricalStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ShoreChargingInlet Inlet = new HamJet.Types.XCTypes.ShoreChargingInlet();
        public HamJet.Types.XCTypes.Voltage Voltage = new HamJet.Types.XCTypes.Voltage();
        public HamJet.Types.XCTypes.CurrentBipolarUltraHigh Current = new HamJet.Types.XCTypes.CurrentBipolarUltraHigh();
        public HamJet.Types.XCTypes.PowerBipolar Power = new HamJet.Types.XCTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InletMetadata = new FieldMetadata(nameof(Inlet), 1, 1, 4, typeof(HamJet.Types.XCTypes.ShoreChargingInlet));
        public static FieldMetadata VoltageMetadata = new FieldMetadata(nameof(Voltage), 2, 1, 16, typeof(HamJet.Types.XCTypes.Voltage));
        public static FieldMetadata CurrentMetadata = new FieldMetadata(nameof(Current), 3, 1, 16, typeof(HamJet.Types.XCTypes.CurrentBipolarUltraHigh));
        public static FieldMetadata PowerMetadata = new FieldMetadata(nameof(Power), 4, 1, 16, typeof(HamJet.Types.XCTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InletMetadata,
            VoltageMetadata,
            CurrentMetadata,
            PowerMetadata,
        };


        /// Create a new, unfilled parameter group
        public ShoreChargingInletElectricalStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ShoreChargingInletElectricalStatus(HamJet.Types.XCTypes.ShoreChargingInlet inlet, HamJet.Types.XCTypes.Voltage voltage, HamJet.Types.XCTypes.CurrentBipolarUltraHigh current, HamJet.Types.XCTypes.PowerBipolar power)
        {
            
            this.Inlet = inlet;
            this.Voltage = voltage;
            this.Current = current;
            this.Power = power;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Inlet=" + Inlet.ToString()
                     + " " +
                    "Voltage=" + Voltage.ToString()
                     + " " +
                    "Current=" + Current.ToString()
                     + " " +
                    "Power=" + Power.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNShoreChargingInletElectricalStatus; }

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

                Inlet.PackInto( packer );

                Voltage.PackInto( packer );

                Current.PackInto( packer );

                Power.PackInto( packer );

                // 12 bit fill
                packer.Add( 0xFFFFFFFFu, 12 );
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

            Inlet.UnpackFrom( unpacker );

            Voltage.UnpackFrom( unpacker );

            Current.UnpackFrom( unpacker );

            Power.UnpackFrom( unpacker );

            // 12 bit fill
            unpacker.Skip(12);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Inlet):
                    value = this.Inlet;
                    break;
                case nameof(this.Voltage):
                    value = this.Voltage;
                    break;
                case nameof(this.Current):
                    value = this.Current;
                    break;
                case nameof(this.Power):
                    value = this.Power;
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
                    this.Inlet = (HamJet.Types.XCTypes.ShoreChargingInlet)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Voltage = (HamJet.Types.XCTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Current = (HamJet.Types.XCTypes.CurrentBipolarUltraHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Power = (HamJet.Types.XCTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the temperature state of a Shore Charging Inlet within an electrical system.: 0xff57
    //////////////////////////////////////////////////////////////////////////////
    public class ShoreChargingInletTemperatureStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ShoreChargingInlet Inlet = new HamJet.Types.XCTypes.ShoreChargingInlet();
        public HamJet.Types.XCTypes.Temperature HighSideInletTemperature = new HamJet.Types.XCTypes.Temperature();
        public HamJet.Types.XCTypes.Temperature LowSideInletTemperature = new HamJet.Types.XCTypes.Temperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata InletMetadata = new FieldMetadata(nameof(Inlet), 1, 1, 4, typeof(HamJet.Types.XCTypes.ShoreChargingInlet));
        public static FieldMetadata HighSideInletTemperatureMetadata = new FieldMetadata(nameof(HighSideInletTemperature), 2, 1, 8, typeof(HamJet.Types.XCTypes.Temperature));
        public static FieldMetadata LowSideInletTemperatureMetadata = new FieldMetadata(nameof(LowSideInletTemperature), 3, 1, 8, typeof(HamJet.Types.XCTypes.Temperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            InletMetadata,
            HighSideInletTemperatureMetadata,
            LowSideInletTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public ShoreChargingInletTemperatureStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ShoreChargingInletTemperatureStatus(HamJet.Types.XCTypes.ShoreChargingInlet inlet, HamJet.Types.XCTypes.Temperature highsideinlettemperature, HamJet.Types.XCTypes.Temperature lowsideinlettemperature)
        {
            
            this.Inlet = inlet;
            this.HighSideInletTemperature = highsideinlettemperature;
            this.LowSideInletTemperature = lowsideinlettemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Inlet=" + Inlet.ToString()
                     + " " +
                    "HighSideInletTemperature=" + HighSideInletTemperature.ToString()
                     + " " +
                    "LowSideInletTemperature=" + LowSideInletTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNShoreChargingInletTemperatureStatus; }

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

                Inlet.PackInto( packer );

                HighSideInletTemperature.PackInto( packer );

                LowSideInletTemperature.PackInto( packer );

                // 44 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 44 );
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

            Inlet.UnpackFrom( unpacker );

            HighSideInletTemperature.UnpackFrom( unpacker );

            LowSideInletTemperature.UnpackFrom( unpacker );

            // 44 bit fill
            unpacker.Skip(44);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Inlet):
                    value = this.Inlet;
                    break;
                case nameof(this.HighSideInletTemperature):
                    value = this.HighSideInletTemperature;
                    break;
                case nameof(this.LowSideInletTemperature):
                    value = this.LowSideInletTemperature;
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
                    this.Inlet = (HamJet.Types.XCTypes.ShoreChargingInlet)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HighSideInletTemperature = (HamJet.Types.XCTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.LowSideInletTemperature = (HamJet.Types.XCTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the operational status of an Electric Converter within an electrical system.
    //  An Electric Converter generically refers to a variety of devices.
    //  The specific function is identified in the Function field.: 0xff58
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricConverterStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ElectricConverterFunction Function = new HamJet.Types.XCTypes.ElectricConverterFunction();
        public byte FunctionInstance = new byte();
        public HamJet.Types.XCTypes.ElectricConverter Converter = new HamJet.Types.XCTypes.ElectricConverter();
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public bool HasFault = new bool();
        public bool InLocal = new bool();
        public HamJet.Types.XCTypes.Discrete DisconnectorState = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete FuseState = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.MonitoredTemperature JunctionTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature BaseplateTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata FunctionMetadata = new FieldMetadata(nameof(Function), 1, 1, 4, typeof(HamJet.Types.XCTypes.ElectricConverterFunction));
        public static FieldMetadata FunctionInstanceMetadata = new FieldMetadata(nameof(FunctionInstance), 2, 1, 4, typeof(byte));
        public static FieldMetadata ConverterMetadata = new FieldMetadata(nameof(Converter), 3, 1, 4, typeof(HamJet.Types.XCTypes.ElectricConverter));
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 4, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 5, 1, 1, typeof(bool));
        public static FieldMetadata InLocalMetadata = new FieldMetadata(nameof(InLocal), 6, 1, 1, typeof(bool));
        public static FieldMetadata DisconnectorStateMetadata = new FieldMetadata(nameof(DisconnectorState), 7, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata FuseStateMetadata = new FieldMetadata(nameof(FuseState), 8, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata JunctionTemperatureMetadata = new FieldMetadata(nameof(JunctionTemperature), 9, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata BaseplateTemperatureMetadata = new FieldMetadata(nameof(BaseplateTemperature), 10, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            FunctionMetadata,
            FunctionInstanceMetadata,
            ConverterMetadata,
            StatusMetadata,
            HasFaultMetadata,
            InLocalMetadata,
            DisconnectorStateMetadata,
            FuseStateMetadata,
            JunctionTemperatureMetadata,
            BaseplateTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricConverterStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricConverterStatus(HamJet.Types.XCTypes.ElectricConverterFunction function, byte functioninstance, HamJet.Types.XCTypes.ElectricConverter converter, HamJet.Types.XCTypes.OperationalStatus status, bool hasfault, bool inlocal, HamJet.Types.XCTypes.Discrete disconnectorstate, HamJet.Types.XCTypes.Discrete fusestate, HamJet.Types.XCTypes.MonitoredTemperature junctiontemperature, HamJet.Types.XCTypes.MonitoredTemperature baseplatetemperature)
        {
            
            this.Function = function;
            this.FunctionInstance = functioninstance;
            this.Converter = converter;
            this.Status = status;
            this.HasFault = hasfault;
            this.InLocal = inlocal;
            this.DisconnectorState = disconnectorstate;
            this.FuseState = fusestate;
            this.JunctionTemperature = junctiontemperature;
            this.BaseplateTemperature = baseplatetemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Function=" + Function.ToString()
                     + " " +
                    "FunctionInstance=" + FunctionInstance.ToString()
                     + " " +
                    "Converter=" + Converter.ToString()
                     + " " +
                    "Status=" + Status.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "InLocal=" + InLocal.ToString()
                     + " " +
                    "DisconnectorState=" + DisconnectorState.ToString()
                     + " " +
                    "FuseState=" + FuseState.ToString()
                     + " " +
                    "JunctionTemperature=" + JunctionTemperature.ToString()
                     + " " +
                    "BaseplateTemperature=" + BaseplateTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricConverterStatus; }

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

                Function.PackInto( packer );

                FunctionInstance.PackInto( 4, packer );

                Converter.PackInto( packer );

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                InLocal.PackInto( 1, packer );

                DisconnectorState.PackInto( packer );

                FuseState.PackInto( packer );

                JunctionTemperature.PackInto( packer );

                BaseplateTemperature.PackInto( packer );

                // 22 bit fill
                packer.Add( 0xFFFFFFFFu, 22 );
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

            Function.UnpackFrom( unpacker );

            FunctionInstance.UnpackFrom( 4, unpacker );

            Converter.UnpackFrom( unpacker );

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            InLocal.UnpackFrom( 1, unpacker );

            DisconnectorState.UnpackFrom( unpacker );

            FuseState.UnpackFrom( unpacker );

            JunctionTemperature.UnpackFrom( unpacker );

            BaseplateTemperature.UnpackFrom( unpacker );

            // 22 bit fill
            unpacker.Skip(22);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Function):
                    value = this.Function;
                    break;
                case nameof(this.FunctionInstance):
                    value = this.FunctionInstance;
                    break;
                case nameof(this.Converter):
                    value = this.Converter;
                    break;
                case nameof(this.Status):
                    value = this.Status;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.InLocal):
                    value = this.InLocal;
                    break;
                case nameof(this.DisconnectorState):
                    value = this.DisconnectorState;
                    break;
                case nameof(this.FuseState):
                    value = this.FuseState;
                    break;
                case nameof(this.JunctionTemperature):
                    value = this.JunctionTemperature;
                    break;
                case nameof(this.BaseplateTemperature):
                    value = this.BaseplateTemperature;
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
                    this.Function = (HamJet.Types.XCTypes.ElectricConverterFunction)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.FunctionInstance = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Converter = (HamJet.Types.XCTypes.ElectricConverter)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.InLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.DisconnectorState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.FuseState = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.JunctionTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.BaseplateTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the overall status of the Electrical System.: 0xff59
    //////////////////////////////////////////////////////////////////////////////
    public class HighVoltagePowerSystemStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ElectricalSystemStartStopStatus StartStopStatus = HamJet.Types.XCTypes.ElectricalSystemStartStopStatus.NotFitted;
        public HamJet.Types.XCTypes.ElectricalSystemPowerMode PowerMode = new HamJet.Types.XCTypes.ElectricalSystemPowerMode();
        public bool ResetIsRequired = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StartStopStatusMetadata = new FieldMetadata(nameof(StartStopStatus), 1, 1, 4, typeof(HamJet.Types.XCTypes.ElectricalSystemStartStopStatus));
        public static FieldMetadata PowerModeMetadata = new FieldMetadata(nameof(PowerMode), 2, 1, 4, typeof(HamJet.Types.XCTypes.ElectricalSystemPowerMode));
        public static FieldMetadata ResetIsRequiredMetadata = new FieldMetadata(nameof(ResetIsRequired), 3, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StartStopStatusMetadata,
            PowerModeMetadata,
            ResetIsRequiredMetadata,
        };


        /// Create a new, unfilled parameter group
        public HighVoltagePowerSystemStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HighVoltagePowerSystemStatus(HamJet.Types.XCTypes.ElectricalSystemStartStopStatus startstopstatus, HamJet.Types.XCTypes.ElectricalSystemPowerMode powermode, bool resetisrequired)
        {
            
            this.StartStopStatus = startstopstatus;
            this.PowerMode = powermode;
            this.ResetIsRequired = resetisrequired;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "StartStopStatus=" + StartStopStatus.ToString()
                     + " " +
                    "PowerMode=" + PowerMode.ToString()
                     + " " +
                    "ResetIsRequired=" + ResetIsRequired.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHighVoltagePowerSystemStatus; }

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

                StartStopStatus.PackInto( packer );

                PowerMode.PackInto( packer );

                ResetIsRequired.PackInto( 1, packer );

                // 55 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 55 );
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

            StartStopStatus.UnpackFrom( unpacker );

            PowerMode.UnpackFrom( unpacker );

            ResetIsRequired.UnpackFrom( 1, unpacker );

            // 55 bit fill
            unpacker.Skip(55);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.StartStopStatus):
                    value = this.StartStopStatus;
                    break;
                case nameof(this.PowerMode):
                    value = this.PowerMode;
                    break;
                case nameof(this.ResetIsRequired):
                    value = this.ResetIsRequired;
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
                    this.StartStopStatus = (HamJet.Types.XCTypes.ElectricalSystemStartStopStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.PowerMode = (HamJet.Types.XCTypes.ElectricalSystemPowerMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ResetIsRequired = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the Demand (control set point) values provided to the powertrain's control system.: 0xff5a
    //////////////////////////////////////////////////////////////////////////////
    public class HybridPowertrainDemand : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.RPM PropulsionLineRPM = new HamJet.Types.XCTypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata PropulsionLineRPMMetadata = new FieldMetadata(nameof(PropulsionLineRPM), 1, 1, 16, typeof(HamJet.Types.XCTypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            PropulsionLineRPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public HybridPowertrainDemand()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HybridPowertrainDemand(HamJet.Types.XCTypes.RPM propulsionlinerpm)
        {
            
            this.PropulsionLineRPM = propulsionlinerpm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "PropulsionLineRPM=" + PropulsionLineRPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHybridPowertrainDemand; }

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

                PropulsionLineRPM.PackInto( packer );

                // 48 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 48 );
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

            PropulsionLineRPM.UnpackFrom( unpacker );

            // 48 bit fill
            unpacker.Skip(48);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.PropulsionLineRPM):
                    value = this.PropulsionLineRPM;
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
                    this.PropulsionLineRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the state of a Hybrid Powertrain.: 0xff5b
    //////////////////////////////////////////////////////////////////////////////
    public class HybridPowertrainStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ElectricPropulsionStatus ElectricPropulsionStatus = new HamJet.Types.XCTypes.ElectricPropulsionStatus();
        public bool ElectricPropulsionHasFault = new bool();
        public bool ElectricPropulsionInLocal = new bool();
        public HamJet.Types.XCTypes.RPMBipolar PropulsionLineRPM = new HamJet.Types.XCTypes.RPMBipolar();
        public HamJet.Types.XCTypes.PropulsionLinePowerMode PowerMode = new HamJet.Types.XCTypes.PropulsionLinePowerMode();
        public HamJet.Types.XCTypes.TransmissionGear ShaftEngagement = new HamJet.Types.XCTypes.TransmissionGear();
        public HamJet.Types.XCTypes.Discrete ZeroThrustElectricStopStatus = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.TimeIntervalShort ZeroThrustElectricStopTimeout = new HamJet.Types.XCTypes.TimeIntervalShort();
        public HamJet.Types.XCTypes.TimeIntervalShort EngineStopTimeout = new HamJet.Types.XCTypes.TimeIntervalShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ElectricPropulsionStatusMetadata = new FieldMetadata(nameof(ElectricPropulsionStatus), 1, 1, 4, typeof(HamJet.Types.XCTypes.ElectricPropulsionStatus));
        public static FieldMetadata ElectricPropulsionHasFaultMetadata = new FieldMetadata(nameof(ElectricPropulsionHasFault), 2, 1, 1, typeof(bool));
        public static FieldMetadata ElectricPropulsionInLocalMetadata = new FieldMetadata(nameof(ElectricPropulsionInLocal), 3, 1, 1, typeof(bool));
        public static FieldMetadata PropulsionLineRPMMetadata = new FieldMetadata(nameof(PropulsionLineRPM), 4, 1, 16, typeof(HamJet.Types.XCTypes.RPMBipolar));
        public static FieldMetadata PowerModeMetadata = new FieldMetadata(nameof(PowerMode), 5, 1, 4, typeof(HamJet.Types.XCTypes.PropulsionLinePowerMode));
        public static FieldMetadata ShaftEngagementMetadata = new FieldMetadata(nameof(ShaftEngagement), 6, 1, 4, typeof(HamJet.Types.XCTypes.TransmissionGear));
        public static FieldMetadata ZeroThrustElectricStopStatusMetadata = new FieldMetadata(nameof(ZeroThrustElectricStopStatus), 7, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata ZeroThrustElectricStopTimeoutMetadata = new FieldMetadata(nameof(ZeroThrustElectricStopTimeout), 8, 1, 8, typeof(HamJet.Types.XCTypes.TimeIntervalShort));
        public static FieldMetadata EngineStopTimeoutMetadata = new FieldMetadata(nameof(EngineStopTimeout), 9, 1, 8, typeof(HamJet.Types.XCTypes.TimeIntervalShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ElectricPropulsionStatusMetadata,
            ElectricPropulsionHasFaultMetadata,
            ElectricPropulsionInLocalMetadata,
            PropulsionLineRPMMetadata,
            PowerModeMetadata,
            ShaftEngagementMetadata,
            ZeroThrustElectricStopStatusMetadata,
            ZeroThrustElectricStopTimeoutMetadata,
            EngineStopTimeoutMetadata,
        };


        /// Create a new, unfilled parameter group
        public HybridPowertrainStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HybridPowertrainStatus(HamJet.Types.XCTypes.ElectricPropulsionStatus electricpropulsionstatus, bool electricpropulsionhasfault, bool electricpropulsioninlocal, HamJet.Types.XCTypes.RPMBipolar propulsionlinerpm, HamJet.Types.XCTypes.PropulsionLinePowerMode powermode, HamJet.Types.XCTypes.TransmissionGear shaftengagement, HamJet.Types.XCTypes.Discrete zerothrustelectricstopstatus, HamJet.Types.XCTypes.TimeIntervalShort zerothrustelectricstoptimeout, HamJet.Types.XCTypes.TimeIntervalShort enginestoptimeout)
        {
            
            this.ElectricPropulsionStatus = electricpropulsionstatus;
            this.ElectricPropulsionHasFault = electricpropulsionhasfault;
            this.ElectricPropulsionInLocal = electricpropulsioninlocal;
            this.PropulsionLineRPM = propulsionlinerpm;
            this.PowerMode = powermode;
            this.ShaftEngagement = shaftengagement;
            this.ZeroThrustElectricStopStatus = zerothrustelectricstopstatus;
            this.ZeroThrustElectricStopTimeout = zerothrustelectricstoptimeout;
            this.EngineStopTimeout = enginestoptimeout;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ElectricPropulsionStatus=" + ElectricPropulsionStatus.ToString()
                     + " " +
                    "ElectricPropulsionHasFault=" + ElectricPropulsionHasFault.ToString()
                     + " " +
                    "ElectricPropulsionInLocal=" + ElectricPropulsionInLocal.ToString()
                     + " " +
                    "PropulsionLineRPM=" + PropulsionLineRPM.ToString()
                     + " " +
                    "PowerMode=" + PowerMode.ToString()
                     + " " +
                    "ShaftEngagement=" + ShaftEngagement.ToString()
                     + " " +
                    "ZeroThrustElectricStopStatus=" + ZeroThrustElectricStopStatus.ToString()
                     + " " +
                    "ZeroThrustElectricStopTimeout=" + ZeroThrustElectricStopTimeout.ToString()
                     + " " +
                    "EngineStopTimeout=" + EngineStopTimeout.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHybridPowertrainStatus; }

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

                ElectricPropulsionStatus.PackInto( packer );

                ElectricPropulsionHasFault.PackInto( 1, packer );

                ElectricPropulsionInLocal.PackInto( 1, packer );

                PropulsionLineRPM.PackInto( packer );

                PowerMode.PackInto( packer );

                ShaftEngagement.PackInto( packer );

                ZeroThrustElectricStopStatus.PackInto( packer );

                ZeroThrustElectricStopTimeout.PackInto( packer );

                EngineStopTimeout.PackInto( packer );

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

            ElectricPropulsionStatus.UnpackFrom( unpacker );

            ElectricPropulsionHasFault.UnpackFrom( 1, unpacker );

            ElectricPropulsionInLocal.UnpackFrom( 1, unpacker );

            PropulsionLineRPM.UnpackFrom( unpacker );

            PowerMode.UnpackFrom( unpacker );

            ShaftEngagement.UnpackFrom( unpacker );

            ZeroThrustElectricStopStatus.UnpackFrom( unpacker );

            ZeroThrustElectricStopTimeout.UnpackFrom( unpacker );

            EngineStopTimeout.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ElectricPropulsionStatus):
                    value = this.ElectricPropulsionStatus;
                    break;
                case nameof(this.ElectricPropulsionHasFault):
                    value = this.ElectricPropulsionHasFault;
                    break;
                case nameof(this.ElectricPropulsionInLocal):
                    value = this.ElectricPropulsionInLocal;
                    break;
                case nameof(this.PropulsionLineRPM):
                    value = this.PropulsionLineRPM;
                    break;
                case nameof(this.PowerMode):
                    value = this.PowerMode;
                    break;
                case nameof(this.ShaftEngagement):
                    value = this.ShaftEngagement;
                    break;
                case nameof(this.ZeroThrustElectricStopStatus):
                    value = this.ZeroThrustElectricStopStatus;
                    break;
                case nameof(this.ZeroThrustElectricStopTimeout):
                    value = this.ZeroThrustElectricStopTimeout;
                    break;
                case nameof(this.EngineStopTimeout):
                    value = this.EngineStopTimeout;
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
                    this.ElectricPropulsionStatus = (HamJet.Types.XCTypes.ElectricPropulsionStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.ElectricPropulsionHasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.ElectricPropulsionInLocal = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.PropulsionLineRPM = (HamJet.Types.XCTypes.RPMBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.PowerMode = (HamJet.Types.XCTypes.PropulsionLinePowerMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.ShaftEngagement = (HamJet.Types.XCTypes.TransmissionGear)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.ZeroThrustElectricStopStatus = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.ZeroThrustElectricStopTimeout = (HamJet.Types.XCTypes.TimeIntervalShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.EngineStopTimeout = (HamJet.Types.XCTypes.TimeIntervalShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the maximum available RPM value for each Propulsion-Line mode.
    //  Modes that are not available will be set to NotFitted.: 0xff5c
    //////////////////////////////////////////////////////////////////////////////
    public class HybridPowertrainModeLimits : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.RPM MaximumElectricRPM = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.RPM MaximumDieselRPM = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.RPM MaximumGenerationRPM = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.RPM MaximumBoostRPM = new HamJet.Types.XCTypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata MaximumElectricRPMMetadata = new FieldMetadata(nameof(MaximumElectricRPM), 1, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata MaximumDieselRPMMetadata = new FieldMetadata(nameof(MaximumDieselRPM), 2, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata MaximumGenerationRPMMetadata = new FieldMetadata(nameof(MaximumGenerationRPM), 3, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata MaximumBoostRPMMetadata = new FieldMetadata(nameof(MaximumBoostRPM), 4, 1, 16, typeof(HamJet.Types.XCTypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            MaximumElectricRPMMetadata,
            MaximumDieselRPMMetadata,
            MaximumGenerationRPMMetadata,
            MaximumBoostRPMMetadata,
        };


        /// Create a new, unfilled parameter group
        public HybridPowertrainModeLimits()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HybridPowertrainModeLimits(HamJet.Types.XCTypes.RPM maximumelectricrpm, HamJet.Types.XCTypes.RPM maximumdieselrpm, HamJet.Types.XCTypes.RPM maximumgenerationrpm, HamJet.Types.XCTypes.RPM maximumboostrpm)
        {
            
            this.MaximumElectricRPM = maximumelectricrpm;
            this.MaximumDieselRPM = maximumdieselrpm;
            this.MaximumGenerationRPM = maximumgenerationrpm;
            this.MaximumBoostRPM = maximumboostrpm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "MaximumElectricRPM=" + MaximumElectricRPM.ToString()
                     + " " +
                    "MaximumDieselRPM=" + MaximumDieselRPM.ToString()
                     + " " +
                    "MaximumGenerationRPM=" + MaximumGenerationRPM.ToString()
                     + " " +
                    "MaximumBoostRPM=" + MaximumBoostRPM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHybridPowertrainModeLimits; }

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

                MaximumElectricRPM.PackInto( packer );

                MaximumDieselRPM.PackInto( packer );

                MaximumGenerationRPM.PackInto( packer );

                MaximumBoostRPM.PackInto( packer );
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

            MaximumElectricRPM.UnpackFrom( unpacker );

            MaximumDieselRPM.UnpackFrom( unpacker );

            MaximumGenerationRPM.UnpackFrom( unpacker );

            MaximumBoostRPM.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.MaximumElectricRPM):
                    value = this.MaximumElectricRPM;
                    break;
                case nameof(this.MaximumDieselRPM):
                    value = this.MaximumDieselRPM;
                    break;
                case nameof(this.MaximumGenerationRPM):
                    value = this.MaximumGenerationRPM;
                    break;
                case nameof(this.MaximumBoostRPM):
                    value = this.MaximumBoostRPM;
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
                    this.MaximumElectricRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.MaximumDieselRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MaximumGenerationRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MaximumBoostRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the overall RPM limits of the Propulsion-Line.: 0xff5d
    //////////////////////////////////////////////////////////////////////////////
    public class HybridPowertrainLimits : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.RPM IdleRPM = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.RPM MaximumRPM = new HamJet.Types.XCTypes.RPM();
        public HamJet.Types.XCTypes.RPM MaximumGenerationPowerPoint = new HamJet.Types.XCTypes.RPM();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata IdleRPMMetadata = new FieldMetadata(nameof(IdleRPM), 1, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata MaximumRPMMetadata = new FieldMetadata(nameof(MaximumRPM), 2, 1, 16, typeof(HamJet.Types.XCTypes.RPM));
        public static FieldMetadata MaximumGenerationPowerPointMetadata = new FieldMetadata(nameof(MaximumGenerationPowerPoint), 3, 1, 16, typeof(HamJet.Types.XCTypes.RPM));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            IdleRPMMetadata,
            MaximumRPMMetadata,
            MaximumGenerationPowerPointMetadata,
        };


        /// Create a new, unfilled parameter group
        public HybridPowertrainLimits()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public HybridPowertrainLimits(HamJet.Types.XCTypes.RPM idlerpm, HamJet.Types.XCTypes.RPM maximumrpm, HamJet.Types.XCTypes.RPM maximumgenerationpowerpoint)
        {
            
            this.IdleRPM = idlerpm;
            this.MaximumRPM = maximumrpm;
            this.MaximumGenerationPowerPoint = maximumgenerationpowerpoint;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "IdleRPM=" + IdleRPM.ToString()
                     + " " +
                    "MaximumRPM=" + MaximumRPM.ToString()
                     + " " +
                    "MaximumGenerationPowerPoint=" + MaximumGenerationPowerPoint.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNHybridPowertrainLimits; }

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

                IdleRPM.PackInto( packer );

                MaximumRPM.PackInto( packer );

                MaximumGenerationPowerPoint.PackInto( packer );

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

            IdleRPM.UnpackFrom( unpacker );

            MaximumRPM.UnpackFrom( unpacker );

            MaximumGenerationPowerPoint.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.IdleRPM):
                    value = this.IdleRPM;
                    break;
                case nameof(this.MaximumRPM):
                    value = this.MaximumRPM;
                    break;
                case nameof(this.MaximumGenerationPowerPoint):
                    value = this.MaximumGenerationPowerPoint;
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
                    this.IdleRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.MaximumRPM = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.MaximumGenerationPowerPoint = (HamJet.Types.XCTypes.RPM)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the operational status of a Propulsion-Line's Electric Machine. Also reports its fault status and load percentage.: 0xff5e
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.OperationalStatus Status = new HamJet.Types.XCTypes.OperationalStatus();
        public bool HasFault = new bool();
        public HamJet.Types.XCTypes.MonitoredPercentageShort LoadPercentage = new HamJet.Types.XCTypes.MonitoredPercentageShort();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StatusMetadata = new FieldMetadata(nameof(Status), 1, 1, 4, typeof(HamJet.Types.XCTypes.OperationalStatus));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 2, 1, 1, typeof(bool));
        public static FieldMetadata LoadPercentageMetadata = new FieldMetadata(nameof(LoadPercentage), 3, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredPercentageShort));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StatusMetadata,
            HasFaultMetadata,
            LoadPercentageMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineStatus(HamJet.Types.XCTypes.OperationalStatus status, bool hasfault, HamJet.Types.XCTypes.MonitoredPercentageShort loadpercentage)
        {
            
            this.Status = status;
            this.HasFault = hasfault;
            this.LoadPercentage = loadpercentage;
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
                     + " " +
                    "HasFault=" + HasFault.ToString()
                     + " " +
                    "LoadPercentage=" + LoadPercentage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricMachineStatus; }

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

                Status.PackInto( packer );

                HasFault.PackInto( 1, packer );

                LoadPercentage.PackInto( packer );

                // 49 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 49 );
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

            Status.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            LoadPercentage.UnpackFrom( unpacker );

            // 49 bit fill
            unpacker.Skip(49);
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
                case nameof(this.HasFault):
                    value = this.HasFault;
                    break;
                case nameof(this.LoadPercentage):
                    value = this.LoadPercentage;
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
                    this.Status = (HamJet.Types.XCTypes.OperationalStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.LoadPercentage = (HamJet.Types.XCTypes.MonitoredPercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the temperature of a Propulsion-Line's Electric Machine. Includes winding and bearing temperatures.
    //  An Electric Machine typically contains 3 physical windings, named U, V, and W. And it typically
    //  has two bearings, named D (drive) and N (neutral).: 0xff5f
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricMachineTemperatures : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.MonitoredTemperature UWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature VWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature WWindingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature DBearingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature NBearingTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata UWindingTemperatureMetadata = new FieldMetadata(nameof(UWindingTemperature), 1, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata VWindingTemperatureMetadata = new FieldMetadata(nameof(VWindingTemperature), 2, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata WWindingTemperatureMetadata = new FieldMetadata(nameof(WWindingTemperature), 3, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata DBearingTemperatureMetadata = new FieldMetadata(nameof(DBearingTemperature), 4, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata NBearingTemperatureMetadata = new FieldMetadata(nameof(NBearingTemperature), 5, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            UWindingTemperatureMetadata,
            VWindingTemperatureMetadata,
            WWindingTemperatureMetadata,
            DBearingTemperatureMetadata,
            NBearingTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricMachineTemperatures()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricMachineTemperatures(HamJet.Types.XCTypes.MonitoredTemperature uwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature vwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature wwindingtemperature, HamJet.Types.XCTypes.MonitoredTemperature dbearingtemperature, HamJet.Types.XCTypes.MonitoredTemperature nbearingtemperature)
        {
            
            this.UWindingTemperature = uwindingtemperature;
            this.VWindingTemperature = vwindingtemperature;
            this.WWindingTemperature = wwindingtemperature;
            this.DBearingTemperature = dbearingtemperature;
            this.NBearingTemperature = nbearingtemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "UWindingTemperature=" + UWindingTemperature.ToString()
                     + " " +
                    "VWindingTemperature=" + VWindingTemperature.ToString()
                     + " " +
                    "WWindingTemperature=" + WWindingTemperature.ToString()
                     + " " +
                    "DBearingTemperature=" + DBearingTemperature.ToString()
                     + " " +
                    "NBearingTemperature=" + NBearingTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricMachineTemperatures; }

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

                UWindingTemperature.PackInto( packer );

                VWindingTemperature.PackInto( packer );

                WWindingTemperature.PackInto( packer );

                DBearingTemperature.PackInto( packer );

                NBearingTemperature.PackInto( packer );

                // 14 bit fill
                packer.Add( 0xFFFFFFFFu, 14 );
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

            UWindingTemperature.UnpackFrom( unpacker );

            VWindingTemperature.UnpackFrom( unpacker );

            WWindingTemperature.UnpackFrom( unpacker );

            DBearingTemperature.UnpackFrom( unpacker );

            NBearingTemperature.UnpackFrom( unpacker );

            // 14 bit fill
            unpacker.Skip(14);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.UWindingTemperature):
                    value = this.UWindingTemperature;
                    break;
                case nameof(this.VWindingTemperature):
                    value = this.VWindingTemperature;
                    break;
                case nameof(this.WWindingTemperature):
                    value = this.WWindingTemperature;
                    break;
                case nameof(this.DBearingTemperature):
                    value = this.DBearingTemperature;
                    break;
                case nameof(this.NBearingTemperature):
                    value = this.NBearingTemperature;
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
                    this.UWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.WWindingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.DBearingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.NBearingTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the vessel's estimated remaining range in distance and time.: 0xff60
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricRangeFeedback : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.RangeDistance DistanceRemaining = new HamJet.Types.XCTypes.RangeDistance();
        public HamJet.Types.XCTypes.RangeTime TimeRemaining = new HamJet.Types.XCTypes.RangeTime();
        public HamJet.Types.XCTypes.RangeTime TimeToFullCharge = new HamJet.Types.XCTypes.RangeTime();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata DistanceRemainingMetadata = new FieldMetadata(nameof(DistanceRemaining), 1, 1, 16, typeof(HamJet.Types.XCTypes.RangeDistance));
        public static FieldMetadata TimeRemainingMetadata = new FieldMetadata(nameof(TimeRemaining), 2, 1, 16, typeof(HamJet.Types.XCTypes.RangeTime));
        public static FieldMetadata TimeToFullChargeMetadata = new FieldMetadata(nameof(TimeToFullCharge), 3, 1, 16, typeof(HamJet.Types.XCTypes.RangeTime));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            DistanceRemainingMetadata,
            TimeRemainingMetadata,
            TimeToFullChargeMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricRangeFeedback()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public ElectricRangeFeedback(HamJet.Types.XCTypes.RangeDistance distanceremaining, HamJet.Types.XCTypes.RangeTime timeremaining, HamJet.Types.XCTypes.RangeTime timetofullcharge)
        {
            
            this.DistanceRemaining = distanceremaining;
            this.TimeRemaining = timeremaining;
            this.TimeToFullCharge = timetofullcharge;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "DistanceRemaining=" + DistanceRemaining.ToString()
                     + " " +
                    "TimeRemaining=" + TimeRemaining.ToString()
                     + " " +
                    "TimeToFullCharge=" + TimeToFullCharge.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricRangeFeedback; }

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

                DistanceRemaining.PackInto( packer );

                TimeRemaining.PackInto( packer );

                TimeToFullCharge.PackInto( packer );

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

            DistanceRemaining.UnpackFrom( unpacker );

            TimeRemaining.UnpackFrom( unpacker );

            TimeToFullCharge.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.DistanceRemaining):
                    value = this.DistanceRemaining;
                    break;
                case nameof(this.TimeRemaining):
                    value = this.TimeRemaining;
                    break;
                case nameof(this.TimeToFullCharge):
                    value = this.TimeToFullCharge;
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
                    this.DistanceRemaining = (HamJet.Types.XCTypes.RangeDistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.TimeRemaining = (HamJet.Types.XCTypes.RangeTime)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.TimeToFullCharge = (HamJet.Types.XCTypes.RangeTime)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Vessel power mode and mode availability information for Electric and Hybrid vessels.: 0xff61
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricAndHybridVesselStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.VesselPowerMode VesselPowerMode = new HamJet.Types.XCTypes.VesselPowerMode();
        public bool HybridAutomaticIsAvailable = new bool();
        public bool HybridElectricIsAvailable = new bool();
        public bool HybridBoostIsAvailable = new bool();
        public bool HybridDieselIsAvailable = new bool();
        public bool HybridGenerationIsAvailable = new bool();
        public bool ShoreChargingStartIsAvailable = new bool();
        public bool ShoreChargingStopIsAvailable = new bool();
        public bool[] ElectricalSystemStopIsAvailable = new bool[2] ;
        public bool[] ElectricalSystemSwitchboardStartIsAvailable = new bool[2] ;
        public bool[] ElectricalSystemGensetStartIsAvailable = new bool[2] ;
        public bool[] BeginGensetWarmUpIsAvailable = new bool[2] ;
        public bool[] CancelGensetWarmUpIsAvailable = new bool[2] ;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VesselPowerModeMetadata = new FieldMetadata(nameof(VesselPowerMode), 1, 1, 4, typeof(HamJet.Types.XCTypes.VesselPowerMode));
        public static FieldMetadata HybridAutomaticIsAvailableMetadata = new FieldMetadata(nameof(HybridAutomaticIsAvailable), 2, 1, 1, typeof(bool));
        public static FieldMetadata HybridElectricIsAvailableMetadata = new FieldMetadata(nameof(HybridElectricIsAvailable), 3, 1, 1, typeof(bool));
        public static FieldMetadata HybridBoostIsAvailableMetadata = new FieldMetadata(nameof(HybridBoostIsAvailable), 4, 1, 1, typeof(bool));
        public static FieldMetadata HybridDieselIsAvailableMetadata = new FieldMetadata(nameof(HybridDieselIsAvailable), 5, 1, 1, typeof(bool));
        public static FieldMetadata HybridGenerationIsAvailableMetadata = new FieldMetadata(nameof(HybridGenerationIsAvailable), 6, 1, 1, typeof(bool));
        public static FieldMetadata ShoreChargingStartIsAvailableMetadata = new FieldMetadata(nameof(ShoreChargingStartIsAvailable), 7, 1, 1, typeof(bool));
        public static FieldMetadata ShoreChargingStopIsAvailableMetadata = new FieldMetadata(nameof(ShoreChargingStopIsAvailable), 8, 1, 1, typeof(bool));
        public static FieldMetadata ElectricalSystemStopIsAvailableMetadata = new FieldMetadata(nameof(ElectricalSystemStopIsAvailable), 9, 2, 1, typeof(bool[]));
        public static FieldMetadata ElectricalSystemSwitchboardStartIsAvailableMetadata = new FieldMetadata(nameof(ElectricalSystemSwitchboardStartIsAvailable), 10, 2, 1, typeof(bool[]));
        public static FieldMetadata ElectricalSystemGensetStartIsAvailableMetadata = new FieldMetadata(nameof(ElectricalSystemGensetStartIsAvailable), 11, 2, 1, typeof(bool[]));
        public static FieldMetadata BeginGensetWarmUpIsAvailableMetadata = new FieldMetadata(nameof(BeginGensetWarmUpIsAvailable), 12, 2, 1, typeof(bool[]));
        public static FieldMetadata CancelGensetWarmUpIsAvailableMetadata = new FieldMetadata(nameof(CancelGensetWarmUpIsAvailable), 13, 2, 1, typeof(bool[]));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VesselPowerModeMetadata,
            HybridAutomaticIsAvailableMetadata,
            HybridElectricIsAvailableMetadata,
            HybridBoostIsAvailableMetadata,
            HybridDieselIsAvailableMetadata,
            HybridGenerationIsAvailableMetadata,
            ShoreChargingStartIsAvailableMetadata,
            ShoreChargingStopIsAvailableMetadata,
            ElectricalSystemStopIsAvailableMetadata,
            ElectricalSystemSwitchboardStartIsAvailableMetadata,
            ElectricalSystemGensetStartIsAvailableMetadata,
            BeginGensetWarmUpIsAvailableMetadata,
            CancelGensetWarmUpIsAvailableMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricAndHybridVesselStatus()
        {
            
        for (uint i=0; i< 2; i++)
        {
            ElectricalSystemStopIsAvailable[i] = new bool();
        }
        for (uint i=0; i< 2; i++)
        {
            ElectricalSystemSwitchboardStartIsAvailable[i] = new bool();
        }
        for (uint i=0; i< 2; i++)
        {
            ElectricalSystemGensetStartIsAvailable[i] = new bool();
        }
        for (uint i=0; i< 2; i++)
        {
            BeginGensetWarmUpIsAvailable[i] = new bool();
        }
        for (uint i=0; i< 2; i++)
        {
            CancelGensetWarmUpIsAvailable[i] = new bool();
        }
        }
        /// Create a new parameter group filled with the given values
        public ElectricAndHybridVesselStatus(HamJet.Types.XCTypes.VesselPowerMode vesselpowermode, bool hybridautomaticisavailable, bool hybridelectricisavailable, bool hybridboostisavailable, bool hybriddieselisavailable, bool hybridgenerationisavailable, bool shorechargingstartisavailable, bool shorechargingstopisavailable, bool[] electricalsystemstopisavailable, uint numElectricalSystemStopIsAvailable, bool[] electricalsystemswitchboardstartisavailable, uint numElectricalSystemSwitchboardStartIsAvailable, bool[] electricalsystemgensetstartisavailable, uint numElectricalSystemGensetStartIsAvailable, bool[] begingensetwarmupisavailable, uint numBeginGensetWarmUpIsAvailable, bool[] cancelgensetwarmupisavailable, uint numCancelGensetWarmUpIsAvailable)
        {
            
            uint toCopy;
            this.VesselPowerMode = vesselpowermode;
            this.HybridAutomaticIsAvailable = hybridautomaticisavailable;
            this.HybridElectricIsAvailable = hybridelectricisavailable;
            this.HybridBoostIsAvailable = hybridboostisavailable;
            this.HybridDieselIsAvailable = hybriddieselisavailable;
            this.HybridGenerationIsAvailable = hybridgenerationisavailable;
            this.ShoreChargingStartIsAvailable = shorechargingstartisavailable;
            this.ShoreChargingStopIsAvailable = shorechargingstopisavailable;
            toCopy = numElectricalSystemStopIsAvailable;
            if (numElectricalSystemStopIsAvailable > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ElectricalSystemStopIsAvailable[i] = electricalsystemstopisavailable[i];
            }
            toCopy = numElectricalSystemSwitchboardStartIsAvailable;
            if (numElectricalSystemSwitchboardStartIsAvailable > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ElectricalSystemSwitchboardStartIsAvailable[i] = electricalsystemswitchboardstartisavailable[i];
            }
            toCopy = numElectricalSystemGensetStartIsAvailable;
            if (numElectricalSystemGensetStartIsAvailable > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ElectricalSystemGensetStartIsAvailable[i] = electricalsystemgensetstartisavailable[i];
            }
            toCopy = numBeginGensetWarmUpIsAvailable;
            if (numBeginGensetWarmUpIsAvailable > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.BeginGensetWarmUpIsAvailable[i] = begingensetwarmupisavailable[i];
            }
            toCopy = numCancelGensetWarmUpIsAvailable;
            if (numCancelGensetWarmUpIsAvailable > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.CancelGensetWarmUpIsAvailable[i] = cancelgensetwarmupisavailable[i];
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
                    "VesselPowerMode=" + VesselPowerMode.ToString()
                     + " " +
                    "HybridAutomaticIsAvailable=" + HybridAutomaticIsAvailable.ToString()
                     + " " +
                    "HybridElectricIsAvailable=" + HybridElectricIsAvailable.ToString()
                     + " " +
                    "HybridBoostIsAvailable=" + HybridBoostIsAvailable.ToString()
                     + " " +
                    "HybridDieselIsAvailable=" + HybridDieselIsAvailable.ToString()
                     + " " +
                    "HybridGenerationIsAvailable=" + HybridGenerationIsAvailable.ToString()
                     + " " +
                    "ShoreChargingStartIsAvailable=" + ShoreChargingStartIsAvailable.ToString()
                     + " " +
                    "ShoreChargingStopIsAvailable=" + ShoreChargingStopIsAvailable.ToString()
                     + " " +
                    "ElectricalSystemStopIsAvailable=" + "["+ElectricalSystemStopIsAvailable[0].ToString()+"]" + "["+ElectricalSystemStopIsAvailable[1].ToString()+"]"
                     + " " +
                    "ElectricalSystemSwitchboardStartIsAvailable=" + "["+ElectricalSystemSwitchboardStartIsAvailable[0].ToString()+"]" + "["+ElectricalSystemSwitchboardStartIsAvailable[1].ToString()+"]"
                     + " " +
                    "ElectricalSystemGensetStartIsAvailable=" + "["+ElectricalSystemGensetStartIsAvailable[0].ToString()+"]" + "["+ElectricalSystemGensetStartIsAvailable[1].ToString()+"]"
                     + " " +
                    "BeginGensetWarmUpIsAvailable=" + "["+BeginGensetWarmUpIsAvailable[0].ToString()+"]" + "["+BeginGensetWarmUpIsAvailable[1].ToString()+"]"
                     + " " +
                    "CancelGensetWarmUpIsAvailable=" + "["+CancelGensetWarmUpIsAvailable[0].ToString()+"]" + "["+CancelGensetWarmUpIsAvailable[1].ToString()+"]"
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricAndHybridVesselStatus; }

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

                VesselPowerMode.PackInto( packer );

                HybridAutomaticIsAvailable.PackInto( 1, packer );

                HybridElectricIsAvailable.PackInto( 1, packer );

                HybridBoostIsAvailable.PackInto( 1, packer );

                HybridDieselIsAvailable.PackInto( 1, packer );

                HybridGenerationIsAvailable.PackInto( 1, packer );

                ShoreChargingStartIsAvailable.PackInto( 1, packer );

                ShoreChargingStopIsAvailable.PackInto( 1, packer );

                for (uint i = 0; i < 2; i++)
                {
                    ElectricalSystemStopIsAvailable[i].PackInto( 1, packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    ElectricalSystemSwitchboardStartIsAvailable[i].PackInto( 1, packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    ElectricalSystemGensetStartIsAvailable[i].PackInto( 1, packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    BeginGensetWarmUpIsAvailable[i].PackInto( 1, packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    CancelGensetWarmUpIsAvailable[i].PackInto( 1, packer );
                }

                // 43 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 43 );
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

            VesselPowerMode.UnpackFrom( unpacker );

            HybridAutomaticIsAvailable.UnpackFrom( 1, unpacker );

            HybridElectricIsAvailable.UnpackFrom( 1, unpacker );

            HybridBoostIsAvailable.UnpackFrom( 1, unpacker );

            HybridDieselIsAvailable.UnpackFrom( 1, unpacker );

            HybridGenerationIsAvailable.UnpackFrom( 1, unpacker );

            ShoreChargingStartIsAvailable.UnpackFrom( 1, unpacker );

            ShoreChargingStopIsAvailable.UnpackFrom( 1, unpacker );

            for (uint i = 0; i < 2; i++)
            {
                ElectricalSystemStopIsAvailable[i].UnpackFrom( 1, unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                ElectricalSystemSwitchboardStartIsAvailable[i].UnpackFrom( 1, unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                ElectricalSystemGensetStartIsAvailable[i].UnpackFrom( 1, unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                BeginGensetWarmUpIsAvailable[i].UnpackFrom( 1, unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                CancelGensetWarmUpIsAvailable[i].UnpackFrom( 1, unpacker );
            }

            // 43 bit fill
            unpacker.Skip(43);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VesselPowerMode):
                    value = this.VesselPowerMode;
                    break;
                case nameof(this.HybridAutomaticIsAvailable):
                    value = this.HybridAutomaticIsAvailable;
                    break;
                case nameof(this.HybridElectricIsAvailable):
                    value = this.HybridElectricIsAvailable;
                    break;
                case nameof(this.HybridBoostIsAvailable):
                    value = this.HybridBoostIsAvailable;
                    break;
                case nameof(this.HybridDieselIsAvailable):
                    value = this.HybridDieselIsAvailable;
                    break;
                case nameof(this.HybridGenerationIsAvailable):
                    value = this.HybridGenerationIsAvailable;
                    break;
                case nameof(this.ShoreChargingStartIsAvailable):
                    value = this.ShoreChargingStartIsAvailable;
                    break;
                case nameof(this.ShoreChargingStopIsAvailable):
                    value = this.ShoreChargingStopIsAvailable;
                    break;
                case nameof(this.ElectricalSystemStopIsAvailable):
                    value = this.ElectricalSystemStopIsAvailable;
                    break;
                case nameof(this.ElectricalSystemSwitchboardStartIsAvailable):
                    value = this.ElectricalSystemSwitchboardStartIsAvailable;
                    break;
                case nameof(this.ElectricalSystemGensetStartIsAvailable):
                    value = this.ElectricalSystemGensetStartIsAvailable;
                    break;
                case nameof(this.BeginGensetWarmUpIsAvailable):
                    value = this.BeginGensetWarmUpIsAvailable;
                    break;
                case nameof(this.CancelGensetWarmUpIsAvailable):
                    value = this.CancelGensetWarmUpIsAvailable;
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
                    this.VesselPowerMode = (HamJet.Types.XCTypes.VesselPowerMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HybridAutomaticIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HybridElectricIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.HybridBoostIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HybridDieselIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.HybridGenerationIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.ShoreChargingStartIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.ShoreChargingStopIsAvailable = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.ElectricalSystemStopIsAvailable[arrayIndex] = (bool)value;
                    break;
                case 10:
                    this.ElectricalSystemSwitchboardStartIsAvailable[arrayIndex] = (bool)value;
                    break;
                case 11:
                    this.ElectricalSystemGensetStartIsAvailable[arrayIndex] = (bool)value;
                    break;
                case 12:
                    this.BeginGensetWarmUpIsAvailable[arrayIndex] = (bool)value;
                    break;
                case 13:
                    this.CancelGensetWarmUpIsAvailable[arrayIndex] = (bool)value;
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Electric and hybrid-specific button input for associated input to an Operator Position.: 0xff62
    //////////////////////////////////////////////////////////////////////////////
    public class ElectricAndHybridButtonInput : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Discrete HybridAutomatic = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HybridElectric = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HybridDiesel = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HybridGeneration = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HybridBoost = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete[] ClearElectricalSystemFaults = new HamJet.Types.XCTypes.Discrete[2] ;
        public HamJet.Types.XCTypes.Discrete ShoreChargingStart = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete ShoreChargingStop = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HybridGensetNominal = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete HybridGensetMaximum = new HamJet.Types.XCTypes.Discrete();
        public HamJet.Types.XCTypes.Discrete[] ElectricalSystemStop = new HamJet.Types.XCTypes.Discrete[2] ;
        public HamJet.Types.XCTypes.Discrete[] ElectricalSystemSwitchboardStart = new HamJet.Types.XCTypes.Discrete[2] ;
        public HamJet.Types.XCTypes.Discrete[] ElectricalSystemGensetStart = new HamJet.Types.XCTypes.Discrete[2] ;
        public HamJet.Types.XCTypes.Discrete[] BeginGensetWarmUp = new HamJet.Types.XCTypes.Discrete[2] ;
        public HamJet.Types.XCTypes.Discrete[] CancelGensetWarmUp = new HamJet.Types.XCTypes.Discrete[2] ;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata HybridAutomaticMetadata = new FieldMetadata(nameof(HybridAutomatic), 1, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HybridElectricMetadata = new FieldMetadata(nameof(HybridElectric), 2, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HybridDieselMetadata = new FieldMetadata(nameof(HybridDiesel), 3, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HybridGenerationMetadata = new FieldMetadata(nameof(HybridGeneration), 4, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HybridBoostMetadata = new FieldMetadata(nameof(HybridBoost), 5, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata ClearElectricalSystemFaultsMetadata = new FieldMetadata(nameof(ClearElectricalSystemFaults), 6, 2, 2, typeof(HamJet.Types.XCTypes.Discrete[]));
        public static FieldMetadata ShoreChargingStartMetadata = new FieldMetadata(nameof(ShoreChargingStart), 7, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata ShoreChargingStopMetadata = new FieldMetadata(nameof(ShoreChargingStop), 8, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HybridGensetNominalMetadata = new FieldMetadata(nameof(HybridGensetNominal), 9, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata HybridGensetMaximumMetadata = new FieldMetadata(nameof(HybridGensetMaximum), 10, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));
        public static FieldMetadata ElectricalSystemStopMetadata = new FieldMetadata(nameof(ElectricalSystemStop), 11, 2, 2, typeof(HamJet.Types.XCTypes.Discrete[]));
        public static FieldMetadata ElectricalSystemSwitchboardStartMetadata = new FieldMetadata(nameof(ElectricalSystemSwitchboardStart), 12, 2, 2, typeof(HamJet.Types.XCTypes.Discrete[]));
        public static FieldMetadata ElectricalSystemGensetStartMetadata = new FieldMetadata(nameof(ElectricalSystemGensetStart), 13, 2, 2, typeof(HamJet.Types.XCTypes.Discrete[]));
        public static FieldMetadata BeginGensetWarmUpMetadata = new FieldMetadata(nameof(BeginGensetWarmUp), 14, 2, 2, typeof(HamJet.Types.XCTypes.Discrete[]));
        public static FieldMetadata CancelGensetWarmUpMetadata = new FieldMetadata(nameof(CancelGensetWarmUp), 15, 2, 2, typeof(HamJet.Types.XCTypes.Discrete[]));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            HybridAutomaticMetadata,
            HybridElectricMetadata,
            HybridDieselMetadata,
            HybridGenerationMetadata,
            HybridBoostMetadata,
            ClearElectricalSystemFaultsMetadata,
            ShoreChargingStartMetadata,
            ShoreChargingStopMetadata,
            HybridGensetNominalMetadata,
            HybridGensetMaximumMetadata,
            ElectricalSystemStopMetadata,
            ElectricalSystemSwitchboardStartMetadata,
            ElectricalSystemGensetStartMetadata,
            BeginGensetWarmUpMetadata,
            CancelGensetWarmUpMetadata,
        };


        /// Create a new, unfilled parameter group
        public ElectricAndHybridButtonInput()
        {
            
        for (uint i=0; i< 2; i++)
        {
            ClearElectricalSystemFaults[i] = new HamJet.Types.XCTypes.Discrete();
        }
        for (uint i=0; i< 2; i++)
        {
            ElectricalSystemStop[i] = new HamJet.Types.XCTypes.Discrete();
        }
        for (uint i=0; i< 2; i++)
        {
            ElectricalSystemSwitchboardStart[i] = new HamJet.Types.XCTypes.Discrete();
        }
        for (uint i=0; i< 2; i++)
        {
            ElectricalSystemGensetStart[i] = new HamJet.Types.XCTypes.Discrete();
        }
        for (uint i=0; i< 2; i++)
        {
            BeginGensetWarmUp[i] = new HamJet.Types.XCTypes.Discrete();
        }
        for (uint i=0; i< 2; i++)
        {
            CancelGensetWarmUp[i] = new HamJet.Types.XCTypes.Discrete();
        }
        }
        /// Create a new parameter group filled with the given values
        public ElectricAndHybridButtonInput(HamJet.Types.XCTypes.Discrete hybridautomatic, HamJet.Types.XCTypes.Discrete hybridelectric, HamJet.Types.XCTypes.Discrete hybriddiesel, HamJet.Types.XCTypes.Discrete hybridgeneration, HamJet.Types.XCTypes.Discrete hybridboost, HamJet.Types.XCTypes.Discrete[] clearelectricalsystemfaults, uint numClearElectricalSystemFaults, HamJet.Types.XCTypes.Discrete shorechargingstart, HamJet.Types.XCTypes.Discrete shorechargingstop, HamJet.Types.XCTypes.Discrete hybridgensetnominal, HamJet.Types.XCTypes.Discrete hybridgensetmaximum, HamJet.Types.XCTypes.Discrete[] electricalsystemstop, uint numElectricalSystemStop, HamJet.Types.XCTypes.Discrete[] electricalsystemswitchboardstart, uint numElectricalSystemSwitchboardStart, HamJet.Types.XCTypes.Discrete[] electricalsystemgensetstart, uint numElectricalSystemGensetStart, HamJet.Types.XCTypes.Discrete[] begingensetwarmup, uint numBeginGensetWarmUp, HamJet.Types.XCTypes.Discrete[] cancelgensetwarmup, uint numCancelGensetWarmUp)
        {
            
            uint toCopy;
            this.HybridAutomatic = hybridautomatic;
            this.HybridElectric = hybridelectric;
            this.HybridDiesel = hybriddiesel;
            this.HybridGeneration = hybridgeneration;
            this.HybridBoost = hybridboost;
            toCopy = numClearElectricalSystemFaults;
            if (numClearElectricalSystemFaults > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ClearElectricalSystemFaults[i] = clearelectricalsystemfaults[i];
            }
            this.ShoreChargingStart = shorechargingstart;
            this.ShoreChargingStop = shorechargingstop;
            this.HybridGensetNominal = hybridgensetnominal;
            this.HybridGensetMaximum = hybridgensetmaximum;
            toCopy = numElectricalSystemStop;
            if (numElectricalSystemStop > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ElectricalSystemStop[i] = electricalsystemstop[i];
            }
            toCopy = numElectricalSystemSwitchboardStart;
            if (numElectricalSystemSwitchboardStart > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ElectricalSystemSwitchboardStart[i] = electricalsystemswitchboardstart[i];
            }
            toCopy = numElectricalSystemGensetStart;
            if (numElectricalSystemGensetStart > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ElectricalSystemGensetStart[i] = electricalsystemgensetstart[i];
            }
            toCopy = numBeginGensetWarmUp;
            if (numBeginGensetWarmUp > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.BeginGensetWarmUp[i] = begingensetwarmup[i];
            }
            toCopy = numCancelGensetWarmUp;
            if (numCancelGensetWarmUp > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.CancelGensetWarmUp[i] = cancelgensetwarmup[i];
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
                    "HybridAutomatic=" + HybridAutomatic.ToString()
                     + " " +
                    "HybridElectric=" + HybridElectric.ToString()
                     + " " +
                    "HybridDiesel=" + HybridDiesel.ToString()
                     + " " +
                    "HybridGeneration=" + HybridGeneration.ToString()
                     + " " +
                    "HybridBoost=" + HybridBoost.ToString()
                     + " " +
                    "ClearElectricalSystemFaults=" + "["+ClearElectricalSystemFaults[0].ToString()+"]" + "["+ClearElectricalSystemFaults[1].ToString()+"]"
                     + " " +
                    "ShoreChargingStart=" + ShoreChargingStart.ToString()
                     + " " +
                    "ShoreChargingStop=" + ShoreChargingStop.ToString()
                     + " " +
                    "HybridGensetNominal=" + HybridGensetNominal.ToString()
                     + " " +
                    "HybridGensetMaximum=" + HybridGensetMaximum.ToString()
                     + " " +
                    "ElectricalSystemStop=" + "["+ElectricalSystemStop[0].ToString()+"]" + "["+ElectricalSystemStop[1].ToString()+"]"
                     + " " +
                    "ElectricalSystemSwitchboardStart=" + "["+ElectricalSystemSwitchboardStart[0].ToString()+"]" + "["+ElectricalSystemSwitchboardStart[1].ToString()+"]"
                     + " " +
                    "ElectricalSystemGensetStart=" + "["+ElectricalSystemGensetStart[0].ToString()+"]" + "["+ElectricalSystemGensetStart[1].ToString()+"]"
                     + " " +
                    "BeginGensetWarmUp=" + "["+BeginGensetWarmUp[0].ToString()+"]" + "["+BeginGensetWarmUp[1].ToString()+"]"
                     + " " +
                    "CancelGensetWarmUp=" + "["+CancelGensetWarmUp[0].ToString()+"]" + "["+CancelGensetWarmUp[1].ToString()+"]"
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNElectricAndHybridButtonInput; }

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

                HybridAutomatic.PackInto( packer );

                HybridElectric.PackInto( packer );

                HybridDiesel.PackInto( packer );

                HybridGeneration.PackInto( packer );

                HybridBoost.PackInto( packer );

                for (uint i = 0; i < 2; i++)
                {
                    ClearElectricalSystemFaults[i].PackInto( packer );
                }

                ShoreChargingStart.PackInto( packer );

                ShoreChargingStop.PackInto( packer );

                HybridGensetNominal.PackInto( packer );

                HybridGensetMaximum.PackInto( packer );

                for (uint i = 0; i < 2; i++)
                {
                    ElectricalSystemStop[i].PackInto( packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    ElectricalSystemSwitchboardStart[i].PackInto( packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    ElectricalSystemGensetStart[i].PackInto( packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    BeginGensetWarmUp[i].PackInto( packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    CancelGensetWarmUp[i].PackInto( packer );
                }

                // 22 bit fill
                packer.Add( 0xFFFFFFFFu, 22 );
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

            HybridAutomatic.UnpackFrom( unpacker );

            HybridElectric.UnpackFrom( unpacker );

            HybridDiesel.UnpackFrom( unpacker );

            HybridGeneration.UnpackFrom( unpacker );

            HybridBoost.UnpackFrom( unpacker );

            for (uint i = 0; i < 2; i++)
            {
                ClearElectricalSystemFaults[i].UnpackFrom( unpacker );
            }

            ShoreChargingStart.UnpackFrom( unpacker );

            ShoreChargingStop.UnpackFrom( unpacker );

            HybridGensetNominal.UnpackFrom( unpacker );

            HybridGensetMaximum.UnpackFrom( unpacker );

            for (uint i = 0; i < 2; i++)
            {
                ElectricalSystemStop[i].UnpackFrom( unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                ElectricalSystemSwitchboardStart[i].UnpackFrom( unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                ElectricalSystemGensetStart[i].UnpackFrom( unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                BeginGensetWarmUp[i].UnpackFrom( unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                CancelGensetWarmUp[i].UnpackFrom( unpacker );
            }

            // 22 bit fill
            unpacker.Skip(22);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.HybridAutomatic):
                    value = this.HybridAutomatic;
                    break;
                case nameof(this.HybridElectric):
                    value = this.HybridElectric;
                    break;
                case nameof(this.HybridDiesel):
                    value = this.HybridDiesel;
                    break;
                case nameof(this.HybridGeneration):
                    value = this.HybridGeneration;
                    break;
                case nameof(this.HybridBoost):
                    value = this.HybridBoost;
                    break;
                case nameof(this.ClearElectricalSystemFaults):
                    value = this.ClearElectricalSystemFaults;
                    break;
                case nameof(this.ShoreChargingStart):
                    value = this.ShoreChargingStart;
                    break;
                case nameof(this.ShoreChargingStop):
                    value = this.ShoreChargingStop;
                    break;
                case nameof(this.HybridGensetNominal):
                    value = this.HybridGensetNominal;
                    break;
                case nameof(this.HybridGensetMaximum):
                    value = this.HybridGensetMaximum;
                    break;
                case nameof(this.ElectricalSystemStop):
                    value = this.ElectricalSystemStop;
                    break;
                case nameof(this.ElectricalSystemSwitchboardStart):
                    value = this.ElectricalSystemSwitchboardStart;
                    break;
                case nameof(this.ElectricalSystemGensetStart):
                    value = this.ElectricalSystemGensetStart;
                    break;
                case nameof(this.BeginGensetWarmUp):
                    value = this.BeginGensetWarmUp;
                    break;
                case nameof(this.CancelGensetWarmUp):
                    value = this.CancelGensetWarmUp;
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
                    this.HybridAutomatic = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.HybridElectric = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.HybridDiesel = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.HybridGeneration = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HybridBoost = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.ClearElectricalSystemFaults[arrayIndex] = (HamJet.Types.XCTypes.Discrete)value;
                    break;
                case 7:
                    this.ShoreChargingStart = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.ShoreChargingStop = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.HybridGensetNominal = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.HybridGensetMaximum = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.ElectricalSystemStop[arrayIndex] = (HamJet.Types.XCTypes.Discrete)value;
                    break;
                case 12:
                    this.ElectricalSystemSwitchboardStart[arrayIndex] = (HamJet.Types.XCTypes.Discrete)value;
                    break;
                case 13:
                    this.ElectricalSystemGensetStart[arrayIndex] = (HamJet.Types.XCTypes.Discrete)value;
                    break;
                case 14:
                    this.BeginGensetWarmUp[arrayIndex] = (HamJet.Types.XCTypes.Discrete)value;
                    break;
                case 15:
                    this.CancelGensetWarmUp[arrayIndex] = (HamJet.Types.XCTypes.Discrete)value;
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Button input for associated input to an Operator Position.: 0xff63
    //////////////////////////////////////////////////////////////////////////////
    public class OperatorPositionButtonInput : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Discrete AlarmAckOrSilence = new HamJet.Types.XCTypes.Discrete();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata AlarmAckOrSilenceMetadata = new FieldMetadata(nameof(AlarmAckOrSilence), 1, 1, 2, typeof(HamJet.Types.XCTypes.Discrete));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            AlarmAckOrSilenceMetadata,
        };


        /// Create a new, unfilled parameter group
        public OperatorPositionButtonInput()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public OperatorPositionButtonInput(HamJet.Types.XCTypes.Discrete alarmackorsilence)
        {
            
            this.AlarmAckOrSilence = alarmackorsilence;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "AlarmAckOrSilence=" + AlarmAckOrSilence.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNOperatorPositionButtonInput; }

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

                AlarmAckOrSilence.PackInto( packer );

                // 62 bit fill
                packer.AddULong( 0xFFFFFFFFFFFFFFFFuL, 62 );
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

            AlarmAckOrSilence.UnpackFrom( unpacker );

            // 62 bit fill
            unpacker.Skip(62);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.AlarmAckOrSilence):
                    value = this.AlarmAckOrSilence;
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
                    this.AlarmAckOrSilence = (HamJet.Types.XCTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Operator Position Alarm Status: 0xff64
    //////////////////////////////////////////////////////////////////////////////
    public class OperatorPositionStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ControlStation ControlStation = new HamJet.Types.XCTypes.ControlStation();
        public HamJet.Types.XCTypes.OperatorPosition OperatorPosition = new HamJet.Types.XCTypes.OperatorPosition();
        public HamJet.Types.XCTypes.AlarmCode IndicatedAlarmCode = new HamJet.Types.XCTypes.AlarmCode();
        public HamJet.Types.XCTypes.Address IndicatedAlarmSource = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.AlarmSubcode IndicatedAlarmSubcode = new HamJet.Types.XCTypes.AlarmSubcode();
        public HamJet.Types.XCTypes.AlarmOrigin IndicatedAlarmOrigin = new HamJet.Types.XCTypes.AlarmOrigin();
        public bool InControl = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ControlStationMetadata = new FieldMetadata(nameof(ControlStation), 1, 1, 3, typeof(HamJet.Types.XCTypes.ControlStation));
        public static FieldMetadata OperatorPositionMetadata = new FieldMetadata(nameof(OperatorPosition), 2, 1, 3, typeof(HamJet.Types.XCTypes.OperatorPosition));
        public static FieldMetadata IndicatedAlarmCodeMetadata = new FieldMetadata(nameof(IndicatedAlarmCode), 3, 1, 16, typeof(HamJet.Types.XCTypes.AlarmCode));
        public static FieldMetadata IndicatedAlarmSourceMetadata = new FieldMetadata(nameof(IndicatedAlarmSource), 4, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata IndicatedAlarmSubcodeMetadata = new FieldMetadata(nameof(IndicatedAlarmSubcode), 5, 1, 16, typeof(HamJet.Types.XCTypes.AlarmSubcode));
        public static FieldMetadata IndicatedAlarmOriginMetadata = new FieldMetadata(nameof(IndicatedAlarmOrigin), 6, 1, 8, typeof(HamJet.Types.XCTypes.AlarmOrigin));
        public static FieldMetadata InControlMetadata = new FieldMetadata(nameof(InControl), 7, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ControlStationMetadata,
            OperatorPositionMetadata,
            IndicatedAlarmCodeMetadata,
            IndicatedAlarmSourceMetadata,
            IndicatedAlarmSubcodeMetadata,
            IndicatedAlarmOriginMetadata,
            InControlMetadata,
        };


        /// Create a new, unfilled parameter group
        public OperatorPositionStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public OperatorPositionStatus(HamJet.Types.XCTypes.ControlStation controlstation, HamJet.Types.XCTypes.OperatorPosition operatorposition, HamJet.Types.XCTypes.AlarmCode indicatedalarmcode, HamJet.Types.XCTypes.Address indicatedalarmsource, HamJet.Types.XCTypes.AlarmSubcode indicatedalarmsubcode, HamJet.Types.XCTypes.AlarmOrigin indicatedalarmorigin, bool incontrol)
        {
            
            this.ControlStation = controlstation;
            this.OperatorPosition = operatorposition;
            this.IndicatedAlarmCode = indicatedalarmcode;
            this.IndicatedAlarmSource = indicatedalarmsource;
            this.IndicatedAlarmSubcode = indicatedalarmsubcode;
            this.IndicatedAlarmOrigin = indicatedalarmorigin;
            this.InControl = incontrol;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "ControlStation=" + ControlStation.ToString()
                     + " " +
                    "OperatorPosition=" + OperatorPosition.ToString()
                     + " " +
                    "IndicatedAlarmCode=" + IndicatedAlarmCode.ToString()
                     + " " +
                    "IndicatedAlarmSource=" + IndicatedAlarmSource.ToString()
                     + " " +
                    "IndicatedAlarmSubcode=" + IndicatedAlarmSubcode.ToString()
                     + " " +
                    "IndicatedAlarmOrigin=" + IndicatedAlarmOrigin.ToString()
                     + " " +
                    "InControl=" + InControl.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNOperatorPositionStatus; }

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

                ControlStation.PackInto( packer );

                OperatorPosition.PackInto( packer );

                IndicatedAlarmCode.PackInto( packer );

                IndicatedAlarmSource.PackInto( packer );

                IndicatedAlarmSubcode.PackInto( packer );

                IndicatedAlarmOrigin.PackInto( packer );

                InControl.PackInto( 1, packer );

                // 9 bit fill
                packer.Add( 0xFFFFFFFFu, 9 );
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

            ControlStation.UnpackFrom( unpacker );

            OperatorPosition.UnpackFrom( unpacker );

            IndicatedAlarmCode.UnpackFrom( unpacker );

            IndicatedAlarmSource.UnpackFrom( unpacker );

            IndicatedAlarmSubcode.UnpackFrom( unpacker );

            IndicatedAlarmOrigin.UnpackFrom( unpacker );

            InControl.UnpackFrom( 1, unpacker );

            // 9 bit fill
            unpacker.Skip(9);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ControlStation):
                    value = this.ControlStation;
                    break;
                case nameof(this.OperatorPosition):
                    value = this.OperatorPosition;
                    break;
                case nameof(this.IndicatedAlarmCode):
                    value = this.IndicatedAlarmCode;
                    break;
                case nameof(this.IndicatedAlarmSource):
                    value = this.IndicatedAlarmSource;
                    break;
                case nameof(this.IndicatedAlarmSubcode):
                    value = this.IndicatedAlarmSubcode;
                    break;
                case nameof(this.IndicatedAlarmOrigin):
                    value = this.IndicatedAlarmOrigin;
                    break;
                case nameof(this.InControl):
                    value = this.InControl;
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
                    this.ControlStation = (HamJet.Types.XCTypes.ControlStation)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.OperatorPosition = (HamJet.Types.XCTypes.OperatorPosition)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.IndicatedAlarmCode = (HamJet.Types.XCTypes.AlarmCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.IndicatedAlarmSource = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.IndicatedAlarmSubcode = (HamJet.Types.XCTypes.AlarmSubcode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.IndicatedAlarmOrigin = (HamJet.Types.XCTypes.AlarmOrigin)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.InControl = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Attempt to reset the sub-system related to an alarm.
    //  Not supported on all systems, and may not be supported for all alarm codes.: 0xff65
    //////////////////////////////////////////////////////////////////////////////
    public class SubSystemReset : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.Address Target = new HamJet.Types.XCTypes.Address();
        public HamJet.Types.XCTypes.AlarmCode Code = new HamJet.Types.XCTypes.AlarmCode();
        public HamJet.Types.XCTypes.AlarmSubcode Subcode = new HamJet.Types.XCTypes.AlarmSubcode();
        public HamJet.Types.XCTypes.AlarmOrigin Origin = new HamJet.Types.XCTypes.AlarmOrigin();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata TargetMetadata = new FieldMetadata(nameof(Target), 1, 1, 8, typeof(HamJet.Types.XCTypes.Address));
        public static FieldMetadata CodeMetadata = new FieldMetadata(nameof(Code), 2, 1, 16, typeof(HamJet.Types.XCTypes.AlarmCode));
        public static FieldMetadata SubcodeMetadata = new FieldMetadata(nameof(Subcode), 3, 1, 16, typeof(HamJet.Types.XCTypes.AlarmSubcode));
        public static FieldMetadata OriginMetadata = new FieldMetadata(nameof(Origin), 4, 1, 8, typeof(HamJet.Types.XCTypes.AlarmOrigin));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            TargetMetadata,
            CodeMetadata,
            SubcodeMetadata,
            OriginMetadata,
        };


        /// Create a new, unfilled parameter group
        public SubSystemReset()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public SubSystemReset(HamJet.Types.XCTypes.Address target, HamJet.Types.XCTypes.AlarmCode code, HamJet.Types.XCTypes.AlarmSubcode subcode, HamJet.Types.XCTypes.AlarmOrigin origin)
        {
            
            this.Target = target;
            this.Code = code;
            this.Subcode = subcode;
            this.Origin = origin;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Target=" + Target.ToString()
                     + " " +
                    "Code=" + Code.ToString()
                     + " " +
                    "Subcode=" + Subcode.ToString()
                     + " " +
                    "Origin=" + Origin.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNSubSystemReset; }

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

                Target.PackInto( packer );

                Code.PackInto( packer );

                Subcode.PackInto( packer );

                Origin.PackInto( packer );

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

            Target.UnpackFrom( unpacker );

            Code.UnpackFrom( unpacker );

            Subcode.UnpackFrom( unpacker );

            Origin.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Target):
                    value = this.Target;
                    break;
                case nameof(this.Code):
                    value = this.Code;
                    break;
                case nameof(this.Subcode):
                    value = this.Subcode;
                    break;
                case nameof(this.Origin):
                    value = this.Origin;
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
                    this.Target = (HamJet.Types.XCTypes.Address)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.Code = (HamJet.Types.XCTypes.AlarmCode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.Subcode = (HamJet.Types.XCTypes.AlarmSubcode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.Origin = (HamJet.Types.XCTypes.AlarmOrigin)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the fault status and coolant temperature values of a stack of battery modules.: 0xff66
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryStackStatus : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryStack Stack = new HamJet.Types.XCTypes.BatteryStack();
        public HamJet.Types.XCTypes.MonitoredTemperature InletCoolantTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.MonitoredTemperature OutletCoolantTemperature = new HamJet.Types.XCTypes.MonitoredTemperature();
        public HamJet.Types.XCTypes.PercentageShort MinimumRequiredCoolantFlow = new HamJet.Types.XCTypes.PercentageShort();
        public bool HasFault = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata StackMetadata = new FieldMetadata(nameof(Stack), 1, 1, 8, typeof(HamJet.Types.XCTypes.BatteryStack));
        public static FieldMetadata InletCoolantTemperatureMetadata = new FieldMetadata(nameof(InletCoolantTemperature), 2, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata OutletCoolantTemperatureMetadata = new FieldMetadata(nameof(OutletCoolantTemperature), 3, 1, 10, typeof(HamJet.Types.XCTypes.MonitoredTemperature));
        public static FieldMetadata MinimumRequiredCoolantFlowMetadata = new FieldMetadata(nameof(MinimumRequiredCoolantFlow), 4, 1, 8, typeof(HamJet.Types.XCTypes.PercentageShort));
        public static FieldMetadata HasFaultMetadata = new FieldMetadata(nameof(HasFault), 5, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            StackMetadata,
            InletCoolantTemperatureMetadata,
            OutletCoolantTemperatureMetadata,
            MinimumRequiredCoolantFlowMetadata,
            HasFaultMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryStackStatus()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryStackStatus(HamJet.Types.XCTypes.BatteryStack stack, HamJet.Types.XCTypes.MonitoredTemperature inletcoolanttemperature, HamJet.Types.XCTypes.MonitoredTemperature outletcoolanttemperature, HamJet.Types.XCTypes.PercentageShort minimumrequiredcoolantflow, bool hasfault)
        {
            
            this.Stack = stack;
            this.InletCoolantTemperature = inletcoolanttemperature;
            this.OutletCoolantTemperature = outletcoolanttemperature;
            this.MinimumRequiredCoolantFlow = minimumrequiredcoolantflow;
            this.HasFault = hasfault;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "Stack=" + Stack.ToString()
                     + " " +
                    "InletCoolantTemperature=" + InletCoolantTemperature.ToString()
                     + " " +
                    "OutletCoolantTemperature=" + OutletCoolantTemperature.ToString()
                     + " " +
                    "MinimumRequiredCoolantFlow=" + MinimumRequiredCoolantFlow.ToString()
                     + " " +
                    "HasFault=" + HasFault.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryStackStatus; }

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

                Stack.PackInto( packer );

                InletCoolantTemperature.PackInto( packer );

                OutletCoolantTemperature.PackInto( packer );

                MinimumRequiredCoolantFlow.PackInto( packer );

                HasFault.PackInto( 1, packer );

                // 27 bit fill
                packer.Add( 0xFFFFFFFFu, 27 );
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

            Stack.UnpackFrom( unpacker );

            InletCoolantTemperature.UnpackFrom( unpacker );

            OutletCoolantTemperature.UnpackFrom( unpacker );

            MinimumRequiredCoolantFlow.UnpackFrom( unpacker );

            HasFault.UnpackFrom( 1, unpacker );

            // 27 bit fill
            unpacker.Skip(27);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.Stack):
                    value = this.Stack;
                    break;
                case nameof(this.InletCoolantTemperature):
                    value = this.InletCoolantTemperature;
                    break;
                case nameof(this.OutletCoolantTemperature):
                    value = this.OutletCoolantTemperature;
                    break;
                case nameof(this.MinimumRequiredCoolantFlow):
                    value = this.MinimumRequiredCoolantFlow;
                    break;
                case nameof(this.HasFault):
                    value = this.HasFault;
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
                    this.Stack = (HamJet.Types.XCTypes.BatteryStack)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.InletCoolantTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.OutletCoolantTemperature = (HamJet.Types.XCTypes.MonitoredTemperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MinimumRequiredCoolantFlow = (HamJet.Types.XCTypes.PercentageShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.HasFault = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Reports the Battery String's Cell Temperature status.: 0xff67
    //////////////////////////////////////////////////////////////////////////////
    public class BatteryCellTemperatures : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.BatteryString BatteryString = new HamJet.Types.XCTypes.BatteryString();
        public HamJet.Types.XCTypes.MonitoredTemperatureFine MinimumCellTemperature = new HamJet.Types.XCTypes.MonitoredTemperatureFine();
        public HamJet.Types.XCTypes.MonitoredTemperatureFine AverageCellTemperature = new HamJet.Types.XCTypes.MonitoredTemperatureFine();
        public HamJet.Types.XCTypes.MonitoredTemperatureFine MaximumCellTemperature = new HamJet.Types.XCTypes.MonitoredTemperatureFine();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata BatteryStringMetadata = new FieldMetadata(nameof(BatteryString), 1, 1, 8, typeof(HamJet.Types.XCTypes.BatteryString));
        public static FieldMetadata MinimumCellTemperatureMetadata = new FieldMetadata(nameof(MinimumCellTemperature), 2, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredTemperatureFine));
        public static FieldMetadata AverageCellTemperatureMetadata = new FieldMetadata(nameof(AverageCellTemperature), 3, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredTemperatureFine));
        public static FieldMetadata MaximumCellTemperatureMetadata = new FieldMetadata(nameof(MaximumCellTemperature), 4, 1, 18, typeof(HamJet.Types.XCTypes.MonitoredTemperatureFine));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            BatteryStringMetadata,
            MinimumCellTemperatureMetadata,
            AverageCellTemperatureMetadata,
            MaximumCellTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public BatteryCellTemperatures()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public BatteryCellTemperatures(HamJet.Types.XCTypes.BatteryString batterystring, HamJet.Types.XCTypes.MonitoredTemperatureFine minimumcelltemperature, HamJet.Types.XCTypes.MonitoredTemperatureFine averagecelltemperature, HamJet.Types.XCTypes.MonitoredTemperatureFine maximumcelltemperature)
        {
            
            this.BatteryString = batterystring;
            this.MinimumCellTemperature = minimumcelltemperature;
            this.AverageCellTemperature = averagecelltemperature;
            this.MaximumCellTemperature = maximumcelltemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "BatteryString=" + BatteryString.ToString()
                     + " " +
                    "MinimumCellTemperature=" + MinimumCellTemperature.ToString()
                     + " " +
                    "AverageCellTemperature=" + AverageCellTemperature.ToString()
                     + " " +
                    "MaximumCellTemperature=" + MaximumCellTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNBatteryCellTemperatures; }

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

                BatteryString.PackInto( packer );

                MinimumCellTemperature.PackInto( packer );

                AverageCellTemperature.PackInto( packer );

                MaximumCellTemperature.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            BatteryString.UnpackFrom( unpacker );

            MinimumCellTemperature.UnpackFrom( unpacker );

            AverageCellTemperature.UnpackFrom( unpacker );

            MaximumCellTemperature.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.BatteryString):
                    value = this.BatteryString;
                    break;
                case nameof(this.MinimumCellTemperature):
                    value = this.MinimumCellTemperature;
                    break;
                case nameof(this.AverageCellTemperature):
                    value = this.AverageCellTemperature;
                    break;
                case nameof(this.MaximumCellTemperature):
                    value = this.MaximumCellTemperature;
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
                    this.BatteryString = (HamJet.Types.XCTypes.BatteryString)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.MinimumCellTemperature = (HamJet.Types.XCTypes.MonitoredTemperatureFine)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.AverageCellTemperature = (HamJet.Types.XCTypes.MonitoredTemperatureFine)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.MaximumCellTemperature = (HamJet.Types.XCTypes.MonitoredTemperatureFine)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  An Error Page contains up to two (Error Code, Error Subcode) pairs. Each error is uniquely identified
    //  by the combination of Error Code, Error Subcode, and sending address. The sending address identifies
    //  the origin. Multiple Error Pages are sent to comprise an error list of active errors. Each unique error
    //  only occurs once in the error list.
    //  The encoding of the Error Code and Error Subcode depends on the sending address.
    //  The encoding is implementation specific, and not documented here.: 0xff6e
    //////////////////////////////////////////////////////////////////////////////
    public class ErrorPage : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.XCTypes.ErrorCode[] ErrorCodes = new HamJet.Types.XCTypes.ErrorCode[2] ;
        public HamJet.Types.XCTypes.ErrorSubcode[] ErrorSubcodes = new HamJet.Types.XCTypes.ErrorSubcode[2] ;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata ErrorCodesMetadata = new FieldMetadata(nameof(ErrorCodes), 1, 2, 16, typeof(HamJet.Types.XCTypes.ErrorCode[]));
        public static FieldMetadata ErrorSubcodesMetadata = new FieldMetadata(nameof(ErrorSubcodes), 2, 2, 16, typeof(HamJet.Types.XCTypes.ErrorSubcode[]));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            ErrorCodesMetadata,
            ErrorSubcodesMetadata,
        };


        /// Create a new, unfilled parameter group
        public ErrorPage()
        {
            
        for (uint i=0; i< 2; i++)
        {
            ErrorCodes[i] = new HamJet.Types.XCTypes.ErrorCode();
        }
        for (uint i=0; i< 2; i++)
        {
            ErrorSubcodes[i] = new HamJet.Types.XCTypes.ErrorSubcode();
        }
        }
        /// Create a new parameter group filled with the given values
        public ErrorPage(HamJet.Types.XCTypes.ErrorCode[] errorcodes, uint numErrorCodes, HamJet.Types.XCTypes.ErrorSubcode[] errorsubcodes, uint numErrorSubcodes)
        {
            
            uint toCopy;
            toCopy = numErrorCodes;
            if (numErrorCodes > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ErrorCodes[i] = errorcodes[i];
            }
            toCopy = numErrorSubcodes;
            if (numErrorSubcodes > 2)
            {
                toCopy = 2;
            }
            for (uint i = 0; i < toCopy; i++)
            {
                this.ErrorSubcodes[i] = errorsubcodes[i];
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
                    "ErrorCodes=" + "["+ErrorCodes[0].ToString()+"]" + "["+ErrorCodes[1].ToString()+"]"
                     + " " +
                    "ErrorSubcodes=" + "["+ErrorSubcodes[0].ToString()+"]" + "["+ErrorSubcodes[1].ToString()+"]"
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNErrorPage; }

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

                for (uint i = 0; i < 2; i++)
                {
                    ErrorCodes[i].PackInto( packer );
                }

                for (uint i = 0; i < 2; i++)
                {
                    ErrorSubcodes[i].PackInto( packer );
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

            for (uint i = 0; i < 2; i++)
            {
                ErrorCodes[i].UnpackFrom( unpacker );
            }

            for (uint i = 0; i < 2; i++)
            {
                ErrorSubcodes[i].UnpackFrom( unpacker );
            }
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.ErrorCodes):
                    value = this.ErrorCodes;
                    break;
                case nameof(this.ErrorSubcodes):
                    value = this.ErrorSubcodes;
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
                    this.ErrorCodes[arrayIndex] = (HamJet.Types.XCTypes.ErrorCode)value;
                    break;
                case 2:
                    this.ErrorSubcodes[arrayIndex] = (HamJet.Types.XCTypes.ErrorSubcode)value;
                    break;
                default:
                    break;
            }
        }
    };



    public class XCProtocolMap
    {
        private static List<(string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _lookup = new List<(string, PGNumber, Type, FieldMetadata[])>()
        {
                ( "SystemStatus", PGNumber.PGNSystemStatus, typeof(SystemStatus),  SystemStatus.FieldMetadata ),
                ( "ExternalControlInterface", PGNumber.PGNExternalControlInterface, typeof(ExternalControlInterface),  ExternalControlInterface.FieldMetadata ),
                ( "AutopilotStatus", PGNumber.PGNAutopilotStatus, typeof(AutopilotStatus),  AutopilotStatus.FieldMetadata ),
                ( "WaterjetSteeringStatus", PGNumber.PGNWaterjetSteeringStatus, typeof(WaterjetSteeringStatus),  WaterjetSteeringStatus.FieldMetadata ),
                ( "WaterjetReverseStatus", PGNumber.PGNWaterjetReverseStatus, typeof(WaterjetReverseStatus),  WaterjetReverseStatus.FieldMetadata ),
                ( "ThrustBearing", PGNumber.PGNThrustBearing, typeof(ThrustBearing),  ThrustBearing.FieldMetadata ),
                ( "HydraulicPowerUnit", PGNumber.PGNHydraulicPowerUnit, typeof(HydraulicPowerUnit),  HydraulicPowerUnit.FieldMetadata ),
                ( "WaterjetControllerStatus", PGNumber.PGNWaterjetControllerStatus, typeof(WaterjetControllerStatus),  WaterjetControllerStatus.FieldMetadata ),
                ( "TransmissionStatus", PGNumber.PGNTransmissionStatus, typeof(TransmissionStatus),  TransmissionStatus.FieldMetadata ),
                ( "ShaftStatus", PGNumber.PGNShaftStatus, typeof(ShaftStatus),  ShaftStatus.FieldMetadata ),
                ( "EngineStatus", PGNumber.PGNEngineStatus, typeof(EngineStatus),  EngineStatus.FieldMetadata ),
                ( "EngineControllerStatus", PGNumber.PGNEngineControllerStatus, typeof(EngineControllerStatus),  EngineControllerStatus.FieldMetadata ),
                ( "SupplyStatus", PGNumber.PGNSupplyStatus, typeof(SupplyStatus),  SupplyStatus.FieldMetadata ),
                ( "Alarm", PGNumber.PGNAlarm, typeof(Alarm),  Alarm.FieldMetadata ),
                ( "AlarmText", PGNumber.PGNAlarmText, typeof(AlarmText),  AlarmText.FieldMetadata ),
                ( "WaterjetSteeringDemand", PGNumber.PGNWaterjetSteeringDemand, typeof(WaterjetSteeringDemand),  WaterjetSteeringDemand.FieldMetadata ),
                ( "WaterjetReverseDemand", PGNumber.PGNWaterjetReverseDemand, typeof(WaterjetReverseDemand),  WaterjetReverseDemand.FieldMetadata ),
                ( "EngineDemand", PGNumber.PGNEngineDemand, typeof(EngineDemand),  EngineDemand.FieldMetadata ),
                ( "IdleRPMDemand", PGNumber.PGNIdleRPMDemand, typeof(IdleRPMDemand),  IdleRPMDemand.FieldMetadata ),
                ( "VesselThrustDemand", PGNumber.PGNVesselThrustDemand, typeof(VesselThrustDemand),  VesselThrustDemand.FieldMetadata ),
                ( "TransmissionDemand", PGNumber.PGNTransmissionDemand, typeof(TransmissionDemand),  TransmissionDemand.FieldMetadata ),
                ( "TransferDemand", PGNumber.PGNTransferDemand, typeof(TransferDemand),  TransferDemand.FieldMetadata ),
                ( "AlarmAcknowledge", PGNumber.PGNAlarmAcknowledge, typeof(AlarmAcknowledge),  AlarmAcknowledge.FieldMetadata ),
                ( "ControlSetFeedback", PGNumber.PGNControlSetFeedback, typeof(ControlSetFeedback),  ControlSetFeedback.FieldMetadata ),
                ( "AdvancedControlStatus", PGNumber.PGNAdvancedControlStatus, typeof(AdvancedControlStatus),  AdvancedControlStatus.FieldMetadata ),
                ( "AdvancedControlErrors", PGNumber.PGNAdvancedControlErrors, typeof(AdvancedControlErrors),  AdvancedControlErrors.FieldMetadata ),
                ( "AdvancedControlGPSDynamics", PGNumber.PGNAdvancedControlGPSDynamics, typeof(AdvancedControlGPSDynamics),  AdvancedControlGPSDynamics.FieldMetadata ),
                ( "AdvancedControlGPSPositionAndAccuracy", PGNumber.PGNAdvancedControlGPSPositionAndAccuracy, typeof(AdvancedControlGPSPositionAndAccuracy),  AdvancedControlGPSPositionAndAccuracy.FieldMetadata ),
                ( "AdvancedControlDemand", PGNumber.PGNAdvancedControlDemand, typeof(AdvancedControlDemand),  AdvancedControlDemand.FieldMetadata ),
                ( "VesselHeadingAndVelocityStatus", PGNumber.PGNVesselHeadingAndVelocityStatus, typeof(VesselHeadingAndVelocityStatus),  VesselHeadingAndVelocityStatus.FieldMetadata ),
                ( "VesselHeadingAndVelocityDemand", PGNumber.PGNVesselHeadingAndVelocityDemand, typeof(VesselHeadingAndVelocityDemand),  VesselHeadingAndVelocityDemand.FieldMetadata ),
                ( "VesselHeadingAndSurgeThrustDemand", PGNumber.PGNVesselHeadingAndSurgeThrustDemand, typeof(VesselHeadingAndSurgeThrustDemand),  VesselHeadingAndSurgeThrustDemand.FieldMetadata ),
                ( "VesselYawThrustAndVelocityDemand", PGNumber.PGNVesselYawThrustAndVelocityDemand, typeof(VesselYawThrustAndVelocityDemand),  VesselYawThrustAndVelocityDemand.FieldMetadata ),
                ( "ElectricMachineDemand", PGNumber.PGNElectricMachineDemand, typeof(ElectricMachineDemand),  ElectricMachineDemand.FieldMetadata ),
                ( "ElectricMachineFeedback", PGNumber.PGNElectricMachineFeedback, typeof(ElectricMachineFeedback),  ElectricMachineFeedback.FieldMetadata ),
                ( "ElectricalSystemFaults", PGNumber.PGNElectricalSystemFaults, typeof(ElectricalSystemFaults),  ElectricalSystemFaults.FieldMetadata ),
                ( "ElectricPropulsionFaults", PGNumber.PGNElectricPropulsionFaults, typeof(ElectricPropulsionFaults),  ElectricPropulsionFaults.FieldMetadata ),
                ( "EnergyStorageSystemStatus", PGNumber.PGNEnergyStorageSystemStatus, typeof(EnergyStorageSystemStatus),  EnergyStorageSystemStatus.FieldMetadata ),
                ( "ElectricMachineDemandFlagBased", PGNumber.PGNElectricMachineDemandFlagBased, typeof(ElectricMachineDemandFlagBased),  ElectricMachineDemandFlagBased.FieldMetadata ),
                ( "ElectricMachineFeedbackFlagBased", PGNumber.PGNElectricMachineFeedbackFlagBased, typeof(ElectricMachineFeedbackFlagBased),  ElectricMachineFeedbackFlagBased.FieldMetadata ),
                ( "DCLinkStatus", PGNumber.PGNDCLinkStatus, typeof(DCLinkStatus),  DCLinkStatus.FieldMetadata ),
                ( "GensetStatus", PGNumber.PGNGensetStatus, typeof(GensetStatus),  GensetStatus.FieldMetadata ),
                ( "GensetEngineStatus", PGNumber.PGNGensetEngineStatus, typeof(GensetEngineStatus),  GensetEngineStatus.FieldMetadata ),
                ( "GensetElectricMachineStatus", PGNumber.PGNGensetElectricMachineStatus, typeof(GensetElectricMachineStatus),  GensetElectricMachineStatus.FieldMetadata ),
                ( "BatterySystemStatus", PGNumber.PGNBatterySystemStatus, typeof(BatterySystemStatus),  BatterySystemStatus.FieldMetadata ),
                ( "BatterySystemPowerStatus", PGNumber.PGNBatterySystemPowerStatus, typeof(BatterySystemPowerStatus),  BatterySystemPowerStatus.FieldMetadata ),
                ( "BatterySystemEnvironmentStatus", PGNumber.PGNBatterySystemEnvironmentStatus, typeof(BatterySystemEnvironmentStatus),  BatterySystemEnvironmentStatus.FieldMetadata ),
                ( "BatteryStringGroupStatus", PGNumber.PGNBatteryStringGroupStatus, typeof(BatteryStringGroupStatus),  BatteryStringGroupStatus.FieldMetadata ),
                ( "BatteryStringGroupFilterStatus", PGNumber.PGNBatteryStringGroupFilterStatus, typeof(BatteryStringGroupFilterStatus),  BatteryStringGroupFilterStatus.FieldMetadata ),
                ( "BatteryStringStatus", PGNumber.PGNBatteryStringStatus, typeof(BatteryStringStatus),  BatteryStringStatus.FieldMetadata ),
                ( "BatteryStringElectricalStatus", PGNumber.PGNBatteryStringElectricalStatus, typeof(BatteryStringElectricalStatus),  BatteryStringElectricalStatus.FieldMetadata ),
                ( "BatteryCellVoltages", PGNumber.PGNBatteryCellVoltages, typeof(BatteryCellVoltages),  BatteryCellVoltages.FieldMetadata ),
                ( "BatteryCellStatus", PGNumber.PGNBatteryCellStatus, typeof(BatteryCellStatus),  BatteryCellStatus.FieldMetadata ),
                ( "HouseLoadStatus", PGNumber.PGNHouseLoadStatus, typeof(HouseLoadStatus),  HouseLoadStatus.FieldMetadata ),
                ( "HouseLoadFeedback", PGNumber.PGNHouseLoadFeedback, typeof(HouseLoadFeedback),  HouseLoadFeedback.FieldMetadata ),
                ( "HouseLoadTransformerStatus", PGNumber.PGNHouseLoadTransformerStatus, typeof(HouseLoadTransformerStatus),  HouseLoadTransformerStatus.FieldMetadata ),
                ( "ShoreChargingSystemStatus", PGNumber.PGNShoreChargingSystemStatus, typeof(ShoreChargingSystemStatus),  ShoreChargingSystemStatus.FieldMetadata ),
                ( "ShoreChargingInletStatus", PGNumber.PGNShoreChargingInletStatus, typeof(ShoreChargingInletStatus),  ShoreChargingInletStatus.FieldMetadata ),
                ( "ShoreChargingInletElectricalStatus", PGNumber.PGNShoreChargingInletElectricalStatus, typeof(ShoreChargingInletElectricalStatus),  ShoreChargingInletElectricalStatus.FieldMetadata ),
                ( "ShoreChargingInletTemperatureStatus", PGNumber.PGNShoreChargingInletTemperatureStatus, typeof(ShoreChargingInletTemperatureStatus),  ShoreChargingInletTemperatureStatus.FieldMetadata ),
                ( "ElectricConverterStatus", PGNumber.PGNElectricConverterStatus, typeof(ElectricConverterStatus),  ElectricConverterStatus.FieldMetadata ),
                ( "HighVoltagePowerSystemStatus", PGNumber.PGNHighVoltagePowerSystemStatus, typeof(HighVoltagePowerSystemStatus),  HighVoltagePowerSystemStatus.FieldMetadata ),
                ( "HybridPowertrainDemand", PGNumber.PGNHybridPowertrainDemand, typeof(HybridPowertrainDemand),  HybridPowertrainDemand.FieldMetadata ),
                ( "HybridPowertrainStatus", PGNumber.PGNHybridPowertrainStatus, typeof(HybridPowertrainStatus),  HybridPowertrainStatus.FieldMetadata ),
                ( "HybridPowertrainModeLimits", PGNumber.PGNHybridPowertrainModeLimits, typeof(HybridPowertrainModeLimits),  HybridPowertrainModeLimits.FieldMetadata ),
                ( "HybridPowertrainLimits", PGNumber.PGNHybridPowertrainLimits, typeof(HybridPowertrainLimits),  HybridPowertrainLimits.FieldMetadata ),
                ( "ElectricMachineStatus", PGNumber.PGNElectricMachineStatus, typeof(ElectricMachineStatus),  ElectricMachineStatus.FieldMetadata ),
                ( "ElectricMachineTemperatures", PGNumber.PGNElectricMachineTemperatures, typeof(ElectricMachineTemperatures),  ElectricMachineTemperatures.FieldMetadata ),
                ( "ElectricRangeFeedback", PGNumber.PGNElectricRangeFeedback, typeof(ElectricRangeFeedback),  ElectricRangeFeedback.FieldMetadata ),
                ( "ElectricAndHybridVesselStatus", PGNumber.PGNElectricAndHybridVesselStatus, typeof(ElectricAndHybridVesselStatus),  ElectricAndHybridVesselStatus.FieldMetadata ),
                ( "ElectricAndHybridButtonInput", PGNumber.PGNElectricAndHybridButtonInput, typeof(ElectricAndHybridButtonInput),  ElectricAndHybridButtonInput.FieldMetadata ),
                ( "OperatorPositionButtonInput", PGNumber.PGNOperatorPositionButtonInput, typeof(OperatorPositionButtonInput),  OperatorPositionButtonInput.FieldMetadata ),
                ( "OperatorPositionStatus", PGNumber.PGNOperatorPositionStatus, typeof(OperatorPositionStatus),  OperatorPositionStatus.FieldMetadata ),
                ( "SubSystemReset", PGNumber.PGNSubSystemReset, typeof(SubSystemReset),  SubSystemReset.FieldMetadata ),
                ( "BatteryStackStatus", PGNumber.PGNBatteryStackStatus, typeof(BatteryStackStatus),  BatteryStackStatus.FieldMetadata ),
                ( "BatteryCellTemperatures", PGNumber.PGNBatteryCellTemperatures, typeof(BatteryCellTemperatures),  BatteryCellTemperatures.FieldMetadata ),
                ( "ErrorPage", PGNumber.PGNErrorPage, typeof(ErrorPage),  ErrorPage.FieldMetadata ),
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
// namespace HamJet.Protocols.XCProtocol











































