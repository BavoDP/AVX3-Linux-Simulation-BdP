/// Protocol level TransfluidTypes formats definition, version 1.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/TransfluidTypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.TransfluidTypes
{
    // Type Helpers
    public static class TypeHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static bool IsValid( object value )
        {
            bool isValid = true;

            if ( value is HamJet.Types.TransfluidTypes.DiagnosticCode myDiagnosticCode )
            {
                isValid = HamJet.Types.TransfluidTypes.TypeHelpers.IsValid( myDiagnosticCode );
            }
            else if ( value is HamJet.Types.TransfluidTypes.NodeID myNodeID )
            {
                isValid = HamJet.Types.TransfluidTypes.TypeHelpers.IsValid( myNodeID );
            }
            else if ( value is HamJet.Types.TransfluidTypes.GearState myGearState )
            {
                isValid = HamJet.Types.TransfluidTypes.TypeHelpers.IsValid( myGearState );
            }
            else if ( value is HamJet.Types.TransfluidTypes.HeartbeatStatus myHeartbeatStatus )
            {
                isValid = HamJet.Types.TransfluidTypes.TypeHelpers.IsValid( myHeartbeatStatus );
            }
            else if ( value is HamJet.Types.TransfluidTypes.DriveMode myDriveMode )
            {
                isValid = HamJet.Types.TransfluidTypes.TypeHelpers.IsValid( myDriveMode );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.TransfluidTypes.DiagnosticCode myDiagnosticCode )
            {
                isInRange = HamJet.Types.TransfluidTypes.TypeHelpers.IsInRange( myDiagnosticCode );
            }
            else if ( value is HamJet.Types.TransfluidTypes.NodeID myNodeID )
            {
                isInRange = HamJet.Types.TransfluidTypes.TypeHelpers.IsInRange( myNodeID );
            }
            else if ( value is HamJet.Types.TransfluidTypes.GearState myGearState )
            {
                isInRange = HamJet.Types.TransfluidTypes.TypeHelpers.IsInRange( myGearState );
            }
            else if ( value is HamJet.Types.TransfluidTypes.HeartbeatStatus myHeartbeatStatus )
            {
                isInRange = HamJet.Types.TransfluidTypes.TypeHelpers.IsInRange( myHeartbeatStatus );
            }
            else if ( value is HamJet.Types.TransfluidTypes.DriveMode myDriveMode )
            {
                isInRange = HamJet.Types.TransfluidTypes.TypeHelpers.IsInRange( myDriveMode );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.TransfluidTypes.DiagnosticCode myDiagnosticCode )
        {
            switch ( myDiagnosticCode )
            {
                case DiagnosticCode.None:
                case DiagnosticCode.CommandStationIsEnabled:
                case DiagnosticCode.CommandStationIsRequestingCommand:
                case DiagnosticCode.CommandStationIsInCommand:
                case DiagnosticCode.CommandStationIsInThrottleWarmUp:
                case DiagnosticCode.GearboxDemand:
                case DiagnosticCode.ThrottleDemand:
                case DiagnosticCode.DriveMode:
                case DiagnosticCode.IsDemandingBoostMode:
                case DiagnosticCode.ToggleGenerationMode:
                case DiagnosticCode.ActivateDieselMode:
                case DiagnosticCode.ActivateElectricMode:
                case DiagnosticCode.DieselModeAvailable:
                case DiagnosticCode.ElectricModeAvailable:
                case DiagnosticCode.BoostModeAvailable:
                case DiagnosticCode.GenerationModeAvailable:
                case DiagnosticCode.RPMOutput:
                case DiagnosticCode.ThrottleAttenuation:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.TransfluidTypes.DiagnosticCode myDiagnosticCode )
        {
            switch ( myDiagnosticCode )
            {
                case DiagnosticCode.None:
                case DiagnosticCode.CommandStationIsEnabled:
                case DiagnosticCode.CommandStationIsRequestingCommand:
                case DiagnosticCode.CommandStationIsInCommand:
                case DiagnosticCode.CommandStationIsInThrottleWarmUp:
                case DiagnosticCode.GearboxDemand:
                case DiagnosticCode.ThrottleDemand:
                case DiagnosticCode.DriveMode:
                case DiagnosticCode.IsDemandingBoostMode:
                case DiagnosticCode.ToggleGenerationMode:
                case DiagnosticCode.ActivateDieselMode:
                case DiagnosticCode.ActivateElectricMode:
                case DiagnosticCode.DieselModeAvailable:
                case DiagnosticCode.ElectricModeAvailable:
                case DiagnosticCode.BoostModeAvailable:
                case DiagnosticCode.GenerationModeAvailable:
                case DiagnosticCode.RPMOutput:
                case DiagnosticCode.ThrottleAttenuation:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.TransfluidTypes.NodeID myNodeID )
        {
            switch ( myNodeID )
            {
                case NodeID.Broadcast:
                case NodeID.TransfluidStation:
                case NodeID.HJStation:
                case NodeID.PortThrottleAttenuation:
                case NodeID.StarboardThrottleAttenuation:
                case NodeID.PortControlFeedback:
                case NodeID.StarboardControlFeedback:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.TransfluidTypes.NodeID myNodeID )
        {
            switch ( myNodeID )
            {
                case NodeID.Broadcast:
                case NodeID.TransfluidStation:
                case NodeID.HJStation:
                case NodeID.PortThrottleAttenuation:
                case NodeID.StarboardThrottleAttenuation:
                case NodeID.PortControlFeedback:
                case NodeID.StarboardControlFeedback:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.TransfluidTypes.GearState myGearState )
        {
            switch ( myGearState )
            {
                case GearState.Neutral:
                case GearState.Forward:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.TransfluidTypes.GearState myGearState )
        {
            switch ( myGearState )
            {
                case GearState.Neutral:
                case GearState.Forward:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.TransfluidTypes.HeartbeatStatus myHeartbeatStatus )
        {
            switch ( myHeartbeatStatus )
            {
                case HeartbeatStatus.Bootup:
                case HeartbeatStatus.Stopped:
                case HeartbeatStatus.Operational:
                case HeartbeatStatus.Preoperational:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.TransfluidTypes.HeartbeatStatus myHeartbeatStatus )
        {
            switch ( myHeartbeatStatus )
            {
                case HeartbeatStatus.Bootup:
                case HeartbeatStatus.Stopped:
                case HeartbeatStatus.Operational:
                case HeartbeatStatus.Preoperational:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.TransfluidTypes.DriveMode myDriveMode )
        {
            switch ( myDriveMode )
            {
                case DriveMode.NoControl:
                case DriveMode.DieselMode:
                case DriveMode.ElectricMode:
                case DriveMode.BoostMode:
                case DriveMode.GenerationMode:
                case DriveMode.TransitionMode:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.TransfluidTypes.DriveMode myDriveMode )
        {
            switch ( myDriveMode )
            {
                case DriveMode.NoControl:
                case DriveMode.DieselMode:
                case DriveMode.ElectricMode:
                case DriveMode.BoostMode:
                case DriveMode.GenerationMode:
                case DriveMode.TransitionMode:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    // Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect Parameter Number) in SAE-J1939.
    // Specific to Transfluid Hybrid Systems BUT MUST NOT OVERLAP with AVX3 or HJ or anything else used with Transfluid System Support.
    public enum DiagnosticCode : uint
    {
        [Description("None")]
        // 0x0
        None = 0,
        [Description("Command Station Is Enabled")]
        // 0xb100
        CommandStationIsEnabled = 45312,
        [Description("Command Station Is Requesting Command")]
        CommandStationIsRequestingCommand = 45313,
        [Description("Command Station Is In Command")]
        CommandStationIsInCommand = 45314,
        [Description("Command Station Is In Throttle Warm-Up")]
        CommandStationIsInThrottleWarmUp = 45315,
        [Description("Gearbox Demand")]
        GearboxDemand = 45316,
        [Description("Throttle Demand")]
        ThrottleDemand = 45317,
        [Description("Drive Mode")]
        DriveMode = 45318,
        [Description("Is Demanding Boost Mode")]
        IsDemandingBoostMode = 45319,
        [Description("Toggle Generation Mode")]
        ToggleGenerationMode = 45320,
        [Description("Activate Diesel Mode")]
        ActivateDieselMode = 45321,
        [Description("Activate Electric Mode")]
        ActivateElectricMode = 45322,
        [Description("Diesel Mode Available")]
        DieselModeAvailable = 45323,
        [Description("Electric Mode Available")]
        ElectricModeAvailable = 45324,
        [Description("Boost Mode Available")]
        BoostModeAvailable = 45325,
        [Description("Generation Mode Available")]
        GenerationModeAvailable = 45326,
        [Description("RPM Output")]
        RPMOutput = 45327,
        [Description("Throttle Attenuation")]
        ThrottleAttenuation = 45328,
        [Description("Invalid")]
        // 0xffff
        Invalid = 65535,
    };

    public static class DiagnosticCodeExtensions
    {
        public static string ToString(this DiagnosticCode entry)
        {
            switch (entry)
            {
                case DiagnosticCode.None:
                    return "None";
                case DiagnosticCode.CommandStationIsEnabled:
                    return "Command Station Is Enabled";
                case DiagnosticCode.CommandStationIsRequestingCommand:
                    return "Command Station Is Requesting Command";
                case DiagnosticCode.CommandStationIsInCommand:
                    return "Command Station Is In Command";
                case DiagnosticCode.CommandStationIsInThrottleWarmUp:
                    return "Command Station Is In Throttle Warm-Up";
                case DiagnosticCode.GearboxDemand:
                    return "Gearbox Demand";
                case DiagnosticCode.ThrottleDemand:
                    return "Throttle Demand";
                case DiagnosticCode.DriveMode:
                    return "Drive Mode";
                case DiagnosticCode.IsDemandingBoostMode:
                    return "Is Demanding Boost Mode";
                case DiagnosticCode.ToggleGenerationMode:
                    return "Toggle Generation Mode";
                case DiagnosticCode.ActivateDieselMode:
                    return "Activate Diesel Mode";
                case DiagnosticCode.ActivateElectricMode:
                    return "Activate Electric Mode";
                case DiagnosticCode.DieselModeAvailable:
                    return "Diesel Mode Available";
                case DiagnosticCode.ElectricModeAvailable:
                    return "Electric Mode Available";
                case DiagnosticCode.BoostModeAvailable:
                    return "Boost Mode Available";
                case DiagnosticCode.GenerationModeAvailable:
                    return "Generation Mode Available";
                case DiagnosticCode.RPMOutput:
                    return "RPM Output";
                case DiagnosticCode.ThrottleAttenuation:
                    return "Throttle Attenuation";
                case DiagnosticCode.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // CANopen Node ID as used in Transfluid Lever-controlled Hybrid System.
    // NOTE that this is a pretty loose usage of Node ID - treat with a healthy suspicion. As such we don't actually use it in the Protocol,
    // this is only here for reference really.
    public enum NodeID : uint
    {
        [Description("Broadcast")]
        // 0x0
        Broadcast = 0,
        [Description("Transfluid Station")]
        // 0x1
        TransfluidStation = 1,
        [Description("HJ Station")]
        // 0x2
        HJStation = 2,
        [Description("Port Throttle Attenuation")]
        // 0x3
        PortThrottleAttenuation = 3,
        [Description("Starboard Throttle Attenuation")]
        // 0x4
        StarboardThrottleAttenuation = 4,
        [Description("Port Control Feedback")]
        // 0x7
        PortControlFeedback = 7,
        [Description("Starboard Control Feedback")]
        // 0x8
        StarboardControlFeedback = 8,
    };

    public static class NodeIDExtensions
    {
        public static string ToString(this NodeID entry)
        {
            switch (entry)
            {
                case NodeID.Broadcast:
                    return "Broadcast";
                case NodeID.TransfluidStation:
                    return "Transfluid Station";
                case NodeID.HJStation:
                    return "HJ Station";
                case NodeID.PortThrottleAttenuation:
                    return "Port Throttle Attenuation";
                case NodeID.StarboardThrottleAttenuation:
                    return "Starboard Throttle Attenuation";
                case NodeID.PortControlFeedback:
                    return "Port Control Feedback";
                case NodeID.StarboardControlFeedback:
                    return "Starboard Control Feedback";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GearState : uint
    {
        [Description("Neutral")]
        // 0x0
        Neutral = 0,
        [Description("Forward")]
        // 0xff
        Forward = 255,
    };

    public static class GearStateExtensions
    {
        public static string ToString(this GearState entry)
        {
            switch (entry)
            {
                case GearState.Neutral:
                    return "Neutral";
                case GearState.Forward:
                    return "Forward";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HeartbeatStatus : uint
    {
        [Description("Bootup")]
        // 0x0
        Bootup = 0,
        [Description("Stopped")]
        // 0x4
        Stopped = 4,
        [Description("Operational")]
        // 0x5
        Operational = 5,
        [Description("Preoperational")]
        // 0x7f
        Preoperational = 127,
    };

    public static class HeartbeatStatusExtensions
    {
        public static string ToString(this HeartbeatStatus entry)
        {
            switch (entry)
            {
                case HeartbeatStatus.Bootup:
                    return "Bootup";
                case HeartbeatStatus.Stopped:
                    return "Stopped";
                case HeartbeatStatus.Operational:
                    return "Operational";
                case HeartbeatStatus.Preoperational:
                    return "Preoperational";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum DriveMode : uint
    {
        [Description("No Control")]
        NoControl = 0,
        [Description("Diesel Mode")]
        DieselMode = 1,
        [Description("Electric Mode")]
        ElectricMode = 2,
        [Description("Boost Mode")]
        BoostMode = 3,
        [Description("Generation Mode")]
        GenerationMode = 4,
        [Description("Transition Mode")]
        TransitionMode = 5,
    };

    public static class DriveModeExtensions
    {
        public static string ToString(this DriveMode entry)
        {
            switch (entry)
            {
                case DriveMode.NoControl:
                    return "No Control";
                case DriveMode.DieselMode:
                    return "Diesel Mode";
                case DriveMode.ElectricMode:
                    return "Electric Mode";
                case DriveMode.BoostMode:
                    return "Boost Mode";
                case DriveMode.GenerationMode:
                    return "Generation Mode";
                case DriveMode.TransitionMode:
                    return "Transition Mode";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // PERCENT
    //////////////////////////////////////////////////////////////////////////
    public class Percent : BaseNumericType
    {
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 100;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Percent()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Percent( double initialValue )
        {
            this.Value = initialValue;
        }

        public Percent( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Percent t = obj as Percent;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Percent t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Percent myPercent )
        {
            return ( ( _BaseMinimum <= (byte)myPercent.BaseValue ) &&
                     ( (byte)myPercent.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Percent myPercent )
        {
            return Percent.IsInRange( myPercent );
        }

        public static implicit operator Percent( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Percent instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Percent();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Percent( byte baseValue )
        {
            var instance = new Percent();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Percent

    //////////////////////////////////////////////////////////////////////////
    // RPM
    //////////////////////////////////////////////////////////////////////////
    public class RPM : BaseNumericType
    {
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65535 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65535;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPM()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPM( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPM( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65535 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RPM t = obj as RPM;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPM t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( RPM myRPM )
        {
            return ( ( _BaseMinimum <= (ushort)myRPM.BaseValue ) &&
                     ( (ushort)myRPM.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPM myRPM )
        {
            return RPM.IsInRange( myRPM );
        }

        public static implicit operator RPM( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RPM instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RPM();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RPM( ushort baseValue )
        {
            var instance = new RPM();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPM


// Structs


    // Type Metadata:
    public static class DiagnosticCodeMetadata
    {
        public const uint Width = 16;
    }

    public static class NodeIDMetadata
    {
        public const uint Width = 7;
    }

    public static class GearStateMetadata
    {
        public const uint Width = 8;
    }

    public static class HeartbeatStatusMetadata
    {
        public const uint Width = 8;
    }

    public static class DriveModeMetadata
    {
        public const uint Width = 8;
    }

    public static class PercentMetadata
    {
        public const uint Width = 8;
    }

    public static class RPMMetadata
    {
        public const uint Width = 16;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class TransfluidTypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.TransfluidTypes.DiagnosticCode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.TransfluidTypes.DiagnosticCode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.TransfluidTypes.DiagnosticCode)( newValue );
        }

        public static void PackInto( this HamJet.Types.TransfluidTypes.NodeID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 7u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.TransfluidTypes.NodeID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 7u, unpacker );
            value = (HamJet.Types.TransfluidTypes.NodeID)( newValue );
        }

        public static void PackInto( this HamJet.Types.TransfluidTypes.GearState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.TransfluidTypes.GearState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.TransfluidTypes.GearState)( newValue );
        }

        public static void PackInto( this HamJet.Types.TransfluidTypes.HeartbeatStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.TransfluidTypes.HeartbeatStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.TransfluidTypes.HeartbeatStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.TransfluidTypes.DriveMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.TransfluidTypes.DriveMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.TransfluidTypes.DriveMode)( newValue );
        }

     }
}

