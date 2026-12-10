/// Protocol level PLETypes formats definition, version 1.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/PLETypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.PLETypes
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

            if ( value is HamJet.Types.PLETypes.ThrottleDemandType myThrottleDemandType )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myThrottleDemandType );
            }
            else if ( value is HamJet.Types.PLETypes.AxisLoadingType myAxisLoadingType )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAxisLoadingType );
            }
            else if ( value is HamJet.Types.PLETypes.GearboxFeedbackOverride myGearboxFeedbackOverride )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myGearboxFeedbackOverride );
            }
            else if ( value is HamJet.Types.PLETypes.PositionFeedbackOverride myPositionFeedbackOverride )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myPositionFeedbackOverride );
            }
            else if ( value is HamJet.Types.PLETypes.FluidLevelSelect myFluidLevelSelect )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myFluidLevelSelect );
            }
            else if ( value is HamJet.Types.PLETypes.HydraulicFluidPressureSelect myHydraulicFluidPressureSelect )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myHydraulicFluidPressureSelect );
            }
            else if ( value is HamJet.Types.PLETypes.FluidTemperatureSelect myFluidTemperatureSelect )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myFluidTemperatureSelect );
            }
            else if ( value is HamJet.Types.PLETypes.RPMSensorSelect myRPMSensorSelect )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myRPMSensorSelect );
            }
            else if ( value is HamJet.Types.PLETypes.FluidPressureSelect myFluidPressureSelect )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myFluidPressureSelect );
            }
            else if ( value is HamJet.Types.PLETypes.AxisID myAxisID )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAxisID );
            }
            else if ( value is HamJet.Types.PLETypes.FlashType myFlashType )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myFlashType );
            }
            else if ( value is HamJet.Types.PLETypes.TransmissionGear myTransmissionGear )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myTransmissionGear );
            }
            else if ( value is HamJet.Types.PLETypes.UnitType myUnitType )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myUnitType );
            }
            else if ( value is HamJet.Types.PLETypes.NodeType myNodeType )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myNodeType );
            }
            else if ( value is HamJet.Types.PLETypes.GroupID myGroupID )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myGroupID );
            }
            else if ( value is HamJet.Types.PLETypes.SystemRole mySystemRole )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( mySystemRole );
            }
            else if ( value is HamJet.Types.PLETypes.JetSetBits myJetSetBits )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myJetSetBits );
            }
            else if ( value is HamJet.Types.PLETypes.Mode myMode )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myMode );
            }
            else if ( value is HamJet.Types.PLETypes.ElectricMachineControlMode myElectricMachineControlMode )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myElectricMachineControlMode );
            }
            else if ( value is HamJet.Types.PLETypes.InputShaftDevice myInputShaftDevice )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myInputShaftDevice );
            }
            else if ( value is HamJet.Types.PLETypes.AuxiliaryDevice myAuxiliaryDevice )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAuxiliaryDevice );
            }
            else if ( value is HamJet.Types.PLETypes.DD176 myDD176 )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myDD176 );
            }
            else if ( value is HamJet.Types.PLETypes.ShaftBrakeStateOverride myShaftBrakeStateOverride )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myShaftBrakeStateOverride );
            }
            else if ( value is HamJet.Types.PLETypes.OutputFunction myOutputFunction )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myOutputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.InputFunction myInputFunction )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myInputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogOutputFunction myAnalogOutputFunction )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAnalogOutputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogInputFunction myAnalogInputFunction )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAnalogInputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.DigitalInputPin myDigitalInputPin )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myDigitalInputPin );
            }
            else if ( value is HamJet.Types.PLETypes.DigitalOutputPin myDigitalOutputPin )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myDigitalOutputPin );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogOutputPin myAnalogOutputPin )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAnalogOutputPin );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogInputPin myAnalogInputPin )
            {
                isValid = HamJet.Types.PLETypes.TypeHelpers.IsValid( myAnalogInputPin );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.PLETypes.ThrottleDemandType myThrottleDemandType )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myThrottleDemandType );
            }
            else if ( value is HamJet.Types.PLETypes.AxisLoadingType myAxisLoadingType )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAxisLoadingType );
            }
            else if ( value is HamJet.Types.PLETypes.GearboxFeedbackOverride myGearboxFeedbackOverride )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myGearboxFeedbackOverride );
            }
            else if ( value is HamJet.Types.PLETypes.PositionFeedbackOverride myPositionFeedbackOverride )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myPositionFeedbackOverride );
            }
            else if ( value is HamJet.Types.PLETypes.FluidLevelSelect myFluidLevelSelect )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myFluidLevelSelect );
            }
            else if ( value is HamJet.Types.PLETypes.HydraulicFluidPressureSelect myHydraulicFluidPressureSelect )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myHydraulicFluidPressureSelect );
            }
            else if ( value is HamJet.Types.PLETypes.FluidTemperatureSelect myFluidTemperatureSelect )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myFluidTemperatureSelect );
            }
            else if ( value is HamJet.Types.PLETypes.RPMSensorSelect myRPMSensorSelect )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myRPMSensorSelect );
            }
            else if ( value is HamJet.Types.PLETypes.FluidPressureSelect myFluidPressureSelect )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myFluidPressureSelect );
            }
            else if ( value is HamJet.Types.PLETypes.AxisID myAxisID )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAxisID );
            }
            else if ( value is HamJet.Types.PLETypes.FlashType myFlashType )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myFlashType );
            }
            else if ( value is HamJet.Types.PLETypes.TransmissionGear myTransmissionGear )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myTransmissionGear );
            }
            else if ( value is HamJet.Types.PLETypes.UnitType myUnitType )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myUnitType );
            }
            else if ( value is HamJet.Types.PLETypes.NodeType myNodeType )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myNodeType );
            }
            else if ( value is HamJet.Types.PLETypes.GroupID myGroupID )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myGroupID );
            }
            else if ( value is HamJet.Types.PLETypes.SystemRole mySystemRole )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( mySystemRole );
            }
            else if ( value is HamJet.Types.PLETypes.JetSetBits myJetSetBits )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myJetSetBits );
            }
            else if ( value is HamJet.Types.PLETypes.Mode myMode )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myMode );
            }
            else if ( value is HamJet.Types.PLETypes.ElectricMachineControlMode myElectricMachineControlMode )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myElectricMachineControlMode );
            }
            else if ( value is HamJet.Types.PLETypes.InputShaftDevice myInputShaftDevice )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myInputShaftDevice );
            }
            else if ( value is HamJet.Types.PLETypes.AuxiliaryDevice myAuxiliaryDevice )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAuxiliaryDevice );
            }
            else if ( value is HamJet.Types.PLETypes.DD176 myDD176 )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myDD176 );
            }
            else if ( value is HamJet.Types.PLETypes.ShaftBrakeStateOverride myShaftBrakeStateOverride )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myShaftBrakeStateOverride );
            }
            else if ( value is HamJet.Types.PLETypes.OutputFunction myOutputFunction )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myOutputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.InputFunction myInputFunction )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myInputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogOutputFunction myAnalogOutputFunction )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAnalogOutputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogInputFunction myAnalogInputFunction )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAnalogInputFunction );
            }
            else if ( value is HamJet.Types.PLETypes.DigitalInputPin myDigitalInputPin )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myDigitalInputPin );
            }
            else if ( value is HamJet.Types.PLETypes.DigitalOutputPin myDigitalOutputPin )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myDigitalOutputPin );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogOutputPin myAnalogOutputPin )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAnalogOutputPin );
            }
            else if ( value is HamJet.Types.PLETypes.AnalogInputPin myAnalogInputPin )
            {
                isInRange = HamJet.Types.PLETypes.TypeHelpers.IsInRange( myAnalogInputPin );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.PLETypes.ThrottleDemandType myThrottleDemandType )
        {
            switch ( myThrottleDemandType )
            {
                case ThrottleDemandType.Invalid:
                case ThrottleDemandType.Voltage:
                case ThrottleDemandType.Current:
                case ThrottleDemandType.Frequency:
                case ThrottleDemandType.PWM:
                case ThrottleDemandType.IncrementDecrement:
                case ThrottleDemandType.Local:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.ThrottleDemandType myThrottleDemandType )
        {
            switch ( myThrottleDemandType )
            {
                case ThrottleDemandType.Invalid:
                case ThrottleDemandType.Voltage:
                case ThrottleDemandType.Current:
                case ThrottleDemandType.Frequency:
                case ThrottleDemandType.PWM:
                case ThrottleDemandType.IncrementDecrement:
                case ThrottleDemandType.Local:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AxisLoadingType myAxisLoadingType )
        {
            switch ( myAxisLoadingType )
            {
                case AxisLoadingType.None:
                case AxisLoadingType.Constant:
                case AxisLoadingType.Linear:
                case AxisLoadingType.Bucket:
                case AxisLoadingType.Nozzle:
                case AxisLoadingType.TrimTab:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AxisLoadingType myAxisLoadingType )
        {
            switch ( myAxisLoadingType )
            {
                case AxisLoadingType.None:
                case AxisLoadingType.Constant:
                case AxisLoadingType.Linear:
                case AxisLoadingType.Bucket:
                case AxisLoadingType.Nozzle:
                case AxisLoadingType.TrimTab:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.GearboxFeedbackOverride myGearboxFeedbackOverride )
        {
            switch ( myGearboxFeedbackOverride )
            {
                case GearboxFeedbackOverride.Normal:
                case GearboxFeedbackOverride.Low:
                case GearboxFeedbackOverride.High:
                case GearboxFeedbackOverride.Loopback:
                case GearboxFeedbackOverride.SlowWiggly:
                case GearboxFeedbackOverride.FastWiggly:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.GearboxFeedbackOverride myGearboxFeedbackOverride )
        {
            switch ( myGearboxFeedbackOverride )
            {
                case GearboxFeedbackOverride.Normal:
                case GearboxFeedbackOverride.Low:
                case GearboxFeedbackOverride.High:
                case GearboxFeedbackOverride.Loopback:
                case GearboxFeedbackOverride.SlowWiggly:
                case GearboxFeedbackOverride.FastWiggly:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.PositionFeedbackOverride myPositionFeedbackOverride )
        {
            switch ( myPositionFeedbackOverride )
            {
                case PositionFeedbackOverride.Normal:
                case PositionFeedbackOverride.AStuck:
                case PositionFeedbackOverride.AHigh:
                case PositionFeedbackOverride.ALow:
                case PositionFeedbackOverride.BStuck:
                case PositionFeedbackOverride.BHigh:
                case PositionFeedbackOverride.BLow:
                case PositionFeedbackOverride.ABStuck:
                case PositionFeedbackOverride.ABHigh:
                case PositionFeedbackOverride.ABLow:
                case PositionFeedbackOverride.AHighBStuck:
                case PositionFeedbackOverride.AHighBLow:
                case PositionFeedbackOverride.ALowBStuck:
                case PositionFeedbackOverride.ALowBHigh:
                case PositionFeedbackOverride.AStuckBHigh:
                case PositionFeedbackOverride.AStuckBLow:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.PositionFeedbackOverride myPositionFeedbackOverride )
        {
            switch ( myPositionFeedbackOverride )
            {
                case PositionFeedbackOverride.Normal:
                case PositionFeedbackOverride.AStuck:
                case PositionFeedbackOverride.AHigh:
                case PositionFeedbackOverride.ALow:
                case PositionFeedbackOverride.BStuck:
                case PositionFeedbackOverride.BHigh:
                case PositionFeedbackOverride.BLow:
                case PositionFeedbackOverride.ABStuck:
                case PositionFeedbackOverride.ABHigh:
                case PositionFeedbackOverride.ABLow:
                case PositionFeedbackOverride.AHighBStuck:
                case PositionFeedbackOverride.AHighBLow:
                case PositionFeedbackOverride.ALowBStuck:
                case PositionFeedbackOverride.ALowBHigh:
                case PositionFeedbackOverride.AStuckBHigh:
                case PositionFeedbackOverride.AStuckBLow:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.FluidLevelSelect myFluidLevelSelect )
        {
            switch ( myFluidLevelSelect )
            {
                case FluidLevelSelect.Switch:
                case FluidLevelSelect.Analog:
                case FluidLevelSelect.OverrideLevel:
                case FluidLevelSelect.OverrideVoltage:
                case FluidLevelSelect.Empty:
                case FluidLevelSelect.Full:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.FluidLevelSelect myFluidLevelSelect )
        {
            switch ( myFluidLevelSelect )
            {
                case FluidLevelSelect.Switch:
                case FluidLevelSelect.Analog:
                case FluidLevelSelect.OverrideLevel:
                case FluidLevelSelect.OverrideVoltage:
                case FluidLevelSelect.Empty:
                case FluidLevelSelect.Full:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.HydraulicFluidPressureSelect myHydraulicFluidPressureSelect )
        {
            switch ( myHydraulicFluidPressureSelect )
            {
                case HydraulicFluidPressureSelect.Analog:
                case HydraulicFluidPressureSelect.OverridePressure:
                case HydraulicFluidPressureSelect.OverrideCurrent:
                case HydraulicFluidPressureSelect.ZeroMilliAmps:
                case HydraulicFluidPressureSelect.FourMilliAmps:
                case HydraulicFluidPressureSelect.TwentyMilliAmps:
                case HydraulicFluidPressureSelect.TwentyFiveMilliAmps:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.HydraulicFluidPressureSelect myHydraulicFluidPressureSelect )
        {
            switch ( myHydraulicFluidPressureSelect )
            {
                case HydraulicFluidPressureSelect.Analog:
                case HydraulicFluidPressureSelect.OverridePressure:
                case HydraulicFluidPressureSelect.OverrideCurrent:
                case HydraulicFluidPressureSelect.ZeroMilliAmps:
                case HydraulicFluidPressureSelect.FourMilliAmps:
                case HydraulicFluidPressureSelect.TwentyMilliAmps:
                case HydraulicFluidPressureSelect.TwentyFiveMilliAmps:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.FluidTemperatureSelect myFluidTemperatureSelect )
        {
            switch ( myFluidTemperatureSelect )
            {
                case FluidTemperatureSelect.Analog:
                case FluidTemperatureSelect.OverrideTemperature:
                case FluidTemperatureSelect.FortyDegC:
                case FluidTemperatureSelect.EightyTwoDegC:
                case FluidTemperatureSelect.OverrideVoltage:
                case FluidTemperatureSelect.ZeroVolts:
                case FluidTemperatureSelect.FiveVolts:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.FluidTemperatureSelect myFluidTemperatureSelect )
        {
            switch ( myFluidTemperatureSelect )
            {
                case FluidTemperatureSelect.Analog:
                case FluidTemperatureSelect.OverrideTemperature:
                case FluidTemperatureSelect.FortyDegC:
                case FluidTemperatureSelect.EightyTwoDegC:
                case FluidTemperatureSelect.OverrideVoltage:
                case FluidTemperatureSelect.ZeroVolts:
                case FluidTemperatureSelect.FiveVolts:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.RPMSensorSelect myRPMSensorSelect )
        {
            switch ( myRPMSensorSelect )
            {
                case RPMSensorSelect.ThreeFeatureNormal:
                case RPMSensorSelect.ThreeFeatureEquiSpaced:
                case RPMSensorSelect.ThreeFeatureReverse:
                case RPMSensorSelect.ThreeFeatureNarrow:
                case RPMSensorSelect.Low:
                case RPMSensorSelect.High:
                case RPMSensorSelect.FourFeatureEquiSpaced:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.RPMSensorSelect myRPMSensorSelect )
        {
            switch ( myRPMSensorSelect )
            {
                case RPMSensorSelect.ThreeFeatureNormal:
                case RPMSensorSelect.ThreeFeatureEquiSpaced:
                case RPMSensorSelect.ThreeFeatureReverse:
                case RPMSensorSelect.ThreeFeatureNarrow:
                case RPMSensorSelect.Low:
                case RPMSensorSelect.High:
                case RPMSensorSelect.FourFeatureEquiSpaced:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.FluidPressureSelect myFluidPressureSelect )
        {
            switch ( myFluidPressureSelect )
            {
                case FluidPressureSelect.Analog:
                case FluidPressureSelect.OverridePressure:
                case FluidPressureSelect.OverrideVoltage:
                case FluidPressureSelect.ZeroVolts:
                case FluidPressureSelect.FiveVolts:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.FluidPressureSelect myFluidPressureSelect )
        {
            switch ( myFluidPressureSelect )
            {
                case FluidPressureSelect.Analog:
                case FluidPressureSelect.OverridePressure:
                case FluidPressureSelect.OverrideVoltage:
                case FluidPressureSelect.ZeroVolts:
                case FluidPressureSelect.FiveVolts:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AxisID myAxisID )
        {
            switch ( myAxisID )
            {
                case AxisID.Invalid:
                case AxisID.Steering:
                case AxisID.Reverse:
                case AxisID.Interceptor:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AxisID myAxisID )
        {
            switch ( myAxisID )
            {
                case AxisID.Invalid:
                case AxisID.Steering:
                case AxisID.Reverse:
                case AxisID.Interceptor:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.FlashType myFlashType )
        {
            switch ( myFlashType )
            {
                case FlashType.Off:
                case FlashType.On:
                case FlashType.Slow:
                case FlashType.Fast:
                case FlashType._1Short:
                case FlashType._2Short:
                case FlashType._3Short:
                case FlashType._1Long:
                case FlashType._2Long:
                case FlashType._3Long:
                case FlashType.SlowOccult:
                case FlashType.FastOccult:
                case FlashType.SlowOffOff:
                case FlashType._1Continuous:
                case FlashType.Number:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.FlashType myFlashType )
        {
            switch ( myFlashType )
            {
                case FlashType.Off:
                case FlashType.On:
                case FlashType.Slow:
                case FlashType.Fast:
                case FlashType._1Short:
                case FlashType._2Short:
                case FlashType._3Short:
                case FlashType._1Long:
                case FlashType._2Long:
                case FlashType._3Long:
                case FlashType.SlowOccult:
                case FlashType.FastOccult:
                case FlashType.SlowOffOff:
                case FlashType._1Continuous:
                case FlashType.Number:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.TransmissionGear myTransmissionGear )
        {
            switch ( myTransmissionGear )
            {
                case TransmissionGear.Unknown:
                case TransmissionGear.Reverse:
                case TransmissionGear.Reverse2:
                case TransmissionGear.Neutral:
                case TransmissionGear.Drive:
                case TransmissionGear.Drive2:
                case TransmissionGear.Engaging:
                case TransmissionGear.Disengaging:
                case TransmissionGear.Error:
                case TransmissionGear.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.TransmissionGear myTransmissionGear )
        {
            switch ( myTransmissionGear )
            {
                case TransmissionGear.Unknown:
                case TransmissionGear.Reverse:
                case TransmissionGear.Reverse2:
                case TransmissionGear.Neutral:
                case TransmissionGear.Drive:
                case TransmissionGear.Drive2:
                case TransmissionGear.Engaging:
                case TransmissionGear.Disengaging:
                case TransmissionGear.Error:
                case TransmissionGear.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.UnitType myUnitType )
        {
            switch ( myUnitType )
            {
                case UnitType.UnitInvalid:
                case UnitType.XTDEAU:
                case UnitType.UnitPLEU:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.UnitType myUnitType )
        {
            switch ( myUnitType )
            {
                case UnitType.UnitInvalid:
                case UnitType.XTDEAU:
                case UnitType.UnitPLEU:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.NodeType myNodeType )
        {
            switch ( myNodeType )
            {
                case NodeType.XCPToDanfossECSAdapter:
                case NodeType.NodePLEUEmulator:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.NodeType myNodeType )
        {
            switch ( myNodeType )
            {
                case NodeType.XCPToDanfossECSAdapter:
                case NodeType.NodePLEUEmulator:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.GroupID myGroupID )
        {
            switch ( myGroupID )
            {
                case GroupID.GroupIDNone:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.GroupID myGroupID )
        {
            switch ( myGroupID )
            {
                case GroupID.GroupIDNone:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.SystemRole mySystemRole )
        {
            switch ( mySystemRole )
            {
                case SystemRole.SystemRoleInvalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.SystemRole mySystemRole )
        {
            switch ( mySystemRole )
            {
                case SystemRole.SystemRoleInvalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.JetSetBits myJetSetBits )
        {
            switch ( myJetSetBits )
            {
                case JetSetBits.JetSetBitsNone:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.JetSetBits myJetSetBits )
        {
            switch ( myJetSetBits )
            {
                case JetSetBits.JetSetBitsNone:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.Mode myMode )
        {
            switch ( myMode )
            {
                case Mode.ModeOperational:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.Mode myMode )
        {
            switch ( myMode )
            {
                case Mode.ModeOperational:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.ElectricMachineControlMode myElectricMachineControlMode )
        {
            switch ( myElectricMachineControlMode )
            {
                case ElectricMachineControlMode.RPM:
                case ElectricMachineControlMode.Torque:
                case ElectricMachineControlMode.Power:
                case ElectricMachineControlMode.Off:
                case ElectricMachineControlMode.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.ElectricMachineControlMode myElectricMachineControlMode )
        {
            switch ( myElectricMachineControlMode )
            {
                case ElectricMachineControlMode.RPM:
                case ElectricMachineControlMode.Torque:
                case ElectricMachineControlMode.Power:
                case ElectricMachineControlMode.Off:
                case ElectricMachineControlMode.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.InputShaftDevice myInputShaftDevice )
        {
            switch ( myInputShaftDevice )
            {
                case InputShaftDevice.Engine:
                case InputShaftDevice.ElectricMachine:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.InputShaftDevice myInputShaftDevice )
        {
            switch ( myInputShaftDevice )
            {
                case InputShaftDevice.Engine:
                case InputShaftDevice.ElectricMachine:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AuxiliaryDevice myAuxiliaryDevice )
        {
            switch ( myAuxiliaryDevice )
            {
                case AuxiliaryDevice.None:
                case AuxiliaryDevice.ElectricMachine:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AuxiliaryDevice myAuxiliaryDevice )
        {
            switch ( myAuxiliaryDevice )
            {
                case AuxiliaryDevice.None:
                case AuxiliaryDevice.ElectricMachine:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.DD176 myDD176 )
        {
            switch ( myDD176 )
            {
                case DD176.Reserved:
                case DD176.Reserved2:
                case DD176.Nulladdress:
                case DD176.Globaladdress:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.DD176 myDD176 )
        {
            switch ( myDD176 )
            {
                case DD176.Reserved:
                case DD176.Reserved2:
                case DD176.Nulladdress:
                case DD176.Globaladdress:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.ShaftBrakeStateOverride myShaftBrakeStateOverride )
        {
            switch ( myShaftBrakeStateOverride )
            {
                case ShaftBrakeStateOverride.None:
                case ShaftBrakeStateOverride.Disengaged:
                case ShaftBrakeStateOverride.Engaged:
                case ShaftBrakeStateOverride.Failed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.ShaftBrakeStateOverride myShaftBrakeStateOverride )
        {
            switch ( myShaftBrakeStateOverride )
            {
                case ShaftBrakeStateOverride.None:
                case ShaftBrakeStateOverride.Disengaged:
                case ShaftBrakeStateOverride.Engaged:
                case ShaftBrakeStateOverride.Failed:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.OutputFunction myOutputFunction )
        {
            switch ( myOutputFunction )
            {
                case OutputFunction.GearboxDriveFeedback:
                case OutputFunction.GearboxNeutralFeedback:
                case OutputFunction.GearboxBackflushFeedback:
                case OutputFunction.GearboxShiftInhibit:
                case OutputFunction.GearboxAuxiliaryClutchEngagedFeedback:
                case OutputFunction.ShaftBrakeEngagedFeedback:
                case OutputFunction.ShaftBrakeFailed:
                case OutputFunction.ShaftBrakeInhibit:
                case OutputFunction.EngineRunning:
                case OutputFunction.EngineLocalThrottle:
                case OutputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.OutputFunction myOutputFunction )
        {
            switch ( myOutputFunction )
            {
                case OutputFunction.GearboxDriveFeedback:
                case OutputFunction.GearboxNeutralFeedback:
                case OutputFunction.GearboxBackflushFeedback:
                case OutputFunction.GearboxShiftInhibit:
                case OutputFunction.GearboxAuxiliaryClutchEngagedFeedback:
                case OutputFunction.ShaftBrakeEngagedFeedback:
                case OutputFunction.ShaftBrakeFailed:
                case OutputFunction.ShaftBrakeInhibit:
                case OutputFunction.EngineRunning:
                case OutputFunction.EngineLocalThrottle:
                case OutputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.InputFunction myInputFunction )
        {
            switch ( myInputFunction )
            {
                case InputFunction.EngineIgnitionPower:
                case InputFunction.EngineIgnitionStarter:
                case InputFunction.ThrottleIncrement:
                case InputFunction.ThrottleDecrement:
                case InputFunction.GearboxAuxiliaryOilPumpStart:
                case InputFunction.JetBearingStart:
                case InputFunction.JHPUAuxiliaryStart:
                case InputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.InputFunction myInputFunction )
        {
            switch ( myInputFunction )
            {
                case InputFunction.EngineIgnitionPower:
                case InputFunction.EngineIgnitionStarter:
                case InputFunction.ThrottleIncrement:
                case InputFunction.ThrottleDecrement:
                case InputFunction.GearboxAuxiliaryOilPumpStart:
                case InputFunction.JetBearingStart:
                case InputFunction.JHPUAuxiliaryStart:
                case InputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AnalogOutputFunction myAnalogOutputFunction )
        {
            switch ( myAnalogOutputFunction )
            {
                case AnalogOutputFunction.SteeringPositionA:
                case AnalogOutputFunction.SteeringPositionB:
                case AnalogOutputFunction.ReversePositionA:
                case AnalogOutputFunction.ReversePositionB:
                case AnalogOutputFunction.BearingOilLevel:
                case AnalogOutputFunction.BearingOilPressure:
                case AnalogOutputFunction.BearingOilTemperature:
                case AnalogOutputFunction.HydraulicOilLevel:
                case AnalogOutputFunction.HydraulicOilPressure:
                case AnalogOutputFunction.HydraulicOilTemperature:
                case AnalogOutputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AnalogOutputFunction myAnalogOutputFunction )
        {
            switch ( myAnalogOutputFunction )
            {
                case AnalogOutputFunction.SteeringPositionA:
                case AnalogOutputFunction.SteeringPositionB:
                case AnalogOutputFunction.ReversePositionA:
                case AnalogOutputFunction.ReversePositionB:
                case AnalogOutputFunction.BearingOilLevel:
                case AnalogOutputFunction.BearingOilPressure:
                case AnalogOutputFunction.BearingOilTemperature:
                case AnalogOutputFunction.HydraulicOilLevel:
                case AnalogOutputFunction.HydraulicOilPressure:
                case AnalogOutputFunction.HydraulicOilTemperature:
                case AnalogOutputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AnalogInputFunction myAnalogInputFunction )
        {
            switch ( myAnalogInputFunction )
            {
                case AnalogInputFunction.SteeringPortSolenoid:
                case AnalogInputFunction.SteeringStarboardSolenoid:
                case AnalogInputFunction.ReverseUpSolenoid:
                case AnalogInputFunction.ReverseDownSolenoid:
                case AnalogInputFunction.GearboxDriveSolenoid:
                case AnalogInputFunction.GearboxNeutralSolenoid:
                case AnalogInputFunction.GearboxBackflushSolenoid:
                case AnalogInputFunction.PTOEngageSolenoid:
                case AnalogInputFunction.PTODisengageSolenoid:
                case AnalogInputFunction.ShaftBrakeEngageSolenoid:
                case AnalogInputFunction.PrimaryThrottleV:
                case AnalogInputFunction.PrimaryThrottleI:
                case AnalogInputFunction.PrimaryThrottlePWM:
                case AnalogInputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AnalogInputFunction myAnalogInputFunction )
        {
            switch ( myAnalogInputFunction )
            {
                case AnalogInputFunction.SteeringPortSolenoid:
                case AnalogInputFunction.SteeringStarboardSolenoid:
                case AnalogInputFunction.ReverseUpSolenoid:
                case AnalogInputFunction.ReverseDownSolenoid:
                case AnalogInputFunction.GearboxDriveSolenoid:
                case AnalogInputFunction.GearboxNeutralSolenoid:
                case AnalogInputFunction.GearboxBackflushSolenoid:
                case AnalogInputFunction.PTOEngageSolenoid:
                case AnalogInputFunction.PTODisengageSolenoid:
                case AnalogInputFunction.ShaftBrakeEngageSolenoid:
                case AnalogInputFunction.PrimaryThrottleV:
                case AnalogInputFunction.PrimaryThrottleI:
                case AnalogInputFunction.PrimaryThrottlePWM:
                case AnalogInputFunction.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.DigitalInputPin myDigitalInputPin )
        {
            switch ( myDigitalInputPin )
            {
                case DigitalInputPin.DIN1:
                case DigitalInputPin.DIN2:
                case DigitalInputPin.DIN3:
                case DigitalInputPin.DIN4:
                case DigitalInputPin.DIN5:
                case DigitalInputPin.DIN6:
                case DigitalInputPin.XDIN1:
                case DigitalInputPin.XDIN2:
                case DigitalInputPin.XDIN3:
                case DigitalInputPin.XDIN4:
                case DigitalInputPin.XDIN5:
                case DigitalInputPin.XDIN6:
                case DigitalInputPin.XDIN7:
                case DigitalInputPin.XDIN8:
                case DigitalInputPin.X2DIN1:
                case DigitalInputPin.X2DIN2:
                case DigitalInputPin.X2DIN3:
                case DigitalInputPin.X2DIN4:
                case DigitalInputPin.X2DIN5:
                case DigitalInputPin.X2DIN6:
                case DigitalInputPin.X2DIN7:
                case DigitalInputPin.X2DIN8:
                case DigitalInputPin.GPIO9:
                case DigitalInputPin.GPIO10:
                case DigitalInputPin.GPIO11:
                case DigitalInputPin.GPIO12:
                case DigitalInputPin.GPIO13:
                case DigitalInputPin.GPIO14:
                case DigitalInputPin.GPIO15:
                case DigitalInputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.DigitalInputPin myDigitalInputPin )
        {
            switch ( myDigitalInputPin )
            {
                case DigitalInputPin.DIN1:
                case DigitalInputPin.DIN2:
                case DigitalInputPin.DIN3:
                case DigitalInputPin.DIN4:
                case DigitalInputPin.DIN5:
                case DigitalInputPin.DIN6:
                case DigitalInputPin.XDIN1:
                case DigitalInputPin.XDIN2:
                case DigitalInputPin.XDIN3:
                case DigitalInputPin.XDIN4:
                case DigitalInputPin.XDIN5:
                case DigitalInputPin.XDIN6:
                case DigitalInputPin.XDIN7:
                case DigitalInputPin.XDIN8:
                case DigitalInputPin.X2DIN1:
                case DigitalInputPin.X2DIN2:
                case DigitalInputPin.X2DIN3:
                case DigitalInputPin.X2DIN4:
                case DigitalInputPin.X2DIN5:
                case DigitalInputPin.X2DIN6:
                case DigitalInputPin.X2DIN7:
                case DigitalInputPin.X2DIN8:
                case DigitalInputPin.GPIO9:
                case DigitalInputPin.GPIO10:
                case DigitalInputPin.GPIO11:
                case DigitalInputPin.GPIO12:
                case DigitalInputPin.GPIO13:
                case DigitalInputPin.GPIO14:
                case DigitalInputPin.GPIO15:
                case DigitalInputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.DigitalOutputPin myDigitalOutputPin )
        {
            switch ( myDigitalOutputPin )
            {
                case DigitalOutputPin.DOUT1:
                case DigitalOutputPin.DOUT2:
                case DigitalOutputPin.DOUT3:
                case DigitalOutputPin.DOUT4:
                case DigitalOutputPin.DOUT5:
                case DigitalOutputPin.DOUT6:
                case DigitalOutputPin.DOUT7:
                case DigitalOutputPin.DOUT8:
                case DigitalOutputPin.XDOUT1:
                case DigitalOutputPin.XDOUT2:
                case DigitalOutputPin.XDOUT3:
                case DigitalOutputPin.XDOUT4:
                case DigitalOutputPin.XDOUT5:
                case DigitalOutputPin.XDOUT6:
                case DigitalOutputPin.XDOUT7:
                case DigitalOutputPin.XDOUT8:
                case DigitalOutputPin.X2DOUT1:
                case DigitalOutputPin.X2DOUT2:
                case DigitalOutputPin.X2DOUT3:
                case DigitalOutputPin.X2DOUT4:
                case DigitalOutputPin.X2DOUT5:
                case DigitalOutputPin.X2DOUT6:
                case DigitalOutputPin.X2DOUT7:
                case DigitalOutputPin.X2DOUT8:
                case DigitalOutputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.DigitalOutputPin myDigitalOutputPin )
        {
            switch ( myDigitalOutputPin )
            {
                case DigitalOutputPin.DOUT1:
                case DigitalOutputPin.DOUT2:
                case DigitalOutputPin.DOUT3:
                case DigitalOutputPin.DOUT4:
                case DigitalOutputPin.DOUT5:
                case DigitalOutputPin.DOUT6:
                case DigitalOutputPin.DOUT7:
                case DigitalOutputPin.DOUT8:
                case DigitalOutputPin.XDOUT1:
                case DigitalOutputPin.XDOUT2:
                case DigitalOutputPin.XDOUT3:
                case DigitalOutputPin.XDOUT4:
                case DigitalOutputPin.XDOUT5:
                case DigitalOutputPin.XDOUT6:
                case DigitalOutputPin.XDOUT7:
                case DigitalOutputPin.XDOUT8:
                case DigitalOutputPin.X2DOUT1:
                case DigitalOutputPin.X2DOUT2:
                case DigitalOutputPin.X2DOUT3:
                case DigitalOutputPin.X2DOUT4:
                case DigitalOutputPin.X2DOUT5:
                case DigitalOutputPin.X2DOUT6:
                case DigitalOutputPin.X2DOUT7:
                case DigitalOutputPin.X2DOUT8:
                case DigitalOutputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AnalogOutputPin myAnalogOutputPin )
        {
            switch ( myAnalogOutputPin )
            {
                case AnalogOutputPin.DACOUT1:
                case AnalogOutputPin.DACOUT2:
                case AnalogOutputPin.DACOUT3:
                case AnalogOutputPin.DACOUT4:
                case AnalogOutputPin.DACOUT5:
                case AnalogOutputPin.DACOUT6:
                case AnalogOutputPin.DACOUT7:
                case AnalogOutputPin.DACOUT8:
                case AnalogOutputPin.DACOUT9:
                case AnalogOutputPin.DACOUT10:
                case AnalogOutputPin.DACOUT11:
                case AnalogOutputPin.DACOUT12:
                case AnalogOutputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AnalogOutputPin myAnalogOutputPin )
        {
            switch ( myAnalogOutputPin )
            {
                case AnalogOutputPin.DACOUT1:
                case AnalogOutputPin.DACOUT2:
                case AnalogOutputPin.DACOUT3:
                case AnalogOutputPin.DACOUT4:
                case AnalogOutputPin.DACOUT5:
                case AnalogOutputPin.DACOUT6:
                case AnalogOutputPin.DACOUT7:
                case AnalogOutputPin.DACOUT8:
                case AnalogOutputPin.DACOUT9:
                case AnalogOutputPin.DACOUT10:
                case AnalogOutputPin.DACOUT11:
                case AnalogOutputPin.DACOUT12:
                case AnalogOutputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.PLETypes.AnalogInputPin myAnalogInputPin )
        {
            switch ( myAnalogInputPin )
            {
                case AnalogInputPin.MON_IN1:
                case AnalogInputPin.MON_IN2:
                case AnalogInputPin.MON_IN3:
                case AnalogInputPin.MON_IN4:
                case AnalogInputPin.XMON_IN1:
                case AnalogInputPin.XMON_IN2:
                case AnalogInputPin.XMON_IN3:
                case AnalogInputPin.XMON_IN4:
                case AnalogInputPin.X2MON_IN1:
                case AnalogInputPin.X2MON_IN2:
                case AnalogInputPin.X2MON_IN3:
                case AnalogInputPin.X2MON_IN4:
                case AnalogInputPin.SOLENOID_CUR1:
                case AnalogInputPin.SOLENOID_CUR2:
                case AnalogInputPin.SOLENOID_CUR3:
                case AnalogInputPin.SOLENOID_CUR4:
                case AnalogInputPin.SOLENOID_CUR5:
                case AnalogInputPin.SOLENOID_CUR6:
                case AnalogInputPin.SOLENOID_CUR7:
                case AnalogInputPin.SOLENOID_CUR8:
                case AnalogInputPin.SOLENOID_CUR9:
                case AnalogInputPin.SOLENOID_CUR10:
                case AnalogInputPin.DIN7:
                case AnalogInputPin.DIN8:
                case AnalogInputPin.None:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.PLETypes.AnalogInputPin myAnalogInputPin )
        {
            switch ( myAnalogInputPin )
            {
                case AnalogInputPin.MON_IN1:
                case AnalogInputPin.MON_IN2:
                case AnalogInputPin.MON_IN3:
                case AnalogInputPin.MON_IN4:
                case AnalogInputPin.XMON_IN1:
                case AnalogInputPin.XMON_IN2:
                case AnalogInputPin.XMON_IN3:
                case AnalogInputPin.XMON_IN4:
                case AnalogInputPin.X2MON_IN1:
                case AnalogInputPin.X2MON_IN2:
                case AnalogInputPin.X2MON_IN3:
                case AnalogInputPin.X2MON_IN4:
                case AnalogInputPin.SOLENOID_CUR1:
                case AnalogInputPin.SOLENOID_CUR2:
                case AnalogInputPin.SOLENOID_CUR3:
                case AnalogInputPin.SOLENOID_CUR4:
                case AnalogInputPin.SOLENOID_CUR5:
                case AnalogInputPin.SOLENOID_CUR6:
                case AnalogInputPin.SOLENOID_CUR7:
                case AnalogInputPin.SOLENOID_CUR8:
                case AnalogInputPin.SOLENOID_CUR9:
                case AnalogInputPin.SOLENOID_CUR10:
                case AnalogInputPin.DIN7:
                case AnalogInputPin.DIN8:
                case AnalogInputPin.None:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    public enum ThrottleDemandType : uint
    {
        [Description("Invalid")]
        Invalid = 0,
        [Description("Voltage")]
        Voltage = 1,
        [Description("Current")]
        Current = 2,
        [Description("Frequency")]
        Frequency = 3,
        [Description("PWM")]
        PWM = 4,
        [Description("Increment Decrement")]
        IncrementDecrement = 5,
        [Description("Local")]
        Local = 6,
    };

    public static class ThrottleDemandTypeExtensions
    {
        public static string ToString(this ThrottleDemandType entry)
        {
            switch (entry)
            {
                case ThrottleDemandType.Invalid:
                    return "Invalid";
                case ThrottleDemandType.Voltage:
                    return "Voltage";
                case ThrottleDemandType.Current:
                    return "Current";
                case ThrottleDemandType.Frequency:
                    return "Frequency";
                case ThrottleDemandType.PWM:
                    return "PWM";
                case ThrottleDemandType.IncrementDecrement:
                    return "Increment Decrement";
                case ThrottleDemandType.Local:
                    return "Local";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AxisLoadingType : uint
    {
        [Description("None")]
        None = 0,
        [Description("Constant")]
        Constant = 1,
        [Description("Linear")]
        Linear = 2,
        [Description("Bucket")]
        Bucket = 3,
        [Description("Nozzle")]
        Nozzle = 4,
        [Description("Trim Tab")]
        TrimTab = 5,
    };

    public static class AxisLoadingTypeExtensions
    {
        public static string ToString(this AxisLoadingType entry)
        {
            switch (entry)
            {
                case AxisLoadingType.None:
                    return "None";
                case AxisLoadingType.Constant:
                    return "Constant";
                case AxisLoadingType.Linear:
                    return "Linear";
                case AxisLoadingType.Bucket:
                    return "Bucket";
                case AxisLoadingType.Nozzle:
                    return "Nozzle";
                case AxisLoadingType.TrimTab:
                    return "Trim Tab";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GearboxFeedbackOverride : uint
    {
        [Description("Normal")]
        Normal = 0,
        [Description("Low")]
        Low = 1,
        [Description("High")]
        High = 2,
        [Description("Loopback")]
        Loopback = 3,
        [Description("Slow Wiggly")]
        SlowWiggly = 4,
        [Description("Fast Wiggly")]
        FastWiggly = 5,
    };

    public static class GearboxFeedbackOverrideExtensions
    {
        public static string ToString(this GearboxFeedbackOverride entry)
        {
            switch (entry)
            {
                case GearboxFeedbackOverride.Normal:
                    return "Normal";
                case GearboxFeedbackOverride.Low:
                    return "Low";
                case GearboxFeedbackOverride.High:
                    return "High";
                case GearboxFeedbackOverride.Loopback:
                    return "Loopback";
                case GearboxFeedbackOverride.SlowWiggly:
                    return "Slow Wiggly";
                case GearboxFeedbackOverride.FastWiggly:
                    return "Fast Wiggly";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PositionFeedbackOverride : uint
    {
        [Description("Normal")]
        Normal = 0,
        [Description("A Stuck")]
        AStuck = 1,
        [Description("A High")]
        AHigh = 2,
        [Description("A Low")]
        ALow = 3,
        [Description("B Stuck")]
        BStuck = 4,
        [Description("B High")]
        BHigh = 5,
        [Description("B Low")]
        BLow = 6,
        [Description("AB Stuck")]
        ABStuck = 7,
        [Description("AB High")]
        ABHigh = 8,
        [Description("AB Low")]
        ABLow = 9,
        [Description("A High B Stuck")]
        AHighBStuck = 10,
        [Description("A High B Low")]
        AHighBLow = 11,
        [Description("A Low B Stuck")]
        ALowBStuck = 12,
        [Description("A Low B High")]
        ALowBHigh = 13,
        [Description("A Stuck B High")]
        AStuckBHigh = 14,
        [Description("A Stuck B Low")]
        AStuckBLow = 15,
    };

    public static class PositionFeedbackOverrideExtensions
    {
        public static string ToString(this PositionFeedbackOverride entry)
        {
            switch (entry)
            {
                case PositionFeedbackOverride.Normal:
                    return "Normal";
                case PositionFeedbackOverride.AStuck:
                    return "A Stuck";
                case PositionFeedbackOverride.AHigh:
                    return "A High";
                case PositionFeedbackOverride.ALow:
                    return "A Low";
                case PositionFeedbackOverride.BStuck:
                    return "B Stuck";
                case PositionFeedbackOverride.BHigh:
                    return "B High";
                case PositionFeedbackOverride.BLow:
                    return "B Low";
                case PositionFeedbackOverride.ABStuck:
                    return "AB Stuck";
                case PositionFeedbackOverride.ABHigh:
                    return "AB High";
                case PositionFeedbackOverride.ABLow:
                    return "AB Low";
                case PositionFeedbackOverride.AHighBStuck:
                    return "A High B Stuck";
                case PositionFeedbackOverride.AHighBLow:
                    return "A High B Low";
                case PositionFeedbackOverride.ALowBStuck:
                    return "A Low B Stuck";
                case PositionFeedbackOverride.ALowBHigh:
                    return "A Low B High";
                case PositionFeedbackOverride.AStuckBHigh:
                    return "A Stuck B High";
                case PositionFeedbackOverride.AStuckBLow:
                    return "A Stuck B Low";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FluidLevelSelect : uint
    {
        [Description("Switch")]
        Switch = 0,
        [Description("Analog")]
        Analog = 1,
        [Description("Override Level")]
        OverrideLevel = 2,
        [Description("Override Voltage")]
        OverrideVoltage = 3,
        [Description("Empty")]
        Empty = 4,
        [Description("Full")]
        Full = 5,
    };

    public static class FluidLevelSelectExtensions
    {
        public static string ToString(this FluidLevelSelect entry)
        {
            switch (entry)
            {
                case FluidLevelSelect.Switch:
                    return "Switch";
                case FluidLevelSelect.Analog:
                    return "Analog";
                case FluidLevelSelect.OverrideLevel:
                    return "Override Level";
                case FluidLevelSelect.OverrideVoltage:
                    return "Override Voltage";
                case FluidLevelSelect.Empty:
                    return "Empty";
                case FluidLevelSelect.Full:
                    return "Full";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HydraulicFluidPressureSelect : uint
    {
        [Description("Analog")]
        Analog = 0,
        [Description("Override Pressure")]
        OverridePressure = 1,
        [Description("Override Current")]
        OverrideCurrent = 2,
        [Description("Zero MilliAmps")]
        ZeroMilliAmps = 3,
        [Description("Four MilliAmps")]
        FourMilliAmps = 4,
        [Description("Twenty MilliAmps")]
        TwentyMilliAmps = 5,
        [Description("TwentyFive MilliAmps")]
        TwentyFiveMilliAmps = 6,
    };

    public static class HydraulicFluidPressureSelectExtensions
    {
        public static string ToString(this HydraulicFluidPressureSelect entry)
        {
            switch (entry)
            {
                case HydraulicFluidPressureSelect.Analog:
                    return "Analog";
                case HydraulicFluidPressureSelect.OverridePressure:
                    return "Override Pressure";
                case HydraulicFluidPressureSelect.OverrideCurrent:
                    return "Override Current";
                case HydraulicFluidPressureSelect.ZeroMilliAmps:
                    return "Zero MilliAmps";
                case HydraulicFluidPressureSelect.FourMilliAmps:
                    return "Four MilliAmps";
                case HydraulicFluidPressureSelect.TwentyMilliAmps:
                    return "Twenty MilliAmps";
                case HydraulicFluidPressureSelect.TwentyFiveMilliAmps:
                    return "TwentyFive MilliAmps";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FluidTemperatureSelect : uint
    {
        [Description("Analog")]
        Analog = 0,
        [Description("Override Temperature")]
        OverrideTemperature = 1,
        [Description("Forty DegC")]
        FortyDegC = 2,
        [Description("EightyTwo DegC")]
        EightyTwoDegC = 3,
        [Description("Override Voltage")]
        OverrideVoltage = 4,
        [Description("Zero Volts")]
        ZeroVolts = 5,
        [Description("Five Volts")]
        FiveVolts = 6,
    };

    public static class FluidTemperatureSelectExtensions
    {
        public static string ToString(this FluidTemperatureSelect entry)
        {
            switch (entry)
            {
                case FluidTemperatureSelect.Analog:
                    return "Analog";
                case FluidTemperatureSelect.OverrideTemperature:
                    return "Override Temperature";
                case FluidTemperatureSelect.FortyDegC:
                    return "Forty DegC";
                case FluidTemperatureSelect.EightyTwoDegC:
                    return "EightyTwo DegC";
                case FluidTemperatureSelect.OverrideVoltage:
                    return "Override Voltage";
                case FluidTemperatureSelect.ZeroVolts:
                    return "Zero Volts";
                case FluidTemperatureSelect.FiveVolts:
                    return "Five Volts";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum RPMSensorSelect : uint
    {
        [Description("Three Feature Normal")]
        ThreeFeatureNormal = 0,
        [Description("Three Feature Equi Spaced")]
        ThreeFeatureEquiSpaced = 1,
        [Description("Three Feature Reverse")]
        ThreeFeatureReverse = 2,
        [Description("Three Feature Narrow")]
        ThreeFeatureNarrow = 3,
        [Description("Low")]
        Low = 4,
        [Description("High")]
        High = 5,
        [Description("Four Feature Equi Spaced")]
        FourFeatureEquiSpaced = 6,
    };

    public static class RPMSensorSelectExtensions
    {
        public static string ToString(this RPMSensorSelect entry)
        {
            switch (entry)
            {
                case RPMSensorSelect.ThreeFeatureNormal:
                    return "Three Feature Normal";
                case RPMSensorSelect.ThreeFeatureEquiSpaced:
                    return "Three Feature Equi Spaced";
                case RPMSensorSelect.ThreeFeatureReverse:
                    return "Three Feature Reverse";
                case RPMSensorSelect.ThreeFeatureNarrow:
                    return "Three Feature Narrow";
                case RPMSensorSelect.Low:
                    return "Low";
                case RPMSensorSelect.High:
                    return "High";
                case RPMSensorSelect.FourFeatureEquiSpaced:
                    return "Four Feature Equi Spaced";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FluidPressureSelect : uint
    {
        [Description("Analog")]
        Analog = 0,
        [Description("Override Pressure")]
        OverridePressure = 1,
        [Description("Override Voltage")]
        OverrideVoltage = 2,
        [Description("Zero Volts")]
        ZeroVolts = 3,
        [Description("Five Volts")]
        FiveVolts = 4,
    };

    public static class FluidPressureSelectExtensions
    {
        public static string ToString(this FluidPressureSelect entry)
        {
            switch (entry)
            {
                case FluidPressureSelect.Analog:
                    return "Analog";
                case FluidPressureSelect.OverridePressure:
                    return "Override Pressure";
                case FluidPressureSelect.OverrideVoltage:
                    return "Override Voltage";
                case FluidPressureSelect.ZeroVolts:
                    return "Zero Volts";
                case FluidPressureSelect.FiveVolts:
                    return "Five Volts";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AxisID : uint
    {
        [Description("Invalid")]
        Invalid = 0,
        [Description("Steering")]
        Steering = 1,
        [Description("Reverse")]
        Reverse = 2,
        [Description("Interceptor")]
        Interceptor = 3,
    };

    public static class AxisIDExtensions
    {
        public static string ToString(this AxisID entry)
        {
            switch (entry)
            {
                case AxisID.Invalid:
                    return "Invalid";
                case AxisID.Steering:
                    return "Steering";
                case AxisID.Reverse:
                    return "Reverse";
                case AxisID.Interceptor:
                    return "Interceptor";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FlashType : uint
    {
        [Description("Off")]
        Off = 0,
        [Description("On")]
        On = 1,
        [Description("Slow")]
        Slow = 2,
        [Description("Fast")]
        Fast = 3,
        [Description("1 Short")]
        _1Short = 4,
        [Description("2 Short")]
        _2Short = 5,
        [Description("3 Short")]
        _3Short = 6,
        [Description("1 Long")]
        _1Long = 7,
        [Description("2 Long")]
        _2Long = 8,
        [Description("3 Long")]
        _3Long = 9,
        [Description("Slow Occult")]
        SlowOccult = 10,
        [Description("Fast Occult")]
        FastOccult = 11,
        [Description("Slow Off Off")]
        SlowOffOff = 12,
        [Description("1 Continuous")]
        _1Continuous = 13,
        [Description("Number")]
        Number = 14,
    };

    public static class FlashTypeExtensions
    {
        public static string ToString(this FlashType entry)
        {
            switch (entry)
            {
                case FlashType.Off:
                    return "Off";
                case FlashType.On:
                    return "On";
                case FlashType.Slow:
                    return "Slow";
                case FlashType.Fast:
                    return "Fast";
                case FlashType._1Short:
                    return "1 Short";
                case FlashType._2Short:
                    return "2 Short";
                case FlashType._3Short:
                    return "3 Short";
                case FlashType._1Long:
                    return "1 Long";
                case FlashType._2Long:
                    return "2 Long";
                case FlashType._3Long:
                    return "3 Long";
                case FlashType.SlowOccult:
                    return "Slow Occult";
                case FlashType.FastOccult:
                    return "Fast Occult";
                case FlashType.SlowOffOff:
                    return "Slow Off Off";
                case FlashType._1Continuous:
                    return "1 Continuous";
                case FlashType.Number:
                    return "Number";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Represents the demanded gear and the current gear the transmission is
    // in.
    public enum TransmissionGear : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("Reverse")]
        Reverse = 1,
        [Description("Reverse 2")]
        Reverse2 = 2,
        [Description("Neutral")]
        Neutral = 3,
        [Description("Drive")]
        Drive = 4,
        [Description("Drive 2")]
        Drive2 = 5,
        [Description("Engaging")]
        // 0xc
        Engaging = 12,
        [Description("Disengaging")]
        // 0xd
        Disengaging = 13,
        [Description("Error")]
        // 0xe
        Error = 14,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
    };

    public static class TransmissionGearExtensions
    {
        public static string ToString(this TransmissionGear entry)
        {
            switch (entry)
            {
                case TransmissionGear.Unknown:
                    return "Unknown";
                case TransmissionGear.Reverse:
                    return "Reverse";
                case TransmissionGear.Reverse2:
                    return "Reverse 2";
                case TransmissionGear.Neutral:
                    return "Neutral";
                case TransmissionGear.Drive:
                    return "Drive";
                case TransmissionGear.Drive2:
                    return "Drive 2";
                case TransmissionGear.Engaging:
                    return "Engaging";
                case TransmissionGear.Disengaging:
                    return "Disengaging";
                case TransmissionGear.Error:
                    return "Error";
                case TransmissionGear.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum UnitType : uint
    {
        [Description("Unit Invalid")]
        // 0x0
        UnitInvalid = 0,
        [Description("XTDEAU")]
        // 0x1
        XTDEAU = 1,
        [Description("Unit PLEU")]
        // 0x39
        UnitPLEU = 57,
    };

    public static class UnitTypeExtensions
    {
        public static string ToString(this UnitType entry)
        {
            switch (entry)
            {
                case UnitType.UnitInvalid:
                    return "Unit Invalid";
                case UnitType.XTDEAU:
                    return "XTDEAU";
                case UnitType.UnitPLEU:
                    return "Unit PLEU";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum NodeType : uint
    {
        [Description("XCP To Danfoss ECS Adapter")]
        // 0x1
        XCPToDanfossECSAdapter = 1,
        [Description("NodePLEUEmulator")]
        // 0x39
        NodePLEUEmulator = 57,
    };

    public static class NodeTypeExtensions
    {
        public static string ToString(this NodeType entry)
        {
            switch (entry)
            {
                case NodeType.XCPToDanfossECSAdapter:
                    return "XCP To Danfoss ECS Adapter";
                case NodeType.NodePLEUEmulator:
                    return "NodePLEUEmulator";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GroupID : uint
    {
        [Description("Group ID None")]
        // 0xe
        GroupIDNone = 14,
    };

    public static class GroupIDExtensions
    {
        public static string ToString(this GroupID entry)
        {
            switch (entry)
            {
                case GroupID.GroupIDNone:
                    return "Group ID None";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum SystemRole : uint
    {
        [Description("System Role Invalid")]
        // 0x0
        SystemRoleInvalid = 0,
    };

    public static class SystemRoleExtensions
    {
        public static string ToString(this SystemRole entry)
        {
            switch (entry)
            {
                case SystemRole.SystemRoleInvalid:
                    return "System Role Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum JetSetBits : uint
    {
        [Description("Jet Set Bits None")]
        // 0x0
        JetSetBitsNone = 0,
    };

    public static class JetSetBitsExtensions
    {
        public static string ToString(this JetSetBits entry)
        {
            switch (entry)
            {
                case JetSetBits.JetSetBitsNone:
                    return "Jet Set Bits None";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum Mode : uint
    {
        [Description("Mode Operational")]
        // 0x5
        ModeOperational = 5,
    };

    public static class ModeExtensions
    {
        public static string ToString(this Mode entry)
        {
            switch (entry)
            {
                case Mode.ModeOperational:
                    return "Mode Operational";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ElectricMachineControlMode : uint
    {
        [Description("RPM")]
        RPM = 0,
        [Description("Torque")]
        Torque = 1,
        [Description("Power")]
        Power = 2,
        [Description("Off")]
        Off = 3,
        [Description("Not Fitted")]
        // 0x7
        NotFitted = 7,
    };

    public static class ElectricMachineControlModeExtensions
    {
        public static string ToString(this ElectricMachineControlMode entry)
        {
            switch (entry)
            {
                case ElectricMachineControlMode.RPM:
                    return "RPM";
                case ElectricMachineControlMode.Torque:
                    return "Torque";
                case ElectricMachineControlMode.Power:
                    return "Power";
                case ElectricMachineControlMode.Off:
                    return "Off";
                case ElectricMachineControlMode.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum InputShaftDevice : uint
    {
        [Description("Engine")]
        // 0x0
        Engine = 0,
        [Description("Electric Machine")]
        ElectricMachine = 1,
    };

    public static class InputShaftDeviceExtensions
    {
        public static string ToString(this InputShaftDevice entry)
        {
            switch (entry)
            {
                case InputShaftDevice.Engine:
                    return "Engine";
                case InputShaftDevice.ElectricMachine:
                    return "Electric Machine";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AuxiliaryDevice : uint
    {
        [Description("None")]
        None = 0,
        [Description("Electric Machine")]
        ElectricMachine = 1,
    };

    public static class AuxiliaryDeviceExtensions
    {
        public static string ToString(this AuxiliaryDevice entry)
        {
            switch (entry)
            {
                case AuxiliaryDevice.None:
                    return "None";
                case AuxiliaryDevice.ElectricMachine:
                    return "Electric Machine";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // 0x00 to 0xFB (0 to 251) = Claimable NMEA 2000 network address space
    public enum DD176 : uint
    {
        [Description("Reserved")]
        // 0xfc
        Reserved = 252,
        [Description("Reserved2")]
        // 0xfd
        Reserved2 = 253,
        [Description("Null address")]
        // 0xfe
        Nulladdress = 254,
        [Description("Global address")]
        // 0xff
        Globaladdress = 255,
    };

    public static class DD176Extensions
    {
        public static string ToString(this DD176 entry)
        {
            switch (entry)
            {
                case DD176.Reserved:
                    return "Reserved";
                case DD176.Reserved2:
                    return "Reserved2";
                case DD176.Nulladdress:
                    return "Null address";
                case DD176.Globaladdress:
                    return "Global address";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ShaftBrakeStateOverride : uint
    {
        [Description("None")]
        None = 0,
        [Description("Disengaged")]
        Disengaged = 1,
        [Description("Engaged")]
        Engaged = 2,
        [Description("Failed")]
        Failed = 3,
    };

    public static class ShaftBrakeStateOverrideExtensions
    {
        public static string ToString(this ShaftBrakeStateOverride entry)
        {
            switch (entry)
            {
                case ShaftBrakeStateOverride.None:
                    return "None";
                case ShaftBrakeStateOverride.Disengaged:
                    return "Disengaged";
                case ShaftBrakeStateOverride.Engaged:
                    return "Engaged";
                case ShaftBrakeStateOverride.Failed:
                    return "Failed";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // PLE-specific Output Functions. Each Function may be assigned to none, one, or multiple Output(s).
    // Which Outputs and Functions are available may depend on the Hardware it is running on.
    public enum OutputFunction : uint
    {
        [Description("Gearbox Drive Feedback")]
        // Gearbox emulation 'Drive Engaged' signal
        GearboxDriveFeedback = 0,
        [Description("Gearbox Neutral Feedback")]
        // Gearbox emulation 'Neutral Engaged' signal
        GearboxNeutralFeedback = 1,
        [Description("Gearbox Backflush Feedback")]
        // Gearbox emulation 'Backflush Engaged' signal
        GearboxBackflushFeedback = 2,
        [Description("Gearbox Shift Inhibit")]
        // Gearbox emulation 'Shift Inhibited' signal
        GearboxShiftInhibit = 3,
        [Description("Gearbox Auxiliary Clutch Engaged Feedback")]
        // Gearbox emulation 'Aux Clutch Engaged' signal
        GearboxAuxiliaryClutchEngagedFeedback = 4,
        [Description("Shaft Brake Engaged Feedback")]
        // Shaft Brake emulation 'Is Engaged' feedback signal
        ShaftBrakeEngagedFeedback = 5,
        [Description("Shaft Brake Failed")]
        // Shaft Brake emulation 'Failed' signal
        ShaftBrakeFailed = 6,
        [Description("Shaft Brake Inhibit")]
        // Shaft Brake emulation 'Is Inhibited' signal
        ShaftBrakeInhibit = 7,
        [Description("Engine Running")]
        // Engine Emulation 'Is Running' signal. Indicate when the engine is in Running State.
        EngineRunning = 8,
        [Description("Engine Local Throttle")]
        // Engine Emulation 'In Local' signal. lIndicates when the engine is using Local Throttle control.
        EngineLocalThrottle = 9,
        [Description("Not Fitted")]
        // 0xff
        NotFitted = 255,
    };

    public static class OutputFunctionExtensions
    {
        public static string ToString(this OutputFunction entry)
        {
            switch (entry)
            {
                case OutputFunction.GearboxDriveFeedback:
                    return "Gearbox Drive Feedback";
                case OutputFunction.GearboxNeutralFeedback:
                    return "Gearbox Neutral Feedback";
                case OutputFunction.GearboxBackflushFeedback:
                    return "Gearbox Backflush Feedback";
                case OutputFunction.GearboxShiftInhibit:
                    return "Gearbox Shift Inhibit";
                case OutputFunction.GearboxAuxiliaryClutchEngagedFeedback:
                    return "Gearbox Auxiliary Clutch Engaged Feedback";
                case OutputFunction.ShaftBrakeEngagedFeedback:
                    return "Shaft Brake Engaged Feedback";
                case OutputFunction.ShaftBrakeFailed:
                    return "Shaft Brake Failed";
                case OutputFunction.ShaftBrakeInhibit:
                    return "Shaft Brake Inhibit";
                case OutputFunction.EngineRunning:
                    return "Engine Running";
                case OutputFunction.EngineLocalThrottle:
                    return "Engine Local Throttle";
                case OutputFunction.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // PLE-specific Input Functions. Each Function is assignable to a single Input, or none.
    // Which Inputs and Functions are available may depend on the Hardware it is running on.
    public enum InputFunction : uint
    {
        [Description("Engine Ignition Power")]
        // Engine emulation Ignition Power input
        EngineIgnitionPower = 0,
        [Description("Engine Ignition Starter")]
        // Engine emulation Ignition Start input
        EngineIgnitionStarter = 1,
        [Description("Throttle Increment")]
        // Engine Emulation Inc/Dec-based Throttle input
        ThrottleIncrement = 2,
        [Description("Throttle Decrement")]
        // Engine Emulation Inc/Dec-based Throttle input
        ThrottleDecrement = 3,
        [Description("Gearbox Auxiliary Oil Pump Start")]
        // Gearbox Emulation Auxiliary Oil Pump Start input
        GearboxAuxiliaryOilPumpStart = 4,
        [Description("Jet Bearing Start")]
        // Jet Emulation Bearing Oil Pump Start input
        JetBearingStart = 5,
        [Description("JHPU Auxiliary Start")]
        // JHPU Emulation Auxiliary Hydraulic Oil Pump Start input
        JHPUAuxiliaryStart = 6,
        [Description("Not Fitted")]
        // 0xff
        NotFitted = 255,
    };

    public static class InputFunctionExtensions
    {
        public static string ToString(this InputFunction entry)
        {
            switch (entry)
            {
                case InputFunction.EngineIgnitionPower:
                    return "Engine Ignition Power";
                case InputFunction.EngineIgnitionStarter:
                    return "Engine Ignition Starter";
                case InputFunction.ThrottleIncrement:
                    return "Throttle Increment";
                case InputFunction.ThrottleDecrement:
                    return "Throttle Decrement";
                case InputFunction.GearboxAuxiliaryOilPumpStart:
                    return "Gearbox Auxiliary Oil Pump Start";
                case InputFunction.JetBearingStart:
                    return "Jet Bearing Start";
                case InputFunction.JHPUAuxiliaryStart:
                    return "JHPU Auxiliary Start";
                case InputFunction.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // PLE-specific Analog Output Functions. Each Function may be assigned to none, one, or multiple Analog Output(s).
    // Which Outputs and Functions are available may depend on the Hardware it is running on.
    public enum AnalogOutputFunction : uint
    {
        [Description("Steering Position A")]
        // Jet Axis Emulation Steering Position Feedback
        SteeringPositionA = 0,
        [Description("Steering Position B")]
        // Jet Axis Emulation Steering Position Feedback
        SteeringPositionB = 1,
        [Description("Reverse Position A")]
        // Jet Axis Emulation Reverse Position Feedback
        ReversePositionA = 2,
        [Description("Reverse Position B")]
        // Jet Axis Emulation Reverse Position Feedback
        ReversePositionB = 3,
        [Description("Bearing Oil Level")]
        // Jet Emulation Bearing Oil Level output
        BearingOilLevel = 4,
        [Description("Bearing Oil Pressure")]
        // Jet Emulation Bearing Oil Pressure output
        BearingOilPressure = 5,
        [Description("Bearing Oil Temperature")]
        // Jet Emulation Bearing Oil Temperature output
        BearingOilTemperature = 6,
        [Description("Hydraulic Oil Level")]
        // JHPU Emulation Oil Level output
        HydraulicOilLevel = 7,
        [Description("Hydraulic Oil Pressure")]
        // JHPU Emulation Oil Pressure output
        HydraulicOilPressure = 8,
        [Description("Hydraulic Oil Temperature")]
        // JHPU Emulation Oil Temperature output
        HydraulicOilTemperature = 9,
        [Description("Not Fitted")]
        // 0xff
        NotFitted = 255,
    };

    public static class AnalogOutputFunctionExtensions
    {
        public static string ToString(this AnalogOutputFunction entry)
        {
            switch (entry)
            {
                case AnalogOutputFunction.SteeringPositionA:
                    return "Steering Position A";
                case AnalogOutputFunction.SteeringPositionB:
                    return "Steering Position B";
                case AnalogOutputFunction.ReversePositionA:
                    return "Reverse Position A";
                case AnalogOutputFunction.ReversePositionB:
                    return "Reverse Position B";
                case AnalogOutputFunction.BearingOilLevel:
                    return "Bearing Oil Level";
                case AnalogOutputFunction.BearingOilPressure:
                    return "Bearing Oil Pressure";
                case AnalogOutputFunction.BearingOilTemperature:
                    return "Bearing Oil Temperature";
                case AnalogOutputFunction.HydraulicOilLevel:
                    return "Hydraulic Oil Level";
                case AnalogOutputFunction.HydraulicOilPressure:
                    return "Hydraulic Oil Pressure";
                case AnalogOutputFunction.HydraulicOilTemperature:
                    return "Hydraulic Oil Temperature";
                case AnalogOutputFunction.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // PLE-specific Analog Input Functions. Each Function is assignable to a single Analog Input, or none.
    // Which Inputs and Functions are available depends on the Node App and the Hardware it is running on.
    public enum AnalogInputFunction : uint
    {
        [Description("Steering Port Solenoid")]
        // Jet Axis Emulation Steering Solenoid Current sense
        SteeringPortSolenoid = 0,
        [Description("Steering Starboard Solenoid")]
        // Jet Axis Emulation Steering Solenoid Current sense
        SteeringStarboardSolenoid = 1,
        [Description("Reverse Up Solenoid")]
        // Jet Axis Reverse Emulation Solenoid Current sense
        ReverseUpSolenoid = 2,
        [Description("Reverse Down Solenoid")]
        // Jet Axis Emulation Reverse Solenoid Current sense
        ReverseDownSolenoid = 3,
        [Description("Gearbox Drive Solenoid")]
        // Gearbox Emulation Drive Solenoid Current sense
        GearboxDriveSolenoid = 4,
        [Description("Gearbox Neutral Solenoid")]
        // Gearbox Emulation Neutral Solenoid Current sense
        GearboxNeutralSolenoid = 5,
        [Description("Gearbox Backflush Solenoid")]
        // Gearbox Emulation Backflush Solenoid Current sense
        GearboxBackflushSolenoid = 6,
        [Description("PTO Engage Solenoid")]
        // PTO/PTI Clutch Emulation Solenoid Current sense
        PTOEngageSolenoid = 7,
        [Description("PTO Disengage Solenoid")]
        // PTO/PTI Clutch Emulation Solenoid Current sense
        PTODisengageSolenoid = 8,
        [Description("Shaft Brake Engage Solenoid")]
        // Shaft Brake Emulation Solenoid Current sense
        ShaftBrakeEngageSolenoid = 9,
        [Description("Primary Throttle V")]
        // Engine Emulation Voltage-based Throttle input
        PrimaryThrottleV = 10,
        [Description("Primary Throttle I")]
        // Engine Emulation Current-based Throttle input
        PrimaryThrottleI = 11,
        [Description("Primary Throttle PWM")]
        // Engine Emulation PWM-based Throttle input
        PrimaryThrottlePWM = 12,
        [Description("Not Fitted")]
        // 0xff
        NotFitted = 255,
    };

    public static class AnalogInputFunctionExtensions
    {
        public static string ToString(this AnalogInputFunction entry)
        {
            switch (entry)
            {
                case AnalogInputFunction.SteeringPortSolenoid:
                    return "Steering Port Solenoid";
                case AnalogInputFunction.SteeringStarboardSolenoid:
                    return "Steering Starboard Solenoid";
                case AnalogInputFunction.ReverseUpSolenoid:
                    return "Reverse Up Solenoid";
                case AnalogInputFunction.ReverseDownSolenoid:
                    return "Reverse Down Solenoid";
                case AnalogInputFunction.GearboxDriveSolenoid:
                    return "Gearbox Drive Solenoid";
                case AnalogInputFunction.GearboxNeutralSolenoid:
                    return "Gearbox Neutral Solenoid";
                case AnalogInputFunction.GearboxBackflushSolenoid:
                    return "Gearbox Backflush Solenoid";
                case AnalogInputFunction.PTOEngageSolenoid:
                    return "PTO Engage Solenoid";
                case AnalogInputFunction.PTODisengageSolenoid:
                    return "PTO Disengage Solenoid";
                case AnalogInputFunction.ShaftBrakeEngageSolenoid:
                    return "Shaft Brake Engage Solenoid";
                case AnalogInputFunction.PrimaryThrottleV:
                    return "Primary Throttle V";
                case AnalogInputFunction.PrimaryThrottleI:
                    return "Primary Throttle I";
                case AnalogInputFunction.PrimaryThrottlePWM:
                    return "Primary Throttle PWM";
                case AnalogInputFunction.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Digital Input Pins available for Input Functions on the PLEv2.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    public enum DigitalInputPin : uint
    {
        [Description("DIN1")]
        // 0x0
        DIN1 = 0,
        [Description("DIN2")]
        DIN2 = 1,
        [Description("DIN3")]
        DIN3 = 2,
        [Description("DIN4")]
        DIN4 = 3,
        [Description("DIN5")]
        DIN5 = 4,
        [Description("DIN6")]
        DIN6 = 5,
        [Description("XDIN1")]
        XDIN1 = 6,
        [Description("XDIN2")]
        XDIN2 = 7,
        [Description("XDIN3")]
        XDIN3 = 8,
        [Description("XDIN4")]
        XDIN4 = 9,
        [Description("XDIN5")]
        XDIN5 = 10,
        [Description("XDIN6")]
        XDIN6 = 11,
        [Description("XDIN7")]
        XDIN7 = 12,
        [Description("XDIN8")]
        XDIN8 = 13,
        [Description("X2DIN1")]
        X2DIN1 = 14,
        [Description("X2DIN2")]
        X2DIN2 = 15,
        [Description("X2DIN3")]
        X2DIN3 = 16,
        [Description("X2DIN4")]
        X2DIN4 = 17,
        [Description("X2DIN5")]
        X2DIN5 = 18,
        [Description("X2DIN6")]
        X2DIN6 = 19,
        [Description("X2DIN7")]
        X2DIN7 = 20,
        [Description("X2DIN8")]
        X2DIN8 = 21,
        [Description("GPIO9")]
        GPIO9 = 22,
        [Description("GPIO10")]
        GPIO10 = 23,
        [Description("GPIO11")]
        GPIO11 = 24,
        [Description("GPIO12")]
        GPIO12 = 25,
        [Description("GPIO13")]
        GPIO13 = 26,
        [Description("GPIO14")]
        GPIO14 = 27,
        [Description("GPIO15")]
        GPIO15 = 28,
        [Description("Count")]
        Count = 29,
        [Description("None")]
        // 0xff
        None = 255,
    };

    public static class DigitalInputPinExtensions
    {
        public static string ToString(this DigitalInputPin entry)
        {
            switch (entry)
            {
                case DigitalInputPin.DIN1:
                    return "DIN1";
                case DigitalInputPin.DIN2:
                    return "DIN2";
                case DigitalInputPin.DIN3:
                    return "DIN3";
                case DigitalInputPin.DIN4:
                    return "DIN4";
                case DigitalInputPin.DIN5:
                    return "DIN5";
                case DigitalInputPin.DIN6:
                    return "DIN6";
                case DigitalInputPin.XDIN1:
                    return "XDIN1";
                case DigitalInputPin.XDIN2:
                    return "XDIN2";
                case DigitalInputPin.XDIN3:
                    return "XDIN3";
                case DigitalInputPin.XDIN4:
                    return "XDIN4";
                case DigitalInputPin.XDIN5:
                    return "XDIN5";
                case DigitalInputPin.XDIN6:
                    return "XDIN6";
                case DigitalInputPin.XDIN7:
                    return "XDIN7";
                case DigitalInputPin.XDIN8:
                    return "XDIN8";
                case DigitalInputPin.X2DIN1:
                    return "X2DIN1";
                case DigitalInputPin.X2DIN2:
                    return "X2DIN2";
                case DigitalInputPin.X2DIN3:
                    return "X2DIN3";
                case DigitalInputPin.X2DIN4:
                    return "X2DIN4";
                case DigitalInputPin.X2DIN5:
                    return "X2DIN5";
                case DigitalInputPin.X2DIN6:
                    return "X2DIN6";
                case DigitalInputPin.X2DIN7:
                    return "X2DIN7";
                case DigitalInputPin.X2DIN8:
                    return "X2DIN8";
                case DigitalInputPin.GPIO9:
                    return "GPIO9";
                case DigitalInputPin.GPIO10:
                    return "GPIO10";
                case DigitalInputPin.GPIO11:
                    return "GPIO11";
                case DigitalInputPin.GPIO12:
                    return "GPIO12";
                case DigitalInputPin.GPIO13:
                    return "GPIO13";
                case DigitalInputPin.GPIO14:
                    return "GPIO14";
                case DigitalInputPin.GPIO15:
                    return "GPIO15";
                case DigitalInputPin.Count:
                    return "Count";
                case DigitalInputPin.None:
                    return "None";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Digital Output Pins available for Output Functions on the PLEv2.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    public enum DigitalOutputPin : uint
    {
        [Description("DOUT1")]
        // 0x0
        DOUT1 = 0,
        [Description("DOUT2")]
        DOUT2 = 1,
        [Description("DOUT3")]
        DOUT3 = 2,
        [Description("DOUT4")]
        DOUT4 = 3,
        [Description("DOUT5")]
        DOUT5 = 4,
        [Description("DOUT6")]
        DOUT6 = 5,
        [Description("DOUT7")]
        DOUT7 = 6,
        [Description("DOUT8")]
        DOUT8 = 7,
        [Description("XDOUT1")]
        XDOUT1 = 8,
        [Description("XDOUT2")]
        XDOUT2 = 9,
        [Description("XDOUT3")]
        XDOUT3 = 10,
        [Description("XDOUT4")]
        XDOUT4 = 11,
        [Description("XDOUT5")]
        XDOUT5 = 12,
        [Description("XDOUT6")]
        XDOUT6 = 13,
        [Description("XDOUT7")]
        XDOUT7 = 14,
        [Description("XDOUT8")]
        XDOUT8 = 15,
        [Description("X2DOUT1")]
        X2DOUT1 = 16,
        [Description("X2DOUT2")]
        X2DOUT2 = 17,
        [Description("X2DOUT3")]
        X2DOUT3 = 18,
        [Description("X2DOUT4")]
        X2DOUT4 = 19,
        [Description("X2DOUT5")]
        X2DOUT5 = 20,
        [Description("X2DOUT6")]
        X2DOUT6 = 21,
        [Description("X2DOUT7")]
        X2DOUT7 = 22,
        [Description("X2DOUT8")]
        X2DOUT8 = 23,
        [Description("Count")]
        Count = 24,
        [Description("None")]
        // 0xff
        None = 255,
    };

    public static class DigitalOutputPinExtensions
    {
        public static string ToString(this DigitalOutputPin entry)
        {
            switch (entry)
            {
                case DigitalOutputPin.DOUT1:
                    return "DOUT1";
                case DigitalOutputPin.DOUT2:
                    return "DOUT2";
                case DigitalOutputPin.DOUT3:
                    return "DOUT3";
                case DigitalOutputPin.DOUT4:
                    return "DOUT4";
                case DigitalOutputPin.DOUT5:
                    return "DOUT5";
                case DigitalOutputPin.DOUT6:
                    return "DOUT6";
                case DigitalOutputPin.DOUT7:
                    return "DOUT7";
                case DigitalOutputPin.DOUT8:
                    return "DOUT8";
                case DigitalOutputPin.XDOUT1:
                    return "XDOUT1";
                case DigitalOutputPin.XDOUT2:
                    return "XDOUT2";
                case DigitalOutputPin.XDOUT3:
                    return "XDOUT3";
                case DigitalOutputPin.XDOUT4:
                    return "XDOUT4";
                case DigitalOutputPin.XDOUT5:
                    return "XDOUT5";
                case DigitalOutputPin.XDOUT6:
                    return "XDOUT6";
                case DigitalOutputPin.XDOUT7:
                    return "XDOUT7";
                case DigitalOutputPin.XDOUT8:
                    return "XDOUT8";
                case DigitalOutputPin.X2DOUT1:
                    return "X2DOUT1";
                case DigitalOutputPin.X2DOUT2:
                    return "X2DOUT2";
                case DigitalOutputPin.X2DOUT3:
                    return "X2DOUT3";
                case DigitalOutputPin.X2DOUT4:
                    return "X2DOUT4";
                case DigitalOutputPin.X2DOUT5:
                    return "X2DOUT5";
                case DigitalOutputPin.X2DOUT6:
                    return "X2DOUT6";
                case DigitalOutputPin.X2DOUT7:
                    return "X2DOUT7";
                case DigitalOutputPin.X2DOUT8:
                    return "X2DOUT8";
                case DigitalOutputPin.Count:
                    return "Count";
                case DigitalOutputPin.None:
                    return "None";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Analog Output Pins available for Analog Output Functions on the PLEv2.
    // We don't yet make the AAC channels available as Analog Outputs, but if we did they would be added here.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    public enum AnalogOutputPin : uint
    {
        [Description("DACOUT1")]
        // 0x0
        DACOUT1 = 0,
        [Description("DACOUT2")]
        DACOUT2 = 1,
        [Description("DACOUT3")]
        DACOUT3 = 2,
        [Description("DACOUT4")]
        DACOUT4 = 3,
        [Description("DACOUT5")]
        DACOUT5 = 4,
        [Description("DACOUT6")]
        DACOUT6 = 5,
        [Description("DACOUT7")]
        DACOUT7 = 6,
        [Description("DACOUT8")]
        DACOUT8 = 7,
        [Description("DACOUT9")]
        DACOUT9 = 8,
        [Description("DACOUT10")]
        DACOUT10 = 9,
        [Description("DACOUT11")]
        DACOUT11 = 10,
        [Description("DACOUT12")]
        DACOUT12 = 11,
        [Description("Count")]
        Count = 12,
        [Description("None")]
        // 0xff
        None = 255,
    };

    public static class AnalogOutputPinExtensions
    {
        public static string ToString(this AnalogOutputPin entry)
        {
            switch (entry)
            {
                case AnalogOutputPin.DACOUT1:
                    return "DACOUT1";
                case AnalogOutputPin.DACOUT2:
                    return "DACOUT2";
                case AnalogOutputPin.DACOUT3:
                    return "DACOUT3";
                case AnalogOutputPin.DACOUT4:
                    return "DACOUT4";
                case AnalogOutputPin.DACOUT5:
                    return "DACOUT5";
                case AnalogOutputPin.DACOUT6:
                    return "DACOUT6";
                case AnalogOutputPin.DACOUT7:
                    return "DACOUT7";
                case AnalogOutputPin.DACOUT8:
                    return "DACOUT8";
                case AnalogOutputPin.DACOUT9:
                    return "DACOUT9";
                case AnalogOutputPin.DACOUT10:
                    return "DACOUT10";
                case AnalogOutputPin.DACOUT11:
                    return "DACOUT11";
                case AnalogOutputPin.DACOUT12:
                    return "DACOUT12";
                case AnalogOutputPin.Count:
                    return "Count";
                case AnalogOutputPin.None:
                    return "None";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Analog Input Pins available for Analog Output Functions on the PLEv2.
    // NOTE that the names directly match the HAL and Schematic names. THIS IS DELIBERATE!
    public enum AnalogInputPin : uint
    {
        [Description("MON_IN1")]
        // 0x0
        MON_IN1 = 0,
        [Description("MON_IN2")]
        MON_IN2 = 1,
        [Description("MON_IN3")]
        MON_IN3 = 2,
        [Description("MON_IN4")]
        MON_IN4 = 3,
        [Description("XMON_IN1")]
        XMON_IN1 = 4,
        [Description("XMON_IN2")]
        XMON_IN2 = 5,
        [Description("XMON_IN3")]
        XMON_IN3 = 6,
        [Description("XMON_IN4")]
        XMON_IN4 = 7,
        [Description("X2MON_IN1")]
        X2MON_IN1 = 8,
        [Description("X2MON_IN2")]
        X2MON_IN2 = 9,
        [Description("X2MON_IN3")]
        X2MON_IN3 = 10,
        [Description("X2MON_IN4")]
        X2MON_IN4 = 11,
        [Description("SOLENOID_CUR1")]
        SOLENOID_CUR1 = 12,
        [Description("SOLENOID_CUR2")]
        SOLENOID_CUR2 = 13,
        [Description("SOLENOID_CUR3")]
        SOLENOID_CUR3 = 14,
        [Description("SOLENOID_CUR4")]
        SOLENOID_CUR4 = 15,
        [Description("SOLENOID_CUR5")]
        SOLENOID_CUR5 = 16,
        [Description("SOLENOID_CUR6")]
        SOLENOID_CUR6 = 17,
        [Description("SOLENOID_CUR7")]
        SOLENOID_CUR7 = 18,
        [Description("SOLENOID_CUR8")]
        SOLENOID_CUR8 = 19,
        [Description("SOLENOID_CUR9")]
        SOLENOID_CUR9 = 20,
        [Description("SOLENOID_CUR10")]
        SOLENOID_CUR10 = 21,
        [Description("DIN7")]
        DIN7 = 22,
        [Description("DIN8")]
        DIN8 = 23,
        [Description("Count")]
        Count = 24,
        [Description("None")]
        // 0xff
        None = 255,
    };

    public static class AnalogInputPinExtensions
    {
        public static string ToString(this AnalogInputPin entry)
        {
            switch (entry)
            {
                case AnalogInputPin.MON_IN1:
                    return "MON_IN1";
                case AnalogInputPin.MON_IN2:
                    return "MON_IN2";
                case AnalogInputPin.MON_IN3:
                    return "MON_IN3";
                case AnalogInputPin.MON_IN4:
                    return "MON_IN4";
                case AnalogInputPin.XMON_IN1:
                    return "XMON_IN1";
                case AnalogInputPin.XMON_IN2:
                    return "XMON_IN2";
                case AnalogInputPin.XMON_IN3:
                    return "XMON_IN3";
                case AnalogInputPin.XMON_IN4:
                    return "XMON_IN4";
                case AnalogInputPin.X2MON_IN1:
                    return "X2MON_IN1";
                case AnalogInputPin.X2MON_IN2:
                    return "X2MON_IN2";
                case AnalogInputPin.X2MON_IN3:
                    return "X2MON_IN3";
                case AnalogInputPin.X2MON_IN4:
                    return "X2MON_IN4";
                case AnalogInputPin.SOLENOID_CUR1:
                    return "SOLENOID_CUR1";
                case AnalogInputPin.SOLENOID_CUR2:
                    return "SOLENOID_CUR2";
                case AnalogInputPin.SOLENOID_CUR3:
                    return "SOLENOID_CUR3";
                case AnalogInputPin.SOLENOID_CUR4:
                    return "SOLENOID_CUR4";
                case AnalogInputPin.SOLENOID_CUR5:
                    return "SOLENOID_CUR5";
                case AnalogInputPin.SOLENOID_CUR6:
                    return "SOLENOID_CUR6";
                case AnalogInputPin.SOLENOID_CUR7:
                    return "SOLENOID_CUR7";
                case AnalogInputPin.SOLENOID_CUR8:
                    return "SOLENOID_CUR8";
                case AnalogInputPin.SOLENOID_CUR9:
                    return "SOLENOID_CUR9";
                case AnalogInputPin.SOLENOID_CUR10:
                    return "SOLENOID_CUR10";
                case AnalogInputPin.DIN7:
                    return "DIN7";
                case AnalogInputPin.DIN8:
                    return "DIN8";
                case AnalogInputPin.Count:
                    return "Count";
                case AnalogInputPin.None:
                    return "None";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // UNIT NODE NUMBER
    //////////////////////////////////////////////////////////////////////////
    public class UnitNodeNumber : BaseNumericType
    {
        public enum Values : byte
        {
            // 0x0
            Zero = 0,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)2 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 2;
        public const byte _DefaultBaseValue = 7;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public UnitNodeNumber()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public UnitNodeNumber( double initialValue )
        {
            this.Value = initialValue;
        }

        public UnitNodeNumber( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)2 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 3;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                        case (byte)Values.Zero:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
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
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Zero:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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

            UnitNodeNumber t = obj as UnitNodeNumber;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( UnitNodeNumber t )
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

        public static bool IsInRange( UnitNodeNumber myUnitNodeNumber )
        {
            return ( ( _BaseMinimum <= (byte)myUnitNodeNumber.BaseValue ) &&
                     ( (byte)myUnitNodeNumber.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( UnitNodeNumber myUnitNodeNumber )
        {
            // return true for any type entries marked as valid
            switch ((byte)myUnitNodeNumber.BaseValue)
            {
            case (byte)Values.Zero:
                return true;
            default:
                break;
            }

            return UnitNodeNumber.IsInRange( myUnitNodeNumber );
        }

        public static implicit operator UnitNodeNumber( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"UnitNodeNumber instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new UnitNodeNumber();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator UnitNodeNumber( byte baseValue )
        {
            var instance = new UnitNodeNumber();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class UnitNodeNumber

    //////////////////////////////////////////////////////////////////////////
    // DD009
    //////////////////////////////////////////////////////////////////////////
    public class DD009 : BaseNumericType
    {
        /* 24-bit Parameter Group Number (PGN) expressed in binary, LSB is transmitted first */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967295;
        public const uint _DefaultBaseValue = 16777215;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DD009()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DD009( double initialValue )
        {
            this.Value = initialValue;
        }

        public DD009( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 24;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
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
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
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

            DD009 t = obj as DD009;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DD009 t )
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

        public static bool IsInRange( DD009 myDD009 )
        {
            return ( ( _BaseMinimum <= (uint)myDD009.BaseValue ) &&
                     ( (uint)myDD009.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DD009 myDD009 )
        {
            return DD009.IsInRange( myDD009 );
        }

        public static implicit operator DD009( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"DD009 instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new DD009();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator DD009( uint baseValue )
        {
            var instance = new DD009();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DD009

    //////////////////////////////////////////////////////////////////////////
    // DD128
    //////////////////////////////////////////////////////////////////////////
    public class DD128 : BaseNumericType
    {
        /* For Engines:
0 = Instance 0;          0 = Single Engine or Dual Engine Port
1 = Instance 1;          1 = Dual Engine StarBoard
(for Multiple Engines,  Instances will start
thru                            from Bow, Port (0) to Stern, Starboard (n) )

n = Instance n,  where n < 253
253 = Reserve
254 = Error;
255 = Not available */
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)252 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 252;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DD128()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DD128( double initialValue )
        {
            this.Value = initialValue;
        }

        public DD128( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)252 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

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

            DD128 t = obj as DD128;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DD128 t )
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

        public static bool IsInRange( DD128 myDD128 )
        {
            return ( ( _BaseMinimum <= (byte)myDD128.BaseValue ) &&
                     ( (byte)myDD128.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DD128 myDD128 )
        {
            return DD128.IsInRange( myDD128 );
        }

        public static implicit operator DD128( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"DD128 instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new DD128();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator DD128( byte baseValue )
        {
            var instance = new DD128();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DD128

    //////////////////////////////////////////////////////////////////////////
    // RPM
    //////////////////////////////////////////////////////////////////////////
    public class RPM : BaseNumericType
    {
        /* Rotational velocity in revolutions per minute. */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffc
            Stopped = 65532,
            // 0xfffd
            Running = 65533,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)8 ) + 0.0;
        public const double MaximumValue = ( ( (double)64255 * (double)1 ) / (double)8 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64255;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 8;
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)8 ) + 0.0;

        public override double NominalMaximum => ( ( (double)64255 * (double)1 ) / (double)8 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)8 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Stopped:
                        case (ushort)Values.Running:
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.Stopped:
            case (ushort)Values.Running:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            // return true for any type entries marked as valid
            switch ((ushort)myRPM.BaseValue)
            {
            case (ushort)Values.Stopped:
            case (ushort)Values.Running:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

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

    //////////////////////////////////////////////////////////////////////////
    // RPM, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class RPMBipolar : BaseNumericType
    {
        /* Rotational velocity in revolutions per minute. */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffc
            Stopped = 32764,
            // 0x7ffd
            Running = 32765,
        };

        public const double MinimumValue = ( ( (double)-32127 * (double)1 ) / (double)8 ) + 0.0;
        public const double MaximumValue = ( ( (double)32127 * (double)1 ) / (double)8 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32127;
        private const short _BaseMaximum = 32127;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 8;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPMBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPMBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPMBipolar( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32127 * (double)1 ) / (double)8 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32127 * (double)1 ) / (double)8 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)8 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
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
                        case (short)Values.Stopped:
                        case (short)Values.Running:
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.Stopped:
            case (short)Values.Running:
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RPMBipolar t = obj as RPMBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPMBipolar t )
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

        public static bool IsInRange( RPMBipolar myRPMBipolar )
        {
            return ( ( _BaseMinimum <= (short)myRPMBipolar.BaseValue ) &&
                     ( (short)myRPMBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPMBipolar myRPMBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myRPMBipolar.BaseValue)
            {
            case (short)Values.Stopped:
            case (short)Values.Running:
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return RPMBipolar.IsInRange( myRPMBipolar );
        }

        public static implicit operator RPMBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"RPMBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"RPMBipolar instantiated with baseValue ({baseValue}) < RPMBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new RPMBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator RPMBipolar( short baseValue )
        {
            var instance = new RPMBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPMBipolar

    //////////////////////////////////////////////////////////////////////////
    // RPM SLEW RATE
    //////////////////////////////////////////////////////////////////////////
    public class RPMSlewRate : BaseNumericType
    {
        /* Engine slew rate */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32767;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPMSlewRate()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPMSlewRate( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPMSlewRate( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " RPM/s";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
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
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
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
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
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

            RPMSlewRate t = obj as RPMSlewRate;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPMSlewRate t )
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

        public static bool IsInRange( RPMSlewRate myRPMSlewRate )
        {
            return ( ( _BaseMinimum <= (short)myRPMSlewRate.BaseValue ) &&
                     ( (short)myRPMSlewRate.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPMSlewRate myRPMSlewRate )
        {
            return RPMSlewRate.IsInRange( myRPMSlewRate );
        }

        public static implicit operator RPMSlewRate( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"RPMSlewRate instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"RPMSlewRate instantiated with baseValue ({baseValue}) < RPMSlewRate.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new RPMSlewRate();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator RPMSlewRate( short baseValue )
        {
            var instance = new RPMSlewRate();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPMSlewRate

    //////////////////////////////////////////////////////////////////////////
    // GEAR RATIO
    //////////////////////////////////////////////////////////////////////////
    public class GearRatio : BaseNumericType
    {
        /* Gearbox reduction ratio between engine and jet-shaft.
Negative values indicate a reverse gear. */
        public enum Values : short
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted = 32767,
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1000 ) + 0.0;
        public const double MaximumValue = ( ( (double)32760 * (double)1 ) / (double)1000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32760;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GearRatio()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GearRatio( double initialValue )
        {
            this.Value = initialValue;
        }

        public GearRatio( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32760 * (double)1 ) / (double)1000 ) + 0.0;

        public override string Units => " :1";

        public override double Resolution => ( (double)1 / (double)1000 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            GearRatio t = obj as GearRatio;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GearRatio t )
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

        public static bool IsInRange( GearRatio myGearRatio )
        {
            return ( ( _BaseMinimum <= (short)myGearRatio.BaseValue ) &&
                     ( (short)myGearRatio.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GearRatio myGearRatio )
        {
            // return true for any type entries marked as valid
            switch ((short)myGearRatio.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return GearRatio.IsInRange( myGearRatio );
        }

        public static implicit operator GearRatio( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"GearRatio instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"GearRatio instantiated with baseValue ({baseValue}) < GearRatio.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new GearRatio();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator GearRatio( short baseValue )
        {
            var instance = new GearRatio();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GearRatio

    //////////////////////////////////////////////////////////////////////////
    // STROKE LENGTH
    //////////////////////////////////////////////////////////////////////////
    public class StrokeLength : BaseNumericType
    {
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)65535 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65535;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public StrokeLength()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public StrokeLength( double initialValue )
        {
            this.Value = initialValue;
        }

        public StrokeLength( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65535 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " mm";

        public override double Resolution => ( (double)1 / (double)10 );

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

            StrokeLength t = obj as StrokeLength;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( StrokeLength t )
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

        public static bool IsInRange( StrokeLength myStrokeLength )
        {
            return ( ( _BaseMinimum <= (ushort)myStrokeLength.BaseValue ) &&
                     ( (ushort)myStrokeLength.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( StrokeLength myStrokeLength )
        {
            return StrokeLength.IsInRange( myStrokeLength );
        }

        public static implicit operator StrokeLength( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"StrokeLength instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new StrokeLength();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator StrokeLength( ushort baseValue )
        {
            var instance = new StrokeLength();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class StrokeLength

    //////////////////////////////////////////////////////////////////////////
    // AREA, SMALL
    //////////////////////////////////////////////////////////////////////////
    public class AreaSmall : BaseNumericType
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
        public AreaSmall()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AreaSmall( double initialValue )
        {
            this.Value = initialValue;
        }

        public AreaSmall( Values initialValue )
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

        public override string Units => " mm2";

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

            AreaSmall t = obj as AreaSmall;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AreaSmall t )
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

        public static bool IsInRange( AreaSmall myAreaSmall )
        {
            return ( ( _BaseMinimum <= (ushort)myAreaSmall.BaseValue ) &&
                     ( (ushort)myAreaSmall.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AreaSmall myAreaSmall )
        {
            return AreaSmall.IsInRange( myAreaSmall );
        }

        public static implicit operator AreaSmall( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"AreaSmall instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new AreaSmall();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator AreaSmall( ushort baseValue )
        {
            var instance = new AreaSmall();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AreaSmall

    //////////////////////////////////////////////////////////////////////////
    // FLOW RATE
    //////////////////////////////////////////////////////////////////////////
    public class FlowRate : BaseNumericType
    {
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65530 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65530;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FlowRate()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public FlowRate( double initialValue )
        {
            this.Value = initialValue;
        }

        public FlowRate( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65530 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " ml/min";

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

            FlowRate t = obj as FlowRate;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( FlowRate t )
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

        public static bool IsInRange( FlowRate myFlowRate )
        {
            return ( ( _BaseMinimum <= (ushort)myFlowRate.BaseValue ) &&
                     ( (ushort)myFlowRate.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( FlowRate myFlowRate )
        {
            return FlowRate.IsInRange( myFlowRate );
        }

        public static implicit operator FlowRate( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"FlowRate instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new FlowRate();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator FlowRate( ushort baseValue )
        {
            var instance = new FlowRate();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class FlowRate

    //////////////////////////////////////////////////////////////////////////
    // PRESSURE
    //////////////////////////////////////////////////////////////////////////
    public class Pressure : BaseNumericType
    {
        /* Pressure used for low pressure hydraulics. (Integer equivalent to kPa) */
        public enum Values : short
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted = 32767,
        };

        public const double MinimumValue = ( ( (double)-32000 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)32000 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32000;
        private const short _BaseMaximum = 32000;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Pressure()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Pressure( double initialValue )
        {
            this.Value = initialValue;
        }

        public Pressure( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32000 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32000 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " bar";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Pressure t = obj as Pressure;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Pressure t )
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

        public static bool IsInRange( Pressure myPressure )
        {
            return ( ( _BaseMinimum <= (short)myPressure.BaseValue ) &&
                     ( (short)myPressure.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Pressure myPressure )
        {
            // return true for any type entries marked as valid
            switch ((short)myPressure.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Pressure.IsInRange( myPressure );
        }

        public static implicit operator Pressure( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Pressure instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Pressure instantiated with baseValue ({baseValue}) < Pressure.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Pressure();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Pressure( short baseValue )
        {
            var instance = new Pressure();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Pressure

    //////////////////////////////////////////////////////////////////////////
    // DISPLACEMENT, LOW
    //////////////////////////////////////////////////////////////////////////
    public class DisplacementLow : BaseNumericType
    {
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65530 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65530;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DisplacementLow()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DisplacementLow( double initialValue )
        {
            this.Value = initialValue;
        }

        public DisplacementLow( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65530 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " mm";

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

            DisplacementLow t = obj as DisplacementLow;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DisplacementLow t )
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

        public static bool IsInRange( DisplacementLow myDisplacementLow )
        {
            return ( ( _BaseMinimum <= (ushort)myDisplacementLow.BaseValue ) &&
                     ( (ushort)myDisplacementLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DisplacementLow myDisplacementLow )
        {
            return DisplacementLow.IsInRange( myDisplacementLow );
        }

        public static implicit operator DisplacementLow( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"DisplacementLow instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new DisplacementLow();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator DisplacementLow( ushort baseValue )
        {
            var instance = new DisplacementLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DisplacementLow

    //////////////////////////////////////////////////////////////////////////
    // RATIO, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class RatioShort : BaseNumericType
    {
        /* A ratio used */
        public enum Values : byte
        {
            // 0x0
            Disabled = 0,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RatioShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RatioShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public RatioShort( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " :1";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                        case (byte)Values.Disabled:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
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
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Disabled:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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

            RatioShort t = obj as RatioShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RatioShort t )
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

        public static bool IsInRange( RatioShort myRatioShort )
        {
            return ( ( _BaseMinimum <= (byte)myRatioShort.BaseValue ) &&
                     ( (byte)myRatioShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RatioShort myRatioShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myRatioShort.BaseValue)
            {
            case (byte)Values.Disabled:
                return true;
            default:
                break;
            }

            return RatioShort.IsInRange( myRatioShort );
        }

        public static implicit operator RatioShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"RatioShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new RatioShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator RatioShort( byte baseValue )
        {
            var instance = new RatioShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RatioShort

    //////////////////////////////////////////////////////////////////////////
    // VOLUME
    //////////////////////////////////////////////////////////////////////////
    public class Volume : BaseNumericType
    {
        /* Volume in ml (aka cc) */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Volume()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Volume( double initialValue )
        {
            this.Value = initialValue;
        }

        public Volume( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " ml";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Volume t = obj as Volume;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Volume t )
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

        public static bool IsInRange( Volume myVolume )
        {
            return ( ( _BaseMinimum <= (ushort)myVolume.BaseValue ) &&
                     ( (ushort)myVolume.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Volume myVolume )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVolume.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Volume.IsInRange( myVolume );
        }

        public static implicit operator Volume( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Volume instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Volume();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Volume( ushort baseValue )
        {
            var instance = new Volume();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Volume

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE, LOW
    //////////////////////////////////////////////////////////////////////////
    public class TemperatureLow : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TemperatureLow()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TemperatureLow( double initialValue )
        {
            this.Value = initialValue;
        }

        public TemperatureLow( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => "°K";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TemperatureLow t = obj as TemperatureLow;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TemperatureLow t )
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

        public static bool IsInRange( TemperatureLow myTemperatureLow )
        {
            return ( ( _BaseMinimum <= (ushort)myTemperatureLow.BaseValue ) &&
                     ( (ushort)myTemperatureLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TemperatureLow myTemperatureLow )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myTemperatureLow.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TemperatureLow.IsInRange( myTemperatureLow );
        }

        public static implicit operator TemperatureLow( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"TemperatureLow instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new TemperatureLow();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator TemperatureLow( ushort baseValue )
        {
            var instance = new TemperatureLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TemperatureLow

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, BIPOLAR, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class CurrentBipolarShort : BaseNumericType
    {
        /* Bipolar (+/-) DC current */
        public enum Values : sbyte
        {
            // 0x7e
            Error = 126,
            // 0x7f
            NotFitted = 127,
        };

        public const double MinimumValue = ( ( (double)-128 * (double)1 ) / (double)20 ) + 0.0;
        public const double MaximumValue = ( ( (double)124 * (double)1 ) / (double)20 ) + 0.0;

        private const int _BaseOffset = 0;
        private const sbyte _BaseMinimum = -128;
        private const sbyte _BaseMaximum = 124;
        private const sbyte _DefaultBaseValue = (sbyte)Values.NotFitted;

        private const long _ScaleMultiplier = 20;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentBipolarShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentBipolarShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentBipolarShort( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-128 * (double)1 ) / (double)20 ) + 0.0;

        public override double NominalMaximum => ( ( (double)124 * (double)1 ) / (double)20 ) + 0.0;

        public override string Units => " A";

        public override double Resolution => ( (double)1 / (double)20 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                sbyte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (sbyte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (sbyte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (sbyte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (sbyte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                sbyte baseValue = (sbyte)value;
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
                        case (sbyte)Values.Error:
                        case (sbyte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (sbyte)this.BaseValue ) &&
                     ( (sbyte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (sbyte)this.BaseValue )
            {
            case (sbyte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            CurrentBipolarShort t = obj as CurrentBipolarShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentBipolarShort t )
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

        public static bool IsInRange( CurrentBipolarShort myCurrentBipolarShort )
        {
            return ( ( _BaseMinimum <= (sbyte)myCurrentBipolarShort.BaseValue ) &&
                     ( (sbyte)myCurrentBipolarShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentBipolarShort myCurrentBipolarShort )
        {
            // return true for any type entries marked as valid
            switch ((sbyte)myCurrentBipolarShort.BaseValue)
            {
            case (sbyte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return CurrentBipolarShort.IsInRange( myCurrentBipolarShort );
        }

        public static implicit operator CurrentBipolarShort( Int64 baseValue )
        {
            if ( baseValue > sbyte.MaxValue )
            {
                throw new InvalidCastException( $"CurrentBipolarShort instantiated with baseValue ({baseValue}) > sbyte.MaxValue ({sbyte.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"CurrentBipolarShort instantiated with baseValue ({baseValue}) < CurrentBipolarShort.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new CurrentBipolarShort();
                instance.BaseValue = (sbyte)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentBipolarShort( sbyte baseValue )
        {
            var instance = new CurrentBipolarShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentBipolarShort

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, 4 TO 20 MA, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class Current4to20mAShort : BaseNumericType
    {
        /* Current in 4 to 20mA control loops */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)253 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 253;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Current4to20mAShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Current4to20mAShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public Current4to20mAShort( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)253 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " mA";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Current4to20mAShort t = obj as Current4to20mAShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Current4to20mAShort t )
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

        public static bool IsInRange( Current4to20mAShort myCurrent4to20mAShort )
        {
            return ( ( _BaseMinimum <= (byte)myCurrent4to20mAShort.BaseValue ) &&
                     ( (byte)myCurrent4to20mAShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Current4to20mAShort myCurrent4to20mAShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myCurrent4to20mAShort.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Current4to20mAShort.IsInRange( myCurrent4to20mAShort );
        }

        public static implicit operator Current4to20mAShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Current4to20mAShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Current4to20mAShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Current4to20mAShort( byte baseValue )
        {
            var instance = new Current4to20mAShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Current4to20mAShort

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class VoltageShort : BaseNumericType
    {
        /* DC voltage */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)4 ) + 0.0;
        public const double MaximumValue = ( ( (double)63 * (double)1 ) / (double)4 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 63;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 4;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageShort( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)4 ) + 0.0;

        public override double NominalMaximum => ( ( (double)63 * (double)1 ) / (double)4 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)4 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VoltageShort t = obj as VoltageShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageShort t )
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

        public static bool IsInRange( VoltageShort myVoltageShort )
        {
            return ( ( _BaseMinimum <= (byte)myVoltageShort.BaseValue ) &&
                     ( (byte)myVoltageShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageShort myVoltageShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myVoltageShort.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return VoltageShort.IsInRange( myVoltageShort );
        }

        public static implicit operator VoltageShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"VoltageShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new VoltageShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageShort( byte baseValue )
        {
            var instance = new VoltageShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageShort

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, LOW, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class VoltageLowShort : BaseNumericType
    {
        /* DC voltage */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)40 ) + 0.0;
        public const double MaximumValue = ( ( (double)252 * (double)1 ) / (double)40 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 252;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 40;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageLowShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageLowShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageLowShort( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)40 ) + 0.0;

        public override double NominalMaximum => ( ( (double)252 * (double)1 ) / (double)40 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)40 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VoltageLowShort t = obj as VoltageLowShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageLowShort t )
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

        public static bool IsInRange( VoltageLowShort myVoltageLowShort )
        {
            return ( ( _BaseMinimum <= (byte)myVoltageLowShort.BaseValue ) &&
                     ( (byte)myVoltageLowShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageLowShort myVoltageLowShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myVoltageLowShort.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return VoltageLowShort.IsInRange( myVoltageLowShort );
        }

        public static implicit operator VoltageLowShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"VoltageLowShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new VoltageLowShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageLowShort( byte baseValue )
        {
            var instance = new VoltageLowShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageLowShort

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, LOW
    //////////////////////////////////////////////////////////////////////////
    public class VoltageLow : BaseNumericType
    {
        /* DC voltage */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)65000 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageLow()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageLow( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageLow( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65000 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)10000 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VoltageLow t = obj as VoltageLow;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageLow t )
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

        public static bool IsInRange( VoltageLow myVoltageLow )
        {
            return ( ( _BaseMinimum <= (ushort)myVoltageLow.BaseValue ) &&
                     ( (ushort)myVoltageLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageLow myVoltageLow )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVoltageLow.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return VoltageLow.IsInRange( myVoltageLow );
        }

        public static implicit operator VoltageLow( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"VoltageLow instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new VoltageLow();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageLow( ushort baseValue )
        {
            var instance = new VoltageLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageLow

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, FINE
    //////////////////////////////////////////////////////////////////////////
    public class PercentageFine : BaseNumericType
    {
        /* Percentage (0 to 100 in 1/100ths of a percent) */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)10000 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 10000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageFine()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageFine( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageFine( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)10000 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageFine t = obj as PercentageFine;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageFine t )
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

        public static bool IsInRange( PercentageFine myPercentageFine )
        {
            return ( ( _BaseMinimum <= (ushort)myPercentageFine.BaseValue ) &&
                     ( (ushort)myPercentageFine.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageFine myPercentageFine )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPercentageFine.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageFine.IsInRange( myPercentageFine );
        }

        public static implicit operator PercentageFine( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PercentageFine instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PercentageFine();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageFine( ushort baseValue )
        {
            var instance = new PercentageFine();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageFine

    //////////////////////////////////////////////////////////////////////////
    // TORQUE, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class TorqueBipolar : BaseNumericType
    {
        /* Power from -32500 to 32500 Newton-metres (+/-32.5kN m) with 1N m resolution. */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)-32500 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32500 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32500;
        private const short _BaseMaximum = 32500;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TorqueBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TorqueBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public TorqueBipolar( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32500 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32500 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " N m";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TorqueBipolar t = obj as TorqueBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TorqueBipolar t )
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

        public static bool IsInRange( TorqueBipolar myTorqueBipolar )
        {
            return ( ( _BaseMinimum <= (short)myTorqueBipolar.BaseValue ) &&
                     ( (short)myTorqueBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TorqueBipolar myTorqueBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myTorqueBipolar.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TorqueBipolar.IsInRange( myTorqueBipolar );
        }

        public static implicit operator TorqueBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"TorqueBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"TorqueBipolar instantiated with baseValue ({baseValue}) < TorqueBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new TorqueBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator TorqueBipolar( short baseValue )
        {
            var instance = new TorqueBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TorqueBipolar

    //////////////////////////////////////////////////////////////////////////
    // POWER, BIPOLAR, VERY HIGH
    //////////////////////////////////////////////////////////////////////////
    public class PowerBipolarVeryHigh : BaseNumericType
    {
        /* Power from -3,250,000 to 3,250,000 Watts (+/-3.25 MW) with 100 W (0.1kW) resolution. */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)-32500 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32500 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32500;
        private const short _BaseMaximum = 32500;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerBipolarVeryHigh()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerBipolarVeryHigh( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerBipolarVeryHigh( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32500 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32500 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " W";

        public override double Resolution => ( (double)100 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PowerBipolarVeryHigh t = obj as PowerBipolarVeryHigh;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerBipolarVeryHigh t )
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

        public static bool IsInRange( PowerBipolarVeryHigh myPowerBipolarVeryHigh )
        {
            return ( ( _BaseMinimum <= (short)myPowerBipolarVeryHigh.BaseValue ) &&
                     ( (short)myPowerBipolarVeryHigh.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerBipolarVeryHigh myPowerBipolarVeryHigh )
        {
            // return true for any type entries marked as valid
            switch ((short)myPowerBipolarVeryHigh.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PowerBipolarVeryHigh.IsInRange( myPowerBipolarVeryHigh );
        }

        public static implicit operator PowerBipolarVeryHigh( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"PowerBipolarVeryHigh instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"PowerBipolarVeryHigh instantiated with baseValue ({baseValue}) < PowerBipolarVeryHigh.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new PowerBipolarVeryHigh();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerBipolarVeryHigh( short baseValue )
        {
            var instance = new PowerBipolarVeryHigh();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerBipolarVeryHigh

    //////////////////////////////////////////////////////////////////////////
    // POWER, TREMENDOUSLY HIGH, LONG
    //////////////////////////////////////////////////////////////////////////
    public class PowerTremendouslyHighLong : BaseNumericType
    {
        /* Power from 0 to 42,000,000,000.00 Watts (42 TW) with 10 W (0.01 kW) resolution.
An HJ212 has an impeller rating of 1.86 kW.
An HT1000 has an impeller rating of 10.5 MW */
        public enum Values : uint
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        public const double MinimumValue = ( ( (double)0 * (double)10 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4200000000 * (double)10 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4200000000;
        private const uint _DefaultBaseValue = (uint)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 10;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerTremendouslyHighLong()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerTremendouslyHighLong( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerTremendouslyHighLong( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)10 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4200000000 * (double)10 ) / (double)1 ) + 0.0;

        public override string Units => " W";

        public override double Resolution => ( (double)10 / (double)1 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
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
                        case (uint)Values.Error:
                        case (uint)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PowerTremendouslyHighLong t = obj as PowerTremendouslyHighLong;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerTremendouslyHighLong t )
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

        public static bool IsInRange( PowerTremendouslyHighLong myPowerTremendouslyHighLong )
        {
            return ( ( _BaseMinimum <= (uint)myPowerTremendouslyHighLong.BaseValue ) &&
                     ( (uint)myPowerTremendouslyHighLong.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerTremendouslyHighLong myPowerTremendouslyHighLong )
        {
            // return true for any type entries marked as valid
            switch ((uint)myPowerTremendouslyHighLong.BaseValue)
            {
            case (uint)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PowerTremendouslyHighLong.IsInRange( myPowerTremendouslyHighLong );
        }

        public static implicit operator PowerTremendouslyHighLong( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"PowerTremendouslyHighLong instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new PowerTremendouslyHighLong();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerTremendouslyHighLong( uint baseValue )
        {
            var instance = new PowerTremendouslyHighLong();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerTremendouslyHighLong


// Structs


    // Type Metadata:
    public static class ThrottleDemandTypeMetadata
    {
        public const uint Width = 4;
    }

    public static class AxisLoadingTypeMetadata
    {
        public const uint Width = 4;
    }

    public static class GearboxFeedbackOverrideMetadata
    {
        public const uint Width = 4;
    }

    public static class PositionFeedbackOverrideMetadata
    {
        public const uint Width = 8;
    }

    public static class FluidLevelSelectMetadata
    {
        public const uint Width = 4;
    }

    public static class HydraulicFluidPressureSelectMetadata
    {
        public const uint Width = 4;
    }

    public static class FluidTemperatureSelectMetadata
    {
        public const uint Width = 4;
    }

    public static class RPMSensorSelectMetadata
    {
        public const uint Width = 4;
    }

    public static class FluidPressureSelectMetadata
    {
        public const uint Width = 4;
    }

    public static class AxisIDMetadata
    {
        public const uint Width = 8;
    }

    public static class FlashTypeMetadata
    {
        public const uint Width = 4;
    }

    public static class TransmissionGearMetadata
    {
        public const uint Width = 4;
    }

    public static class UnitTypeMetadata
    {
        public const uint Width = 8;
    }

    public static class NodeTypeMetadata
    {
        public const uint Width = 8;
    }

    public static class GroupIDMetadata
    {
        public const uint Width = 4;
    }

    public static class SystemRoleMetadata
    {
        public const uint Width = 8;
    }

    public static class JetSetBitsMetadata
    {
        public const uint Width = 8;
    }

    public static class ModeMetadata
    {
        public const uint Width = 4;
    }

    public static class ElectricMachineControlModeMetadata
    {
        public const uint Width = 3;
    }

    public static class InputShaftDeviceMetadata
    {
        public const uint Width = 8;
    }

    public static class AuxiliaryDeviceMetadata
    {
        public const uint Width = 8;
    }

    public static class DD176Metadata
    {
        public const uint Width = 8;
    }

    public static class ShaftBrakeStateOverrideMetadata
    {
        public const uint Width = 3;
    }

    public static class OutputFunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class InputFunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class AnalogOutputFunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class AnalogInputFunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class DigitalInputPinMetadata
    {
        public const uint Width = 8;
    }

    public static class DigitalOutputPinMetadata
    {
        public const uint Width = 8;
    }

    public static class AnalogOutputPinMetadata
    {
        public const uint Width = 8;
    }

    public static class AnalogInputPinMetadata
    {
        public const uint Width = 8;
    }

    public static class UnitNodeNumberMetadata
    {
        public const uint Width = 3;
    }

    public static class DD009Metadata
    {
        public const uint Width = 24;
    }

    public static class DD128Metadata
    {
        public const uint Width = 8;
    }

    public static class RPMMetadata
    {
        public const uint Width = 16;
    }

    public static class RPMBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class RPMSlewRateMetadata
    {
        public const uint Width = 16;
    }

    public static class GearRatioMetadata
    {
        public const uint Width = 16;
    }

    public static class StrokeLengthMetadata
    {
        public const uint Width = 16;
    }

    public static class AreaSmallMetadata
    {
        public const uint Width = 16;
    }

    public static class FlowRateMetadata
    {
        public const uint Width = 16;
    }

    public static class PressureMetadata
    {
        public const uint Width = 16;
    }

    public static class DisplacementLowMetadata
    {
        public const uint Width = 16;
    }

    public static class RatioShortMetadata
    {
        public const uint Width = 8;
    }

    public static class VolumeMetadata
    {
        public const uint Width = 16;
    }

    public static class TemperatureLowMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentBipolarShortMetadata
    {
        public const uint Width = 8;
    }

    public static class Current4to20mAShortMetadata
    {
        public const uint Width = 8;
    }

    public static class VoltageShortMetadata
    {
        public const uint Width = 8;
    }

    public static class VoltageLowShortMetadata
    {
        public const uint Width = 8;
    }

    public static class VoltageLowMetadata
    {
        public const uint Width = 16;
    }

    public static class PercentageFineMetadata
    {
        public const uint Width = 16;
    }

    public static class TorqueBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerBipolarVeryHighMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerTremendouslyHighLongMetadata
    {
        public const uint Width = 32;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class PLETypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.PLETypes.ThrottleDemandType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.ThrottleDemandType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.ThrottleDemandType)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AxisLoadingType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AxisLoadingType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.AxisLoadingType)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.GearboxFeedbackOverride value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.GearboxFeedbackOverride value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.GearboxFeedbackOverride)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.PositionFeedbackOverride value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.PositionFeedbackOverride value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.PositionFeedbackOverride)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.FluidLevelSelect value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.FluidLevelSelect value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.FluidLevelSelect)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.HydraulicFluidPressureSelect value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.HydraulicFluidPressureSelect value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.HydraulicFluidPressureSelect)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.FluidTemperatureSelect value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.FluidTemperatureSelect value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.FluidTemperatureSelect)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.RPMSensorSelect value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.RPMSensorSelect value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.RPMSensorSelect)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.FluidPressureSelect value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.FluidPressureSelect value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.FluidPressureSelect)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AxisID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AxisID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.AxisID)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.FlashType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.FlashType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.FlashType)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.TransmissionGear value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.TransmissionGear value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.TransmissionGear)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.UnitType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.UnitType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.UnitType)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.NodeType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.NodeType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.NodeType)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.GroupID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.GroupID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.GroupID)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.SystemRole value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.SystemRole value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.SystemRole)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.JetSetBits value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.JetSetBits value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.JetSetBits)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.Mode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.Mode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.PLETypes.Mode)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.ElectricMachineControlMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.ElectricMachineControlMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.PLETypes.ElectricMachineControlMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.InputShaftDevice value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.InputShaftDevice value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.InputShaftDevice)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AuxiliaryDevice value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AuxiliaryDevice value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.AuxiliaryDevice)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.DD176 value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.DD176 value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.DD176)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.ShaftBrakeStateOverride value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.ShaftBrakeStateOverride value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.PLETypes.ShaftBrakeStateOverride)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.OutputFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.OutputFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.OutputFunction)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.InputFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.InputFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.InputFunction)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AnalogOutputFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AnalogOutputFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.AnalogOutputFunction)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AnalogInputFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AnalogInputFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.AnalogInputFunction)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.DigitalInputPin value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.DigitalInputPin value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.DigitalInputPin)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.DigitalOutputPin value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.DigitalOutputPin value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.DigitalOutputPin)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AnalogOutputPin value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AnalogOutputPin value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.AnalogOutputPin)( newValue );
        }

        public static void PackInto( this HamJet.Types.PLETypes.AnalogInputPin value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.PLETypes.AnalogInputPin value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.PLETypes.AnalogInputPin)( newValue );
        }

     }
}

