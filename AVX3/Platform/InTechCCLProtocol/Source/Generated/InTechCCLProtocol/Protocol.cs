/// Packable struct declaration for InTech CCL Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cs.tmpl -o ./Source/Generated/InTechCCLProtocol/Protocol.cs -d ../../Platform/InTechCCLTypes/Definitions/Types.xml Definitions/Protocol.xml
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
namespace HamJet.Protocols.InTechCCLProtocol
{

    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff00
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_Shutdown : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CCLErrorNumber CCL_ErrorNumber = new HamJet.Types.InTechCCLTypes.CCLErrorNumber();
        public HamJet.Types.InTechCCLTypes.EVSEStatus EVSE_StatusCode = new HamJet.Types.InTechCCLTypes.EVSEStatus();
        public HamJet.Types.InTechCCLTypes.ButtonState CCL_ButtonState = new HamJet.Types.InTechCCLTypes.ButtonState();
        public bool CCL_ShutdownRequest = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_ErrorNumberMetadata = new FieldMetadata(nameof(CCL_ErrorNumber), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CCLErrorNumber));
        public static FieldMetadata EVSE_StatusCodeMetadata = new FieldMetadata(nameof(EVSE_StatusCode), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEStatus));
        public static FieldMetadata CCL_ButtonStateMetadata = new FieldMetadata(nameof(CCL_ButtonState), 4, 1, 2, typeof(HamJet.Types.InTechCCLTypes.ButtonState));
        public static FieldMetadata CCL_ShutdownRequestMetadata = new FieldMetadata(nameof(CCL_ShutdownRequest), 5, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_ErrorNumberMetadata,
            EVSE_StatusCodeMetadata,
            CCL_ButtonStateMetadata,
            CCL_ShutdownRequestMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_Shutdown()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_Shutdown(HamJet.Types.InTechCCLTypes.CCLErrorNumber ccl_errornumber, HamJet.Types.InTechCCLTypes.EVSEStatus evse_statuscode, HamJet.Types.InTechCCLTypes.ButtonState ccl_buttonstate, bool ccl_shutdownrequest)
        {
            
            this.CCL_ErrorNumber = ccl_errornumber;
            this.EVSE_StatusCode = evse_statuscode;
            this.CCL_ButtonState = ccl_buttonstate;
            this.CCL_ShutdownRequest = ccl_shutdownrequest;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_ErrorNumber=" + CCL_ErrorNumber.ToString()
                     + " " +
                    "EVSE_StatusCode=" + EVSE_StatusCode.ToString()
                     + " " +
                    "CCL_ButtonState=" + CCL_ButtonState.ToString()
                     + " " +
                    "CCL_ShutdownRequest=" + CCL_ShutdownRequest.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_Shutdown; }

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

                CCL_ErrorNumber.PackInto( packer );

                EVSE_StatusCode.PackInto( packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                CCL_ButtonState.PackInto( packer );

                CCL_ShutdownRequest.PackInto( 1, packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 40 bit fill
                packer.AddULong( 0, 40 );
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

            CCL_ErrorNumber.UnpackFrom( unpacker );

            EVSE_StatusCode.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            CCL_ButtonState.UnpackFrom( unpacker );

            CCL_ShutdownRequest.UnpackFrom( 1, unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 40 bit fill
            unpacker.Skip(40);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_ErrorNumber):
                    value = this.CCL_ErrorNumber;
                    break;
                case nameof(this.EVSE_StatusCode):
                    value = this.EVSE_StatusCode;
                    break;
                case nameof(this.CCL_ButtonState):
                    value = this.CCL_ButtonState;
                    break;
                case nameof(this.CCL_ShutdownRequest):
                    value = this.CCL_ShutdownRequest;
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
                    this.CCL_ErrorNumber = (HamJet.Types.InTechCCLTypes.CCLErrorNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_StatusCode = (HamJet.Types.InTechCCLTypes.EVSEStatus)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_ButtonState = (HamJet.Types.InTechCCLTypes.ButtonState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.CCL_ShutdownRequest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff01
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_ChargingState : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.WakeupReason CCL_WakeUpReason = new HamJet.Types.InTechCCLTypes.WakeupReason();
        public HamJet.Types.InTechCCLTypes.LockState CCL_LockState = new HamJet.Types.InTechCCLTypes.LockState();
        public HamJet.Types.InTechCCLTypes.HighVoltageSwitchState CCL_HVSWState = new HamJet.Types.InTechCCLTypes.HighVoltageSwitchState();
        public HamJet.Types.InTechCCLTypes.CCLState CCL_State = new HamJet.Types.InTechCCLTypes.CCLState();
        public HamJet.Types.InTechCCLTypes.CurrentBipolar CCL_TargetCurrent = new HamJet.Types.InTechCCLTypes.CurrentBipolar();
        public HamJet.Types.InTechCCLTypes.ChargingMode CCL_ChargingMode = new HamJet.Types.InTechCCLTypes.ChargingMode();
        public HamJet.Types.InTechCCLTypes.ChargingProtocol CCL_ActualChargingProtocol = new HamJet.Types.InTechCCLTypes.ChargingProtocol();
        public HamJet.Types.InTechCCLTypes.ResistanceShort CCL_ProximityPinResistor = new HamJet.Types.InTechCCLTypes.ResistanceShort();
        public HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback CCL_HVSWAllClosedFbk = new HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_WakeUpReasonMetadata = new FieldMetadata(nameof(CCL_WakeUpReason), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.WakeupReason));
        public static FieldMetadata CCL_LockStateMetadata = new FieldMetadata(nameof(CCL_LockState), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.LockState));
        public static FieldMetadata CCL_HVSWStateMetadata = new FieldMetadata(nameof(CCL_HVSWState), 3, 1, 4, typeof(HamJet.Types.InTechCCLTypes.HighVoltageSwitchState));
        public static FieldMetadata CCL_StateMetadata = new FieldMetadata(nameof(CCL_State), 4, 1, 4, typeof(HamJet.Types.InTechCCLTypes.CCLState));
        public static FieldMetadata CCL_TargetCurrentMetadata = new FieldMetadata(nameof(CCL_TargetCurrent), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentBipolar));
        public static FieldMetadata CCL_ChargingModeMetadata = new FieldMetadata(nameof(CCL_ChargingMode), 6, 1, 4, typeof(HamJet.Types.InTechCCLTypes.ChargingMode));
        public static FieldMetadata CCL_ActualChargingProtocolMetadata = new FieldMetadata(nameof(CCL_ActualChargingProtocol), 8, 1, 4, typeof(HamJet.Types.InTechCCLTypes.ChargingProtocol));
        public static FieldMetadata CCL_ProximityPinResistorMetadata = new FieldMetadata(nameof(CCL_ProximityPinResistor), 10, 1, 8, typeof(HamJet.Types.InTechCCLTypes.ResistanceShort));
        public static FieldMetadata CCL_HVSWAllClosedFbkMetadata = new FieldMetadata(nameof(CCL_HVSWAllClosedFbk), 11, 1, 2, typeof(HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_WakeUpReasonMetadata,
            CCL_LockStateMetadata,
            CCL_HVSWStateMetadata,
            CCL_StateMetadata,
            CCL_TargetCurrentMetadata,
            CCL_ChargingModeMetadata,
            CCL_ActualChargingProtocolMetadata,
            CCL_ProximityPinResistorMetadata,
            CCL_HVSWAllClosedFbkMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_ChargingState()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_ChargingState(HamJet.Types.InTechCCLTypes.WakeupReason ccl_wakeupreason, HamJet.Types.InTechCCLTypes.LockState ccl_lockstate, HamJet.Types.InTechCCLTypes.HighVoltageSwitchState ccl_hvswstate, HamJet.Types.InTechCCLTypes.CCLState ccl_state, HamJet.Types.InTechCCLTypes.CurrentBipolar ccl_targetcurrent, HamJet.Types.InTechCCLTypes.ChargingMode ccl_chargingmode, HamJet.Types.InTechCCLTypes.ChargingProtocol ccl_actualchargingprotocol, HamJet.Types.InTechCCLTypes.ResistanceShort ccl_proximitypinresistor, HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback ccl_hvswallclosedfbk)
        {
            
            this.CCL_WakeUpReason = ccl_wakeupreason;
            this.CCL_LockState = ccl_lockstate;
            this.CCL_HVSWState = ccl_hvswstate;
            this.CCL_State = ccl_state;
            this.CCL_TargetCurrent = ccl_targetcurrent;
            this.CCL_ChargingMode = ccl_chargingmode;
            this.CCL_ActualChargingProtocol = ccl_actualchargingprotocol;
            this.CCL_ProximityPinResistor = ccl_proximitypinresistor;
            this.CCL_HVSWAllClosedFbk = ccl_hvswallclosedfbk;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_WakeUpReason=" + CCL_WakeUpReason.ToString()
                     + " " +
                    "CCL_LockState=" + CCL_LockState.ToString()
                     + " " +
                    "CCL_HVSWState=" + CCL_HVSWState.ToString()
                     + " " +
                    "CCL_State=" + CCL_State.ToString()
                     + " " +
                    "CCL_TargetCurrent=" + CCL_TargetCurrent.ToString()
                     + " " +
                    "CCL_ChargingMode=" + CCL_ChargingMode.ToString()
                     + " " +
                    "CCL_ActualChargingProtocol=" + CCL_ActualChargingProtocol.ToString()
                     + " " +
                    "CCL_ProximityPinResistor=" + CCL_ProximityPinResistor.ToString()
                     + " " +
                    "CCL_HVSWAllClosedFbk=" + CCL_HVSWAllClosedFbk.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_ChargingState; }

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

                CCL_WakeUpReason.PackInto( packer );

                CCL_LockState.PackInto( packer );

                CCL_HVSWState.PackInto( packer );

                CCL_State.PackInto( packer );

                CCL_TargetCurrent.PackInto( packer );

                CCL_ChargingMode.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                CCL_ActualChargingProtocol.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                CCL_ProximityPinResistor.PackInto( packer );

                CCL_HVSWAllClosedFbk.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 6 bit fill
                packer.Add( 0, 6 );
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

            CCL_WakeUpReason.UnpackFrom( unpacker );

            CCL_LockState.UnpackFrom( unpacker );

            CCL_HVSWState.UnpackFrom( unpacker );

            CCL_State.UnpackFrom( unpacker );

            CCL_TargetCurrent.UnpackFrom( unpacker );

            CCL_ChargingMode.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            CCL_ActualChargingProtocol.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            CCL_ProximityPinResistor.UnpackFrom( unpacker );

            CCL_HVSWAllClosedFbk.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 6 bit fill
            unpacker.Skip(6);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_WakeUpReason):
                    value = this.CCL_WakeUpReason;
                    break;
                case nameof(this.CCL_LockState):
                    value = this.CCL_LockState;
                    break;
                case nameof(this.CCL_HVSWState):
                    value = this.CCL_HVSWState;
                    break;
                case nameof(this.CCL_State):
                    value = this.CCL_State;
                    break;
                case nameof(this.CCL_TargetCurrent):
                    value = this.CCL_TargetCurrent;
                    break;
                case nameof(this.CCL_ChargingMode):
                    value = this.CCL_ChargingMode;
                    break;
                case nameof(this.CCL_ActualChargingProtocol):
                    value = this.CCL_ActualChargingProtocol;
                    break;
                case nameof(this.CCL_ProximityPinResistor):
                    value = this.CCL_ProximityPinResistor;
                    break;
                case nameof(this.CCL_HVSWAllClosedFbk):
                    value = this.CCL_HVSWAllClosedFbk;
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
                    this.CCL_WakeUpReason = (HamJet.Types.InTechCCLTypes.WakeupReason)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CCL_LockState = (HamJet.Types.InTechCCLTypes.LockState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CCL_HVSWState = (HamJet.Types.InTechCCLTypes.HighVoltageSwitchState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_State = (HamJet.Types.InTechCCLTypes.CCLState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.CCL_TargetCurrent = (HamJet.Types.InTechCCLTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.CCL_ChargingMode = (HamJet.Types.InTechCCLTypes.ChargingMode)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.CCL_ActualChargingProtocol = (HamJet.Types.InTechCCLTypes.ChargingProtocol)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.CCL_ProximityPinResistor = (HamJet.Types.InTechCCLTypes.ResistanceShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.CCL_HVSWAllClosedFbk = (HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff02
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEChargingValues_1 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.BatteryEnergy EVSE_EnergyToBeDelivered = new HamJet.Types.InTechCCLTypes.BatteryEnergy();
        public HamJet.Types.InTechCCLTypes.CurrentVeryLowShort EVSE_PeakCurrentRipple = new HamJet.Types.InTechCCLTypes.CurrentVeryLowShort();
        public HamJet.Types.InTechCCLTypes.CurrentVeryLowShort EVSE_CurrentRegTolerance = new HamJet.Types.InTechCCLTypes.CurrentVeryLowShort();
        public HamJet.Types.InTechCCLTypes.EVSEState EVSE_State = new HamJet.Types.InTechCCLTypes.EVSEState();
        public bool EVSE_PowerLimitAchieved = new bool();
        public bool EVSE_CurrentLimitAchieved = new bool();
        public bool EVSE_VoltageLimitAchieved = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EnergyToBeDeliveredMetadata = new FieldMetadata(nameof(EVSE_EnergyToBeDelivered), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergy));
        public static FieldMetadata EVSE_PeakCurrentRippleMetadata = new FieldMetadata(nameof(EVSE_PeakCurrentRipple), 2, 1, 8, typeof(HamJet.Types.InTechCCLTypes.CurrentVeryLowShort));
        public static FieldMetadata EVSE_CurrentRegToleranceMetadata = new FieldMetadata(nameof(EVSE_CurrentRegTolerance), 3, 1, 8, typeof(HamJet.Types.InTechCCLTypes.CurrentVeryLowShort));
        public static FieldMetadata EVSE_StateMetadata = new FieldMetadata(nameof(EVSE_State), 4, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEState));
        public static FieldMetadata EVSE_PowerLimitAchievedMetadata = new FieldMetadata(nameof(EVSE_PowerLimitAchieved), 5, 1, 1, typeof(bool));
        public static FieldMetadata EVSE_CurrentLimitAchievedMetadata = new FieldMetadata(nameof(EVSE_CurrentLimitAchieved), 6, 1, 1, typeof(bool));
        public static FieldMetadata EVSE_VoltageLimitAchievedMetadata = new FieldMetadata(nameof(EVSE_VoltageLimitAchieved), 7, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EnergyToBeDeliveredMetadata,
            EVSE_PeakCurrentRippleMetadata,
            EVSE_CurrentRegToleranceMetadata,
            EVSE_StateMetadata,
            EVSE_PowerLimitAchievedMetadata,
            EVSE_CurrentLimitAchievedMetadata,
            EVSE_VoltageLimitAchievedMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEChargingValues_1()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEChargingValues_1(HamJet.Types.InTechCCLTypes.BatteryEnergy evse_energytobedelivered, HamJet.Types.InTechCCLTypes.CurrentVeryLowShort evse_peakcurrentripple, HamJet.Types.InTechCCLTypes.CurrentVeryLowShort evse_currentregtolerance, HamJet.Types.InTechCCLTypes.EVSEState evse_state, bool evse_powerlimitachieved, bool evse_currentlimitachieved, bool evse_voltagelimitachieved)
        {
            
            this.EVSE_EnergyToBeDelivered = evse_energytobedelivered;
            this.EVSE_PeakCurrentRipple = evse_peakcurrentripple;
            this.EVSE_CurrentRegTolerance = evse_currentregtolerance;
            this.EVSE_State = evse_state;
            this.EVSE_PowerLimitAchieved = evse_powerlimitachieved;
            this.EVSE_CurrentLimitAchieved = evse_currentlimitachieved;
            this.EVSE_VoltageLimitAchieved = evse_voltagelimitachieved;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EnergyToBeDelivered=" + EVSE_EnergyToBeDelivered.ToString()
                     + " " +
                    "EVSE_PeakCurrentRipple=" + EVSE_PeakCurrentRipple.ToString()
                     + " " +
                    "EVSE_CurrentRegTolerance=" + EVSE_CurrentRegTolerance.ToString()
                     + " " +
                    "EVSE_State=" + EVSE_State.ToString()
                     + " " +
                    "EVSE_PowerLimitAchieved=" + EVSE_PowerLimitAchieved.ToString()
                     + " " +
                    "EVSE_CurrentLimitAchieved=" + EVSE_CurrentLimitAchieved.ToString()
                     + " " +
                    "EVSE_VoltageLimitAchieved=" + EVSE_VoltageLimitAchieved.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEChargingValues_1; }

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

                EVSE_EnergyToBeDelivered.PackInto( packer );

                EVSE_PeakCurrentRipple.PackInto( packer );

                EVSE_CurrentRegTolerance.PackInto( packer );

                EVSE_State.PackInto( packer );

                EVSE_PowerLimitAchieved.PackInto( 1, packer );

                EVSE_CurrentLimitAchieved.PackInto( 1, packer );

                EVSE_VoltageLimitAchieved.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 24 bit fill
                packer.Add( 0, 24 );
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

            EVSE_EnergyToBeDelivered.UnpackFrom( unpacker );

            EVSE_PeakCurrentRipple.UnpackFrom( unpacker );

            EVSE_CurrentRegTolerance.UnpackFrom( unpacker );

            EVSE_State.UnpackFrom( unpacker );

            EVSE_PowerLimitAchieved.UnpackFrom( 1, unpacker );

            EVSE_CurrentLimitAchieved.UnpackFrom( 1, unpacker );

            EVSE_VoltageLimitAchieved.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EnergyToBeDelivered):
                    value = this.EVSE_EnergyToBeDelivered;
                    break;
                case nameof(this.EVSE_PeakCurrentRipple):
                    value = this.EVSE_PeakCurrentRipple;
                    break;
                case nameof(this.EVSE_CurrentRegTolerance):
                    value = this.EVSE_CurrentRegTolerance;
                    break;
                case nameof(this.EVSE_State):
                    value = this.EVSE_State;
                    break;
                case nameof(this.EVSE_PowerLimitAchieved):
                    value = this.EVSE_PowerLimitAchieved;
                    break;
                case nameof(this.EVSE_CurrentLimitAchieved):
                    value = this.EVSE_CurrentLimitAchieved;
                    break;
                case nameof(this.EVSE_VoltageLimitAchieved):
                    value = this.EVSE_VoltageLimitAchieved;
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
                    this.EVSE_EnergyToBeDelivered = (HamJet.Types.InTechCCLTypes.BatteryEnergy)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_PeakCurrentRipple = (HamJet.Types.InTechCCLTypes.CurrentVeryLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_CurrentRegTolerance = (HamJet.Types.InTechCCLTypes.CurrentVeryLowShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_State = (HamJet.Types.InTechCCLTypes.EVSEState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_PowerLimitAchieved = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.EVSE_CurrentLimitAchieved = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.EVSE_VoltageLimitAchieved = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff03
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEMaxLimits : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CurrentHigh EVSE_MaximumCurrentLimit = new HamJet.Types.InTechCCLTypes.CurrentHigh();
        public HamJet.Types.InTechCCLTypes.Voltage EVSE_MaximumVoltageLimit = new HamJet.Types.InTechCCLTypes.Voltage();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MaximumPowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.RampRate EVSE_PowerRampLimitation = new HamJet.Types.InTechCCLTypes.RampRate();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_MaximumCurrentLimitMetadata = new FieldMetadata(nameof(EVSE_MaximumCurrentLimit), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentHigh));
        public static FieldMetadata EVSE_MaximumVoltageLimitMetadata = new FieldMetadata(nameof(EVSE_MaximumVoltageLimit), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));
        public static FieldMetadata EVSE_MaximumPowerLimitMetadata = new FieldMetadata(nameof(EVSE_MaximumPowerLimit), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata EVSE_PowerRampLimitationMetadata = new FieldMetadata(nameof(EVSE_PowerRampLimitation), 4, 1, 8, typeof(HamJet.Types.InTechCCLTypes.RampRate));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_MaximumCurrentLimitMetadata,
            EVSE_MaximumVoltageLimitMetadata,
            EVSE_MaximumPowerLimitMetadata,
            EVSE_PowerRampLimitationMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEMaxLimits()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEMaxLimits(HamJet.Types.InTechCCLTypes.CurrentHigh evse_maximumcurrentlimit, HamJet.Types.InTechCCLTypes.Voltage evse_maximumvoltagelimit, HamJet.Types.InTechCCLTypes.PowerHigh evse_maximumpowerlimit, HamJet.Types.InTechCCLTypes.RampRate evse_powerramplimitation)
        {
            
            this.EVSE_MaximumCurrentLimit = evse_maximumcurrentlimit;
            this.EVSE_MaximumVoltageLimit = evse_maximumvoltagelimit;
            this.EVSE_MaximumPowerLimit = evse_maximumpowerlimit;
            this.EVSE_PowerRampLimitation = evse_powerramplimitation;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_MaximumCurrentLimit=" + EVSE_MaximumCurrentLimit.ToString()
                     + " " +
                    "EVSE_MaximumVoltageLimit=" + EVSE_MaximumVoltageLimit.ToString()
                     + " " +
                    "EVSE_MaximumPowerLimit=" + EVSE_MaximumPowerLimit.ToString()
                     + " " +
                    "EVSE_PowerRampLimitation=" + EVSE_PowerRampLimitation.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEMaxLimits; }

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

                EVSE_MaximumCurrentLimit.PackInto( packer );

                EVSE_MaximumVoltageLimit.PackInto( packer );

                EVSE_MaximumPowerLimit.PackInto( packer );

                EVSE_PowerRampLimitation.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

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

            EVSE_MaximumCurrentLimit.UnpackFrom( unpacker );

            EVSE_MaximumVoltageLimit.UnpackFrom( unpacker );

            EVSE_MaximumPowerLimit.UnpackFrom( unpacker );

            EVSE_PowerRampLimitation.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_MaximumCurrentLimit):
                    value = this.EVSE_MaximumCurrentLimit;
                    break;
                case nameof(this.EVSE_MaximumVoltageLimit):
                    value = this.EVSE_MaximumVoltageLimit;
                    break;
                case nameof(this.EVSE_MaximumPowerLimit):
                    value = this.EVSE_MaximumPowerLimit;
                    break;
                case nameof(this.EVSE_PowerRampLimitation):
                    value = this.EVSE_PowerRampLimitation;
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
                    this.EVSE_MaximumCurrentLimit = (HamJet.Types.InTechCCLTypes.CurrentHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_MaximumVoltageLimit = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_MaximumPowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_PowerRampLimitation = (HamJet.Types.InTechCCLTypes.RampRate)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff04
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEMinLimits : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CurrentBipolar EVSE_MinimumCurrentLimit = new HamJet.Types.InTechCCLTypes.CurrentBipolar();
        public HamJet.Types.InTechCCLTypes.Voltage EVSE_MinimumVoltageLimit = new HamJet.Types.InTechCCLTypes.Voltage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_MinimumCurrentLimitMetadata = new FieldMetadata(nameof(EVSE_MinimumCurrentLimit), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentBipolar));
        public static FieldMetadata EVSE_MinimumVoltageLimitMetadata = new FieldMetadata(nameof(EVSE_MinimumVoltageLimit), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_MinimumCurrentLimitMetadata,
            EVSE_MinimumVoltageLimitMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEMinLimits()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEMinLimits(HamJet.Types.InTechCCLTypes.CurrentBipolar evse_minimumcurrentlimit, HamJet.Types.InTechCCLTypes.Voltage evse_minimumvoltagelimit)
        {
            
            this.EVSE_MinimumCurrentLimit = evse_minimumcurrentlimit;
            this.EVSE_MinimumVoltageLimit = evse_minimumvoltagelimit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_MinimumCurrentLimit=" + EVSE_MinimumCurrentLimit.ToString()
                     + " " +
                    "EVSE_MinimumVoltageLimit=" + EVSE_MinimumVoltageLimit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEMinLimits; }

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

                EVSE_MinimumCurrentLimit.PackInto( packer );

                EVSE_MinimumVoltageLimit.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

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
            if ( bufferLength < 4 )
            {
                // Fail - message too small!
                return false;
            }

            EVSE_MinimumCurrentLimit.UnpackFrom( unpacker );

            EVSE_MinimumVoltageLimit.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_MinimumCurrentLimit):
                    value = this.EVSE_MinimumCurrentLimit;
                    break;
                case nameof(this.EVSE_MinimumVoltageLimit):
                    value = this.EVSE_MinimumVoltageLimit;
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
                    this.EVSE_MinimumCurrentLimit = (HamJet.Types.InTechCCLTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_MinimumVoltageLimit = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff05
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_VersionInformation : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte CCL_HWVersion = new byte();
        public byte CCL_CANVersion = new byte();
        public byte CCL_SWMajorVersion = new byte();
        public byte CCL_SWBuildVersion = new byte();
        public byte CCL_SWMinorVersion = new byte();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_HWVersionMetadata = new FieldMetadata(nameof(CCL_HWVersion), 1, 1, 8, typeof(byte));
        public static FieldMetadata CCL_CANVersionMetadata = new FieldMetadata(nameof(CCL_CANVersion), 2, 1, 8, typeof(byte));
        public static FieldMetadata CCL_SWMajorVersionMetadata = new FieldMetadata(nameof(CCL_SWMajorVersion), 3, 1, 8, typeof(byte));
        public static FieldMetadata CCL_SWBuildVersionMetadata = new FieldMetadata(nameof(CCL_SWBuildVersion), 4, 1, 8, typeof(byte));
        public static FieldMetadata CCL_SWMinorVersionMetadata = new FieldMetadata(nameof(CCL_SWMinorVersion), 5, 1, 8, typeof(byte));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_HWVersionMetadata,
            CCL_CANVersionMetadata,
            CCL_SWMajorVersionMetadata,
            CCL_SWBuildVersionMetadata,
            CCL_SWMinorVersionMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_VersionInformation()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_VersionInformation(byte ccl_hwversion, byte ccl_canversion, byte ccl_swmajorversion, byte ccl_swbuildversion, byte ccl_swminorversion)
        {
            
            this.CCL_HWVersion = ccl_hwversion;
            this.CCL_CANVersion = ccl_canversion;
            this.CCL_SWMajorVersion = ccl_swmajorversion;
            this.CCL_SWBuildVersion = ccl_swbuildversion;
            this.CCL_SWMinorVersion = ccl_swminorversion;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_HWVersion=" + CCL_HWVersion.ToString()
                     + " " +
                    "CCL_CANVersion=" + CCL_CANVersion.ToString()
                     + " " +
                    "CCL_SWMajorVersion=" + CCL_SWMajorVersion.ToString()
                     + " " +
                    "CCL_SWBuildVersion=" + CCL_SWBuildVersion.ToString()
                     + " " +
                    "CCL_SWMinorVersion=" + CCL_SWMinorVersion.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_VersionInformation; }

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

                CCL_HWVersion.PackInto( 8, packer );

                CCL_CANVersion.PackInto( 8, packer );

                CCL_SWMajorVersion.PackInto( 8, packer );

                CCL_SWBuildVersion.PackInto( 8, packer );

                CCL_SWMinorVersion.PackInto( 8, packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 24 bit fill
                packer.Add( 0, 24 );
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

            CCL_HWVersion.UnpackFrom( 8, unpacker );

            CCL_CANVersion.UnpackFrom( 8, unpacker );

            CCL_SWMajorVersion.UnpackFrom( 8, unpacker );

            CCL_SWBuildVersion.UnpackFrom( 8, unpacker );

            CCL_SWMinorVersion.UnpackFrom( 8, unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_HWVersion):
                    value = this.CCL_HWVersion;
                    break;
                case nameof(this.CCL_CANVersion):
                    value = this.CCL_CANVersion;
                    break;
                case nameof(this.CCL_SWMajorVersion):
                    value = this.CCL_SWMajorVersion;
                    break;
                case nameof(this.CCL_SWBuildVersion):
                    value = this.CCL_SWBuildVersion;
                    break;
                case nameof(this.CCL_SWMinorVersion):
                    value = this.CCL_SWMinorVersion;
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
                    this.CCL_HWVersion = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CCL_CANVersion = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CCL_SWMajorVersion = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_SWBuildVersion = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.CCL_SWMinorVersion = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff06
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_SafePlugStates : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte CCL_CRC = new byte();
        public HamJet.Types.InTechCCLTypes.CounterShort CCL_SequenceCounter = new HamJet.Types.InTechCCLTypes.CounterShort();
        public HamJet.Types.InTechCCLTypes.SwitchStateDemand CCL_HVSW1StateRequest = new HamJet.Types.InTechCCLTypes.SwitchStateDemand();
        public HamJet.Types.InTechCCLTypes.SwitchStateDemand CCL_HVSW2StateRequest = new HamJet.Types.InTechCCLTypes.SwitchStateDemand();
        public HamJet.Types.InTechCCLTypes.PlugState CCL_PlugState = new HamJet.Types.InTechCCLTypes.PlugState();
        public HamJet.Types.InTechCCLTypes.SwitchStateFeedback CCL_IL1State = new HamJet.Types.InTechCCLTypes.SwitchStateFeedback();
        public HamJet.Types.InTechCCLTypes.SwitchStateFeedback CCL_IL2State = new HamJet.Types.InTechCCLTypes.SwitchStateFeedback();
        public bool CCL_EmergencyShutdown = new bool();
        public HamJet.Types.InTechCCLTypes.Discrete CCL_DeactivateEVIsoMeasurement = new HamJet.Types.InTechCCLTypes.Discrete();
        public HamJet.Types.InTechCCLTypes.CCSPlugType CCL_SafeProximityPinState = new HamJet.Types.InTechCCLTypes.CCSPlugType();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_CRCMetadata = new FieldMetadata(nameof(CCL_CRC), 1, 1, 8, typeof(byte));
        public static FieldMetadata CCL_SequenceCounterMetadata = new FieldMetadata(nameof(CCL_SequenceCounter), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.CounterShort));
        public static FieldMetadata CCL_HVSW1StateRequestMetadata = new FieldMetadata(nameof(CCL_HVSW1StateRequest), 3, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SwitchStateDemand));
        public static FieldMetadata CCL_HVSW2StateRequestMetadata = new FieldMetadata(nameof(CCL_HVSW2StateRequest), 4, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SwitchStateDemand));
        public static FieldMetadata CCL_PlugStateMetadata = new FieldMetadata(nameof(CCL_PlugState), 5, 1, 4, typeof(HamJet.Types.InTechCCLTypes.PlugState));
        public static FieldMetadata CCL_IL1StateMetadata = new FieldMetadata(nameof(CCL_IL1State), 6, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SwitchStateFeedback));
        public static FieldMetadata CCL_IL2StateMetadata = new FieldMetadata(nameof(CCL_IL2State), 7, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SwitchStateFeedback));
        public static FieldMetadata CCL_EmergencyShutdownMetadata = new FieldMetadata(nameof(CCL_EmergencyShutdown), 8, 1, 1, typeof(bool));
        public static FieldMetadata CCL_DeactivateEVIsoMeasurementMetadata = new FieldMetadata(nameof(CCL_DeactivateEVIsoMeasurement), 10, 1, 2, typeof(HamJet.Types.InTechCCLTypes.Discrete));
        public static FieldMetadata CCL_SafeProximityPinStateMetadata = new FieldMetadata(nameof(CCL_SafeProximityPinState), 11, 1, 4, typeof(HamJet.Types.InTechCCLTypes.CCSPlugType));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_CRCMetadata,
            CCL_SequenceCounterMetadata,
            CCL_HVSW1StateRequestMetadata,
            CCL_HVSW2StateRequestMetadata,
            CCL_PlugStateMetadata,
            CCL_IL1StateMetadata,
            CCL_IL2StateMetadata,
            CCL_EmergencyShutdownMetadata,
            CCL_DeactivateEVIsoMeasurementMetadata,
            CCL_SafeProximityPinStateMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_SafePlugStates()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_SafePlugStates(byte ccl_crc, HamJet.Types.InTechCCLTypes.CounterShort ccl_sequencecounter, HamJet.Types.InTechCCLTypes.SwitchStateDemand ccl_hvsw1staterequest, HamJet.Types.InTechCCLTypes.SwitchStateDemand ccl_hvsw2staterequest, HamJet.Types.InTechCCLTypes.PlugState ccl_plugstate, HamJet.Types.InTechCCLTypes.SwitchStateFeedback ccl_il1state, HamJet.Types.InTechCCLTypes.SwitchStateFeedback ccl_il2state, bool ccl_emergencyshutdown, HamJet.Types.InTechCCLTypes.Discrete ccl_deactivateevisomeasurement, HamJet.Types.InTechCCLTypes.CCSPlugType ccl_safeproximitypinstate)
        {
            
            this.CCL_CRC = ccl_crc;
            this.CCL_SequenceCounter = ccl_sequencecounter;
            this.CCL_HVSW1StateRequest = ccl_hvsw1staterequest;
            this.CCL_HVSW2StateRequest = ccl_hvsw2staterequest;
            this.CCL_PlugState = ccl_plugstate;
            this.CCL_IL1State = ccl_il1state;
            this.CCL_IL2State = ccl_il2state;
            this.CCL_EmergencyShutdown = ccl_emergencyshutdown;
            this.CCL_DeactivateEVIsoMeasurement = ccl_deactivateevisomeasurement;
            this.CCL_SafeProximityPinState = ccl_safeproximitypinstate;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_CRC=" + CCL_CRC.ToString()
                     + " " +
                    "CCL_SequenceCounter=" + CCL_SequenceCounter.ToString()
                     + " " +
                    "CCL_HVSW1StateRequest=" + CCL_HVSW1StateRequest.ToString()
                     + " " +
                    "CCL_HVSW2StateRequest=" + CCL_HVSW2StateRequest.ToString()
                     + " " +
                    "CCL_PlugState=" + CCL_PlugState.ToString()
                     + " " +
                    "CCL_IL1State=" + CCL_IL1State.ToString()
                     + " " +
                    "CCL_IL2State=" + CCL_IL2State.ToString()
                     + " " +
                    "CCL_EmergencyShutdown=" + CCL_EmergencyShutdown.ToString()
                     + " " +
                    "CCL_DeactivateEVIsoMeasurement=" + CCL_DeactivateEVIsoMeasurement.ToString()
                     + " " +
                    "CCL_SafeProximityPinState=" + CCL_SafeProximityPinState.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_SafePlugStates; }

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

                CCL_CRC.PackInto( 8, packer );

                CCL_SequenceCounter.PackInto( packer );

                CCL_HVSW1StateRequest.PackInto( packer );

                CCL_HVSW2StateRequest.PackInto( packer );

                CCL_PlugState.PackInto( packer );

                CCL_IL1State.PackInto( packer );

                CCL_IL2State.PackInto( packer );

                CCL_EmergencyShutdown.PackInto( 1, packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                CCL_DeactivateEVIsoMeasurement.PackInto( packer );

                CCL_SafeProximityPinState.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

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
            if ( bufferLength < 4 )
            {
                // Fail - message too small!
                return false;
            }

            CCL_CRC.UnpackFrom( 8, unpacker );

            CCL_SequenceCounter.UnpackFrom( unpacker );

            CCL_HVSW1StateRequest.UnpackFrom( unpacker );

            CCL_HVSW2StateRequest.UnpackFrom( unpacker );

            CCL_PlugState.UnpackFrom( unpacker );

            CCL_IL1State.UnpackFrom( unpacker );

            CCL_IL2State.UnpackFrom( unpacker );

            CCL_EmergencyShutdown.UnpackFrom( 1, unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            CCL_DeactivateEVIsoMeasurement.UnpackFrom( unpacker );

            CCL_SafeProximityPinState.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_CRC):
                    value = this.CCL_CRC;
                    break;
                case nameof(this.CCL_SequenceCounter):
                    value = this.CCL_SequenceCounter;
                    break;
                case nameof(this.CCL_HVSW1StateRequest):
                    value = this.CCL_HVSW1StateRequest;
                    break;
                case nameof(this.CCL_HVSW2StateRequest):
                    value = this.CCL_HVSW2StateRequest;
                    break;
                case nameof(this.CCL_PlugState):
                    value = this.CCL_PlugState;
                    break;
                case nameof(this.CCL_IL1State):
                    value = this.CCL_IL1State;
                    break;
                case nameof(this.CCL_IL2State):
                    value = this.CCL_IL2State;
                    break;
                case nameof(this.CCL_EmergencyShutdown):
                    value = this.CCL_EmergencyShutdown;
                    break;
                case nameof(this.CCL_DeactivateEVIsoMeasurement):
                    value = this.CCL_DeactivateEVIsoMeasurement;
                    break;
                case nameof(this.CCL_SafeProximityPinState):
                    value = this.CCL_SafeProximityPinState;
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
                    this.CCL_CRC = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CCL_SequenceCounter = (HamJet.Types.InTechCCLTypes.CounterShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CCL_HVSW1StateRequest = (HamJet.Types.InTechCCLTypes.SwitchStateDemand)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_HVSW2StateRequest = (HamJet.Types.InTechCCLTypes.SwitchStateDemand)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.CCL_PlugState = (HamJet.Types.InTechCCLTypes.PlugState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.CCL_IL1State = (HamJet.Types.InTechCCLTypes.SwitchStateFeedback)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.CCL_IL2State = (HamJet.Types.InTechCCLTypes.SwitchStateFeedback)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.CCL_EmergencyShutdown = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.CCL_DeactivateEVIsoMeasurement = (HamJet.Types.InTechCCLTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 11:
                    this.CCL_SafeProximityPinState = (HamJet.Types.InTechCCLTypes.CCSPlugType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff07
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEChargingValues_2 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CurrentBipolar EVSE_PresentCurrent = new HamJet.Types.InTechCCLTypes.CurrentBipolar();
        public HamJet.Types.InTechCCLTypes.Voltage EVSE_PresentVoltage = new HamJet.Types.InTechCCLTypes.Voltage();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_PresentCurrentMetadata = new FieldMetadata(nameof(EVSE_PresentCurrent), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentBipolar));
        public static FieldMetadata EVSE_PresentVoltageMetadata = new FieldMetadata(nameof(EVSE_PresentVoltage), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_PresentCurrentMetadata,
            EVSE_PresentVoltageMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEChargingValues_2()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEChargingValues_2(HamJet.Types.InTechCCLTypes.CurrentBipolar evse_presentcurrent, HamJet.Types.InTechCCLTypes.Voltage evse_presentvoltage)
        {
            
            this.EVSE_PresentCurrent = evse_presentcurrent;
            this.EVSE_PresentVoltage = evse_presentvoltage;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_PresentCurrent=" + EVSE_PresentCurrent.ToString()
                     + " " +
                    "EVSE_PresentVoltage=" + EVSE_PresentVoltage.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEChargingValues_2; }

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

                EVSE_PresentCurrent.PackInto( packer );

                EVSE_PresentVoltage.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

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
            if ( bufferLength < 4 )
            {
                // Fail - message too small!
                return false;
            }

            EVSE_PresentCurrent.UnpackFrom( unpacker );

            EVSE_PresentVoltage.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 32 bit fill
            unpacker.Skip(32);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_PresentCurrent):
                    value = this.EVSE_PresentCurrent;
                    break;
                case nameof(this.EVSE_PresentVoltage):
                    value = this.EVSE_PresentVoltage;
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
                    this.EVSE_PresentCurrent = (HamJet.Types.InTechCCLTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_PresentVoltage = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the base variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_EVSEID_Mux'.
    //  This PG should not be sent directly.: 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = new HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber evse_evseid_mux)
        {
            
            this.EVSE_EVSEID_Mux = evse_evseid_mux;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID; }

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

                // 56 bit fill
                packer.AddULong( 0, 56 );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            // 56 bit fill
            unpacker.Skip(56);

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                case 2:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the '1' variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID_1 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.IDSegment EVSE_EVSEID1 = new HamJet.Types.InTechCCLTypes.IDSegment();
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber.EVSEID1;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID1Metadata = new FieldMetadata(nameof(EVSE_EVSEID1), 1, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID1Metadata,
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID_1()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID_1(HamJet.Types.InTechCCLTypes.IDSegment evse_evseid1)
        {
            
            this.EVSE_EVSEID1 = evse_evseid1;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID1=" + EVSE_EVSEID1.ToString()
                     + " " +
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID_1; }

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

                EVSE_EVSEID1.PackInto( packer );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            EVSE_EVSEID1.UnpackFrom( unpacker );

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID1):
                    value = this.EVSE_EVSEID1;
                    break;
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                    this.EVSE_EVSEID1 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the '2' variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID_2 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.IDSegment EVSE_EVSEID2 = new HamJet.Types.InTechCCLTypes.IDSegment();
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber.EVSEID2;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID2Metadata = new FieldMetadata(nameof(EVSE_EVSEID2), 1, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID2Metadata,
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID_2()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID_2(HamJet.Types.InTechCCLTypes.IDSegment evse_evseid2)
        {
            
            this.EVSE_EVSEID2 = evse_evseid2;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID2=" + EVSE_EVSEID2.ToString()
                     + " " +
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID_2; }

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

                EVSE_EVSEID2.PackInto( packer );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            EVSE_EVSEID2.UnpackFrom( unpacker );

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID2):
                    value = this.EVSE_EVSEID2;
                    break;
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                    this.EVSE_EVSEID2 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the '3' variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID_3 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.IDSegment EVSE_EVSEID3 = new HamJet.Types.InTechCCLTypes.IDSegment();
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber.EVSEID3;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID3Metadata = new FieldMetadata(nameof(EVSE_EVSEID3), 1, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID3Metadata,
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID_3()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID_3(HamJet.Types.InTechCCLTypes.IDSegment evse_evseid3)
        {
            
            this.EVSE_EVSEID3 = evse_evseid3;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID3=" + EVSE_EVSEID3.ToString()
                     + " " +
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID_3; }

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

                EVSE_EVSEID3.PackInto( packer );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            EVSE_EVSEID3.UnpackFrom( unpacker );

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID3):
                    value = this.EVSE_EVSEID3;
                    break;
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                    this.EVSE_EVSEID3 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the '4' variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID_4 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.IDSegment EVSE_EVSEID4 = new HamJet.Types.InTechCCLTypes.IDSegment();
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber.EVSEID4;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID4Metadata = new FieldMetadata(nameof(EVSE_EVSEID4), 1, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID4Metadata,
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID_4()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID_4(HamJet.Types.InTechCCLTypes.IDSegment evse_evseid4)
        {
            
            this.EVSE_EVSEID4 = evse_evseid4;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID4=" + EVSE_EVSEID4.ToString()
                     + " " +
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID_4; }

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

                EVSE_EVSEID4.PackInto( packer );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            EVSE_EVSEID4.UnpackFrom( unpacker );

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID4):
                    value = this.EVSE_EVSEID4;
                    break;
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                    this.EVSE_EVSEID4 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the '5' variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID_5 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.IDSegment EVSE_EVSEID5 = new HamJet.Types.InTechCCLTypes.IDSegment();
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber.EVSEID5;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID5Metadata = new FieldMetadata(nameof(EVSE_EVSEID5), 1, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID5Metadata,
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID_5()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID_5(HamJet.Types.InTechCCLTypes.IDSegment evse_evseid5)
        {
            
            this.EVSE_EVSEID5 = evse_evseid5;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID5=" + EVSE_EVSEID5.ToString()
                     + " " +
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID_5; }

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

                EVSE_EVSEID5.PackInto( packer );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            EVSE_EVSEID5.UnpackFrom( unpacker );

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID5):
                    value = this.EVSE_EVSEID5;
                    break;
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                    this.EVSE_EVSEID5 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the '6' variant for the multiplexed PG 'CCL_EVSEID'.
    //  All variants share the same PGN: 65288.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEID_6 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEFinalIDSegmentTruncated EVSE_EVSEID6 = new HamJet.Types.InTechCCLTypes.EVSEFinalIDSegmentTruncated();
        public HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber EVSE_EVSEID_Mux = HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber.EVSEID6;

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_EVSEID6Metadata = new FieldMetadata(nameof(EVSE_EVSEID6), 1, 1, 24, typeof(HamJet.Types.InTechCCLTypes.EVSEFinalIDSegmentTruncated));
        public static FieldMetadata EVSE_EVSEID_MuxMetadata = new FieldMetadata(nameof(EVSE_EVSEID_Mux), 3, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_EVSEID6Metadata,
            EVSE_EVSEID_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEID_6()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEID_6(HamJet.Types.InTechCCLTypes.EVSEFinalIDSegmentTruncated evse_evseid6)
        {
            
            this.EVSE_EVSEID6 = evse_evseid6;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_EVSEID6=" + EVSE_EVSEID6.ToString()
                     + " " +
                    "EVSE_EVSEID_Mux=" + EVSE_EVSEID_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEID_6; }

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

                EVSE_EVSEID6.PackInto( packer );

                // 32 bit fill
                packer.Add( 0, 32 );

                EVSE_EVSEID_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );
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

            EVSE_EVSEID6.UnpackFrom( unpacker );

            // 32 bit fill
            unpacker.Skip(32);

            EVSE_EVSEID_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_EVSEID6):
                    value = this.EVSE_EVSEID6;
                    break;
                case nameof(this.EVSE_EVSEID_Mux):
                    value = this.EVSE_EVSEID_Mux;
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
                    this.EVSE_EVSEID6 = (HamJet.Types.InTechCCLTypes.EVSEFinalIDSegmentTruncated)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_EVSEID_Mux = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff09
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_Temperature : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.Temperature CCL_InletDCTemperature = new HamJet.Types.InTechCCLTypes.Temperature();
        public HamJet.Types.InTechCCLTypes.Temperature CCL_InletPT1Temperature = new HamJet.Types.InTechCCLTypes.Temperature();
        public HamJet.Types.InTechCCLTypes.Temperature CCL_InletPT2Temperature = new HamJet.Types.InTechCCLTypes.Temperature();
        public HamJet.Types.InTechCCLTypes.Temperature CCL_AuxiliaryTemperature = new HamJet.Types.InTechCCLTypes.Temperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_InletDCTemperatureMetadata = new FieldMetadata(nameof(CCL_InletDCTemperature), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Temperature));
        public static FieldMetadata CCL_InletPT1TemperatureMetadata = new FieldMetadata(nameof(CCL_InletPT1Temperature), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Temperature));
        public static FieldMetadata CCL_InletPT2TemperatureMetadata = new FieldMetadata(nameof(CCL_InletPT2Temperature), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Temperature));
        public static FieldMetadata CCL_AuxiliaryTemperatureMetadata = new FieldMetadata(nameof(CCL_AuxiliaryTemperature), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Temperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_InletDCTemperatureMetadata,
            CCL_InletPT1TemperatureMetadata,
            CCL_InletPT2TemperatureMetadata,
            CCL_AuxiliaryTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_Temperature()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_Temperature(HamJet.Types.InTechCCLTypes.Temperature ccl_inletdctemperature, HamJet.Types.InTechCCLTypes.Temperature ccl_inletpt1temperature, HamJet.Types.InTechCCLTypes.Temperature ccl_inletpt2temperature, HamJet.Types.InTechCCLTypes.Temperature ccl_auxiliarytemperature)
        {
            
            this.CCL_InletDCTemperature = ccl_inletdctemperature;
            this.CCL_InletPT1Temperature = ccl_inletpt1temperature;
            this.CCL_InletPT2Temperature = ccl_inletpt2temperature;
            this.CCL_AuxiliaryTemperature = ccl_auxiliarytemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_InletDCTemperature=" + CCL_InletDCTemperature.ToString()
                     + " " +
                    "CCL_InletPT1Temperature=" + CCL_InletPT1Temperature.ToString()
                     + " " +
                    "CCL_InletPT2Temperature=" + CCL_InletPT2Temperature.ToString()
                     + " " +
                    "CCL_AuxiliaryTemperature=" + CCL_AuxiliaryTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_Temperature; }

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

                CCL_InletDCTemperature.PackInto( packer );

                CCL_InletPT1Temperature.PackInto( packer );

                CCL_InletPT2Temperature.PackInto( packer );

                CCL_AuxiliaryTemperature.PackInto( packer );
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

            CCL_InletDCTemperature.UnpackFrom( unpacker );

            CCL_InletPT1Temperature.UnpackFrom( unpacker );

            CCL_InletPT2Temperature.UnpackFrom( unpacker );

            CCL_AuxiliaryTemperature.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_InletDCTemperature):
                    value = this.CCL_InletDCTemperature;
                    break;
                case nameof(this.CCL_InletPT1Temperature):
                    value = this.CCL_InletPT1Temperature;
                    break;
                case nameof(this.CCL_InletPT2Temperature):
                    value = this.CCL_InletPT2Temperature;
                    break;
                case nameof(this.CCL_AuxiliaryTemperature):
                    value = this.CCL_AuxiliaryTemperature;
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
                    this.CCL_InletDCTemperature = (HamJet.Types.InTechCCLTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CCL_InletPT1Temperature = (HamJet.Types.InTechCCLTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CCL_InletPT2Temperature = (HamJet.Types.InTechCCLTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_AuxiliaryTemperature = (HamJet.Types.InTechCCLTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff0a
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_External_AC : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CCSPlugType CCL_ProximityPinState = new HamJet.Types.InTechCCLTypes.CCSPlugType();
        public HamJet.Types.InTechCCLTypes.ControlPilotState CCL_ControlPilotState = new HamJet.Types.InTechCCLTypes.ControlPilotState();
        public bool CCL_ACChargingPossible = new bool();
        public HamJet.Types.InTechCCLTypes.DutyCycle CCL_ControlPilotDutyCycle = new HamJet.Types.InTechCCLTypes.DutyCycle();
        public HamJet.Types.InTechCCLTypes.Temperature CCL_InletACTemperature = new HamJet.Types.InTechCCLTypes.Temperature();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_ProximityPinStateMetadata = new FieldMetadata(nameof(CCL_ProximityPinState), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.CCSPlugType));
        public static FieldMetadata CCL_ControlPilotStateMetadata = new FieldMetadata(nameof(CCL_ControlPilotState), 4, 1, 4, typeof(HamJet.Types.InTechCCLTypes.ControlPilotState));
        public static FieldMetadata CCL_ACChargingPossibleMetadata = new FieldMetadata(nameof(CCL_ACChargingPossible), 6, 1, 1, typeof(bool));
        public static FieldMetadata CCL_ControlPilotDutyCycleMetadata = new FieldMetadata(nameof(CCL_ControlPilotDutyCycle), 7, 1, 7, typeof(HamJet.Types.InTechCCLTypes.DutyCycle));
        public static FieldMetadata CCL_InletACTemperatureMetadata = new FieldMetadata(nameof(CCL_InletACTemperature), 8, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Temperature));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_ProximityPinStateMetadata,
            CCL_ControlPilotStateMetadata,
            CCL_ACChargingPossibleMetadata,
            CCL_ControlPilotDutyCycleMetadata,
            CCL_InletACTemperatureMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_External_AC()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_External_AC(HamJet.Types.InTechCCLTypes.CCSPlugType ccl_proximitypinstate, HamJet.Types.InTechCCLTypes.ControlPilotState ccl_controlpilotstate, bool ccl_acchargingpossible, HamJet.Types.InTechCCLTypes.DutyCycle ccl_controlpilotdutycycle, HamJet.Types.InTechCCLTypes.Temperature ccl_inletactemperature)
        {
            
            this.CCL_ProximityPinState = ccl_proximitypinstate;
            this.CCL_ControlPilotState = ccl_controlpilotstate;
            this.CCL_ACChargingPossible = ccl_acchargingpossible;
            this.CCL_ControlPilotDutyCycle = ccl_controlpilotdutycycle;
            this.CCL_InletACTemperature = ccl_inletactemperature;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_ProximityPinState=" + CCL_ProximityPinState.ToString()
                     + " " +
                    "CCL_ControlPilotState=" + CCL_ControlPilotState.ToString()
                     + " " +
                    "CCL_ACChargingPossible=" + CCL_ACChargingPossible.ToString()
                     + " " +
                    "CCL_ControlPilotDutyCycle=" + CCL_ControlPilotDutyCycle.ToString()
                     + " " +
                    "CCL_InletACTemperature=" + CCL_InletACTemperature.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_External_AC; }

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

                // 8 bit fill
                packer.Add( 0, 8 );

                CCL_ProximityPinState.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                CCL_ControlPilotState.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                CCL_ACChargingPossible.PackInto( 1, packer );

                CCL_ControlPilotDutyCycle.PackInto( packer );

                CCL_InletACTemperature.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 16 bit fill
                packer.Add( 0, 16 );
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

            // 8 bit fill
            unpacker.Skip(8);

            CCL_ProximityPinState.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            CCL_ControlPilotState.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            CCL_ACChargingPossible.UnpackFrom( 1, unpacker );

            CCL_ControlPilotDutyCycle.UnpackFrom( unpacker );

            CCL_InletACTemperature.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_ProximityPinState):
                    value = this.CCL_ProximityPinState;
                    break;
                case nameof(this.CCL_ControlPilotState):
                    value = this.CCL_ControlPilotState;
                    break;
                case nameof(this.CCL_ACChargingPossible):
                    value = this.CCL_ACChargingPossible;
                    break;
                case nameof(this.CCL_ControlPilotDutyCycle):
                    value = this.CCL_ControlPilotDutyCycle;
                    break;
                case nameof(this.CCL_InletACTemperature):
                    value = this.CCL_InletACTemperature;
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
                case 2:
                    this.CCL_ProximityPinState = (HamJet.Types.InTechCCLTypes.CCSPlugType)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_ControlPilotState = (HamJet.Types.InTechCCLTypes.ControlPilotState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.CCL_ACChargingPossible = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.CCL_ControlPilotDutyCycle = (HamJet.Types.InTechCCLTypes.DutyCycle)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.CCL_InletACTemperature = (HamJet.Types.InTechCCLTypes.Temperature)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the base variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_ACDCPower_Mux'.
    //  This PG should not be sent directly.: 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = new HamJet.Types.InTechCCLTypes.EVSEACDCParameterID();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_ACDCPower_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID evse_acdcpower_mux)
        {
            
            this.EVSE_ACDCPower_Mux = evse_acdcpower_mux;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower; }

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

                // 12 bit fill
                packer.Add( 0, 12 );

                EVSE_ACDCPower_Mux.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 48 bit fill
                packer.AddULong( 0, 48 );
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

            // 12 bit fill
            unpacker.Skip(12);

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 48 bit fill
            unpacker.Skip(48);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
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
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'DC Max Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_DCMaxDischargeValues : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.DCMaxDischargeValues;
        public HamJet.Types.InTechCCLTypes.CurrentDischarge EVSE_MaximumDischargeCurrentLim = new HamJet.Types.InTechCCLTypes.CurrentDischarge();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MaximumDischargePowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_MaximumDischargeCurrentLimMetadata = new FieldMetadata(nameof(EVSE_MaximumDischargeCurrentLim), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentDischarge));
        public static FieldMetadata EVSE_MaximumDischargePowerLimitMetadata = new FieldMetadata(nameof(EVSE_MaximumDischargePowerLimit), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_ACDCPower_MuxMetadata,
            EVSE_MaximumDischargeCurrentLimMetadata,
            EVSE_MaximumDischargePowerLimitMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_DCMaxDischargeValues()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_DCMaxDischargeValues(HamJet.Types.InTechCCLTypes.CurrentDischarge evse_maximumdischargecurrentlim, HamJet.Types.InTechCCLTypes.PowerHigh evse_maximumdischargepowerlimit)
        {
            
            this.EVSE_MaximumDischargeCurrentLim = evse_maximumdischargecurrentlim;
            this.EVSE_MaximumDischargePowerLimit = evse_maximumdischargepowerlimit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_MaximumDischargeCurrentLim=" + EVSE_MaximumDischargeCurrentLim.ToString()
                     + " " +
                    "EVSE_MaximumDischargePowerLimit=" + EVSE_MaximumDischargePowerLimit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_DCMaxDischargeValues; }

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

                // 12 bit fill
                packer.Add( 0, 12 );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_MaximumDischargeCurrentLim.PackInto( packer );

                EVSE_MaximumDischargePowerLimit.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 16 bit fill
                packer.Add( 0, 16 );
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

            // 12 bit fill
            unpacker.Skip(12);

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_MaximumDischargeCurrentLim.UnpackFrom( unpacker );

            EVSE_MaximumDischargePowerLimit.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_MaximumDischargeCurrentLim):
                    value = this.EVSE_MaximumDischargeCurrentLim;
                    break;
                case nameof(this.EVSE_MaximumDischargePowerLimit):
                    value = this.EVSE_MaximumDischargePowerLimit;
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
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_MaximumDischargeCurrentLim = (HamJet.Types.InTechCCLTypes.CurrentDischarge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_MaximumDischargePowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'DC Min Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_DCMinDischargeValues : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.DCMinDischargeValues;
        public HamJet.Types.InTechCCLTypes.CurrentDischarge EVSE_MinimumDischargeCurrentLim = new HamJet.Types.InTechCCLTypes.CurrentDischarge();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MinimumDischargePowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_MinimumDischargeCurrentLimMetadata = new FieldMetadata(nameof(EVSE_MinimumDischargeCurrentLim), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentDischarge));
        public static FieldMetadata EVSE_MinimumDischargePowerLimitMetadata = new FieldMetadata(nameof(EVSE_MinimumDischargePowerLimit), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_ACDCPower_MuxMetadata,
            EVSE_MinimumDischargeCurrentLimMetadata,
            EVSE_MinimumDischargePowerLimitMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_DCMinDischargeValues()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_DCMinDischargeValues(HamJet.Types.InTechCCLTypes.CurrentDischarge evse_minimumdischargecurrentlim, HamJet.Types.InTechCCLTypes.PowerHigh evse_minimumdischargepowerlimit)
        {
            
            this.EVSE_MinimumDischargeCurrentLim = evse_minimumdischargecurrentlim;
            this.EVSE_MinimumDischargePowerLimit = evse_minimumdischargepowerlimit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_MinimumDischargeCurrentLim=" + EVSE_MinimumDischargeCurrentLim.ToString()
                     + " " +
                    "EVSE_MinimumDischargePowerLimit=" + EVSE_MinimumDischargePowerLimit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_DCMinDischargeValues; }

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

                // 12 bit fill
                packer.Add( 0, 12 );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_MinimumDischargeCurrentLim.PackInto( packer );

                EVSE_MinimumDischargePowerLimit.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 16 bit fill
                packer.Add( 0, 16 );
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

            // 12 bit fill
            unpacker.Skip(12);

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_MinimumDischargeCurrentLim.UnpackFrom( unpacker );

            EVSE_MinimumDischargePowerLimit.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_MinimumDischargeCurrentLim):
                    value = this.EVSE_MinimumDischargeCurrentLim;
                    break;
                case nameof(this.EVSE_MinimumDischargePowerLimit):
                    value = this.EVSE_MinimumDischargePowerLimit;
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
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_MinimumDischargeCurrentLim = (HamJet.Types.InTechCCLTypes.CurrentDischarge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_MinimumDischargePowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'AC/DC MinChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_ACDCMinChargePower : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.ACDCMinChargePower;
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MinimumChargePowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MinimumChargePowerLimit_L2 = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MinimumChargePowerLimit_L3 = new HamJet.Types.InTechCCLTypes.PowerHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_MinimumChargePowerLimitMetadata = new FieldMetadata(nameof(EVSE_MinimumChargePowerLimit), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata EVSE_MinimumChargePowerLimit_L2Metadata = new FieldMetadata(nameof(EVSE_MinimumChargePowerLimit_L2), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata EVSE_MinimumChargePowerLimit_L3Metadata = new FieldMetadata(nameof(EVSE_MinimumChargePowerLimit_L3), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_ACDCPower_MuxMetadata,
            EVSE_MinimumChargePowerLimitMetadata,
            EVSE_MinimumChargePowerLimit_L2Metadata,
            EVSE_MinimumChargePowerLimit_L3Metadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_ACDCMinChargePower()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_ACDCMinChargePower(HamJet.Types.InTechCCLTypes.PowerHigh evse_minimumchargepowerlimit, HamJet.Types.InTechCCLTypes.PowerHigh evse_minimumchargepowerlimit_l2, HamJet.Types.InTechCCLTypes.PowerHigh evse_minimumchargepowerlimit_l3)
        {
            
            this.EVSE_MinimumChargePowerLimit = evse_minimumchargepowerlimit;
            this.EVSE_MinimumChargePowerLimit_L2 = evse_minimumchargepowerlimit_l2;
            this.EVSE_MinimumChargePowerLimit_L3 = evse_minimumchargepowerlimit_l3;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_MinimumChargePowerLimit=" + EVSE_MinimumChargePowerLimit.ToString()
                     + " " +
                    "EVSE_MinimumChargePowerLimit_L2=" + EVSE_MinimumChargePowerLimit_L2.ToString()
                     + " " +
                    "EVSE_MinimumChargePowerLimit_L3=" + EVSE_MinimumChargePowerLimit_L3.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_ACDCMinChargePower; }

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

                // 12 bit fill
                packer.Add( 0, 12 );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_MinimumChargePowerLimit.PackInto( packer );

                EVSE_MinimumChargePowerLimit_L2.PackInto( packer );

                EVSE_MinimumChargePowerLimit_L3.PackInto( packer );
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

            // 12 bit fill
            unpacker.Skip(12);

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_MinimumChargePowerLimit.UnpackFrom( unpacker );

            EVSE_MinimumChargePowerLimit_L2.UnpackFrom( unpacker );

            EVSE_MinimumChargePowerLimit_L3.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_MinimumChargePowerLimit):
                    value = this.EVSE_MinimumChargePowerLimit;
                    break;
                case nameof(this.EVSE_MinimumChargePowerLimit_L2):
                    value = this.EVSE_MinimumChargePowerLimit_L2;
                    break;
                case nameof(this.EVSE_MinimumChargePowerLimit_L3):
                    value = this.EVSE_MinimumChargePowerLimit_L3;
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
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_MinimumChargePowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_MinimumChargePowerLimit_L2 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_MinimumChargePowerLimit_L3 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'AC Max ChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_ACMaxChargePower : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.Frequency EVSE_NominalFrequency = new HamJet.Types.InTechCCLTypes.Frequency();
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.ACMaxChargePower;
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MaximumChargePowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MaximumChargePowerLimit_L2 = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh EVSE_MaximumChargePowerLimit_L3 = new HamJet.Types.InTechCCLTypes.PowerHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_NominalFrequencyMetadata = new FieldMetadata(nameof(EVSE_NominalFrequency), 1, 1, 12, typeof(HamJet.Types.InTechCCLTypes.Frequency));
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_MaximumChargePowerLimitMetadata = new FieldMetadata(nameof(EVSE_MaximumChargePowerLimit), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata EVSE_MaximumChargePowerLimit_L2Metadata = new FieldMetadata(nameof(EVSE_MaximumChargePowerLimit_L2), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata EVSE_MaximumChargePowerLimit_L3Metadata = new FieldMetadata(nameof(EVSE_MaximumChargePowerLimit_L3), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_NominalFrequencyMetadata,
            EVSE_ACDCPower_MuxMetadata,
            EVSE_MaximumChargePowerLimitMetadata,
            EVSE_MaximumChargePowerLimit_L2Metadata,
            EVSE_MaximumChargePowerLimit_L3Metadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_ACMaxChargePower()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_ACMaxChargePower(HamJet.Types.InTechCCLTypes.Frequency evse_nominalfrequency, HamJet.Types.InTechCCLTypes.PowerHigh evse_maximumchargepowerlimit, HamJet.Types.InTechCCLTypes.PowerHigh evse_maximumchargepowerlimit_l2, HamJet.Types.InTechCCLTypes.PowerHigh evse_maximumchargepowerlimit_l3)
        {
            
            this.EVSE_NominalFrequency = evse_nominalfrequency;
            this.EVSE_MaximumChargePowerLimit = evse_maximumchargepowerlimit;
            this.EVSE_MaximumChargePowerLimit_L2 = evse_maximumchargepowerlimit_l2;
            this.EVSE_MaximumChargePowerLimit_L3 = evse_maximumchargepowerlimit_l3;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_NominalFrequency=" + EVSE_NominalFrequency.ToString()
                     + " " +
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_MaximumChargePowerLimit=" + EVSE_MaximumChargePowerLimit.ToString()
                     + " " +
                    "EVSE_MaximumChargePowerLimit_L2=" + EVSE_MaximumChargePowerLimit_L2.ToString()
                     + " " +
                    "EVSE_MaximumChargePowerLimit_L3=" + EVSE_MaximumChargePowerLimit_L3.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_ACMaxChargePower; }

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

                EVSE_NominalFrequency.PackInto( packer );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_MaximumChargePowerLimit.PackInto( packer );

                EVSE_MaximumChargePowerLimit_L2.PackInto( packer );

                EVSE_MaximumChargePowerLimit_L3.PackInto( packer );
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

            EVSE_NominalFrequency.UnpackFrom( unpacker );

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_MaximumChargePowerLimit.UnpackFrom( unpacker );

            EVSE_MaximumChargePowerLimit_L2.UnpackFrom( unpacker );

            EVSE_MaximumChargePowerLimit_L3.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_NominalFrequency):
                    value = this.EVSE_NominalFrequency;
                    break;
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_MaximumChargePowerLimit):
                    value = this.EVSE_MaximumChargePowerLimit;
                    break;
                case nameof(this.EVSE_MaximumChargePowerLimit_L2):
                    value = this.EVSE_MaximumChargePowerLimit_L2;
                    break;
                case nameof(this.EVSE_MaximumChargePowerLimit_L3):
                    value = this.EVSE_MaximumChargePowerLimit_L3;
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
                    this.EVSE_NominalFrequency = (HamJet.Types.InTechCCLTypes.Frequency)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_MaximumChargePowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_MaximumChargePowerLimit_L2 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_MaximumChargePowerLimit_L3 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'AC PresentActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_ACPresentActivePower : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.PowerShortish EVSE_MaximumPowerAsymmetryLimit = new HamJet.Types.InTechCCLTypes.PowerShortish();
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.ACPresentActivePower;
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_PresentActivePower = new HamJet.Types.InTechCCLTypes.PowerBipolar();
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_PresentActivePower_L2 = new HamJet.Types.InTechCCLTypes.PowerBipolar();
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_PresentActivePower_L3 = new HamJet.Types.InTechCCLTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_MaximumPowerAsymmetryLimitMetadata = new FieldMetadata(nameof(EVSE_MaximumPowerAsymmetryLimit), 1, 1, 12, typeof(HamJet.Types.InTechCCLTypes.PowerShortish));
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_PresentActivePowerMetadata = new FieldMetadata(nameof(EVSE_PresentActivePower), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));
        public static FieldMetadata EVSE_PresentActivePower_L2Metadata = new FieldMetadata(nameof(EVSE_PresentActivePower_L2), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));
        public static FieldMetadata EVSE_PresentActivePower_L3Metadata = new FieldMetadata(nameof(EVSE_PresentActivePower_L3), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_MaximumPowerAsymmetryLimitMetadata,
            EVSE_ACDCPower_MuxMetadata,
            EVSE_PresentActivePowerMetadata,
            EVSE_PresentActivePower_L2Metadata,
            EVSE_PresentActivePower_L3Metadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_ACPresentActivePower()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_ACPresentActivePower(HamJet.Types.InTechCCLTypes.PowerShortish evse_maximumpowerasymmetrylimit, HamJet.Types.InTechCCLTypes.PowerBipolar evse_presentactivepower, HamJet.Types.InTechCCLTypes.PowerBipolar evse_presentactivepower_l2, HamJet.Types.InTechCCLTypes.PowerBipolar evse_presentactivepower_l3)
        {
            
            this.EVSE_MaximumPowerAsymmetryLimit = evse_maximumpowerasymmetrylimit;
            this.EVSE_PresentActivePower = evse_presentactivepower;
            this.EVSE_PresentActivePower_L2 = evse_presentactivepower_l2;
            this.EVSE_PresentActivePower_L3 = evse_presentactivepower_l3;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_MaximumPowerAsymmetryLimit=" + EVSE_MaximumPowerAsymmetryLimit.ToString()
                     + " " +
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_PresentActivePower=" + EVSE_PresentActivePower.ToString()
                     + " " +
                    "EVSE_PresentActivePower_L2=" + EVSE_PresentActivePower_L2.ToString()
                     + " " +
                    "EVSE_PresentActivePower_L3=" + EVSE_PresentActivePower_L3.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_ACPresentActivePower; }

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

                EVSE_MaximumPowerAsymmetryLimit.PackInto( packer );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_PresentActivePower.PackInto( packer );

                EVSE_PresentActivePower_L2.PackInto( packer );

                EVSE_PresentActivePower_L3.PackInto( packer );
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

            EVSE_MaximumPowerAsymmetryLimit.UnpackFrom( unpacker );

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_PresentActivePower.UnpackFrom( unpacker );

            EVSE_PresentActivePower_L2.UnpackFrom( unpacker );

            EVSE_PresentActivePower_L3.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_MaximumPowerAsymmetryLimit):
                    value = this.EVSE_MaximumPowerAsymmetryLimit;
                    break;
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_PresentActivePower):
                    value = this.EVSE_PresentActivePower;
                    break;
                case nameof(this.EVSE_PresentActivePower_L2):
                    value = this.EVSE_PresentActivePower_L2;
                    break;
                case nameof(this.EVSE_PresentActivePower_L3):
                    value = this.EVSE_PresentActivePower_L3;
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
                    this.EVSE_MaximumPowerAsymmetryLimit = (HamJet.Types.InTechCCLTypes.PowerShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_PresentActivePower = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_PresentActivePower_L2 = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_PresentActivePower_L3 = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'AC TargetActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_ACTargetActivePower : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.Frequency EVSE_TargetFrequency = new HamJet.Types.InTechCCLTypes.Frequency();
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.ACTargetActivePower;
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_TargetActivePower = new HamJet.Types.InTechCCLTypes.PowerBipolar();
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_TargetActivePower_L2 = new HamJet.Types.InTechCCLTypes.PowerBipolar();
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_TargetActivePower_L3 = new HamJet.Types.InTechCCLTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_TargetFrequencyMetadata = new FieldMetadata(nameof(EVSE_TargetFrequency), 1, 1, 12, typeof(HamJet.Types.InTechCCLTypes.Frequency));
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_TargetActivePowerMetadata = new FieldMetadata(nameof(EVSE_TargetActivePower), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));
        public static FieldMetadata EVSE_TargetActivePower_L2Metadata = new FieldMetadata(nameof(EVSE_TargetActivePower_L2), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));
        public static FieldMetadata EVSE_TargetActivePower_L3Metadata = new FieldMetadata(nameof(EVSE_TargetActivePower_L3), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_TargetFrequencyMetadata,
            EVSE_ACDCPower_MuxMetadata,
            EVSE_TargetActivePowerMetadata,
            EVSE_TargetActivePower_L2Metadata,
            EVSE_TargetActivePower_L3Metadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_ACTargetActivePower()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_ACTargetActivePower(HamJet.Types.InTechCCLTypes.Frequency evse_targetfrequency, HamJet.Types.InTechCCLTypes.PowerBipolar evse_targetactivepower, HamJet.Types.InTechCCLTypes.PowerBipolar evse_targetactivepower_l2, HamJet.Types.InTechCCLTypes.PowerBipolar evse_targetactivepower_l3)
        {
            
            this.EVSE_TargetFrequency = evse_targetfrequency;
            this.EVSE_TargetActivePower = evse_targetactivepower;
            this.EVSE_TargetActivePower_L2 = evse_targetactivepower_l2;
            this.EVSE_TargetActivePower_L3 = evse_targetactivepower_l3;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_TargetFrequency=" + EVSE_TargetFrequency.ToString()
                     + " " +
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_TargetActivePower=" + EVSE_TargetActivePower.ToString()
                     + " " +
                    "EVSE_TargetActivePower_L2=" + EVSE_TargetActivePower_L2.ToString()
                     + " " +
                    "EVSE_TargetActivePower_L3=" + EVSE_TargetActivePower_L3.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_ACTargetActivePower; }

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

                EVSE_TargetFrequency.PackInto( packer );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_TargetActivePower.PackInto( packer );

                EVSE_TargetActivePower_L2.PackInto( packer );

                EVSE_TargetActivePower_L3.PackInto( packer );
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

            EVSE_TargetFrequency.UnpackFrom( unpacker );

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_TargetActivePower.UnpackFrom( unpacker );

            EVSE_TargetActivePower_L2.UnpackFrom( unpacker );

            EVSE_TargetActivePower_L3.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_TargetFrequency):
                    value = this.EVSE_TargetFrequency;
                    break;
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_TargetActivePower):
                    value = this.EVSE_TargetActivePower;
                    break;
                case nameof(this.EVSE_TargetActivePower_L2):
                    value = this.EVSE_TargetActivePower_L2;
                    break;
                case nameof(this.EVSE_TargetActivePower_L3):
                    value = this.EVSE_TargetActivePower_L3;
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
                    this.EVSE_TargetFrequency = (HamJet.Types.InTechCCLTypes.Frequency)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_TargetActivePower = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_TargetActivePower_L2 = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_TargetActivePower_L3 = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes
    //  
    //  This is the 'AC TargetReactivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
    //  All variants share the same PGN: 65291.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_EVSEAcDcPower_ACTargetReactivePower : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.EVSEACDCParameterID EVSE_ACDCPower_Mux = HamJet.Types.InTechCCLTypes.EVSEACDCParameterID.ACTargetReactivePower;
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_TargetReactivePower = new HamJet.Types.InTechCCLTypes.PowerBipolar();
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_TargetReactivePower_L2 = new HamJet.Types.InTechCCLTypes.PowerBipolar();
        public HamJet.Types.InTechCCLTypes.PowerBipolar EVSE_TargetReactivePower_L3 = new HamJet.Types.InTechCCLTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_ACDCPower_MuxMetadata = new FieldMetadata(nameof(EVSE_ACDCPower_Mux), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.EVSEACDCParameterID));
        public static FieldMetadata EVSE_TargetReactivePowerMetadata = new FieldMetadata(nameof(EVSE_TargetReactivePower), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));
        public static FieldMetadata EVSE_TargetReactivePower_L2Metadata = new FieldMetadata(nameof(EVSE_TargetReactivePower_L2), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));
        public static FieldMetadata EVSE_TargetReactivePower_L3Metadata = new FieldMetadata(nameof(EVSE_TargetReactivePower_L3), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_ACDCPower_MuxMetadata,
            EVSE_TargetReactivePowerMetadata,
            EVSE_TargetReactivePower_L2Metadata,
            EVSE_TargetReactivePower_L3Metadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_EVSEAcDcPower_ACTargetReactivePower()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_EVSEAcDcPower_ACTargetReactivePower(HamJet.Types.InTechCCLTypes.PowerBipolar evse_targetreactivepower, HamJet.Types.InTechCCLTypes.PowerBipolar evse_targetreactivepower_l2, HamJet.Types.InTechCCLTypes.PowerBipolar evse_targetreactivepower_l3)
        {
            
            this.EVSE_TargetReactivePower = evse_targetreactivepower;
            this.EVSE_TargetReactivePower_L2 = evse_targetreactivepower_l2;
            this.EVSE_TargetReactivePower_L3 = evse_targetreactivepower_l3;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_ACDCPower_Mux=" + EVSE_ACDCPower_Mux.ToString()
                     + " " +
                    "EVSE_TargetReactivePower=" + EVSE_TargetReactivePower.ToString()
                     + " " +
                    "EVSE_TargetReactivePower_L2=" + EVSE_TargetReactivePower_L2.ToString()
                     + " " +
                    "EVSE_TargetReactivePower_L3=" + EVSE_TargetReactivePower_L3.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_EVSEAcDcPower_ACTargetReactivePower; }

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

                // 12 bit fill
                packer.Add( 0, 12 );

                EVSE_ACDCPower_Mux.PackInto( packer );

                EVSE_TargetReactivePower.PackInto( packer );

                EVSE_TargetReactivePower_L2.PackInto( packer );

                EVSE_TargetReactivePower_L3.PackInto( packer );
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

            // 12 bit fill
            unpacker.Skip(12);

            EVSE_ACDCPower_Mux.UnpackFrom( unpacker );

            EVSE_TargetReactivePower.UnpackFrom( unpacker );

            EVSE_TargetReactivePower_L2.UnpackFrom( unpacker );

            EVSE_TargetReactivePower_L3.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_ACDCPower_Mux):
                    value = this.EVSE_ACDCPower_Mux;
                    break;
                case nameof(this.EVSE_TargetReactivePower):
                    value = this.EVSE_TargetReactivePower;
                    break;
                case nameof(this.EVSE_TargetReactivePower_L2):
                    value = this.EVSE_TargetReactivePower_L2;
                    break;
                case nameof(this.EVSE_TargetReactivePower_L3):
                    value = this.EVSE_TargetReactivePower_L3;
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
                case 2:
                    this.EVSE_ACDCPower_Mux = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_TargetReactivePower = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.EVSE_TargetReactivePower_L2 = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_TargetReactivePower_L3 = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff0c
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_Vdv261 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.TimeInterval EVSE_VDV261_Driveoff = new HamJet.Types.InTechCCLTypes.TimeInterval();
        public HamJet.Types.InTechCCLTypes.EVSEPrecondition EVSE_VDV261_Prec_Dsrd = new HamJet.Types.InTechCCLTypes.EVSEPrecondition();
        public HamJet.Types.InTechCCLTypes.AirConditioningPrecondition EVSE_VDV261_Prec_Hvac = new HamJet.Types.InTechCCLTypes.AirConditioningPrecondition();
        public HamJet.Types.InTechCCLTypes.TemperatureAmbient EVSE_VDV261_Ambienttemp = new HamJet.Types.InTechCCLTypes.TemperatureAmbient();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata EVSE_VDV261_DriveoffMetadata = new FieldMetadata(nameof(EVSE_VDV261_Driveoff), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.TimeInterval));
        public static FieldMetadata EVSE_VDV261_Prec_DsrdMetadata = new FieldMetadata(nameof(EVSE_VDV261_Prec_Dsrd), 2, 1, 8, typeof(HamJet.Types.InTechCCLTypes.EVSEPrecondition));
        public static FieldMetadata EVSE_VDV261_Prec_HvacMetadata = new FieldMetadata(nameof(EVSE_VDV261_Prec_Hvac), 3, 1, 2, typeof(HamJet.Types.InTechCCLTypes.AirConditioningPrecondition));
        public static FieldMetadata EVSE_VDV261_AmbienttempMetadata = new FieldMetadata(nameof(EVSE_VDV261_Ambienttemp), 5, 1, 8, typeof(HamJet.Types.InTechCCLTypes.TemperatureAmbient));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            EVSE_VDV261_DriveoffMetadata,
            EVSE_VDV261_Prec_DsrdMetadata,
            EVSE_VDV261_Prec_HvacMetadata,
            EVSE_VDV261_AmbienttempMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_Vdv261()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_Vdv261(HamJet.Types.InTechCCLTypes.TimeInterval evse_vdv261_driveoff, HamJet.Types.InTechCCLTypes.EVSEPrecondition evse_vdv261_prec_dsrd, HamJet.Types.InTechCCLTypes.AirConditioningPrecondition evse_vdv261_prec_hvac, HamJet.Types.InTechCCLTypes.TemperatureAmbient evse_vdv261_ambienttemp)
        {
            
            this.EVSE_VDV261_Driveoff = evse_vdv261_driveoff;
            this.EVSE_VDV261_Prec_Dsrd = evse_vdv261_prec_dsrd;
            this.EVSE_VDV261_Prec_Hvac = evse_vdv261_prec_hvac;
            this.EVSE_VDV261_Ambienttemp = evse_vdv261_ambienttemp;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "EVSE_VDV261_Driveoff=" + EVSE_VDV261_Driveoff.ToString()
                     + " " +
                    "EVSE_VDV261_Prec_Dsrd=" + EVSE_VDV261_Prec_Dsrd.ToString()
                     + " " +
                    "EVSE_VDV261_Prec_Hvac=" + EVSE_VDV261_Prec_Hvac.ToString()
                     + " " +
                    "EVSE_VDV261_Ambienttemp=" + EVSE_VDV261_Ambienttemp.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_Vdv261; }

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

                EVSE_VDV261_Driveoff.PackInto( packer );

                EVSE_VDV261_Prec_Dsrd.PackInto( packer );

                EVSE_VDV261_Prec_Hvac.PackInto( packer );

                // 6 bit fill
                packer.Add( 0, 6 );

                EVSE_VDV261_Ambienttemp.PackInto( packer );

                //
                // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.

                // 24 bit fill
                packer.Add( 0, 24 );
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

            EVSE_VDV261_Driveoff.UnpackFrom( unpacker );

            EVSE_VDV261_Prec_Dsrd.UnpackFrom( unpacker );

            EVSE_VDV261_Prec_Hvac.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            EVSE_VDV261_Ambienttemp.UnpackFrom( unpacker );

            if ( bufferLength < 8 )
            {
                // We're awl dun here...
                return true;
            }

            // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
            //

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.EVSE_VDV261_Driveoff):
                    value = this.EVSE_VDV261_Driveoff;
                    break;
                case nameof(this.EVSE_VDV261_Prec_Dsrd):
                    value = this.EVSE_VDV261_Prec_Dsrd;
                    break;
                case nameof(this.EVSE_VDV261_Prec_Hvac):
                    value = this.EVSE_VDV261_Prec_Hvac;
                    break;
                case nameof(this.EVSE_VDV261_Ambienttemp):
                    value = this.EVSE_VDV261_Ambienttemp;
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
                    this.EVSE_VDV261_Driveoff = (HamJet.Types.InTechCCLTypes.TimeInterval)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.EVSE_VDV261_Prec_Dsrd = (HamJet.Types.InTechCCLTypes.EVSEPrecondition)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.EVSE_VDV261_Prec_Hvac = (HamJet.Types.InTechCCLTypes.AirConditioningPrecondition)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.EVSE_VDV261_Ambienttemp = (HamJet.Types.InTechCCLTypes.TemperatureAmbient)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff0d
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_TemperatureResistors : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.Resistance CCL_Pt1Resistor = new HamJet.Types.InTechCCLTypes.Resistance();
        public HamJet.Types.InTechCCLTypes.Resistance CCL_Pt2Resistor = new HamJet.Types.InTechCCLTypes.Resistance();
        public HamJet.Types.InTechCCLTypes.Resistance CCL_Pt3Resistor = new HamJet.Types.InTechCCLTypes.Resistance();
        public HamJet.Types.InTechCCLTypes.Resistance CCL_Pt4Resistor = new HamJet.Types.InTechCCLTypes.Resistance();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_Pt1ResistorMetadata = new FieldMetadata(nameof(CCL_Pt1Resistor), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Resistance));
        public static FieldMetadata CCL_Pt2ResistorMetadata = new FieldMetadata(nameof(CCL_Pt2Resistor), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Resistance));
        public static FieldMetadata CCL_Pt3ResistorMetadata = new FieldMetadata(nameof(CCL_Pt3Resistor), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Resistance));
        public static FieldMetadata CCL_Pt4ResistorMetadata = new FieldMetadata(nameof(CCL_Pt4Resistor), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Resistance));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_Pt1ResistorMetadata,
            CCL_Pt2ResistorMetadata,
            CCL_Pt3ResistorMetadata,
            CCL_Pt4ResistorMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_TemperatureResistors()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_TemperatureResistors(HamJet.Types.InTechCCLTypes.Resistance ccl_pt1resistor, HamJet.Types.InTechCCLTypes.Resistance ccl_pt2resistor, HamJet.Types.InTechCCLTypes.Resistance ccl_pt3resistor, HamJet.Types.InTechCCLTypes.Resistance ccl_pt4resistor)
        {
            
            this.CCL_Pt1Resistor = ccl_pt1resistor;
            this.CCL_Pt2Resistor = ccl_pt2resistor;
            this.CCL_Pt3Resistor = ccl_pt3resistor;
            this.CCL_Pt4Resistor = ccl_pt4resistor;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_Pt1Resistor=" + CCL_Pt1Resistor.ToString()
                     + " " +
                    "CCL_Pt2Resistor=" + CCL_Pt2Resistor.ToString()
                     + " " +
                    "CCL_Pt3Resistor=" + CCL_Pt3Resistor.ToString()
                     + " " +
                    "CCL_Pt4Resistor=" + CCL_Pt4Resistor.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_TemperatureResistors; }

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

                CCL_Pt1Resistor.PackInto( packer );

                CCL_Pt2Resistor.PackInto( packer );

                CCL_Pt3Resistor.PackInto( packer );

                CCL_Pt4Resistor.PackInto( packer );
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

            CCL_Pt1Resistor.UnpackFrom( unpacker );

            CCL_Pt2Resistor.UnpackFrom( unpacker );

            CCL_Pt3Resistor.UnpackFrom( unpacker );

            CCL_Pt4Resistor.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_Pt1Resistor):
                    value = this.CCL_Pt1Resistor;
                    break;
                case nameof(this.CCL_Pt2Resistor):
                    value = this.CCL_Pt2Resistor;
                    break;
                case nameof(this.CCL_Pt3Resistor):
                    value = this.CCL_Pt3Resistor;
                    break;
                case nameof(this.CCL_Pt4Resistor):
                    value = this.CCL_Pt4Resistor;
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
                    this.CCL_Pt1Resistor = (HamJet.Types.InTechCCLTypes.Resistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CCL_Pt2Resistor = (HamJet.Types.InTechCCLTypes.Resistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.CCL_Pt3Resistor = (HamJet.Types.InTechCCLTypes.Resistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.CCL_Pt4Resistor = (HamJet.Types.InTechCCLTypes.Resistance)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff10
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_ChargingValues : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CurrentBipolar VCU_EVTargetCurrent = new HamJet.Types.InTechCCLTypes.CurrentBipolar();
        public HamJet.Types.InTechCCLTypes.Voltage VCU_EVTargetVoltage = new HamJet.Types.InTechCCLTypes.Voltage();
        public HamJet.Types.InTechCCLTypes.StateOfCharge VCU_EVSOC = new HamJet.Types.InTechCCLTypes.StateOfCharge();
        public HamJet.Types.InTechCCLTypes.VCUErrorNumber VCU_EVError = new HamJet.Types.InTechCCLTypes.VCUErrorNumber();
        public HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar VCU_EVEnergyRequest = new HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_EVTargetCurrentMetadata = new FieldMetadata(nameof(VCU_EVTargetCurrent), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentBipolar));
        public static FieldMetadata VCU_EVTargetVoltageMetadata = new FieldMetadata(nameof(VCU_EVTargetVoltage), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));
        public static FieldMetadata VCU_EVSOCMetadata = new FieldMetadata(nameof(VCU_EVSOC), 3, 1, 8, typeof(HamJet.Types.InTechCCLTypes.StateOfCharge));
        public static FieldMetadata VCU_EVErrorMetadata = new FieldMetadata(nameof(VCU_EVError), 4, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VCUErrorNumber));
        public static FieldMetadata VCU_EVEnergyRequestMetadata = new FieldMetadata(nameof(VCU_EVEnergyRequest), 6, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_EVTargetCurrentMetadata,
            VCU_EVTargetVoltageMetadata,
            VCU_EVSOCMetadata,
            VCU_EVErrorMetadata,
            VCU_EVEnergyRequestMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_ChargingValues()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_ChargingValues(HamJet.Types.InTechCCLTypes.CurrentBipolar vcu_evtargetcurrent, HamJet.Types.InTechCCLTypes.Voltage vcu_evtargetvoltage, HamJet.Types.InTechCCLTypes.StateOfCharge vcu_evsoc, HamJet.Types.InTechCCLTypes.VCUErrorNumber vcu_everror, HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar vcu_evenergyrequest)
        {
            
            this.VCU_EVTargetCurrent = vcu_evtargetcurrent;
            this.VCU_EVTargetVoltage = vcu_evtargetvoltage;
            this.VCU_EVSOC = vcu_evsoc;
            this.VCU_EVError = vcu_everror;
            this.VCU_EVEnergyRequest = vcu_evenergyrequest;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_EVTargetCurrent=" + VCU_EVTargetCurrent.ToString()
                     + " " +
                    "VCU_EVTargetVoltage=" + VCU_EVTargetVoltage.ToString()
                     + " " +
                    "VCU_EVSOC=" + VCU_EVSOC.ToString()
                     + " " +
                    "VCU_EVError=" + VCU_EVError.ToString()
                     + " " +
                    "VCU_EVEnergyRequest=" + VCU_EVEnergyRequest.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_ChargingValues; }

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

                VCU_EVTargetCurrent.PackInto( packer );

                VCU_EVTargetVoltage.PackInto( packer );

                VCU_EVSOC.PackInto( packer );

                VCU_EVError.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                VCU_EVEnergyRequest.PackInto( packer );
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

            VCU_EVTargetCurrent.UnpackFrom( unpacker );

            VCU_EVTargetVoltage.UnpackFrom( unpacker );

            VCU_EVSOC.UnpackFrom( unpacker );

            VCU_EVError.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            VCU_EVEnergyRequest.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_EVTargetCurrent):
                    value = this.VCU_EVTargetCurrent;
                    break;
                case nameof(this.VCU_EVTargetVoltage):
                    value = this.VCU_EVTargetVoltage;
                    break;
                case nameof(this.VCU_EVSOC):
                    value = this.VCU_EVSOC;
                    break;
                case nameof(this.VCU_EVError):
                    value = this.VCU_EVError;
                    break;
                case nameof(this.VCU_EVEnergyRequest):
                    value = this.VCU_EVEnergyRequest;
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
                    this.VCU_EVTargetCurrent = (HamJet.Types.InTechCCLTypes.CurrentBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VCU_EVTargetVoltage = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVSOC = (HamJet.Types.InTechCCLTypes.StateOfCharge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_EVError = (HamJet.Types.InTechCCLTypes.VCUErrorNumber)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.VCU_EVEnergyRequest = (HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff11
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitsSettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.CurrentHigh VCU_EVMaximumCurrentLimit = new HamJet.Types.InTechCCLTypes.CurrentHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMaximumPowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.Voltage VCU_EVMaximumVoltageLimit = new HamJet.Types.InTechCCLTypes.Voltage();
        public HamJet.Types.InTechCCLTypes.BatteryEnergy VCU_EVEnergyCapacity = new HamJet.Types.InTechCCLTypes.BatteryEnergy();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_EVMaximumCurrentLimitMetadata = new FieldMetadata(nameof(VCU_EVMaximumCurrentLimit), 1, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentHigh));
        public static FieldMetadata VCU_EVMaximumPowerLimitMetadata = new FieldMetadata(nameof(VCU_EVMaximumPowerLimit), 2, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata VCU_EVMaximumVoltageLimitMetadata = new FieldMetadata(nameof(VCU_EVMaximumVoltageLimit), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));
        public static FieldMetadata VCU_EVEnergyCapacityMetadata = new FieldMetadata(nameof(VCU_EVEnergyCapacity), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergy));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_EVMaximumCurrentLimitMetadata,
            VCU_EVMaximumPowerLimitMetadata,
            VCU_EVMaximumVoltageLimitMetadata,
            VCU_EVEnergyCapacityMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitsSettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitsSettings(HamJet.Types.InTechCCLTypes.CurrentHigh vcu_evmaximumcurrentlimit, HamJet.Types.InTechCCLTypes.PowerHigh vcu_evmaximumpowerlimit, HamJet.Types.InTechCCLTypes.Voltage vcu_evmaximumvoltagelimit, HamJet.Types.InTechCCLTypes.BatteryEnergy vcu_evenergycapacity)
        {
            
            this.VCU_EVMaximumCurrentLimit = vcu_evmaximumcurrentlimit;
            this.VCU_EVMaximumPowerLimit = vcu_evmaximumpowerlimit;
            this.VCU_EVMaximumVoltageLimit = vcu_evmaximumvoltagelimit;
            this.VCU_EVEnergyCapacity = vcu_evenergycapacity;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_EVMaximumCurrentLimit=" + VCU_EVMaximumCurrentLimit.ToString()
                     + " " +
                    "VCU_EVMaximumPowerLimit=" + VCU_EVMaximumPowerLimit.ToString()
                     + " " +
                    "VCU_EVMaximumVoltageLimit=" + VCU_EVMaximumVoltageLimit.ToString()
                     + " " +
                    "VCU_EVEnergyCapacity=" + VCU_EVEnergyCapacity.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitsSettings; }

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

                VCU_EVMaximumCurrentLimit.PackInto( packer );

                VCU_EVMaximumPowerLimit.PackInto( packer );

                VCU_EVMaximumVoltageLimit.PackInto( packer );

                VCU_EVEnergyCapacity.PackInto( packer );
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

            VCU_EVMaximumCurrentLimit.UnpackFrom( unpacker );

            VCU_EVMaximumPowerLimit.UnpackFrom( unpacker );

            VCU_EVMaximumVoltageLimit.UnpackFrom( unpacker );

            VCU_EVEnergyCapacity.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_EVMaximumCurrentLimit):
                    value = this.VCU_EVMaximumCurrentLimit;
                    break;
                case nameof(this.VCU_EVMaximumPowerLimit):
                    value = this.VCU_EVMaximumPowerLimit;
                    break;
                case nameof(this.VCU_EVMaximumVoltageLimit):
                    value = this.VCU_EVMaximumVoltageLimit;
                    break;
                case nameof(this.VCU_EVEnergyCapacity):
                    value = this.VCU_EVEnergyCapacity;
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
                    this.VCU_EVMaximumCurrentLimit = (HamJet.Types.InTechCCLTypes.CurrentHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VCU_EVMaximumPowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVMaximumVoltageLimit = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_EVEnergyCapacity = (HamJet.Types.InTechCCLTypes.BatteryEnergy)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff12
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_ChargingPermission : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public bool VCU_LockPermission = new bool();
        public bool VCU_UnlockPermission = new bool();
        public bool VCU_HVReady = new bool();
        public bool VCU_ChargePermission = new bool();
        public HamJet.Types.InTechCCLTypes.RestartSignal VCU_RestartChargingCycle = new HamJet.Types.InTechCCLTypes.RestartSignal();
        public bool VCU_PauseRequest = new bool();
        public bool VCU_Renegotiation = new bool();
        public HamJet.Types.InTechCCLTypes.SleepRequest VCU_SleepRequest = new HamJet.Types.InTechCCLTypes.SleepRequest();
        public HamJet.Types.InTechCCLTypes.SilentRequest VCU_SilentRequest = new HamJet.Types.InTechCCLTypes.SilentRequest();
        public HamJet.Types.InTechCCLTypes.FakeDisconnectDemand VCU_FakeDisconnect = new HamJet.Types.InTechCCLTypes.FakeDisconnectDemand();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LockPermissionMetadata = new FieldMetadata(nameof(VCU_LockPermission), 1, 1, 1, typeof(bool));
        public static FieldMetadata VCU_UnlockPermissionMetadata = new FieldMetadata(nameof(VCU_UnlockPermission), 2, 1, 1, typeof(bool));
        public static FieldMetadata VCU_HVReadyMetadata = new FieldMetadata(nameof(VCU_HVReady), 3, 1, 1, typeof(bool));
        public static FieldMetadata VCU_ChargePermissionMetadata = new FieldMetadata(nameof(VCU_ChargePermission), 4, 1, 1, typeof(bool));
        public static FieldMetadata VCU_RestartChargingCycleMetadata = new FieldMetadata(nameof(VCU_RestartChargingCycle), 5, 1, 2, typeof(HamJet.Types.InTechCCLTypes.RestartSignal));
        public static FieldMetadata VCU_PauseRequestMetadata = new FieldMetadata(nameof(VCU_PauseRequest), 6, 1, 1, typeof(bool));
        public static FieldMetadata VCU_RenegotiationMetadata = new FieldMetadata(nameof(VCU_Renegotiation), 7, 1, 1, typeof(bool));
        public static FieldMetadata VCU_SleepRequestMetadata = new FieldMetadata(nameof(VCU_SleepRequest), 8, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SleepRequest));
        public static FieldMetadata VCU_SilentRequestMetadata = new FieldMetadata(nameof(VCU_SilentRequest), 9, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SilentRequest));
        public static FieldMetadata VCU_FakeDisconnectMetadata = new FieldMetadata(nameof(VCU_FakeDisconnect), 10, 1, 2, typeof(HamJet.Types.InTechCCLTypes.FakeDisconnectDemand));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LockPermissionMetadata,
            VCU_UnlockPermissionMetadata,
            VCU_HVReadyMetadata,
            VCU_ChargePermissionMetadata,
            VCU_RestartChargingCycleMetadata,
            VCU_PauseRequestMetadata,
            VCU_RenegotiationMetadata,
            VCU_SleepRequestMetadata,
            VCU_SilentRequestMetadata,
            VCU_FakeDisconnectMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_ChargingPermission()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_ChargingPermission(bool vcu_lockpermission, bool vcu_unlockpermission, bool vcu_hvready, bool vcu_chargepermission, HamJet.Types.InTechCCLTypes.RestartSignal vcu_restartchargingcycle, bool vcu_pauserequest, bool vcu_renegotiation, HamJet.Types.InTechCCLTypes.SleepRequest vcu_sleeprequest, HamJet.Types.InTechCCLTypes.SilentRequest vcu_silentrequest, HamJet.Types.InTechCCLTypes.FakeDisconnectDemand vcu_fakedisconnect)
        {
            
            this.VCU_LockPermission = vcu_lockpermission;
            this.VCU_UnlockPermission = vcu_unlockpermission;
            this.VCU_HVReady = vcu_hvready;
            this.VCU_ChargePermission = vcu_chargepermission;
            this.VCU_RestartChargingCycle = vcu_restartchargingcycle;
            this.VCU_PauseRequest = vcu_pauserequest;
            this.VCU_Renegotiation = vcu_renegotiation;
            this.VCU_SleepRequest = vcu_sleeprequest;
            this.VCU_SilentRequest = vcu_silentrequest;
            this.VCU_FakeDisconnect = vcu_fakedisconnect;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LockPermission=" + VCU_LockPermission.ToString()
                     + " " +
                    "VCU_UnlockPermission=" + VCU_UnlockPermission.ToString()
                     + " " +
                    "VCU_HVReady=" + VCU_HVReady.ToString()
                     + " " +
                    "VCU_ChargePermission=" + VCU_ChargePermission.ToString()
                     + " " +
                    "VCU_RestartChargingCycle=" + VCU_RestartChargingCycle.ToString()
                     + " " +
                    "VCU_PauseRequest=" + VCU_PauseRequest.ToString()
                     + " " +
                    "VCU_Renegotiation=" + VCU_Renegotiation.ToString()
                     + " " +
                    "VCU_SleepRequest=" + VCU_SleepRequest.ToString()
                     + " " +
                    "VCU_SilentRequest=" + VCU_SilentRequest.ToString()
                     + " " +
                    "VCU_FakeDisconnect=" + VCU_FakeDisconnect.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_ChargingPermission; }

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

                VCU_LockPermission.PackInto( 1, packer );

                VCU_UnlockPermission.PackInto( 1, packer );

                VCU_HVReady.PackInto( 1, packer );

                VCU_ChargePermission.PackInto( 1, packer );

                VCU_RestartChargingCycle.PackInto( packer );

                VCU_PauseRequest.PackInto( 1, packer );

                VCU_Renegotiation.PackInto( 1, packer );

                VCU_SleepRequest.PackInto( packer );

                VCU_SilentRequest.PackInto( packer );

                VCU_FakeDisconnect.PackInto( packer );

                // 50 bit fill
                packer.AddULong( 0, 50 );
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

            VCU_LockPermission.UnpackFrom( 1, unpacker );

            VCU_UnlockPermission.UnpackFrom( 1, unpacker );

            VCU_HVReady.UnpackFrom( 1, unpacker );

            VCU_ChargePermission.UnpackFrom( 1, unpacker );

            VCU_RestartChargingCycle.UnpackFrom( unpacker );

            VCU_PauseRequest.UnpackFrom( 1, unpacker );

            VCU_Renegotiation.UnpackFrom( 1, unpacker );

            VCU_SleepRequest.UnpackFrom( unpacker );

            VCU_SilentRequest.UnpackFrom( unpacker );

            VCU_FakeDisconnect.UnpackFrom( unpacker );

            // 50 bit fill
            unpacker.Skip(50);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LockPermission):
                    value = this.VCU_LockPermission;
                    break;
                case nameof(this.VCU_UnlockPermission):
                    value = this.VCU_UnlockPermission;
                    break;
                case nameof(this.VCU_HVReady):
                    value = this.VCU_HVReady;
                    break;
                case nameof(this.VCU_ChargePermission):
                    value = this.VCU_ChargePermission;
                    break;
                case nameof(this.VCU_RestartChargingCycle):
                    value = this.VCU_RestartChargingCycle;
                    break;
                case nameof(this.VCU_PauseRequest):
                    value = this.VCU_PauseRequest;
                    break;
                case nameof(this.VCU_Renegotiation):
                    value = this.VCU_Renegotiation;
                    break;
                case nameof(this.VCU_SleepRequest):
                    value = this.VCU_SleepRequest;
                    break;
                case nameof(this.VCU_SilentRequest):
                    value = this.VCU_SilentRequest;
                    break;
                case nameof(this.VCU_FakeDisconnect):
                    value = this.VCU_FakeDisconnect;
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
                    this.VCU_LockPermission = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VCU_UnlockPermission = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_HVReady = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_ChargePermission = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_RestartChargingCycle = (HamJet.Types.InTechCCLTypes.RestartSignal)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.VCU_PauseRequest = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.VCU_Renegotiation = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.VCU_SleepRequest = (HamJet.Types.InTechCCLTypes.SleepRequest)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 9:
                    this.VCU_SilentRequest = (HamJet.Types.InTechCCLTypes.SilentRequest)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.VCU_FakeDisconnect = (HamJet.Types.InTechCCLTypes.FakeDisconnectDemand)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff13
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_EVEnergyOfferSchedule : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.TimeIntervalLong VCU_EVPowerScheduleDuration = new HamJet.Types.InTechCCLTypes.TimeIntervalLong();
        public HamJet.Types.InTechCCLTypes.PowerScheduleIndex VCU_EVPowerScheduleIndex = new HamJet.Types.InTechCCLTypes.PowerScheduleIndex();
        public HamJet.Types.InTechCCLTypes.PowerBipolar VCU_EVPowerSchedulePower = new HamJet.Types.InTechCCLTypes.PowerBipolar();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_EVPowerScheduleDurationMetadata = new FieldMetadata(nameof(VCU_EVPowerScheduleDuration), 1, 1, 32, typeof(HamJet.Types.InTechCCLTypes.TimeIntervalLong));
        public static FieldMetadata VCU_EVPowerScheduleIndexMetadata = new FieldMetadata(nameof(VCU_EVPowerScheduleIndex), 2, 1, 8, typeof(HamJet.Types.InTechCCLTypes.PowerScheduleIndex));
        public static FieldMetadata VCU_EVPowerSchedulePowerMetadata = new FieldMetadata(nameof(VCU_EVPowerSchedulePower), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerBipolar));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_EVPowerScheduleDurationMetadata,
            VCU_EVPowerScheduleIndexMetadata,
            VCU_EVPowerSchedulePowerMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_EVEnergyOfferSchedule()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_EVEnergyOfferSchedule(HamJet.Types.InTechCCLTypes.TimeIntervalLong vcu_evpowerscheduleduration, HamJet.Types.InTechCCLTypes.PowerScheduleIndex vcu_evpowerscheduleindex, HamJet.Types.InTechCCLTypes.PowerBipolar vcu_evpowerschedulepower)
        {
            
            this.VCU_EVPowerScheduleDuration = vcu_evpowerscheduleduration;
            this.VCU_EVPowerScheduleIndex = vcu_evpowerscheduleindex;
            this.VCU_EVPowerSchedulePower = vcu_evpowerschedulepower;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_EVPowerScheduleDuration=" + VCU_EVPowerScheduleDuration.ToString()
                     + " " +
                    "VCU_EVPowerScheduleIndex=" + VCU_EVPowerScheduleIndex.ToString()
                     + " " +
                    "VCU_EVPowerSchedulePower=" + VCU_EVPowerSchedulePower.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_EVEnergyOfferSchedule; }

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

                VCU_EVPowerScheduleDuration.PackInto( packer );

                VCU_EVPowerScheduleIndex.PackInto( packer );

                VCU_EVPowerSchedulePower.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_EVPowerScheduleDuration.UnpackFrom( unpacker );

            VCU_EVPowerScheduleIndex.UnpackFrom( unpacker );

            VCU_EVPowerSchedulePower.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_EVPowerScheduleDuration):
                    value = this.VCU_EVPowerScheduleDuration;
                    break;
                case nameof(this.VCU_EVPowerScheduleIndex):
                    value = this.VCU_EVPowerScheduleIndex;
                    break;
                case nameof(this.VCU_EVPowerSchedulePower):
                    value = this.VCU_EVPowerSchedulePower;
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
                    this.VCU_EVPowerScheduleDuration = (HamJet.Types.InTechCCLTypes.TimeIntervalLong)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VCU_EVPowerScheduleIndex = (HamJet.Types.InTechCCLTypes.PowerScheduleIndex)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVPowerSchedulePower = (HamJet.Types.InTechCCLTypes.PowerBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff14
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_StateOfCharge : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.TimeIntervalLongish VCU_EVRemainingTimeToBulkSoC = new HamJet.Types.InTechCCLTypes.TimeIntervalLongish();
        public HamJet.Types.InTechCCLTypes.Discrete VCU_EVCabinConditioning = new HamJet.Types.InTechCCLTypes.Discrete();
        public HamJet.Types.InTechCCLTypes.Discrete VCU_EVRESSConditioning = new HamJet.Types.InTechCCLTypes.Discrete();
        public HamJet.Types.InTechCCLTypes.StateOfCharge VCU_EVBulkSOC = new HamJet.Types.InTechCCLTypes.StateOfCharge();
        public HamJet.Types.InTechCCLTypes.TimeIntervalLongish VCU_EVRemainingTimeToFullSoC = new HamJet.Types.InTechCCLTypes.TimeIntervalLongish();
        public HamJet.Types.InTechCCLTypes.Discrete VCU_EVBulkChargingComplete = new HamJet.Types.InTechCCLTypes.Discrete();
        public HamJet.Types.InTechCCLTypes.StateOfCharge VCU_EVFullSOC = new HamJet.Types.InTechCCLTypes.StateOfCharge();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_EVRemainingTimeToBulkSoCMetadata = new FieldMetadata(nameof(VCU_EVRemainingTimeToBulkSoC), 1, 1, 18, typeof(HamJet.Types.InTechCCLTypes.TimeIntervalLongish));
        public static FieldMetadata VCU_EVCabinConditioningMetadata = new FieldMetadata(nameof(VCU_EVCabinConditioning), 2, 1, 2, typeof(HamJet.Types.InTechCCLTypes.Discrete));
        public static FieldMetadata VCU_EVRESSConditioningMetadata = new FieldMetadata(nameof(VCU_EVRESSConditioning), 3, 1, 2, typeof(HamJet.Types.InTechCCLTypes.Discrete));
        public static FieldMetadata VCU_EVBulkSOCMetadata = new FieldMetadata(nameof(VCU_EVBulkSOC), 5, 1, 8, typeof(HamJet.Types.InTechCCLTypes.StateOfCharge));
        public static FieldMetadata VCU_EVRemainingTimeToFullSoCMetadata = new FieldMetadata(nameof(VCU_EVRemainingTimeToFullSoC), 6, 1, 18, typeof(HamJet.Types.InTechCCLTypes.TimeIntervalLongish));
        public static FieldMetadata VCU_EVBulkChargingCompleteMetadata = new FieldMetadata(nameof(VCU_EVBulkChargingComplete), 8, 1, 2, typeof(HamJet.Types.InTechCCLTypes.Discrete));
        public static FieldMetadata VCU_EVFullSOCMetadata = new FieldMetadata(nameof(VCU_EVFullSOC), 10, 1, 8, typeof(HamJet.Types.InTechCCLTypes.StateOfCharge));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_EVRemainingTimeToBulkSoCMetadata,
            VCU_EVCabinConditioningMetadata,
            VCU_EVRESSConditioningMetadata,
            VCU_EVBulkSOCMetadata,
            VCU_EVRemainingTimeToFullSoCMetadata,
            VCU_EVBulkChargingCompleteMetadata,
            VCU_EVFullSOCMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_StateOfCharge()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_StateOfCharge(HamJet.Types.InTechCCLTypes.TimeIntervalLongish vcu_evremainingtimetobulksoc, HamJet.Types.InTechCCLTypes.Discrete vcu_evcabinconditioning, HamJet.Types.InTechCCLTypes.Discrete vcu_evressconditioning, HamJet.Types.InTechCCLTypes.StateOfCharge vcu_evbulksoc, HamJet.Types.InTechCCLTypes.TimeIntervalLongish vcu_evremainingtimetofullsoc, HamJet.Types.InTechCCLTypes.Discrete vcu_evbulkchargingcomplete, HamJet.Types.InTechCCLTypes.StateOfCharge vcu_evfullsoc)
        {
            
            this.VCU_EVRemainingTimeToBulkSoC = vcu_evremainingtimetobulksoc;
            this.VCU_EVCabinConditioning = vcu_evcabinconditioning;
            this.VCU_EVRESSConditioning = vcu_evressconditioning;
            this.VCU_EVBulkSOC = vcu_evbulksoc;
            this.VCU_EVRemainingTimeToFullSoC = vcu_evremainingtimetofullsoc;
            this.VCU_EVBulkChargingComplete = vcu_evbulkchargingcomplete;
            this.VCU_EVFullSOC = vcu_evfullsoc;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_EVRemainingTimeToBulkSoC=" + VCU_EVRemainingTimeToBulkSoC.ToString()
                     + " " +
                    "VCU_EVCabinConditioning=" + VCU_EVCabinConditioning.ToString()
                     + " " +
                    "VCU_EVRESSConditioning=" + VCU_EVRESSConditioning.ToString()
                     + " " +
                    "VCU_EVBulkSOC=" + VCU_EVBulkSOC.ToString()
                     + " " +
                    "VCU_EVRemainingTimeToFullSoC=" + VCU_EVRemainingTimeToFullSoC.ToString()
                     + " " +
                    "VCU_EVBulkChargingComplete=" + VCU_EVBulkChargingComplete.ToString()
                     + " " +
                    "VCU_EVFullSOC=" + VCU_EVFullSOC.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_StateOfCharge; }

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

                VCU_EVRemainingTimeToBulkSoC.PackInto( packer );

                VCU_EVCabinConditioning.PackInto( packer );

                VCU_EVRESSConditioning.PackInto( packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                VCU_EVBulkSOC.PackInto( packer );

                VCU_EVRemainingTimeToFullSoC.PackInto( packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                VCU_EVBulkChargingComplete.PackInto( packer );

                // 2 bit fill
                packer.Add( 0, 2 );

                VCU_EVFullSOC.PackInto( packer );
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

            VCU_EVRemainingTimeToBulkSoC.UnpackFrom( unpacker );

            VCU_EVCabinConditioning.UnpackFrom( unpacker );

            VCU_EVRESSConditioning.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            VCU_EVBulkSOC.UnpackFrom( unpacker );

            VCU_EVRemainingTimeToFullSoC.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            VCU_EVBulkChargingComplete.UnpackFrom( unpacker );

            // 2 bit fill
            unpacker.Skip(2);

            VCU_EVFullSOC.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_EVRemainingTimeToBulkSoC):
                    value = this.VCU_EVRemainingTimeToBulkSoC;
                    break;
                case nameof(this.VCU_EVCabinConditioning):
                    value = this.VCU_EVCabinConditioning;
                    break;
                case nameof(this.VCU_EVRESSConditioning):
                    value = this.VCU_EVRESSConditioning;
                    break;
                case nameof(this.VCU_EVBulkSOC):
                    value = this.VCU_EVBulkSOC;
                    break;
                case nameof(this.VCU_EVRemainingTimeToFullSoC):
                    value = this.VCU_EVRemainingTimeToFullSoC;
                    break;
                case nameof(this.VCU_EVBulkChargingComplete):
                    value = this.VCU_EVBulkChargingComplete;
                    break;
                case nameof(this.VCU_EVFullSOC):
                    value = this.VCU_EVFullSOC;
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
                    this.VCU_EVRemainingTimeToBulkSoC = (HamJet.Types.InTechCCLTypes.TimeIntervalLongish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VCU_EVCabinConditioning = (HamJet.Types.InTechCCLTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVRESSConditioning = (HamJet.Types.InTechCCLTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_EVBulkSOC = (HamJet.Types.InTechCCLTypes.StateOfCharge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.VCU_EVRemainingTimeToFullSoC = (HamJet.Types.InTechCCLTypes.TimeIntervalLongish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 8:
                    this.VCU_EVBulkChargingComplete = (HamJet.Types.InTechCCLTypes.Discrete)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 10:
                    this.VCU_EVFullSOC = (HamJet.Types.InTechCCLTypes.StateOfCharge)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff15
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_SafeSignals : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public byte VCU_CRC = new byte();
        public HamJet.Types.InTechCCLTypes.CounterShort VCU_SequenceCounter = new HamJet.Types.InTechCCLTypes.CounterShort();
        public HamJet.Types.InTechCCLTypes.SwitchStateFeedback VCU_HVSW1State = new HamJet.Types.InTechCCLTypes.SwitchStateFeedback();
        public HamJet.Types.InTechCCLTypes.SwitchStateFeedback VCU_HVSW2State = new HamJet.Types.InTechCCLTypes.SwitchStateFeedback();
        public HamJet.Types.InTechCCLTypes.Voltage VCU_VehicleVoltage = new HamJet.Types.InTechCCLTypes.Voltage();
        public HamJet.Types.InTechCCLTypes.Voltage VCU_InletVoltage = new HamJet.Types.InTechCCLTypes.Voltage();
        public bool VCU_EmergencySeparation = new bool();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_CRCMetadata = new FieldMetadata(nameof(VCU_CRC), 1, 1, 8, typeof(byte));
        public static FieldMetadata VCU_SequenceCounterMetadata = new FieldMetadata(nameof(VCU_SequenceCounter), 2, 1, 4, typeof(HamJet.Types.InTechCCLTypes.CounterShort));
        public static FieldMetadata VCU_HVSW1StateMetadata = new FieldMetadata(nameof(VCU_HVSW1State), 3, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SwitchStateFeedback));
        public static FieldMetadata VCU_HVSW2StateMetadata = new FieldMetadata(nameof(VCU_HVSW2State), 4, 1, 2, typeof(HamJet.Types.InTechCCLTypes.SwitchStateFeedback));
        public static FieldMetadata VCU_VehicleVoltageMetadata = new FieldMetadata(nameof(VCU_VehicleVoltage), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));
        public static FieldMetadata VCU_InletVoltageMetadata = new FieldMetadata(nameof(VCU_InletVoltage), 6, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Voltage));
        public static FieldMetadata VCU_EmergencySeparationMetadata = new FieldMetadata(nameof(VCU_EmergencySeparation), 7, 1, 1, typeof(bool));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_CRCMetadata,
            VCU_SequenceCounterMetadata,
            VCU_HVSW1StateMetadata,
            VCU_HVSW2StateMetadata,
            VCU_VehicleVoltageMetadata,
            VCU_InletVoltageMetadata,
            VCU_EmergencySeparationMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_SafeSignals()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_SafeSignals(byte vcu_crc, HamJet.Types.InTechCCLTypes.CounterShort vcu_sequencecounter, HamJet.Types.InTechCCLTypes.SwitchStateFeedback vcu_hvsw1state, HamJet.Types.InTechCCLTypes.SwitchStateFeedback vcu_hvsw2state, HamJet.Types.InTechCCLTypes.Voltage vcu_vehiclevoltage, HamJet.Types.InTechCCLTypes.Voltage vcu_inletvoltage, bool vcu_emergencyseparation)
        {
            
            this.VCU_CRC = vcu_crc;
            this.VCU_SequenceCounter = vcu_sequencecounter;
            this.VCU_HVSW1State = vcu_hvsw1state;
            this.VCU_HVSW2State = vcu_hvsw2state;
            this.VCU_VehicleVoltage = vcu_vehiclevoltage;
            this.VCU_InletVoltage = vcu_inletvoltage;
            this.VCU_EmergencySeparation = vcu_emergencyseparation;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_CRC=" + VCU_CRC.ToString()
                     + " " +
                    "VCU_SequenceCounter=" + VCU_SequenceCounter.ToString()
                     + " " +
                    "VCU_HVSW1State=" + VCU_HVSW1State.ToString()
                     + " " +
                    "VCU_HVSW2State=" + VCU_HVSW2State.ToString()
                     + " " +
                    "VCU_VehicleVoltage=" + VCU_VehicleVoltage.ToString()
                     + " " +
                    "VCU_InletVoltage=" + VCU_InletVoltage.ToString()
                     + " " +
                    "VCU_EmergencySeparation=" + VCU_EmergencySeparation.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_SafeSignals; }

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

                VCU_CRC.PackInto( 8, packer );

                VCU_SequenceCounter.PackInto( packer );

                VCU_HVSW1State.PackInto( packer );

                VCU_HVSW2State.PackInto( packer );

                VCU_VehicleVoltage.PackInto( packer );

                VCU_InletVoltage.PackInto( packer );

                VCU_EmergencySeparation.PackInto( 1, packer );

                // 7 bit fill
                packer.Add( 0, 7 );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_CRC.UnpackFrom( 8, unpacker );

            VCU_SequenceCounter.UnpackFrom( unpacker );

            VCU_HVSW1State.UnpackFrom( unpacker );

            VCU_HVSW2State.UnpackFrom( unpacker );

            VCU_VehicleVoltage.UnpackFrom( unpacker );

            VCU_InletVoltage.UnpackFrom( unpacker );

            VCU_EmergencySeparation.UnpackFrom( 1, unpacker );

            // 7 bit fill
            unpacker.Skip(7);

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_CRC):
                    value = this.VCU_CRC;
                    break;
                case nameof(this.VCU_SequenceCounter):
                    value = this.VCU_SequenceCounter;
                    break;
                case nameof(this.VCU_HVSW1State):
                    value = this.VCU_HVSW1State;
                    break;
                case nameof(this.VCU_HVSW2State):
                    value = this.VCU_HVSW2State;
                    break;
                case nameof(this.VCU_VehicleVoltage):
                    value = this.VCU_VehicleVoltage;
                    break;
                case nameof(this.VCU_InletVoltage):
                    value = this.VCU_InletVoltage;
                    break;
                case nameof(this.VCU_EmergencySeparation):
                    value = this.VCU_EmergencySeparation;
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
                    this.VCU_CRC = (byte)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.VCU_SequenceCounter = (HamJet.Types.InTechCCLTypes.CounterShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_HVSW1State = (HamJet.Types.InTechCCLTypes.SwitchStateFeedback)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_HVSW2State = (HamJet.Types.InTechCCLTypes.SwitchStateFeedback)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_VehicleVoltage = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.VCU_InletVoltage = (HamJet.Types.InTechCCLTypes.Voltage)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.VCU_EmergencySeparation = (bool)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff16
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LEDControl : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.LEDBrightness VCU_LED1PWM = new HamJet.Types.InTechCCLTypes.LEDBrightness();
        public HamJet.Types.InTechCCLTypes.LEDBrightness VCU_LED2PWM = new HamJet.Types.InTechCCLTypes.LEDBrightness();
        public HamJet.Types.InTechCCLTypes.LEDBrightness VCU_LED3PWM = new HamJet.Types.InTechCCLTypes.LEDBrightness();
        public HamJet.Types.InTechCCLTypes.LEDBrightness VCU_LED4PWM = new HamJet.Types.InTechCCLTypes.LEDBrightness();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LED1PWMMetadata = new FieldMetadata(nameof(VCU_LED1PWM), 1, 1, 10, typeof(HamJet.Types.InTechCCLTypes.LEDBrightness));
        public static FieldMetadata VCU_LED2PWMMetadata = new FieldMetadata(nameof(VCU_LED2PWM), 3, 1, 10, typeof(HamJet.Types.InTechCCLTypes.LEDBrightness));
        public static FieldMetadata VCU_LED3PWMMetadata = new FieldMetadata(nameof(VCU_LED3PWM), 5, 1, 10, typeof(HamJet.Types.InTechCCLTypes.LEDBrightness));
        public static FieldMetadata VCU_LED4PWMMetadata = new FieldMetadata(nameof(VCU_LED4PWM), 7, 1, 10, typeof(HamJet.Types.InTechCCLTypes.LEDBrightness));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LED1PWMMetadata,
            VCU_LED2PWMMetadata,
            VCU_LED3PWMMetadata,
            VCU_LED4PWMMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LEDControl()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LEDControl(HamJet.Types.InTechCCLTypes.LEDBrightness vcu_led1pwm, HamJet.Types.InTechCCLTypes.LEDBrightness vcu_led2pwm, HamJet.Types.InTechCCLTypes.LEDBrightness vcu_led3pwm, HamJet.Types.InTechCCLTypes.LEDBrightness vcu_led4pwm)
        {
            
            this.VCU_LED1PWM = vcu_led1pwm;
            this.VCU_LED2PWM = vcu_led2pwm;
            this.VCU_LED3PWM = vcu_led3pwm;
            this.VCU_LED4PWM = vcu_led4pwm;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LED1PWM=" + VCU_LED1PWM.ToString()
                     + " " +
                    "VCU_LED2PWM=" + VCU_LED2PWM.ToString()
                     + " " +
                    "VCU_LED3PWM=" + VCU_LED3PWM.ToString()
                     + " " +
                    "VCU_LED4PWM=" + VCU_LED4PWM.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LEDControl; }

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

                VCU_LED1PWM.PackInto( packer );

                // 6 bit fill
                packer.Add( 0, 6 );

                VCU_LED2PWM.PackInto( packer );

                // 6 bit fill
                packer.Add( 0, 6 );

                VCU_LED3PWM.PackInto( packer );

                // 6 bit fill
                packer.Add( 0, 6 );

                VCU_LED4PWM.PackInto( packer );

                // 6 bit fill
                packer.Add( 0, 6 );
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

            VCU_LED1PWM.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            VCU_LED2PWM.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            VCU_LED3PWM.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);

            VCU_LED4PWM.UnpackFrom( unpacker );

            // 6 bit fill
            unpacker.Skip(6);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LED1PWM):
                    value = this.VCU_LED1PWM;
                    break;
                case nameof(this.VCU_LED2PWM):
                    value = this.VCU_LED2PWM;
                    break;
                case nameof(this.VCU_LED3PWM):
                    value = this.VCU_LED3PWM;
                    break;
                case nameof(this.VCU_LED4PWM):
                    value = this.VCU_LED4PWM;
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
                    this.VCU_LED1PWM = (HamJet.Types.InTechCCLTypes.LEDBrightness)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_LED2PWM = (HamJet.Types.InTechCCLTypes.LEDBrightness)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_LED3PWM = (HamJet.Types.InTechCCLTypes.LEDBrightness)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 7:
                    this.VCU_LED4PWM = (HamJet.Types.InTechCCLTypes.LEDBrightness)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff17
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_EVCCID : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public ulong VCU_EVCCIDField = new ulong();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_EVCCIDFieldMetadata = new FieldMetadata(nameof(VCU_EVCCIDField), 1, 1, 64, typeof(ulong));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_EVCCIDFieldMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_EVCCID()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_EVCCID(ulong vcu_evccidfield)
        {
            
            this.VCU_EVCCIDField = vcu_evccidfield;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_EVCCIDField=" + VCU_EVCCIDField.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_EVCCID; }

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

                VCU_EVCCIDField.PackInto( 64, packer );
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

            VCU_EVCCIDField.UnpackFrom( 64, unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_EVCCIDField):
                    value = this.VCU_EVCCIDField;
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
                    this.VCU_EVCCIDField = (ulong)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the base variant for the multiplexed PG 'VCU_Vdv261'.
    //  All variants share the same PGN: 65304.
    //  When received, the actual variant must be determined using the multiplex discriminant field 'VCU_VDV261_Mux'.
    //  This PG should not be sent directly.: 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_Vdv261 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID VCU_VDV261_Mux = new HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_VDV261_MuxMetadata = new FieldMetadata(nameof(VCU_VDV261_Mux), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_VDV261_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_Vdv261()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_Vdv261(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID vcu_vdv261_mux)
        {
            
            this.VCU_VDV261_Mux = vcu_vdv261_mux;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_VDV261_Mux=" + VCU_VDV261_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_Vdv261; }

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

                VCU_VDV261_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                // 56 bit fill
                packer.AddULong( 0, 56 );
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

            VCU_VDV261_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            // 56 bit fill
            unpacker.Skip(56);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_VDV261_Mux):
                    value = this.VCU_VDV261_Mux;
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
                    this.VCU_VDV261_Mux = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '0' variant for the multiplexed PG 'VCU_Vdv261'.
    //  All variants share the same PGN: 65304.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_Vdv261_0 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo0;
        public HamJet.Types.InTechCCLTypes.IDSegment VCU_VDV261_Vin0 = new HamJet.Types.InTechCCLTypes.IDSegment();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_VDV261_MuxMetadata = new FieldMetadata(nameof(VCU_VDV261_Mux), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID));
        public static FieldMetadata VCU_VDV261_Vin0Metadata = new FieldMetadata(nameof(VCU_VDV261_Vin0), 3, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_VDV261_MuxMetadata,
            VCU_VDV261_Vin0Metadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_Vdv261_0()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_Vdv261_0(HamJet.Types.InTechCCLTypes.IDSegment vcu_vdv261_vin0)
        {
            
            this.VCU_VDV261_Vin0 = vcu_vdv261_vin0;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_VDV261_Mux=" + VCU_VDV261_Mux.ToString()
                     + " " +
                    "VCU_VDV261_Vin0=" + VCU_VDV261_Vin0.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_Vdv261_0; }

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

                VCU_VDV261_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                VCU_VDV261_Vin0.PackInto( packer );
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

            VCU_VDV261_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            VCU_VDV261_Vin0.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_VDV261_Mux):
                    value = this.VCU_VDV261_Mux;
                    break;
                case nameof(this.VCU_VDV261_Vin0):
                    value = this.VCU_VDV261_Vin0;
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
                    this.VCU_VDV261_Mux = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_VDV261_Vin0 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '1' variant for the multiplexed PG 'VCU_Vdv261'.
    //  All variants share the same PGN: 65304.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_Vdv261_1 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo1;
        public HamJet.Types.InTechCCLTypes.IDSegment VCU_VDV261_Vin1 = new HamJet.Types.InTechCCLTypes.IDSegment();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_VDV261_MuxMetadata = new FieldMetadata(nameof(VCU_VDV261_Mux), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID));
        public static FieldMetadata VCU_VDV261_Vin1Metadata = new FieldMetadata(nameof(VCU_VDV261_Vin1), 3, 1, 56, typeof(HamJet.Types.InTechCCLTypes.IDSegment));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_VDV261_MuxMetadata,
            VCU_VDV261_Vin1Metadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_Vdv261_1()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_Vdv261_1(HamJet.Types.InTechCCLTypes.IDSegment vcu_vdv261_vin1)
        {
            
            this.VCU_VDV261_Vin1 = vcu_vdv261_vin1;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_VDV261_Mux=" + VCU_VDV261_Mux.ToString()
                     + " " +
                    "VCU_VDV261_Vin1=" + VCU_VDV261_Vin1.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_Vdv261_1; }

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

                VCU_VDV261_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                VCU_VDV261_Vin1.PackInto( packer );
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

            VCU_VDV261_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            VCU_VDV261_Vin1.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_VDV261_Mux):
                    value = this.VCU_VDV261_Mux;
                    break;
                case nameof(this.VCU_VDV261_Vin1):
                    value = this.VCU_VDV261_Vin1;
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
                    this.VCU_VDV261_Mux = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_VDV261_Vin1 = (HamJet.Types.InTechCCLTypes.IDSegment)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '2' variant for the multiplexed PG 'VCU_Vdv261'.
    //  All variants share the same PGN: 65304.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_Vdv261_2 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo2;
        public HamJet.Types.InTechCCLTypes.VDC261FinalIDSegmentTruncated VCU_VDV261_Vin2 = new HamJet.Types.InTechCCLTypes.VDC261FinalIDSegmentTruncated();
        public HamJet.Types.InTechCCLTypes.DistanceOdometer VCU_VDV261_Odo = new HamJet.Types.InTechCCLTypes.DistanceOdometer();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_VDV261_MuxMetadata = new FieldMetadata(nameof(VCU_VDV261_Mux), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID));
        public static FieldMetadata VCU_VDV261_Vin2Metadata = new FieldMetadata(nameof(VCU_VDV261_Vin2), 3, 1, 24, typeof(HamJet.Types.InTechCCLTypes.VDC261FinalIDSegmentTruncated));
        public static FieldMetadata VCU_VDV261_OdoMetadata = new FieldMetadata(nameof(VCU_VDV261_Odo), 4, 1, 32, typeof(HamJet.Types.InTechCCLTypes.DistanceOdometer));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_VDV261_MuxMetadata,
            VCU_VDV261_Vin2Metadata,
            VCU_VDV261_OdoMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_Vdv261_2()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_Vdv261_2(HamJet.Types.InTechCCLTypes.VDC261FinalIDSegmentTruncated vcu_vdv261_vin2, HamJet.Types.InTechCCLTypes.DistanceOdometer vcu_vdv261_odo)
        {
            
            this.VCU_VDV261_Vin2 = vcu_vdv261_vin2;
            this.VCU_VDV261_Odo = vcu_vdv261_odo;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_VDV261_Mux=" + VCU_VDV261_Mux.ToString()
                     + " " +
                    "VCU_VDV261_Vin2=" + VCU_VDV261_Vin2.ToString()
                     + " " +
                    "VCU_VDV261_Odo=" + VCU_VDV261_Odo.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_Vdv261_2; }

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

                VCU_VDV261_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                VCU_VDV261_Vin2.PackInto( packer );

                VCU_VDV261_Odo.PackInto( packer );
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

            VCU_VDV261_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            VCU_VDV261_Vin2.UnpackFrom( unpacker );

            VCU_VDV261_Odo.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_VDV261_Mux):
                    value = this.VCU_VDV261_Mux;
                    break;
                case nameof(this.VCU_VDV261_Vin2):
                    value = this.VCU_VDV261_Vin2;
                    break;
                case nameof(this.VCU_VDV261_Odo):
                    value = this.VCU_VDV261_Odo;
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
                    this.VCU_VDV261_Mux = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_VDV261_Vin2 = (HamJet.Types.InTechCCLTypes.VDC261FinalIDSegmentTruncated)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_VDV261_Odo = (HamJet.Types.InTechCCLTypes.DistanceOdometer)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '3' variant for the multiplexed PG 'VCU_Vdv261'.
    //  All variants share the same PGN: 65304.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_Vdv261_3 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo3;
        public HamJet.Types.InTechCCLTypes.TimeIntervalShort VCU_VDV261_Prec_Reqtime = new HamJet.Types.InTechCCLTypes.TimeIntervalShort();
        public HamJet.Types.InTechCCLTypes.TimeIntervalShort VCU_VDV261_Bat_Reqtime = new HamJet.Types.InTechCCLTypes.TimeIntervalShort();
        public HamJet.Types.InTechCCLTypes.VDV261ChargeState VCU_VDV261_Chrg_Stat = new HamJet.Types.InTechCCLTypes.VDV261ChargeState();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_VDV261_MuxMetadata = new FieldMetadata(nameof(VCU_VDV261_Mux), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID));
        public static FieldMetadata VCU_VDV261_Prec_ReqtimeMetadata = new FieldMetadata(nameof(VCU_VDV261_Prec_Reqtime), 3, 1, 8, typeof(HamJet.Types.InTechCCLTypes.TimeIntervalShort));
        public static FieldMetadata VCU_VDV261_Bat_ReqtimeMetadata = new FieldMetadata(nameof(VCU_VDV261_Bat_Reqtime), 4, 1, 8, typeof(HamJet.Types.InTechCCLTypes.TimeIntervalShort));
        public static FieldMetadata VCU_VDV261_Chrg_StatMetadata = new FieldMetadata(nameof(VCU_VDV261_Chrg_Stat), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.VDV261ChargeState));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_VDV261_MuxMetadata,
            VCU_VDV261_Prec_ReqtimeMetadata,
            VCU_VDV261_Bat_ReqtimeMetadata,
            VCU_VDV261_Chrg_StatMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_Vdv261_3()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_Vdv261_3(HamJet.Types.InTechCCLTypes.TimeIntervalShort vcu_vdv261_prec_reqtime, HamJet.Types.InTechCCLTypes.TimeIntervalShort vcu_vdv261_bat_reqtime, HamJet.Types.InTechCCLTypes.VDV261ChargeState vcu_vdv261_chrg_stat)
        {
            
            this.VCU_VDV261_Prec_Reqtime = vcu_vdv261_prec_reqtime;
            this.VCU_VDV261_Bat_Reqtime = vcu_vdv261_bat_reqtime;
            this.VCU_VDV261_Chrg_Stat = vcu_vdv261_chrg_stat;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_VDV261_Mux=" + VCU_VDV261_Mux.ToString()
                     + " " +
                    "VCU_VDV261_Prec_Reqtime=" + VCU_VDV261_Prec_Reqtime.ToString()
                     + " " +
                    "VCU_VDV261_Bat_Reqtime=" + VCU_VDV261_Bat_Reqtime.ToString()
                     + " " +
                    "VCU_VDV261_Chrg_Stat=" + VCU_VDV261_Chrg_Stat.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_Vdv261_3; }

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

                VCU_VDV261_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                VCU_VDV261_Prec_Reqtime.PackInto( packer );

                VCU_VDV261_Bat_Reqtime.PackInto( packer );

                VCU_VDV261_Chrg_Stat.PackInto( packer );

                // 24 bit fill
                packer.Add( 0, 24 );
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

            VCU_VDV261_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            VCU_VDV261_Prec_Reqtime.UnpackFrom( unpacker );

            VCU_VDV261_Bat_Reqtime.UnpackFrom( unpacker );

            VCU_VDV261_Chrg_Stat.UnpackFrom( unpacker );

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_VDV261_Mux):
                    value = this.VCU_VDV261_Mux;
                    break;
                case nameof(this.VCU_VDV261_Prec_Reqtime):
                    value = this.VCU_VDV261_Prec_Reqtime;
                    break;
                case nameof(this.VCU_VDV261_Bat_Reqtime):
                    value = this.VCU_VDV261_Bat_Reqtime;
                    break;
                case nameof(this.VCU_VDV261_Chrg_Stat):
                    value = this.VCU_VDV261_Chrg_Stat;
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
                    this.VCU_VDV261_Mux = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_VDV261_Prec_Reqtime = (HamJet.Types.InTechCCLTypes.TimeIntervalShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_VDV261_Bat_Reqtime = (HamJet.Types.InTechCCLTypes.TimeIntervalShort)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_VDV261_Chrg_Stat = (HamJet.Types.InTechCCLTypes.VDV261ChargeState)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '4' variant for the multiplexed PG 'VCU_Vdv261'.
    //  All variants share the same PGN: 65304.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_Vdv261_4 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID VCU_VDV261_Mux = HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID.MultiplexedMessageNo4;
        public HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse VCU_VDV261_Prec_Eamount = new HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse();
        public HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse VCU_VDV261_Bat_Eamount = new HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_VDV261_MuxMetadata = new FieldMetadata(nameof(VCU_VDV261_Mux), 1, 1, 4, typeof(HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID));
        public static FieldMetadata VCU_VDV261_Prec_EamountMetadata = new FieldMetadata(nameof(VCU_VDV261_Prec_Eamount), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse));
        public static FieldMetadata VCU_VDV261_Bat_EamountMetadata = new FieldMetadata(nameof(VCU_VDV261_Bat_Eamount), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_VDV261_MuxMetadata,
            VCU_VDV261_Prec_EamountMetadata,
            VCU_VDV261_Bat_EamountMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_Vdv261_4()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_Vdv261_4(HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse vcu_vdv261_prec_eamount, HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse vcu_vdv261_bat_eamount)
        {
            
            this.VCU_VDV261_Prec_Eamount = vcu_vdv261_prec_eamount;
            this.VCU_VDV261_Bat_Eamount = vcu_vdv261_bat_eamount;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_VDV261_Mux=" + VCU_VDV261_Mux.ToString()
                     + " " +
                    "VCU_VDV261_Prec_Eamount=" + VCU_VDV261_Prec_Eamount.ToString()
                     + " " +
                    "VCU_VDV261_Bat_Eamount=" + VCU_VDV261_Bat_Eamount.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_Vdv261_4; }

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

                VCU_VDV261_Mux.PackInto( packer );

                // 4 bit fill
                packer.Add( 0, 4 );

                VCU_VDV261_Prec_Eamount.PackInto( packer );

                VCU_VDV261_Bat_Eamount.PackInto( packer );

                // 24 bit fill
                packer.Add( 0, 24 );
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

            VCU_VDV261_Mux.UnpackFrom( unpacker );

            // 4 bit fill
            unpacker.Skip(4);

            VCU_VDV261_Prec_Eamount.UnpackFrom( unpacker );

            VCU_VDV261_Bat_Eamount.UnpackFrom( unpacker );

            // 24 bit fill
            unpacker.Skip(24);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_VDV261_Mux):
                    value = this.VCU_VDV261_Mux;
                    break;
                case nameof(this.VCU_VDV261_Prec_Eamount):
                    value = this.VCU_VDV261_Prec_Eamount;
                    break;
                case nameof(this.VCU_VDV261_Bat_Eamount):
                    value = this.VCU_VDV261_Bat_Eamount;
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
                    this.VCU_VDV261_Mux = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_VDV261_Prec_Eamount = (HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_VDV261_Bat_Eamount = (HamJet.Types.InTechCCLTypes.BatteryEnergyCoarse)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the base variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //  All variants share the same PGN: 65305.
    //  When received, the actual variant must be determined using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux'.
    //  This PG should not be sent directly.: 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitSettings_ISO20 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = new HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LimitSettings_ISO20_MuxMetadata = new FieldMetadata(nameof(VCU_LimitSettings_ISO20_Mux), 1, 1, 3, typeof(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LimitSettings_ISO20_MuxMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitSettings_ISO20()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitSettings_ISO20(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID vcu_limitsettings_iso20_mux)
        {
            
            this.VCU_LimitSettings_ISO20_Mux = vcu_limitsettings_iso20_mux;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LimitSettings_ISO20_Mux=" + VCU_LimitSettings_ISO20_Mux.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitSettings_ISO20; }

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

                VCU_LimitSettings_ISO20_Mux.PackInto( packer );

                // 5 bit fill
                packer.Add( 0, 5 );

                // 56 bit fill
                packer.AddULong( 0, 56 );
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

            VCU_LimitSettings_ISO20_Mux.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            // 56 bit fill
            unpacker.Skip(56);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LimitSettings_ISO20_Mux):
                    value = this.VCU_LimitSettings_ISO20_Mux;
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
                    this.VCU_LimitSettings_ISO20_Mux = (HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '0' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //  All variants share the same PGN: 65305.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitSettings_ISO20_0 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x0;
        public HamJet.Types.InTechCCLTypes.CurrentHigh VCU_EVMinimumDischargeCurrentLim = new HamJet.Types.InTechCCLTypes.CurrentHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMaximumDischargePowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMinimumDischargePowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LimitSettings_ISO20_MuxMetadata = new FieldMetadata(nameof(VCU_LimitSettings_ISO20_Mux), 1, 1, 3, typeof(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID));
        public static FieldMetadata VCU_EVMinimumDischargeCurrentLimMetadata = new FieldMetadata(nameof(VCU_EVMinimumDischargeCurrentLim), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentHigh));
        public static FieldMetadata VCU_EVMaximumDischargePowerLimitMetadata = new FieldMetadata(nameof(VCU_EVMaximumDischargePowerLimit), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata VCU_EVMinimumDischargePowerLimitMetadata = new FieldMetadata(nameof(VCU_EVMinimumDischargePowerLimit), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LimitSettings_ISO20_MuxMetadata,
            VCU_EVMinimumDischargeCurrentLimMetadata,
            VCU_EVMaximumDischargePowerLimitMetadata,
            VCU_EVMinimumDischargePowerLimitMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitSettings_ISO20_0()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitSettings_ISO20_0(HamJet.Types.InTechCCLTypes.CurrentHigh vcu_evminimumdischargecurrentlim, HamJet.Types.InTechCCLTypes.PowerHigh vcu_evmaximumdischargepowerlimit, HamJet.Types.InTechCCLTypes.PowerHigh vcu_evminimumdischargepowerlimit)
        {
            
            this.VCU_EVMinimumDischargeCurrentLim = vcu_evminimumdischargecurrentlim;
            this.VCU_EVMaximumDischargePowerLimit = vcu_evmaximumdischargepowerlimit;
            this.VCU_EVMinimumDischargePowerLimit = vcu_evminimumdischargepowerlimit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LimitSettings_ISO20_Mux=" + VCU_LimitSettings_ISO20_Mux.ToString()
                     + " " +
                    "VCU_EVMinimumDischargeCurrentLim=" + VCU_EVMinimumDischargeCurrentLim.ToString()
                     + " " +
                    "VCU_EVMaximumDischargePowerLimit=" + VCU_EVMaximumDischargePowerLimit.ToString()
                     + " " +
                    "VCU_EVMinimumDischargePowerLimit=" + VCU_EVMinimumDischargePowerLimit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitSettings_ISO20_0; }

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

                VCU_LimitSettings_ISO20_Mux.PackInto( packer );

                // 5 bit fill
                packer.Add( 0, 5 );

                VCU_EVMinimumDischargeCurrentLim.PackInto( packer );

                VCU_EVMaximumDischargePowerLimit.PackInto( packer );

                VCU_EVMinimumDischargePowerLimit.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_LimitSettings_ISO20_Mux.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            VCU_EVMinimumDischargeCurrentLim.UnpackFrom( unpacker );

            VCU_EVMaximumDischargePowerLimit.UnpackFrom( unpacker );

            VCU_EVMinimumDischargePowerLimit.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LimitSettings_ISO20_Mux):
                    value = this.VCU_LimitSettings_ISO20_Mux;
                    break;
                case nameof(this.VCU_EVMinimumDischargeCurrentLim):
                    value = this.VCU_EVMinimumDischargeCurrentLim;
                    break;
                case nameof(this.VCU_EVMaximumDischargePowerLimit):
                    value = this.VCU_EVMaximumDischargePowerLimit;
                    break;
                case nameof(this.VCU_EVMinimumDischargePowerLimit):
                    value = this.VCU_EVMinimumDischargePowerLimit;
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
                    this.VCU_LimitSettings_ISO20_Mux = (HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVMinimumDischargeCurrentLim = (HamJet.Types.InTechCCLTypes.CurrentHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_EVMaximumDischargePowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_EVMinimumDischargePowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '1' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //  All variants share the same PGN: 65305.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitSettings_ISO20_1 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x1;
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMaximumPowerLimit_L2 = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMaximumPowerLimit_L3 = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish VCU_EVMaximumV2XEnergyRequestLim = new HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LimitSettings_ISO20_MuxMetadata = new FieldMetadata(nameof(VCU_LimitSettings_ISO20_Mux), 1, 1, 3, typeof(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID));
        public static FieldMetadata VCU_EVMaximumPowerLimit_L2Metadata = new FieldMetadata(nameof(VCU_EVMaximumPowerLimit_L2), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata VCU_EVMaximumPowerLimit_L3Metadata = new FieldMetadata(nameof(VCU_EVMaximumPowerLimit_L3), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata VCU_EVMaximumV2XEnergyRequestLimMetadata = new FieldMetadata(nameof(VCU_EVMaximumV2XEnergyRequestLim), 5, 1, 15, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LimitSettings_ISO20_MuxMetadata,
            VCU_EVMaximumPowerLimit_L2Metadata,
            VCU_EVMaximumPowerLimit_L3Metadata,
            VCU_EVMaximumV2XEnergyRequestLimMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitSettings_ISO20_1()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitSettings_ISO20_1(HamJet.Types.InTechCCLTypes.PowerHigh vcu_evmaximumpowerlimit_l2, HamJet.Types.InTechCCLTypes.PowerHigh vcu_evmaximumpowerlimit_l3, HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish vcu_evmaximumv2xenergyrequestlim)
        {
            
            this.VCU_EVMaximumPowerLimit_L2 = vcu_evmaximumpowerlimit_l2;
            this.VCU_EVMaximumPowerLimit_L3 = vcu_evmaximumpowerlimit_l3;
            this.VCU_EVMaximumV2XEnergyRequestLim = vcu_evmaximumv2xenergyrequestlim;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LimitSettings_ISO20_Mux=" + VCU_LimitSettings_ISO20_Mux.ToString()
                     + " " +
                    "VCU_EVMaximumPowerLimit_L2=" + VCU_EVMaximumPowerLimit_L2.ToString()
                     + " " +
                    "VCU_EVMaximumPowerLimit_L3=" + VCU_EVMaximumPowerLimit_L3.ToString()
                     + " " +
                    "VCU_EVMaximumV2XEnergyRequestLim=" + VCU_EVMaximumV2XEnergyRequestLim.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitSettings_ISO20_1; }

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

                VCU_LimitSettings_ISO20_Mux.PackInto( packer );

                // 5 bit fill
                packer.Add( 0, 5 );

                VCU_EVMaximumPowerLimit_L2.PackInto( packer );

                VCU_EVMaximumPowerLimit_L3.PackInto( packer );

                VCU_EVMaximumV2XEnergyRequestLim.PackInto( packer );

                // 1 bit fill
                packer.Add( 0, 1 );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_LimitSettings_ISO20_Mux.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            VCU_EVMaximumPowerLimit_L2.UnpackFrom( unpacker );

            VCU_EVMaximumPowerLimit_L3.UnpackFrom( unpacker );

            VCU_EVMaximumV2XEnergyRequestLim.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LimitSettings_ISO20_Mux):
                    value = this.VCU_LimitSettings_ISO20_Mux;
                    break;
                case nameof(this.VCU_EVMaximumPowerLimit_L2):
                    value = this.VCU_EVMaximumPowerLimit_L2;
                    break;
                case nameof(this.VCU_EVMaximumPowerLimit_L3):
                    value = this.VCU_EVMaximumPowerLimit_L3;
                    break;
                case nameof(this.VCU_EVMaximumV2XEnergyRequestLim):
                    value = this.VCU_EVMaximumV2XEnergyRequestLim;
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
                    this.VCU_LimitSettings_ISO20_Mux = (HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVMaximumPowerLimit_L2 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_EVMaximumPowerLimit_L3 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_EVMaximumV2XEnergyRequestLim = (HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '2' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //  All variants share the same PGN: 65305.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitSettings_ISO20_2 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x2;
        public HamJet.Types.InTechCCLTypes.VoltageReducedRange VCU_EVMinimumVoltageLimit = new HamJet.Types.InTechCCLTypes.VoltageReducedRange();
        public HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar VCU_EVMinimumEnergyRequestLimit = new HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar();
        public HamJet.Types.InTechCCLTypes.Current VCU_EVMinimumCurrentLimit = new HamJet.Types.InTechCCLTypes.Current();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LimitSettings_ISO20_MuxMetadata = new FieldMetadata(nameof(VCU_LimitSettings_ISO20_Mux), 1, 1, 3, typeof(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID));
        public static FieldMetadata VCU_EVMinimumVoltageLimitMetadata = new FieldMetadata(nameof(VCU_EVMinimumVoltageLimit), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.VoltageReducedRange));
        public static FieldMetadata VCU_EVMinimumEnergyRequestLimitMetadata = new FieldMetadata(nameof(VCU_EVMinimumEnergyRequestLimit), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar));
        public static FieldMetadata VCU_EVMinimumCurrentLimitMetadata = new FieldMetadata(nameof(VCU_EVMinimumCurrentLimit), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.Current));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LimitSettings_ISO20_MuxMetadata,
            VCU_EVMinimumVoltageLimitMetadata,
            VCU_EVMinimumEnergyRequestLimitMetadata,
            VCU_EVMinimumCurrentLimitMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitSettings_ISO20_2()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitSettings_ISO20_2(HamJet.Types.InTechCCLTypes.VoltageReducedRange vcu_evminimumvoltagelimit, HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar vcu_evminimumenergyrequestlimit, HamJet.Types.InTechCCLTypes.Current vcu_evminimumcurrentlimit)
        {
            
            this.VCU_EVMinimumVoltageLimit = vcu_evminimumvoltagelimit;
            this.VCU_EVMinimumEnergyRequestLimit = vcu_evminimumenergyrequestlimit;
            this.VCU_EVMinimumCurrentLimit = vcu_evminimumcurrentlimit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LimitSettings_ISO20_Mux=" + VCU_LimitSettings_ISO20_Mux.ToString()
                     + " " +
                    "VCU_EVMinimumVoltageLimit=" + VCU_EVMinimumVoltageLimit.ToString()
                     + " " +
                    "VCU_EVMinimumEnergyRequestLimit=" + VCU_EVMinimumEnergyRequestLimit.ToString()
                     + " " +
                    "VCU_EVMinimumCurrentLimit=" + VCU_EVMinimumCurrentLimit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitSettings_ISO20_2; }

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

                VCU_LimitSettings_ISO20_Mux.PackInto( packer );

                // 5 bit fill
                packer.Add( 0, 5 );

                VCU_EVMinimumVoltageLimit.PackInto( packer );

                VCU_EVMinimumEnergyRequestLimit.PackInto( packer );

                VCU_EVMinimumCurrentLimit.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_LimitSettings_ISO20_Mux.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            VCU_EVMinimumVoltageLimit.UnpackFrom( unpacker );

            VCU_EVMinimumEnergyRequestLimit.UnpackFrom( unpacker );

            VCU_EVMinimumCurrentLimit.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LimitSettings_ISO20_Mux):
                    value = this.VCU_LimitSettings_ISO20_Mux;
                    break;
                case nameof(this.VCU_EVMinimumVoltageLimit):
                    value = this.VCU_EVMinimumVoltageLimit;
                    break;
                case nameof(this.VCU_EVMinimumEnergyRequestLimit):
                    value = this.VCU_EVMinimumEnergyRequestLimit;
                    break;
                case nameof(this.VCU_EVMinimumCurrentLimit):
                    value = this.VCU_EVMinimumCurrentLimit;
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
                    this.VCU_LimitSettings_ISO20_Mux = (HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVMinimumVoltageLimit = (HamJet.Types.InTechCCLTypes.VoltageReducedRange)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_EVMinimumEnergyRequestLimit = (HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_EVMinimumCurrentLimit = (HamJet.Types.InTechCCLTypes.Current)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '3' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //  All variants share the same PGN: 65305.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitSettings_ISO20_3 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x3;
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMinimumPowerLimit_L3 = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMinimumPowerLimit_L2 = new HamJet.Types.InTechCCLTypes.PowerHigh();
        public HamJet.Types.InTechCCLTypes.PowerHigh VCU_EVMinimumPowerLimit = new HamJet.Types.InTechCCLTypes.PowerHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LimitSettings_ISO20_MuxMetadata = new FieldMetadata(nameof(VCU_LimitSettings_ISO20_Mux), 1, 1, 3, typeof(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID));
        public static FieldMetadata VCU_EVMinimumPowerLimit_L3Metadata = new FieldMetadata(nameof(VCU_EVMinimumPowerLimit_L3), 3, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata VCU_EVMinimumPowerLimit_L2Metadata = new FieldMetadata(nameof(VCU_EVMinimumPowerLimit_L2), 4, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));
        public static FieldMetadata VCU_EVMinimumPowerLimitMetadata = new FieldMetadata(nameof(VCU_EVMinimumPowerLimit), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.PowerHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LimitSettings_ISO20_MuxMetadata,
            VCU_EVMinimumPowerLimit_L3Metadata,
            VCU_EVMinimumPowerLimit_L2Metadata,
            VCU_EVMinimumPowerLimitMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitSettings_ISO20_3()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitSettings_ISO20_3(HamJet.Types.InTechCCLTypes.PowerHigh vcu_evminimumpowerlimit_l3, HamJet.Types.InTechCCLTypes.PowerHigh vcu_evminimumpowerlimit_l2, HamJet.Types.InTechCCLTypes.PowerHigh vcu_evminimumpowerlimit)
        {
            
            this.VCU_EVMinimumPowerLimit_L3 = vcu_evminimumpowerlimit_l3;
            this.VCU_EVMinimumPowerLimit_L2 = vcu_evminimumpowerlimit_l2;
            this.VCU_EVMinimumPowerLimit = vcu_evminimumpowerlimit;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LimitSettings_ISO20_Mux=" + VCU_LimitSettings_ISO20_Mux.ToString()
                     + " " +
                    "VCU_EVMinimumPowerLimit_L3=" + VCU_EVMinimumPowerLimit_L3.ToString()
                     + " " +
                    "VCU_EVMinimumPowerLimit_L2=" + VCU_EVMinimumPowerLimit_L2.ToString()
                     + " " +
                    "VCU_EVMinimumPowerLimit=" + VCU_EVMinimumPowerLimit.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitSettings_ISO20_3; }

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

                VCU_LimitSettings_ISO20_Mux.PackInto( packer );

                // 5 bit fill
                packer.Add( 0, 5 );

                VCU_EVMinimumPowerLimit_L3.PackInto( packer );

                VCU_EVMinimumPowerLimit_L2.PackInto( packer );

                VCU_EVMinimumPowerLimit.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_LimitSettings_ISO20_Mux.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            VCU_EVMinimumPowerLimit_L3.UnpackFrom( unpacker );

            VCU_EVMinimumPowerLimit_L2.UnpackFrom( unpacker );

            VCU_EVMinimumPowerLimit.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LimitSettings_ISO20_Mux):
                    value = this.VCU_LimitSettings_ISO20_Mux;
                    break;
                case nameof(this.VCU_EVMinimumPowerLimit_L3):
                    value = this.VCU_EVMinimumPowerLimit_L3;
                    break;
                case nameof(this.VCU_EVMinimumPowerLimit_L2):
                    value = this.VCU_EVMinimumPowerLimit_L2;
                    break;
                case nameof(this.VCU_EVMinimumPowerLimit):
                    value = this.VCU_EVMinimumPowerLimit;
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
                    this.VCU_LimitSettings_ISO20_Mux = (HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVMinimumPowerLimit_L3 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 4:
                    this.VCU_EVMinimumPowerLimit_L2 = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_EVMinimumPowerLimit = (HamJet.Types.InTechCCLTypes.PowerHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes
    //  
    //  This is the '4' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
    //  All variants share the same PGN: 65305.
    //  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_LimitSettings_ISO20_4 : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID VCU_LimitSettings_ISO20_Mux = 0x4;
        public HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish VCU_EVMinimumV2XEnergyRequestLim = new HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish();
        public HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar VCU_EVMaximumEnergyRequestLimit = new HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar();
        public HamJet.Types.InTechCCLTypes.CurrentHigh VCU_EVMaximumDischargeCurrentLim = new HamJet.Types.InTechCCLTypes.CurrentHigh();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_LimitSettings_ISO20_MuxMetadata = new FieldMetadata(nameof(VCU_LimitSettings_ISO20_Mux), 1, 1, 3, typeof(HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID));
        public static FieldMetadata VCU_EVMinimumV2XEnergyRequestLimMetadata = new FieldMetadata(nameof(VCU_EVMinimumV2XEnergyRequestLim), 3, 1, 15, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish));
        public static FieldMetadata VCU_EVMaximumEnergyRequestLimitMetadata = new FieldMetadata(nameof(VCU_EVMaximumEnergyRequestLimit), 5, 1, 16, typeof(HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar));
        public static FieldMetadata VCU_EVMaximumDischargeCurrentLimMetadata = new FieldMetadata(nameof(VCU_EVMaximumDischargeCurrentLim), 6, 1, 16, typeof(HamJet.Types.InTechCCLTypes.CurrentHigh));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_LimitSettings_ISO20_MuxMetadata,
            VCU_EVMinimumV2XEnergyRequestLimMetadata,
            VCU_EVMaximumEnergyRequestLimitMetadata,
            VCU_EVMaximumDischargeCurrentLimMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_LimitSettings_ISO20_4()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_LimitSettings_ISO20_4(HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish vcu_evminimumv2xenergyrequestlim, HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar vcu_evmaximumenergyrequestlimit, HamJet.Types.InTechCCLTypes.CurrentHigh vcu_evmaximumdischargecurrentlim)
        {
            
            this.VCU_EVMinimumV2XEnergyRequestLim = vcu_evminimumv2xenergyrequestlim;
            this.VCU_EVMaximumEnergyRequestLimit = vcu_evmaximumenergyrequestlimit;
            this.VCU_EVMaximumDischargeCurrentLim = vcu_evmaximumdischargecurrentlim;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_LimitSettings_ISO20_Mux=" + VCU_LimitSettings_ISO20_Mux.ToString()
                     + " " +
                    "VCU_EVMinimumV2XEnergyRequestLim=" + VCU_EVMinimumV2XEnergyRequestLim.ToString()
                     + " " +
                    "VCU_EVMaximumEnergyRequestLimit=" + VCU_EVMaximumEnergyRequestLimit.ToString()
                     + " " +
                    "VCU_EVMaximumDischargeCurrentLim=" + VCU_EVMaximumDischargeCurrentLim.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_LimitSettings_ISO20_4; }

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

                VCU_LimitSettings_ISO20_Mux.PackInto( packer );

                // 5 bit fill
                packer.Add( 0, 5 );

                VCU_EVMinimumV2XEnergyRequestLim.PackInto( packer );

                // 1 bit fill
                packer.Add( 0, 1 );

                VCU_EVMaximumEnergyRequestLimit.PackInto( packer );

                VCU_EVMaximumDischargeCurrentLim.PackInto( packer );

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
            if ( bufferLength < 8 )
            {
                // Fail - message too small!
                return false;
            }

            VCU_LimitSettings_ISO20_Mux.UnpackFrom( unpacker );

            // 5 bit fill
            unpacker.Skip(5);

            VCU_EVMinimumV2XEnergyRequestLim.UnpackFrom( unpacker );

            // 1 bit fill
            unpacker.Skip(1);

            VCU_EVMaximumEnergyRequestLimit.UnpackFrom( unpacker );

            VCU_EVMaximumDischargeCurrentLim.UnpackFrom( unpacker );

            // 8 bit fill
            unpacker.Skip(8);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_LimitSettings_ISO20_Mux):
                    value = this.VCU_LimitSettings_ISO20_Mux;
                    break;
                case nameof(this.VCU_EVMinimumV2XEnergyRequestLim):
                    value = this.VCU_EVMinimumV2XEnergyRequestLim;
                    break;
                case nameof(this.VCU_EVMaximumEnergyRequestLimit):
                    value = this.VCU_EVMaximumEnergyRequestLimit;
                    break;
                case nameof(this.VCU_EVMaximumDischargeCurrentLim):
                    value = this.VCU_EVMaximumDischargeCurrentLim;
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
                    this.VCU_LimitSettings_ISO20_Mux = (HamJet.Types.InTechCCLTypes.ISO1511820LimitSettingsParameterID)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 3:
                    this.VCU_EVMinimumV2XEnergyRequestLim = (HamJet.Types.InTechCCLTypes.BatteryEnergyBipolarShortish)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 5:
                    this.VCU_EVMaximumEnergyRequestLimit = (HamJet.Types.InTechCCLTypes.BatteryEnergyBipolar)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 6:
                    this.VCU_EVMaximumDischargeCurrentLim = (HamJet.Types.InTechCCLTypes.CurrentHigh)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by VCU Nodes: 0xff1a
    //////////////////////////////////////////////////////////////////////////////
    public class VCU_SecuritySettings : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.UnixTime VCU_SecurityUnixTime = new HamJet.Types.InTechCCLTypes.UnixTime();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata VCU_SecurityUnixTimeMetadata = new FieldMetadata(nameof(VCU_SecurityUnixTime), 1, 1, 48, typeof(HamJet.Types.InTechCCLTypes.UnixTime));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            VCU_SecurityUnixTimeMetadata,
        };


        /// Create a new, unfilled parameter group
        public VCU_SecuritySettings()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public VCU_SecuritySettings(HamJet.Types.InTechCCLTypes.UnixTime vcu_securityunixtime)
        {
            
            this.VCU_SecurityUnixTime = vcu_securityunixtime;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "VCU_SecurityUnixTime=" + VCU_SecurityUnixTime.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNVCU_SecuritySettings; }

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

                VCU_SecurityUnixTime.PackInto( packer );

                // 16 bit fill
                packer.Add( 0, 16 );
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

            VCU_SecurityUnixTime.UnpackFrom( unpacker );

            // 16 bit fill
            unpacker.Skip(16);
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.VCU_SecurityUnixTime):
                    value = this.VCU_SecurityUnixTime;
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
                    this.VCU_SecurityUnixTime = (HamJet.Types.InTechCCLTypes.UnixTime)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };


    //////////////////////////////////////////////////////////////////////////////
    //  Sent by CCL Nodes: 0xff1b
    //////////////////////////////////////////////////////////////////////////////
    public class CCL_ParameterChecksums : HamJet.Protocols.BaseProtocol.IParameterGroup
    {
        
        // Fields
        public HamJet.Types.InTechCCLTypes.Checksum32 CCL_ParameterStructChecksum = new HamJet.Types.InTechCCLTypes.Checksum32();
        public HamJet.Types.InTechCCLTypes.Checksum32 CCL_ParameterValueChecksum = new HamJet.Types.InTechCCLTypes.Checksum32();

        
        // Field Bounds

        
        // Field Metadata
        public static FieldMetadata CCL_ParameterStructChecksumMetadata = new FieldMetadata(nameof(CCL_ParameterStructChecksum), 1, 1, 32, typeof(HamJet.Types.InTechCCLTypes.Checksum32));
        public static FieldMetadata CCL_ParameterValueChecksumMetadata = new FieldMetadata(nameof(CCL_ParameterValueChecksum), 2, 1, 32, typeof(HamJet.Types.InTechCCLTypes.Checksum32));

        
        public static FieldMetadata[] FieldMetadata = new FieldMetadata[]
        {
            CCL_ParameterStructChecksumMetadata,
            CCL_ParameterValueChecksumMetadata,
        };


        /// Create a new, unfilled parameter group
        public CCL_ParameterChecksums()
        {
            
        }
        /// Create a new parameter group filled with the given values
        public CCL_ParameterChecksums(HamJet.Types.InTechCCLTypes.Checksum32 ccl_parameterstructchecksum, HamJet.Types.InTechCCLTypes.Checksum32 ccl_parametervaluechecksum)
        {
            
            this.CCL_ParameterStructChecksum = ccl_parameterstructchecksum;
            this.CCL_ParameterValueChecksum = ccl_parametervaluechecksum;
        }

        public FieldMetadata[] ParameterGroupFieldMetadata => FieldMetadata;

        public uint TimeStamp { get; set; } = 0;

        
    
        /// Override of the ToString method
        ///
        /// @return  A string containing the fields of this class in a format suitable for output.
        ///
        public override string ToString()
        {    return (
                    "CCL_ParameterStructChecksum=" + CCL_ParameterStructChecksum.ToString()
                     + " " +
                    "CCL_ParameterValueChecksum=" + CCL_ParameterValueChecksum.ToString()
                    );
        }
        /// @return  The PGN for this parameter group.
        ///
        public uint PGN() { return (uint)PGNumber.PGNCCL_ParameterChecksums; }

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

                CCL_ParameterStructChecksum.PackInto( packer );

                CCL_ParameterValueChecksum.PackInto( packer );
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

            CCL_ParameterStructChecksum.UnpackFrom( unpacker );

            CCL_ParameterValueChecksum.UnpackFrom( unpacker );
            return true;
        }
        
        public object FieldValue( string fieldName )
        {
            object value = null;
            switch( fieldName )
            {
                case nameof(this.CCL_ParameterStructChecksum):
                    value = this.CCL_ParameterStructChecksum;
                    break;
                case nameof(this.CCL_ParameterValueChecksum):
                    value = this.CCL_ParameterValueChecksum;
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
                    this.CCL_ParameterStructChecksum = (HamJet.Types.InTechCCLTypes.Checksum32)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                case 2:
                    this.CCL_ParameterValueChecksum = (HamJet.Types.InTechCCLTypes.Checksum32)value;
                    System.Diagnostics.Debug.Assert( arrayIndex == -1, "Cannot specify arrayIndex for a field" );
                    break;
                default:
                    break;
            }
        }
    };



    public class InTechCCLProtocolMap
    {
        private static List<(string PGName, PGNumber PGN, Type PGType, FieldMetadata[] FieldMetadata)> _lookup = new List<(string, PGNumber, Type, FieldMetadata[])>()
        {
                ( "CCL_Shutdown", PGNumber.PGNCCL_Shutdown, typeof(CCL_Shutdown),  CCL_Shutdown.FieldMetadata ),
                ( "CCL_ChargingState", PGNumber.PGNCCL_ChargingState, typeof(CCL_ChargingState),  CCL_ChargingState.FieldMetadata ),
                ( "CCL_EVSEChargingValues_1", PGNumber.PGNCCL_EVSEChargingValues_1, typeof(CCL_EVSEChargingValues_1),  CCL_EVSEChargingValues_1.FieldMetadata ),
                ( "CCL_EVSEMaxLimits", PGNumber.PGNCCL_EVSEMaxLimits, typeof(CCL_EVSEMaxLimits),  CCL_EVSEMaxLimits.FieldMetadata ),
                ( "CCL_EVSEMinLimits", PGNumber.PGNCCL_EVSEMinLimits, typeof(CCL_EVSEMinLimits),  CCL_EVSEMinLimits.FieldMetadata ),
                ( "CCL_VersionInformation", PGNumber.PGNCCL_VersionInformation, typeof(CCL_VersionInformation),  CCL_VersionInformation.FieldMetadata ),
                ( "CCL_SafePlugStates", PGNumber.PGNCCL_SafePlugStates, typeof(CCL_SafePlugStates),  CCL_SafePlugStates.FieldMetadata ),
                ( "CCL_EVSEChargingValues_2", PGNumber.PGNCCL_EVSEChargingValues_2, typeof(CCL_EVSEChargingValues_2),  CCL_EVSEChargingValues_2.FieldMetadata ),
                ( "CCL_EVSEID", PGNumber.PGNCCL_EVSEID, typeof(CCL_EVSEID),  CCL_EVSEID.FieldMetadata ),
                ( "CCL_EVSEID_1", PGNumber.PGNCCL_EVSEID_1, typeof(CCL_EVSEID_1),  CCL_EVSEID_1.FieldMetadata ),
                ( "CCL_EVSEID_2", PGNumber.PGNCCL_EVSEID_2, typeof(CCL_EVSEID_2),  CCL_EVSEID_2.FieldMetadata ),
                ( "CCL_EVSEID_3", PGNumber.PGNCCL_EVSEID_3, typeof(CCL_EVSEID_3),  CCL_EVSEID_3.FieldMetadata ),
                ( "CCL_EVSEID_4", PGNumber.PGNCCL_EVSEID_4, typeof(CCL_EVSEID_4),  CCL_EVSEID_4.FieldMetadata ),
                ( "CCL_EVSEID_5", PGNumber.PGNCCL_EVSEID_5, typeof(CCL_EVSEID_5),  CCL_EVSEID_5.FieldMetadata ),
                ( "CCL_EVSEID_6", PGNumber.PGNCCL_EVSEID_6, typeof(CCL_EVSEID_6),  CCL_EVSEID_6.FieldMetadata ),
                ( "CCL_Temperature", PGNumber.PGNCCL_Temperature, typeof(CCL_Temperature),  CCL_Temperature.FieldMetadata ),
                ( "CCL_External_AC", PGNumber.PGNCCL_External_AC, typeof(CCL_External_AC),  CCL_External_AC.FieldMetadata ),
                ( "CCL_EVSEAcDcPower", PGNumber.PGNCCL_EVSEAcDcPower, typeof(CCL_EVSEAcDcPower),  CCL_EVSEAcDcPower.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_DCMaxDischargeValues", PGNumber.PGNCCL_EVSEAcDcPower_DCMaxDischargeValues, typeof(CCL_EVSEAcDcPower_DCMaxDischargeValues),  CCL_EVSEAcDcPower_DCMaxDischargeValues.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_DCMinDischargeValues", PGNumber.PGNCCL_EVSEAcDcPower_DCMinDischargeValues, typeof(CCL_EVSEAcDcPower_DCMinDischargeValues),  CCL_EVSEAcDcPower_DCMinDischargeValues.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_ACDCMinChargePower", PGNumber.PGNCCL_EVSEAcDcPower_ACDCMinChargePower, typeof(CCL_EVSEAcDcPower_ACDCMinChargePower),  CCL_EVSEAcDcPower_ACDCMinChargePower.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_ACMaxChargePower", PGNumber.PGNCCL_EVSEAcDcPower_ACMaxChargePower, typeof(CCL_EVSEAcDcPower_ACMaxChargePower),  CCL_EVSEAcDcPower_ACMaxChargePower.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_ACPresentActivePower", PGNumber.PGNCCL_EVSEAcDcPower_ACPresentActivePower, typeof(CCL_EVSEAcDcPower_ACPresentActivePower),  CCL_EVSEAcDcPower_ACPresentActivePower.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_ACTargetActivePower", PGNumber.PGNCCL_EVSEAcDcPower_ACTargetActivePower, typeof(CCL_EVSEAcDcPower_ACTargetActivePower),  CCL_EVSEAcDcPower_ACTargetActivePower.FieldMetadata ),
                ( "CCL_EVSEAcDcPower_ACTargetReactivePower", PGNumber.PGNCCL_EVSEAcDcPower_ACTargetReactivePower, typeof(CCL_EVSEAcDcPower_ACTargetReactivePower),  CCL_EVSEAcDcPower_ACTargetReactivePower.FieldMetadata ),
                ( "CCL_Vdv261", PGNumber.PGNCCL_Vdv261, typeof(CCL_Vdv261),  CCL_Vdv261.FieldMetadata ),
                ( "CCL_TemperatureResistors", PGNumber.PGNCCL_TemperatureResistors, typeof(CCL_TemperatureResistors),  CCL_TemperatureResistors.FieldMetadata ),
                ( "VCU_ChargingValues", PGNumber.PGNVCU_ChargingValues, typeof(VCU_ChargingValues),  VCU_ChargingValues.FieldMetadata ),
                ( "VCU_LimitsSettings", PGNumber.PGNVCU_LimitsSettings, typeof(VCU_LimitsSettings),  VCU_LimitsSettings.FieldMetadata ),
                ( "VCU_ChargingPermission", PGNumber.PGNVCU_ChargingPermission, typeof(VCU_ChargingPermission),  VCU_ChargingPermission.FieldMetadata ),
                ( "VCU_EVEnergyOfferSchedule", PGNumber.PGNVCU_EVEnergyOfferSchedule, typeof(VCU_EVEnergyOfferSchedule),  VCU_EVEnergyOfferSchedule.FieldMetadata ),
                ( "VCU_StateOfCharge", PGNumber.PGNVCU_StateOfCharge, typeof(VCU_StateOfCharge),  VCU_StateOfCharge.FieldMetadata ),
                ( "VCU_SafeSignals", PGNumber.PGNVCU_SafeSignals, typeof(VCU_SafeSignals),  VCU_SafeSignals.FieldMetadata ),
                ( "VCU_LEDControl", PGNumber.PGNVCU_LEDControl, typeof(VCU_LEDControl),  VCU_LEDControl.FieldMetadata ),
                ( "VCU_EVCCID", PGNumber.PGNVCU_EVCCID, typeof(VCU_EVCCID),  VCU_EVCCID.FieldMetadata ),
                ( "VCU_Vdv261", PGNumber.PGNVCU_Vdv261, typeof(VCU_Vdv261),  VCU_Vdv261.FieldMetadata ),
                ( "VCU_Vdv261_0", PGNumber.PGNVCU_Vdv261_0, typeof(VCU_Vdv261_0),  VCU_Vdv261_0.FieldMetadata ),
                ( "VCU_Vdv261_1", PGNumber.PGNVCU_Vdv261_1, typeof(VCU_Vdv261_1),  VCU_Vdv261_1.FieldMetadata ),
                ( "VCU_Vdv261_2", PGNumber.PGNVCU_Vdv261_2, typeof(VCU_Vdv261_2),  VCU_Vdv261_2.FieldMetadata ),
                ( "VCU_Vdv261_3", PGNumber.PGNVCU_Vdv261_3, typeof(VCU_Vdv261_3),  VCU_Vdv261_3.FieldMetadata ),
                ( "VCU_Vdv261_4", PGNumber.PGNVCU_Vdv261_4, typeof(VCU_Vdv261_4),  VCU_Vdv261_4.FieldMetadata ),
                ( "VCU_LimitSettings_ISO20", PGNumber.PGNVCU_LimitSettings_ISO20, typeof(VCU_LimitSettings_ISO20),  VCU_LimitSettings_ISO20.FieldMetadata ),
                ( "VCU_LimitSettings_ISO20_0", PGNumber.PGNVCU_LimitSettings_ISO20_0, typeof(VCU_LimitSettings_ISO20_0),  VCU_LimitSettings_ISO20_0.FieldMetadata ),
                ( "VCU_LimitSettings_ISO20_1", PGNumber.PGNVCU_LimitSettings_ISO20_1, typeof(VCU_LimitSettings_ISO20_1),  VCU_LimitSettings_ISO20_1.FieldMetadata ),
                ( "VCU_LimitSettings_ISO20_2", PGNumber.PGNVCU_LimitSettings_ISO20_2, typeof(VCU_LimitSettings_ISO20_2),  VCU_LimitSettings_ISO20_2.FieldMetadata ),
                ( "VCU_LimitSettings_ISO20_3", PGNumber.PGNVCU_LimitSettings_ISO20_3, typeof(VCU_LimitSettings_ISO20_3),  VCU_LimitSettings_ISO20_3.FieldMetadata ),
                ( "VCU_LimitSettings_ISO20_4", PGNumber.PGNVCU_LimitSettings_ISO20_4, typeof(VCU_LimitSettings_ISO20_4),  VCU_LimitSettings_ISO20_4.FieldMetadata ),
                ( "VCU_SecuritySettings", PGNumber.PGNVCU_SecuritySettings, typeof(VCU_SecuritySettings),  VCU_SecuritySettings.FieldMetadata ),
                ( "CCL_ParameterChecksums", PGNumber.PGNCCL_ParameterChecksums, typeof(CCL_ParameterChecksums),  CCL_ParameterChecksums.FieldMetadata ),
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
// namespace HamJet.Protocols.InTechCCLProtocol











































