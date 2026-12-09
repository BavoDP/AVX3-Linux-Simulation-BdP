/// Protocol level NMEA2000Types formats definition, version 2.101,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/NMEA2000Types/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.NMEA2000Types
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

            if ( value is HamJet.Types.NMEA2000Types.GenericStatusPair myGenericStatusPair )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myGenericStatusPair );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ModeData myModeData )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myModeData );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement myErrorCodesAcknowledgement )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myErrorCodesAcknowledgement );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ModeGNSS myModeGNSS )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myModeGNSS );
            }
            else if ( value is HamJet.Types.NMEA2000Types.TimeSource myTimeSource )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myTimeSource );
            }
            else if ( value is HamJet.Types.NMEA2000Types.QualityGNSS myQualityGNSS )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myQualityGNSS );
            }
            else if ( value is HamJet.Types.NMEA2000Types.DirectionReference myDirectionReference )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myDirectionReference );
            }
            else if ( value is HamJet.Types.NMEA2000Types.CalculationType myCalculationType )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myCalculationType );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement myErrorCodesTransmitIntervalAcknowledgement )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myErrorCodesTransmitIntervalAcknowledgement );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement myErrorCodesCommandAcknowledgement )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myErrorCodesCommandAcknowledgement );
            }
            else if ( value is HamJet.Types.NMEA2000Types.GroupFunction myGroupFunction )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myGroupFunction );
            }
            else if ( value is HamJet.Types.NMEA2000Types.PrioritySet myPrioritySet )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myPrioritySet );
            }
            else if ( value is HamJet.Types.NMEA2000Types.TypeOfSystem myTypeOfSystem )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myTypeOfSystem );
            }
            else if ( value is HamJet.Types.NMEA2000Types.GNSSIntegrity myGNSSIntegrity )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myGNSSIntegrity );
            }
            else if ( value is HamJet.Types.NMEA2000Types.NMEACertificationLevel myNMEACertificationLevel )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myNMEACertificationLevel );
            }
            else if ( value is HamJet.Types.NMEA2000Types.CANState myCANState )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myCANState );
            }
            else if ( value is HamJet.Types.NMEA2000Types.DeviceStatus myDeviceStatus )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myDeviceStatus );
            }
            else if ( value is HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode myTransmittedPGNGroupFunctionCode )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myTransmittedPGNGroupFunctionCode );
            }
            else if ( value is HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID myEngineDiscreteWarningStatus1FlagID )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myEngineDiscreteWarningStatus1FlagID );
            }
            else if ( value is HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID myEngineDiscreteWarningStatus2FlagID )
            {
                isValid = HamJet.Types.NMEA2000Types.TypeHelpers.IsValid( myEngineDiscreteWarningStatus2FlagID );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.NMEA2000Types.GenericStatusPair myGenericStatusPair )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myGenericStatusPair );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ModeData myModeData )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myModeData );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement myErrorCodesAcknowledgement )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myErrorCodesAcknowledgement );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ModeGNSS myModeGNSS )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myModeGNSS );
            }
            else if ( value is HamJet.Types.NMEA2000Types.TimeSource myTimeSource )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myTimeSource );
            }
            else if ( value is HamJet.Types.NMEA2000Types.QualityGNSS myQualityGNSS )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myQualityGNSS );
            }
            else if ( value is HamJet.Types.NMEA2000Types.DirectionReference myDirectionReference )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myDirectionReference );
            }
            else if ( value is HamJet.Types.NMEA2000Types.CalculationType myCalculationType )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myCalculationType );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement myErrorCodesTransmitIntervalAcknowledgement )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myErrorCodesTransmitIntervalAcknowledgement );
            }
            else if ( value is HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement myErrorCodesCommandAcknowledgement )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myErrorCodesCommandAcknowledgement );
            }
            else if ( value is HamJet.Types.NMEA2000Types.GroupFunction myGroupFunction )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myGroupFunction );
            }
            else if ( value is HamJet.Types.NMEA2000Types.PrioritySet myPrioritySet )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myPrioritySet );
            }
            else if ( value is HamJet.Types.NMEA2000Types.TypeOfSystem myTypeOfSystem )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myTypeOfSystem );
            }
            else if ( value is HamJet.Types.NMEA2000Types.GNSSIntegrity myGNSSIntegrity )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myGNSSIntegrity );
            }
            else if ( value is HamJet.Types.NMEA2000Types.NMEACertificationLevel myNMEACertificationLevel )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myNMEACertificationLevel );
            }
            else if ( value is HamJet.Types.NMEA2000Types.CANState myCANState )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myCANState );
            }
            else if ( value is HamJet.Types.NMEA2000Types.DeviceStatus myDeviceStatus )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myDeviceStatus );
            }
            else if ( value is HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode myTransmittedPGNGroupFunctionCode )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myTransmittedPGNGroupFunctionCode );
            }
            else if ( value is HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID myEngineDiscreteWarningStatus1FlagID )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myEngineDiscreteWarningStatus1FlagID );
            }
            else if ( value is HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID myEngineDiscreteWarningStatus2FlagID )
            {
                isInRange = HamJet.Types.NMEA2000Types.TypeHelpers.IsInRange( myEngineDiscreteWarningStatus2FlagID );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.NMEA2000Types.GenericStatusPair myGenericStatusPair )
        {
            switch ( myGenericStatusPair )
            {
                case GenericStatusPair.No:
                case GenericStatusPair.Yes:
                case GenericStatusPair.Error:
                case GenericStatusPair.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.GenericStatusPair myGenericStatusPair )
        {
            switch ( myGenericStatusPair )
            {
                case GenericStatusPair.No:
                case GenericStatusPair.Yes:
                case GenericStatusPair.Error:
                case GenericStatusPair.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.ModeData myModeData )
        {
            switch ( myModeData )
            {
                case ModeData.AutonomousMode:
                case ModeData.DifferentialEnhancedMode:
                case ModeData.EstimatedMode:
                case ModeData.SimulatorMode:
                case ModeData.ManualMode:
                case ModeData.Error:
                case ModeData.DataNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.ModeData myModeData )
        {
            switch ( myModeData )
            {
                case ModeData.AutonomousMode:
                case ModeData.DifferentialEnhancedMode:
                case ModeData.EstimatedMode:
                case ModeData.SimulatorMode:
                case ModeData.ManualMode:
                case ModeData.Error:
                case ModeData.DataNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement myErrorCodesAcknowledgement )
        {
            switch ( myErrorCodesAcknowledgement )
            {
                case ErrorCodesAcknowledgement.NoErrorAckOK:
                case ErrorCodesAcknowledgement.NotSupported:
                case ErrorCodesAcknowledgement.CurrentlyUnavailable:
                case ErrorCodesAcknowledgement.AccessDenied:
                case ErrorCodesAcknowledgement.RequestOrCommandNotSupported:
                case ErrorCodesAcknowledgement.HJErrorInvalidParameter:
                case ErrorCodesAcknowledgement.HJErrorIncompleteParameters:
                case ErrorCodesAcknowledgement.HJErrorUnknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement myErrorCodesAcknowledgement )
        {
            switch ( myErrorCodesAcknowledgement )
            {
                case ErrorCodesAcknowledgement.NoErrorAckOK:
                case ErrorCodesAcknowledgement.NotSupported:
                case ErrorCodesAcknowledgement.CurrentlyUnavailable:
                case ErrorCodesAcknowledgement.AccessDenied:
                case ErrorCodesAcknowledgement.RequestOrCommandNotSupported:
                case ErrorCodesAcknowledgement.HJErrorInvalidParameter:
                case ErrorCodesAcknowledgement.HJErrorIncompleteParameters:
                case ErrorCodesAcknowledgement.HJErrorUnknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.ModeGNSS myModeGNSS )
        {
            switch ( myModeGNSS )
            {
                case ModeGNSS._1D:
                case ModeGNSS._2D:
                case ModeGNSS._3D:
                case ModeGNSS.Auto:
                case ModeGNSS.Reserved0:
                case ModeGNSS.Reserved1:
                case ModeGNSS.Error:
                case ModeGNSS.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.ModeGNSS myModeGNSS )
        {
            switch ( myModeGNSS )
            {
                case ModeGNSS._1D:
                case ModeGNSS._2D:
                case ModeGNSS._3D:
                case ModeGNSS.Auto:
                case ModeGNSS.Reserved0:
                case ModeGNSS.Reserved1:
                case ModeGNSS.Error:
                case ModeGNSS.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.TimeSource myTimeSource )
        {
            switch ( myTimeSource )
            {
                case TimeSource.GPS:
                case TimeSource.GLONASS:
                case TimeSource.WWVorequivalentRadioStationTimeSync:
                case TimeSource.LocalCesiumClock:
                case TimeSource.LocalRubidiumClock:
                case TimeSource.LocalCrystalClock:
                case TimeSource.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.TimeSource myTimeSource )
        {
            switch ( myTimeSource )
            {
                case TimeSource.GPS:
                case TimeSource.GLONASS:
                case TimeSource.WWVorequivalentRadioStationTimeSync:
                case TimeSource.LocalCesiumClock:
                case TimeSource.LocalRubidiumClock:
                case TimeSource.LocalCrystalClock:
                case TimeSource.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.QualityGNSS myQualityGNSS )
        {
            switch ( myQualityGNSS )
            {
                case QualityGNSS.NoGPS:
                case QualityGNSS.GNSSFix:
                case QualityGNSS.DGNSSFix:
                case QualityGNSS.PreciseGNSS:
                case QualityGNSS.RTKFixedInteger:
                case QualityGNSS.RTKFloat:
                case QualityGNSS.EstimatedDRMode:
                case QualityGNSS.ManualInput:
                case QualityGNSS.SimulateMode:
                case QualityGNSS.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.QualityGNSS myQualityGNSS )
        {
            switch ( myQualityGNSS )
            {
                case QualityGNSS.NoGPS:
                case QualityGNSS.GNSSFix:
                case QualityGNSS.DGNSSFix:
                case QualityGNSS.PreciseGNSS:
                case QualityGNSS.RTKFixedInteger:
                case QualityGNSS.RTKFloat:
                case QualityGNSS.EstimatedDRMode:
                case QualityGNSS.ManualInput:
                case QualityGNSS.SimulateMode:
                case QualityGNSS.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.DirectionReference myDirectionReference )
        {
            switch ( myDirectionReference )
            {
                case DirectionReference.TrueNorth:
                case DirectionReference.Magnetic:
                case DirectionReference.Error:
                case DirectionReference.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.DirectionReference myDirectionReference )
        {
            switch ( myDirectionReference )
            {
                case DirectionReference.TrueNorth:
                case DirectionReference.Magnetic:
                case DirectionReference.Error:
                case DirectionReference.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.CalculationType myCalculationType )
        {
            switch ( myCalculationType )
            {
                case CalculationType.GreatCircleCalculations:
                case CalculationType.RhumbLineCalculations:
                case CalculationType.Error:
                case CalculationType.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.CalculationType myCalculationType )
        {
            switch ( myCalculationType )
            {
                case CalculationType.GreatCircleCalculations:
                case CalculationType.RhumbLineCalculations:
                case CalculationType.Error:
                case CalculationType.Null:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement myErrorCodesTransmitIntervalAcknowledgement )
        {
            switch ( myErrorCodesTransmitIntervalAcknowledgement )
            {
                case ErrorCodesTransmitIntervalAcknowledgement.NoErrorAckOK:
                case ErrorCodesTransmitIntervalAcknowledgement.NotSupported:
                case ErrorCodesTransmitIntervalAcknowledgement.IntervalTooSmall:
                case ErrorCodesTransmitIntervalAcknowledgement.AccessDenied:
                case ErrorCodesTransmitIntervalAcknowledgement.RequestOrCommandNotSupported:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement myErrorCodesTransmitIntervalAcknowledgement )
        {
            switch ( myErrorCodesTransmitIntervalAcknowledgement )
            {
                case ErrorCodesTransmitIntervalAcknowledgement.NoErrorAckOK:
                case ErrorCodesTransmitIntervalAcknowledgement.NotSupported:
                case ErrorCodesTransmitIntervalAcknowledgement.IntervalTooSmall:
                case ErrorCodesTransmitIntervalAcknowledgement.AccessDenied:
                case ErrorCodesTransmitIntervalAcknowledgement.RequestOrCommandNotSupported:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement myErrorCodesCommandAcknowledgement )
        {
            switch ( myErrorCodesCommandAcknowledgement )
            {
                case ErrorCodesCommandAcknowledgement.NoErrorAckOK:
                case ErrorCodesCommandAcknowledgement.InvalidField:
                case ErrorCodesCommandAcknowledgement.CurrentlyUnavailable:
                case ErrorCodesCommandAcknowledgement.OutOfRange:
                case ErrorCodesCommandAcknowledgement.AccessDenied:
                case ErrorCodesCommandAcknowledgement.RequestOrCommandNotSupported:
                case ErrorCodesCommandAcknowledgement.ReadOrWriteNotSupported:
                case ErrorCodesCommandAcknowledgement.HJErrorUnknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement myErrorCodesCommandAcknowledgement )
        {
            switch ( myErrorCodesCommandAcknowledgement )
            {
                case ErrorCodesCommandAcknowledgement.NoErrorAckOK:
                case ErrorCodesCommandAcknowledgement.InvalidField:
                case ErrorCodesCommandAcknowledgement.CurrentlyUnavailable:
                case ErrorCodesCommandAcknowledgement.OutOfRange:
                case ErrorCodesCommandAcknowledgement.AccessDenied:
                case ErrorCodesCommandAcknowledgement.RequestOrCommandNotSupported:
                case ErrorCodesCommandAcknowledgement.ReadOrWriteNotSupported:
                case ErrorCodesCommandAcknowledgement.HJErrorUnknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.GroupFunction myGroupFunction )
        {
            switch ( myGroupFunction )
            {
                case GroupFunction.RequestMessage:
                case GroupFunction.CommandMessage:
                case GroupFunction.AcknowledgeMessage:
                case GroupFunction.ReadFields:
                case GroupFunction.ReadFieldsReply:
                case GroupFunction.WriteFields:
                case GroupFunction.WriteFieldsReply:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.GroupFunction myGroupFunction )
        {
            switch ( myGroupFunction )
            {
                case GroupFunction.RequestMessage:
                case GroupFunction.CommandMessage:
                case GroupFunction.AcknowledgeMessage:
                case GroupFunction.ReadFields:
                case GroupFunction.ReadFieldsReply:
                case GroupFunction.WriteFields:
                case GroupFunction.WriteFieldsReply:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.PrioritySet myPrioritySet )
        {
            switch ( myPrioritySet )
            {
                case PrioritySet.DoNotChangePriority:
                case PrioritySet.ReturnPriorityToDefault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.PrioritySet myPrioritySet )
        {
            switch ( myPrioritySet )
            {
                case PrioritySet.DoNotChangePriority:
                case PrioritySet.ReturnPriorityToDefault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.TypeOfSystem myTypeOfSystem )
        {
            switch ( myTypeOfSystem )
            {
                case TypeOfSystem.GPS:
                case TypeOfSystem.GLONASS:
                case TypeOfSystem.GPSandGLONASS:
                case TypeOfSystem.GPSandSBASWAAS:
                case TypeOfSystem.GPSandSBASandGLONASS:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.TypeOfSystem myTypeOfSystem )
        {
            switch ( myTypeOfSystem )
            {
                case TypeOfSystem.GPS:
                case TypeOfSystem.GLONASS:
                case TypeOfSystem.GPSandGLONASS:
                case TypeOfSystem.GPSandSBASWAAS:
                case TypeOfSystem.GPSandSBASandGLONASS:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.GNSSIntegrity myGNSSIntegrity )
        {
            switch ( myGNSSIntegrity )
            {
                case GNSSIntegrity.NoIntegrityChecking:
                case GNSSIntegrity.Safe:
                case GNSSIntegrity.Caution:
                case GNSSIntegrity.Unsafe:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.GNSSIntegrity myGNSSIntegrity )
        {
            switch ( myGNSSIntegrity )
            {
                case GNSSIntegrity.NoIntegrityChecking:
                case GNSSIntegrity.Safe:
                case GNSSIntegrity.Caution:
                case GNSSIntegrity.Unsafe:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.NMEACertificationLevel myNMEACertificationLevel )
        {
            switch ( myNMEACertificationLevel )
            {
                case NMEACertificationLevel.LevelA:
                case NMEACertificationLevel.LevelB:
                case NMEACertificationLevel.NotApplicable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.NMEACertificationLevel myNMEACertificationLevel )
        {
            switch ( myNMEACertificationLevel )
            {
                case NMEACertificationLevel.LevelA:
                case NMEACertificationLevel.LevelB:
                case NMEACertificationLevel.NotApplicable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.CANState myCANState )
        {
            switch ( myCANState )
            {
                case CANState.ErrorActive:
                case CANState.ErrorPassive:
                case CANState.BusOff:
                case CANState.NotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.CANState myCANState )
        {
            switch ( myCANState )
            {
                case CANState.ErrorActive:
                case CANState.ErrorPassive:
                case CANState.BusOff:
                case CANState.NotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.DeviceStatus myDeviceStatus )
        {
            switch ( myDeviceStatus )
            {
                case DeviceStatus.Operational:
                case DeviceStatus.Fault:
                case DeviceStatus.Reserved:
                case DeviceStatus.NotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.DeviceStatus myDeviceStatus )
        {
            switch ( myDeviceStatus )
            {
                case DeviceStatus.Operational:
                case DeviceStatus.Fault:
                case DeviceStatus.Reserved:
                case DeviceStatus.NotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode myTransmittedPGNGroupFunctionCode )
        {
            switch ( myTransmittedPGNGroupFunctionCode )
            {
                case TransmittedPGNGroupFunctionCode.TransmitPGNListMessage:
                case TransmittedPGNGroupFunctionCode.ReceivePGNListMessage:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode myTransmittedPGNGroupFunctionCode )
        {
            switch ( myTransmittedPGNGroupFunctionCode )
            {
                case TransmittedPGNGroupFunctionCode.TransmitPGNListMessage:
                case TransmittedPGNGroupFunctionCode.ReceivePGNListMessage:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID myEngineDiscreteWarningStatus1FlagID )
        {
            switch ( myEngineDiscreteWarningStatus1FlagID )
            {
                case EngineDiscreteWarningStatus1FlagID.CheckEngine:
                case EngineDiscreteWarningStatus1FlagID.OverTemperature:
                case EngineDiscreteWarningStatus1FlagID.LowOilPressure:
                case EngineDiscreteWarningStatus1FlagID.LowOilLevel:
                case EngineDiscreteWarningStatus1FlagID.LowFuelPressure:
                case EngineDiscreteWarningStatus1FlagID.LowSystemVoltage:
                case EngineDiscreteWarningStatus1FlagID.LowCoolantLevel:
                case EngineDiscreteWarningStatus1FlagID.WaterFlow:
                case EngineDiscreteWarningStatus1FlagID.WaterInFuel:
                case EngineDiscreteWarningStatus1FlagID.ChargeIndicator:
                case EngineDiscreteWarningStatus1FlagID.PreheatIndicator:
                case EngineDiscreteWarningStatus1FlagID.HighBoostPressure:
                case EngineDiscreteWarningStatus1FlagID.RevLimitExceeded:
                case EngineDiscreteWarningStatus1FlagID.EGRSystem:
                case EngineDiscreteWarningStatus1FlagID.ThrottlePositionSensor:
                case EngineDiscreteWarningStatus1FlagID.EngineEmergencyStopMode:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID myEngineDiscreteWarningStatus1FlagID )
        {
            switch ( myEngineDiscreteWarningStatus1FlagID )
            {
                case EngineDiscreteWarningStatus1FlagID.CheckEngine:
                case EngineDiscreteWarningStatus1FlagID.OverTemperature:
                case EngineDiscreteWarningStatus1FlagID.LowOilPressure:
                case EngineDiscreteWarningStatus1FlagID.LowOilLevel:
                case EngineDiscreteWarningStatus1FlagID.LowFuelPressure:
                case EngineDiscreteWarningStatus1FlagID.LowSystemVoltage:
                case EngineDiscreteWarningStatus1FlagID.LowCoolantLevel:
                case EngineDiscreteWarningStatus1FlagID.WaterFlow:
                case EngineDiscreteWarningStatus1FlagID.WaterInFuel:
                case EngineDiscreteWarningStatus1FlagID.ChargeIndicator:
                case EngineDiscreteWarningStatus1FlagID.PreheatIndicator:
                case EngineDiscreteWarningStatus1FlagID.HighBoostPressure:
                case EngineDiscreteWarningStatus1FlagID.RevLimitExceeded:
                case EngineDiscreteWarningStatus1FlagID.EGRSystem:
                case EngineDiscreteWarningStatus1FlagID.ThrottlePositionSensor:
                case EngineDiscreteWarningStatus1FlagID.EngineEmergencyStopMode:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID myEngineDiscreteWarningStatus2FlagID )
        {
            switch ( myEngineDiscreteWarningStatus2FlagID )
            {
                case EngineDiscreteWarningStatus2FlagID.WarningLevel1:
                case EngineDiscreteWarningStatus2FlagID.WarningLevel2:
                case EngineDiscreteWarningStatus2FlagID.PowerReduction:
                case EngineDiscreteWarningStatus2FlagID.MaintenanceNeeded:
                case EngineDiscreteWarningStatus2FlagID.EngineCommError:
                case EngineDiscreteWarningStatus2FlagID.SubOrSecondaryThrottle:
                case EngineDiscreteWarningStatus2FlagID.NeutralStartProtect:
                case EngineDiscreteWarningStatus2FlagID.EngineShuttingDown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID myEngineDiscreteWarningStatus2FlagID )
        {
            switch ( myEngineDiscreteWarningStatus2FlagID )
            {
                case EngineDiscreteWarningStatus2FlagID.WarningLevel1:
                case EngineDiscreteWarningStatus2FlagID.WarningLevel2:
                case EngineDiscreteWarningStatus2FlagID.PowerReduction:
                case EngineDiscreteWarningStatus2FlagID.MaintenanceNeeded:
                case EngineDiscreteWarningStatus2FlagID.EngineCommError:
                case EngineDiscreteWarningStatus2FlagID.SubOrSecondaryThrottle:
                case EngineDiscreteWarningStatus2FlagID.NeutralStartProtect:
                case EngineDiscreteWarningStatus2FlagID.EngineShuttingDown:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    // DD002: DF52 Bit field
    public enum GenericStatusPair : uint
    {
        [Description("No")]
        // 0x0: Off/Disabled/Reset/0
        No = 0,
        [Description("Yes")]
        // 0x1: On/Enabled/Set/1
        Yes = 1,
        [Description("Error")]
        // 0x2
        Error = 2,
        [Description("Unknown")]
        // 0x3: Unavailable
        Unknown = 3,
    };

    public static class GenericStatusPairExtensions
    {
        public static string ToString(this GenericStatusPair entry)
        {
            switch (entry)
            {
                case GenericStatusPair.No:
                    return "No";
                case GenericStatusPair.Yes:
                    return "Yes";
                case GenericStatusPair.Error:
                    return "Error";
                case GenericStatusPair.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD025: DF52 Bit field
    public enum ModeData : uint
    {
        [Description("Autonomous Mode")]
        // 0x0
        AutonomousMode = 0,
        [Description("Differential, Enhanced Mode")]
        // 0x1
        DifferentialEnhancedMode = 1,
        [Description("Estimated Mode")]
        // 0x2
        EstimatedMode = 2,
        [Description("Simulator Mode")]
        // 0x3
        SimulatorMode = 3,
        [Description("Manual Mode")]
        // 0x4
        ManualMode = 4,
        [Description("Error")]
        // 0xe
        Error = 14,
        [Description("Data Not Available")]
        // 0xf
        DataNotAvailable = 15,
    };

    public static class ModeDataExtensions
    {
        public static string ToString(this ModeData entry)
        {
            switch (entry)
            {
                case ModeData.AutonomousMode:
                    return "Autonomous Mode";
                case ModeData.DifferentialEnhancedMode:
                    return "Differential, Enhanced Mode";
                case ModeData.EstimatedMode:
                    return "Estimated Mode";
                case ModeData.SimulatorMode:
                    return "Simulator Mode";
                case ModeData.ManualMode:
                    return "Manual Mode";
                case ModeData.Error:
                    return "Error";
                case ModeData.DataNotAvailable:
                    return "Data Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD037: DF52 Bit field
    public enum ErrorCodesAcknowledgement : uint
    {
        [Description("No Error Ack OK")]
        // 0x0: No Error/Acknowledge
        NoErrorAckOK = 0,
        [Description("Not Supported")]
        // 0x1: PGN not supported
        NotSupported = 1,
        [Description("Currently Unavailable")]
        // 0x2: PGN temporarily not available
        CurrentlyUnavailable = 2,
        [Description("Access Denied")]
        // 0x3: Access denied
        AccessDenied = 3,
        [Description("Request Or Command Not Supported")]
        // 0x4: Request or Command is not supported
        RequestOrCommandNotSupported = 4,
        [Description("HJ Error Invalid Parameter")]
        // 0xd: HJ-Specific - One or more parameters were invalid
        HJErrorInvalidParameter = 13,
        [Description("HJ Error Incomplete Parameters")]
        // 0xe: HJ-Specific - Not all required parameters were supplied
        HJErrorIncompleteParameters = 14,
        [Description("HJ Error Unknown")]
        // 0xf: HJ-Specific - Unknown Error
        HJErrorUnknown = 15,
    };

    public static class ErrorCodesAcknowledgementExtensions
    {
        public static string ToString(this ErrorCodesAcknowledgement entry)
        {
            switch (entry)
            {
                case ErrorCodesAcknowledgement.NoErrorAckOK:
                    return "No Error Ack OK";
                case ErrorCodesAcknowledgement.NotSupported:
                    return "Not Supported";
                case ErrorCodesAcknowledgement.CurrentlyUnavailable:
                    return "Currently Unavailable";
                case ErrorCodesAcknowledgement.AccessDenied:
                    return "Access Denied";
                case ErrorCodesAcknowledgement.RequestOrCommandNotSupported:
                    return "Request Or Command Not Supported";
                case ErrorCodesAcknowledgement.HJErrorInvalidParameter:
                    return "HJ Error Invalid Parameter";
                case ErrorCodesAcknowledgement.HJErrorIncompleteParameters:
                    return "HJ Error Incomplete Parameters";
                case ErrorCodesAcknowledgement.HJErrorUnknown:
                    return "HJ Error Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD058: DF52 Bit field
    public enum ModeGNSS : uint
    {
        [Description("1D")]
        // 0x0
        _1D = 0,
        [Description("2D")]
        // 0x1
        _2D = 1,
        [Description("3D")]
        // 0x2
        _3D = 2,
        [Description("Auto")]
        // 0x3
        Auto = 3,
        [Description("Reserved0")]
        // 0x4
        Reserved0 = 4,
        [Description("Reserved1")]
        // 0x5
        Reserved1 = 5,
        [Description("Error")]
        // 0x6
        Error = 6,
        [Description("Null")]
        // 0x7
        Null = 7,
    };

    public static class ModeGNSSExtensions
    {
        public static string ToString(this ModeGNSS entry)
        {
            switch (entry)
            {
                case ModeGNSS._1D:
                    return "1D";
                case ModeGNSS._2D:
                    return "2D";
                case ModeGNSS._3D:
                    return "3D";
                case ModeGNSS.Auto:
                    return "Auto";
                case ModeGNSS.Reserved0:
                    return "Reserved0";
                case ModeGNSS.Reserved1:
                    return "Reserved1";
                case ModeGNSS.Error:
                    return "Error";
                case ModeGNSS.Null:
                    return "Null";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD066: DF52 Bit field
    public enum TimeSource : uint
    {
        [Description("GPS")]
        // 0x0
        GPS = 0,
        [Description("GLONASS")]
        // 0x1
        GLONASS = 1,
        [Description("WWV or equivalent Radio Station Time Sync")]
        // 0x2
        WWVorequivalentRadioStationTimeSync = 2,
        [Description("Local Cesium Clock")]
        // 0x3
        LocalCesiumClock = 3,
        [Description("Local Rubidium Clock")]
        // 0x4
        LocalRubidiumClock = 4,
        [Description("Local Crystal Clock")]
        // 0x5
        LocalCrystalClock = 5,
        [Description("Null")]
        // 0xf
        Null = 15,
    };

    public static class TimeSourceExtensions
    {
        public static string ToString(this TimeSource entry)
        {
            switch (entry)
            {
                case TimeSource.GPS:
                    return "GPS";
                case TimeSource.GLONASS:
                    return "GLONASS";
                case TimeSource.WWVorequivalentRadioStationTimeSync:
                    return "WWV or equivalent Radio Station Time Sync";
                case TimeSource.LocalCesiumClock:
                    return "Local Cesium Clock";
                case TimeSource.LocalRubidiumClock:
                    return "Local Rubidium Clock";
                case TimeSource.LocalCrystalClock:
                    return "Local Crystal Clock";
                case TimeSource.Null:
                    return "Null";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD067: DF52 Bit field
    // Values 9-13 are Reserved.
    // Precise GNSS means no deliberate degradation (such as SA) and higher resolution code (P-code),
    // and 2 frequencies are used to correct atmospheric delays.
    public enum QualityGNSS : uint
    {
        [Description("No GPS")]
        // 0x0
        NoGPS = 0,
        [Description("GNSS Fix")]
        // 0x1
        GNSSFix = 1,
        [Description("DGNSS Fix")]
        // 0x2
        DGNSSFix = 2,
        [Description("Precise GNSS")]
        // 0x3
        PreciseGNSS = 3,
        [Description("RTK Fixed Integer")]
        // 0x4
        RTKFixedInteger = 4,
        [Description("RTK Float")]
        // 0x5
        RTKFloat = 5,
        [Description("Estimated DR Mode")]
        // 0x6
        EstimatedDRMode = 6,
        [Description("Manual Input")]
        // 0x7
        ManualInput = 7,
        [Description("Simulate Mode")]
        // 0x8
        SimulateMode = 8,
        [Description("Error")]
        // 0xe
        Error = 14,
        [Description("Null")]
        // 0xf
        Null = 15,
    };

    public static class QualityGNSSExtensions
    {
        public static string ToString(this QualityGNSS entry)
        {
            switch (entry)
            {
                case QualityGNSS.NoGPS:
                    return "No GPS";
                case QualityGNSS.GNSSFix:
                    return "GNSS Fix";
                case QualityGNSS.DGNSSFix:
                    return "DGNSS Fix";
                case QualityGNSS.PreciseGNSS:
                    return "Precise GNSS";
                case QualityGNSS.RTKFixedInteger:
                    return "RTK Fixed Integer";
                case QualityGNSS.RTKFloat:
                    return "RTK Float";
                case QualityGNSS.EstimatedDRMode:
                    return "Estimated DR Mode";
                case QualityGNSS.ManualInput:
                    return "Manual Input";
                case QualityGNSS.SimulateMode:
                    return "Simulate Mode";
                case QualityGNSS.Error:
                    return "Error";
                case QualityGNSS.Null:
                    return "Null";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD117: DF52 Bit field
    public enum DirectionReference : uint
    {
        [Description("True North")]
        // 0x0: Just 'True' according to the spec but Python can't handle the Truth
        TrueNorth = 0,
        [Description("Magnetic")]
        // 0x1
        Magnetic = 1,
        [Description("Error")]
        // 0x2
        Error = 2,
        [Description("Null")]
        // 0x3
        Null = 3,
    };

    public static class DirectionReferenceExtensions
    {
        public static string ToString(this DirectionReference entry)
        {
            switch (entry)
            {
                case DirectionReference.TrueNorth:
                    return "True North";
                case DirectionReference.Magnetic:
                    return "Magnetic";
                case DirectionReference.Error:
                    return "Error";
                case DirectionReference.Null:
                    return "Null";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD119: DF52 Bit field
    public enum CalculationType : uint
    {
        [Description("Great Circle Calculations")]
        // 0x0
        GreatCircleCalculations = 0,
        [Description("Rhumb Line Calculations")]
        // 0x1
        RhumbLineCalculations = 1,
        [Description("Error")]
        // 0x2
        Error = 2,
        [Description("Null")]
        // 0x3
        Null = 3,
    };

    public static class CalculationTypeExtensions
    {
        public static string ToString(this CalculationType entry)
        {
            switch (entry)
            {
                case CalculationType.GreatCircleCalculations:
                    return "Great Circle Calculations";
                case CalculationType.RhumbLineCalculations:
                    return "Rhumb Line Calculations";
                case CalculationType.Error:
                    return "Error";
                case CalculationType.Null:
                    return "Null";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD139: DF52 Bit field
    public enum ErrorCodesTransmitIntervalAcknowledgement : uint
    {
        [Description("No Error Ack OK")]
        // 0x0: No Error/Acknowledge
        NoErrorAckOK = 0,
        [Description("Not Supported")]
        // 0x1: Transmit Interval /Priority not supported
        NotSupported = 1,
        [Description("Interval Too Small")]
        // 0x2: Transmit interval is less than measurement/calculation interval
        IntervalTooSmall = 2,
        [Description("Access Denied")]
        // 0x3: Access denied
        AccessDenied = 3,
        [Description("Request Or Command Not Supported")]
        // 0x4: Request or Command is not supported
        RequestOrCommandNotSupported = 4,
    };

    public static class ErrorCodesTransmitIntervalAcknowledgementExtensions
    {
        public static string ToString(this ErrorCodesTransmitIntervalAcknowledgement entry)
        {
            switch (entry)
            {
                case ErrorCodesTransmitIntervalAcknowledgement.NoErrorAckOK:
                    return "No Error Ack OK";
                case ErrorCodesTransmitIntervalAcknowledgement.NotSupported:
                    return "Not Supported";
                case ErrorCodesTransmitIntervalAcknowledgement.IntervalTooSmall:
                    return "Interval Too Small";
                case ErrorCodesTransmitIntervalAcknowledgement.AccessDenied:
                    return "Access Denied";
                case ErrorCodesTransmitIntervalAcknowledgement.RequestOrCommandNotSupported:
                    return "Request Or Command Not Supported";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD141: DF52 Bit field
    public enum ErrorCodesCommandAcknowledgement : uint
    {
        [Description("No Error Ack OK")]
        // 0x0: No Error/Acknowledge
        NoErrorAckOK = 0,
        [Description("Invalid Field")]
        // 0x1: Invalid request or command parameter field
        InvalidField = 1,
        [Description("Currently Unavailable")]
        // 0x2: Temporarily unable to comply
        CurrentlyUnavailable = 2,
        [Description("Out Of Range")]
        // 0x3: Request or command parameter out of range
        OutOfRange = 3,
        [Description("Access Denied")]
        // 0x4: Access denied
        AccessDenied = 4,
        [Description("Request Or Command Not Supported")]
        // 0x5: Request or Command is not supported
        RequestOrCommandNotSupported = 5,
        [Description("Read Or Write Not Supported")]
        // 0x6: Request or Command is not supported
        ReadOrWriteNotSupported = 6,
        [Description("HJ Error Unknown")]
        // 0xf: HJ-Specific - Unknown Error
        HJErrorUnknown = 15,
    };

    public static class ErrorCodesCommandAcknowledgementExtensions
    {
        public static string ToString(this ErrorCodesCommandAcknowledgement entry)
        {
            switch (entry)
            {
                case ErrorCodesCommandAcknowledgement.NoErrorAckOK:
                    return "No Error Ack OK";
                case ErrorCodesCommandAcknowledgement.InvalidField:
                    return "Invalid Field";
                case ErrorCodesCommandAcknowledgement.CurrentlyUnavailable:
                    return "Currently Unavailable";
                case ErrorCodesCommandAcknowledgement.OutOfRange:
                    return "Out Of Range";
                case ErrorCodesCommandAcknowledgement.AccessDenied:
                    return "Access Denied";
                case ErrorCodesCommandAcknowledgement.RequestOrCommandNotSupported:
                    return "Request Or Command Not Supported";
                case ErrorCodesCommandAcknowledgement.ReadOrWriteNotSupported:
                    return "Read Or Write Not Supported";
                case ErrorCodesCommandAcknowledgement.HJErrorUnknown:
                    return "HJ Error Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD144: DF53 Integer, 8 bit unsigned
    public enum GroupFunction : uint
    {
        [Description("Request Message")]
        // 0x0
        RequestMessage = 0,
        [Description("Command Message")]
        // 0x1
        CommandMessage = 1,
        [Description("Acknowledge Message")]
        // 0x2
        AcknowledgeMessage = 2,
        [Description("Read Fields")]
        // 0x3
        ReadFields = 3,
        [Description("Read Fields Reply")]
        // 0x4
        ReadFieldsReply = 4,
        [Description("Write Fields")]
        // 0x5
        WriteFields = 5,
        [Description("Write Fields Reply")]
        // 0x6
        WriteFieldsReply = 6,
    };

    public static class GroupFunctionExtensions
    {
        public static string ToString(this GroupFunction entry)
        {
            switch (entry)
            {
                case GroupFunction.RequestMessage:
                    return "Request Message";
                case GroupFunction.CommandMessage:
                    return "Command Message";
                case GroupFunction.AcknowledgeMessage:
                    return "Acknowledge Message";
                case GroupFunction.ReadFields:
                    return "Read Fields";
                case GroupFunction.ReadFieldsReply:
                    return "Read Fields Reply";
                case GroupFunction.WriteFields:
                    return "Write Fields";
                case GroupFunction.WriteFieldsReply:
                    return "Write Fields Reply";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD182: DF52 Bit field
    public enum PrioritySet : uint
    {
        [Description("Do Not Change Priority")]
        // 0x8
        DoNotChangePriority = 8,
        [Description("Return Priority To Default")]
        // 0x9
        ReturnPriorityToDefault = 9,
    };

    public static class PrioritySetExtensions
    {
        public static string ToString(this PrioritySet entry)
        {
            switch (entry)
            {
                case PrioritySet.DoNotChangePriority:
                    return "Do Not Change Priority";
                case PrioritySet.ReturnPriorityToDefault:
                    return "Return Priority To Default";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD207: DF52 Bit field
    // Values 5-15 are reserved for future combinations.
    public enum TypeOfSystem : uint
    {
        [Description("GPS")]
        // 0x0
        GPS = 0,
        [Description("GLONASS")]
        // 0x1
        GLONASS = 1,
        [Description("GPS and GLONASS")]
        // 0x2
        GPSandGLONASS = 2,
        [Description("GPS and SBAS (WAAS)")]
        // 0x3
        GPSandSBASWAAS = 3,
        [Description("GPS and SBAS and GLONASS")]
        // 0x4
        GPSandSBASandGLONASS = 4,
    };

    public static class TypeOfSystemExtensions
    {
        public static string ToString(this TypeOfSystem entry)
        {
            switch (entry)
            {
                case TypeOfSystem.GPS:
                    return "GPS";
                case TypeOfSystem.GLONASS:
                    return "GLONASS";
                case TypeOfSystem.GPSandGLONASS:
                    return "GPS and GLONASS";
                case TypeOfSystem.GPSandSBASWAAS:
                    return "GPS and SBAS (WAAS)";
                case TypeOfSystem.GPSandSBASandGLONASS:
                    return "GPS and SBAS and GLONASS";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD209: DF52 Bit field
    // No Integrity Checking means the receiver does not have this capability
    public enum GNSSIntegrity : uint
    {
        [Description("No Integrity Checking")]
        // 0x0
        NoIntegrityChecking = 0,
        [Description("Safe")]
        // 0x1
        Safe = 1,
        [Description("Caution")]
        // 0x2
        Caution = 2,
        [Description("Unsafe")]
        // 0x3
        Unsafe = 3,
    };

    public static class GNSSIntegrityExtensions
    {
        public static string ToString(this GNSSIntegrity entry)
        {
            switch (entry)
            {
                case GNSSIntegrity.NoIntegrityChecking:
                    return "No Integrity Checking";
                case GNSSIntegrity.Safe:
                    return "Safe";
                case GNSSIntegrity.Caution:
                    return "Caution";
                case GNSSIntegrity.Unsafe:
                    return "Unsafe";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD226: DF53 Integer, 8 bit unsigned
    // As of February 2015 and Version 2.000 of the NMEA 2000 Main Document, Certification Level Field (7) shall be set to 2
    // meaning “Not Applicable”.
    public enum NMEACertificationLevel : uint
    {
        [Description("Level A")]
        // 0x0
        LevelA = 0,
        [Description("Level B")]
        // 0x1
        LevelB = 1,
        [Description("Not Applicable")]
        // 0x2
        NotApplicable = 2,
    };

    public static class NMEACertificationLevelExtensions
    {
        public static string ToString(this NMEACertificationLevel entry)
        {
            switch (entry)
            {
                case NMEACertificationLevel.LevelA:
                    return "Level A";
                case NMEACertificationLevel.LevelB:
                    return "Level B";
                case NMEACertificationLevel.NotApplicable:
                    return "Not Applicable";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD384: DF52 Bit field
    public enum CANState : uint
    {
        [Description("Error Active")]
        // 0x0
        ErrorActive = 0,
        [Description("Error Passive")]
        // 0x1
        ErrorPassive = 1,
        [Description("Bus Off")]
        // 0x2
        BusOff = 2,
        [Description("Not Available")]
        // 0x3
        NotAvailable = 3,
    };

    public static class CANStateExtensions
    {
        public static string ToString(this CANState entry)
        {
            switch (entry)
            {
                case CANState.ErrorActive:
                    return "Error Active";
                case CANState.ErrorPassive:
                    return "Error Passive";
                case CANState.BusOff:
                    return "Bus Off";
                case CANState.NotAvailable:
                    return "Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD385: DF52 Bit field
    public enum DeviceStatus : uint
    {
        [Description("Operational")]
        // 0x0
        Operational = 0,
        [Description("Fault")]
        // 0x1
        Fault = 1,
        [Description("Reserved")]
        // 0x2
        Reserved = 2,
        [Description("Not Available")]
        // 0x3
        NotAvailable = 3,
    };

    public static class DeviceStatusExtensions
    {
        public static string ToString(this DeviceStatus entry)
        {
            switch (entry)
            {
                case DeviceStatus.Operational:
                    return "Operational";
                case DeviceStatus.Fault:
                    return "Fault";
                case DeviceStatus.Reserved:
                    return "Reserved";
                case DeviceStatus.NotAvailable:
                    return "Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD145: DF53 Integer, 8 bit unsigned
    // Group Function, Transmit and Receive PGN List
    public enum TransmittedPGNGroupFunctionCode : uint
    {
        [Description("Transmit PGN List Message")]
        // 0x0
        TransmitPGNListMessage = 0,
        [Description("Receive PGN List Message")]
        // 0x1
        ReceivePGNListMessage = 1,
    };

    public static class TransmittedPGNGroupFunctionCodeExtensions
    {
        public static string ToString(this TransmittedPGNGroupFunctionCode entry)
        {
            switch (entry)
            {
                case TransmittedPGNGroupFunctionCode.TransmitPGNListMessage:
                    return "Transmit PGN List Message";
                case TransmittedPGNGroupFunctionCode.ReceivePGNListMessage:
                    return "Receive PGN List Message";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD206: DF52 Bit field
    public enum EngineDiscreteWarningStatus1FlagID : uint
    {
        [Description("Check Engine")]
        // 0x0
        CheckEngine = 0,
        [Description("Over Temperature")]
        // 0x1
        OverTemperature = 1,
        [Description("Low Oil Pressure")]
        // 0x2
        LowOilPressure = 2,
        [Description("Low Oil Level")]
        // 0x3
        LowOilLevel = 3,
        [Description("Low Fuel Pressure")]
        // 0x4
        LowFuelPressure = 4,
        [Description("Low System Voltage")]
        // 0x5
        LowSystemVoltage = 5,
        [Description("Low Coolant Level")]
        // 0x6
        LowCoolantLevel = 6,
        [Description("Water Flow")]
        // 0x7
        WaterFlow = 7,
        [Description("Water In Fuel")]
        // 0x8
        WaterInFuel = 8,
        [Description("Charge Indicator")]
        // 0x9
        ChargeIndicator = 9,
        [Description("Preheat Indicator")]
        // 0xa
        PreheatIndicator = 10,
        [Description("High Boost Pressure")]
        // 0xb
        HighBoostPressure = 11,
        [Description("Rev Limit Exceeded")]
        // 0xc
        RevLimitExceeded = 12,
        [Description("EGR System")]
        // 0xd
        EGRSystem = 13,
        [Description("Throttle Position Sensor")]
        // 0xe
        ThrottlePositionSensor = 14,
        [Description("Engine Emergency Stop Mode")]
        // 0xf
        EngineEmergencyStopMode = 15,
    };

    public static class EngineDiscreteWarningStatus1FlagIDExtensions
    {
        public static string ToString(this EngineDiscreteWarningStatus1FlagID entry)
        {
            switch (entry)
            {
                case EngineDiscreteWarningStatus1FlagID.CheckEngine:
                    return "Check Engine";
                case EngineDiscreteWarningStatus1FlagID.OverTemperature:
                    return "Over Temperature";
                case EngineDiscreteWarningStatus1FlagID.LowOilPressure:
                    return "Low Oil Pressure";
                case EngineDiscreteWarningStatus1FlagID.LowOilLevel:
                    return "Low Oil Level";
                case EngineDiscreteWarningStatus1FlagID.LowFuelPressure:
                    return "Low Fuel Pressure";
                case EngineDiscreteWarningStatus1FlagID.LowSystemVoltage:
                    return "Low System Voltage";
                case EngineDiscreteWarningStatus1FlagID.LowCoolantLevel:
                    return "Low Coolant Level";
                case EngineDiscreteWarningStatus1FlagID.WaterFlow:
                    return "Water Flow";
                case EngineDiscreteWarningStatus1FlagID.WaterInFuel:
                    return "Water In Fuel";
                case EngineDiscreteWarningStatus1FlagID.ChargeIndicator:
                    return "Charge Indicator";
                case EngineDiscreteWarningStatus1FlagID.PreheatIndicator:
                    return "Preheat Indicator";
                case EngineDiscreteWarningStatus1FlagID.HighBoostPressure:
                    return "High Boost Pressure";
                case EngineDiscreteWarningStatus1FlagID.RevLimitExceeded:
                    return "Rev Limit Exceeded";
                case EngineDiscreteWarningStatus1FlagID.EGRSystem:
                    return "EGR System";
                case EngineDiscreteWarningStatus1FlagID.ThrottlePositionSensor:
                    return "Throttle Position Sensor";
                case EngineDiscreteWarningStatus1FlagID.EngineEmergencyStopMode:
                    return "Engine Emergency Stop Mode";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // DD223: DF52 Bit field
    public enum EngineDiscreteWarningStatus2FlagID : uint
    {
        [Description("Warning Level 1")]
        // 0x0
        WarningLevel1 = 0,
        [Description("Warning Level 2")]
        // 0x1
        WarningLevel2 = 1,
        [Description("Power Reduction")]
        // 0x2
        PowerReduction = 2,
        [Description("Maintenance Needed")]
        // 0x3
        MaintenanceNeeded = 3,
        [Description("Engine Comm Error")]
        // 0x4
        EngineCommError = 4,
        [Description("Sub Or Secondary Throttle")]
        // 0x5
        SubOrSecondaryThrottle = 5,
        [Description("Neutral Start Protect")]
        // 0x6
        NeutralStartProtect = 6,
        [Description("Engine Shutting Down")]
        // 0x7
        EngineShuttingDown = 7,
    };

    public static class EngineDiscreteWarningStatus2FlagIDExtensions
    {
        public static string ToString(this EngineDiscreteWarningStatus2FlagID entry)
        {
            switch (entry)
            {
                case EngineDiscreteWarningStatus2FlagID.WarningLevel1:
                    return "Warning Level 1";
                case EngineDiscreteWarningStatus2FlagID.WarningLevel2:
                    return "Warning Level 2";
                case EngineDiscreteWarningStatus2FlagID.PowerReduction:
                    return "Power Reduction";
                case EngineDiscreteWarningStatus2FlagID.MaintenanceNeeded:
                    return "Maintenance Needed";
                case EngineDiscreteWarningStatus2FlagID.EngineCommError:
                    return "Engine Comm Error";
                case EngineDiscreteWarningStatus2FlagID.SubOrSecondaryThrottle:
                    return "Sub Or Secondary Throttle";
                case EngineDiscreteWarningStatus2FlagID.NeutralStartProtect:
                    return "Neutral Start Protect";
                case EngineDiscreteWarningStatus2FlagID.EngineShuttingDown:
                    return "Engine Shutting Down";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // PGN
    //////////////////////////////////////////////////////////////////////////
    public class PGN : BaseNumericType
    {
        /* DD009: DF52 Bit field
24-Bit Parameter Group Number (PGN) expressed in binary, LSB is transmitted first */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)16777215 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 16777215;
        public const uint _DefaultBaseValue = 16777215;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PGN()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PGN( double initialValue )
        {
            this.Value = initialValue;
        }

        public PGN( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)16777215 * (double)1 ) / (double)1 ) + 0.0;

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

            PGN t = obj as PGN;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PGN t )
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

        public static bool IsInRange( PGN myPGN )
        {
            return ( ( _BaseMinimum <= (uint)myPGN.BaseValue ) &&
                     ( (uint)myPGN.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PGN myPGN )
        {
            return PGN.IsInRange( myPGN );
        }

        public static implicit operator PGN( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"PGN instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new PGN();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator PGN( uint baseValue )
        {
            var instance = new PGN();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PGN

    //////////////////////////////////////////////////////////////////////////
    // GENERIC COUNTER, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class GenericCounterShort : BaseNumericType
    {
        /* DD006: DF53 Integer, 8 bit unsigned
Numeric count, event counter, sequence counter */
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
        public GenericCounterShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericCounterShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericCounterShort( Values initialValue )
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

            GenericCounterShort t = obj as GenericCounterShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericCounterShort t )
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

        public static bool IsInRange( GenericCounterShort myGenericCounterShort )
        {
            return ( ( _BaseMinimum <= (byte)myGenericCounterShort.BaseValue ) &&
                     ( (byte)myGenericCounterShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericCounterShort myGenericCounterShort )
        {
            return GenericCounterShort.IsInRange( myGenericCounterShort );
        }

        public static implicit operator GenericCounterShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"GenericCounterShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new GenericCounterShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericCounterShort( byte baseValue )
        {
            var instance = new GenericCounterShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericCounterShort

    //////////////////////////////////////////////////////////////////////////
    // GENERIC NUMERIC ID, MEDIUM
    //////////////////////////////////////////////////////////////////////////
    public class GenericNumericIDMedium : BaseNumericType
    {
        /* DD007: DF54 Integer, 16 bit unsigned */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericNumericIDMedium()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericNumericIDMedium( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericNumericIDMedium( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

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

            GenericNumericIDMedium t = obj as GenericNumericIDMedium;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericNumericIDMedium t )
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

        public static bool IsInRange( GenericNumericIDMedium myGenericNumericIDMedium )
        {
            return ( ( _BaseMinimum <= (ushort)myGenericNumericIDMedium.BaseValue ) &&
                     ( (ushort)myGenericNumericIDMedium.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericNumericIDMedium myGenericNumericIDMedium )
        {
            return GenericNumericIDMedium.IsInRange( myGenericNumericIDMedium );
        }

        public static implicit operator GenericNumericIDMedium( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"GenericNumericIDMedium instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new GenericNumericIDMedium();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericNumericIDMedium( ushort baseValue )
        {
            var instance = new GenericNumericIDMedium();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericNumericIDMedium

    //////////////////////////////////////////////////////////////////////////
    // GENERIC NUMERIC ID, LARGE
    //////////////////////////////////////////////////////////////////////////
    public class GenericNumericIDLarge : BaseNumericType
    {
        /* DD010: DF55 Integer, 32 bit unsigned */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967292 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967292;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericNumericIDLarge()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericNumericIDLarge( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericNumericIDLarge( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)4294967292 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 32;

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

            GenericNumericIDLarge t = obj as GenericNumericIDLarge;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericNumericIDLarge t )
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

        public static bool IsInRange( GenericNumericIDLarge myGenericNumericIDLarge )
        {
            return ( ( _BaseMinimum <= (uint)myGenericNumericIDLarge.BaseValue ) &&
                     ( (uint)myGenericNumericIDLarge.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericNumericIDLarge myGenericNumericIDLarge )
        {
            return GenericNumericIDLarge.IsInRange( myGenericNumericIDLarge );
        }

        public static implicit operator GenericNumericIDLarge( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"GenericNumericIDLarge instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new GenericNumericIDLarge();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericNumericIDLarge( uint baseValue )
        {
            var instance = new GenericNumericIDLarge();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericNumericIDLarge

    //////////////////////////////////////////////////////////////////////////
    // LATITUDE, WGS-84
    //////////////////////////////////////////////////////////////////////////
    public class LatitudeWGS84 : BaseNumericType
    {
        /* DD022: DF23 Latitude
Latitude from -90 deg to +90 deg with 0.0000001 deg ( ~1.1cm ) resolution. */
        public enum Values : int
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        public const double MinimumValue = ( ( (double)-900000000 * (double)1 ) / (double)10000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)900000000 * (double)1 ) / (double)10000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -900000000;
        private const int _BaseMaximum = 900000000;
        public const int _DefaultBaseValue = 2147483647;

        private const long _ScaleMultiplier = 10000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LatitudeWGS84()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LatitudeWGS84( double initialValue )
        {
            this.Value = initialValue;
        }

        public LatitudeWGS84( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-900000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)900000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override string Units => " deg";

        public override double Resolution => ( (double)1 / (double)10000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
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
                        case (int)Values.Error:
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
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            LatitudeWGS84 t = obj as LatitudeWGS84;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LatitudeWGS84 t )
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

        public static bool IsInRange( LatitudeWGS84 myLatitudeWGS84 )
        {
            return ( ( _BaseMinimum <= (int)myLatitudeWGS84.BaseValue ) &&
                     ( (int)myLatitudeWGS84.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LatitudeWGS84 myLatitudeWGS84 )
        {
            return LatitudeWGS84.IsInRange( myLatitudeWGS84 );
        }

        public static implicit operator LatitudeWGS84( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"LatitudeWGS84 instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"LatitudeWGS84 instantiated with baseValue ({baseValue}) < LatitudeWGS84.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new LatitudeWGS84();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator LatitudeWGS84( int baseValue )
        {
            var instance = new LatitudeWGS84();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LatitudeWGS84

    //////////////////////////////////////////////////////////////////////////
    // LONGITUDE, WGS-84
    //////////////////////////////////////////////////////////////////////////
    public class LongitudeWGS84 : BaseNumericType
    {
        /* DD023: DF25 Longitude
Longitude from -180 deg to +180 deg with 0.0000001 deg ( ~1.1cm ) resolution. */
        public enum Values : int
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        public const double MinimumValue = ( ( (double)-1800000000 * (double)1 ) / (double)10000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)1800000000 * (double)1 ) / (double)10000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -1800000000;
        private const int _BaseMaximum = 1800000000;
        public const int _DefaultBaseValue = 2147483647;

        private const long _ScaleMultiplier = 10000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LongitudeWGS84()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LongitudeWGS84( double initialValue )
        {
            this.Value = initialValue;
        }

        public LongitudeWGS84( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-1800000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)1800000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override string Units => " deg";

        public override double Resolution => ( (double)1 / (double)10000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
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
                        case (int)Values.Error:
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
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            LongitudeWGS84 t = obj as LongitudeWGS84;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LongitudeWGS84 t )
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

        public static bool IsInRange( LongitudeWGS84 myLongitudeWGS84 )
        {
            return ( ( _BaseMinimum <= (int)myLongitudeWGS84.BaseValue ) &&
                     ( (int)myLongitudeWGS84.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LongitudeWGS84 myLongitudeWGS84 )
        {
            return LongitudeWGS84.IsInRange( myLongitudeWGS84 );
        }

        public static implicit operator LongitudeWGS84( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"LongitudeWGS84 instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"LongitudeWGS84 instantiated with baseValue ({baseValue}) < LongitudeWGS84.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new LongitudeWGS84();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator LongitudeWGS84( int baseValue )
        {
            var instance = new LongitudeWGS84();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LongitudeWGS84

    //////////////////////////////////////////////////////////////////////////
    // GENERIC DATE
    //////////////////////////////////////////////////////////////////////////
    public class GenericDate : BaseNumericType
    {
        /* DD039: DF41 Date, day count
Days since January 1, 1970. Date is relative to UTC Time. */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericDate()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericDate( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericDate( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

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

            GenericDate t = obj as GenericDate;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericDate t )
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

        public static bool IsInRange( GenericDate myGenericDate )
        {
            return ( ( _BaseMinimum <= (ushort)myGenericDate.BaseValue ) &&
                     ( (ushort)myGenericDate.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericDate myGenericDate )
        {
            return GenericDate.IsInRange( myGenericDate );
        }

        public static implicit operator GenericDate( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"GenericDate instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new GenericDate();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericDate( ushort baseValue )
        {
            var instance = new GenericDate();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericDate

    //////////////////////////////////////////////////////////////////////////
    // GENERIC SPEED
    //////////////////////////////////////////////////////////////////////////
    public class GenericSpeed : BaseNumericType
    {
        /* DD044: DF35 Speed
Speed from 0 to +655.32 m/s with 0.01 m/s resolution. */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericSpeed()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericSpeed( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericSpeed( Values initialValue )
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

        public override string Units => " m/s";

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

            GenericSpeed t = obj as GenericSpeed;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericSpeed t )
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

        public static bool IsInRange( GenericSpeed myGenericSpeed )
        {
            return ( ( _BaseMinimum <= (ushort)myGenericSpeed.BaseValue ) &&
                     ( (ushort)myGenericSpeed.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericSpeed myGenericSpeed )
        {
            return GenericSpeed.IsInRange( myGenericSpeed );
        }

        public static implicit operator GenericSpeed( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"GenericSpeed instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new GenericSpeed();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericSpeed( ushort baseValue )
        {
            var instance = new GenericSpeed();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericSpeed

    //////////////////////////////////////////////////////////////////////////
    // CURRENT FLOW DIRECTION
    //////////////////////////////////////////////////////////////////////////
    public class CurrentFlowDirection : BaseNumericType
    {
        /* DD048: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)62832 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 62832;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentFlowDirection()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentFlowDirection( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentFlowDirection( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)62832 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " radian";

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

            CurrentFlowDirection t = obj as CurrentFlowDirection;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentFlowDirection t )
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

        public static bool IsInRange( CurrentFlowDirection myCurrentFlowDirection )
        {
            return ( ( _BaseMinimum <= (ushort)myCurrentFlowDirection.BaseValue ) &&
                     ( (ushort)myCurrentFlowDirection.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentFlowDirection myCurrentFlowDirection )
        {
            return CurrentFlowDirection.IsInRange( myCurrentFlowDirection );
        }

        public static implicit operator CurrentFlowDirection( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"CurrentFlowDirection instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new CurrentFlowDirection();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentFlowDirection( ushort baseValue )
        {
            var instance = new CurrentFlowDirection();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentFlowDirection

    //////////////////////////////////////////////////////////////////////////
    // DOP
    //////////////////////////////////////////////////////////////////////////
    public class DOP : BaseNumericType
    {
        /* DD055: DF69 Ratio, Relative measure
Dilution of Precision (DOP) indicates the contribution of satellite configuration geometry to positioning error.
A lower DOP value is preferred because less error is being introduced. Reported as components: HDOP (Horizontal),
VDOP (Vertical), TDOP (Time). Minimum DOP value is 1.0 (no error introduced). */
        public enum Values : short
        {
            // 0x7fff
            Error = 32767,
        };

        public const double MinimumValue = ( ( (double)-32764 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)32764 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32764;
        private const short _BaseMaximum = 32764;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DOP()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DOP( double initialValue )
        {
            this.Value = initialValue;
        }

        public DOP( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-32764 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32764 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => "";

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

            DOP t = obj as DOP;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DOP t )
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

        public static bool IsInRange( DOP myDOP )
        {
            return ( ( _BaseMinimum <= (short)myDOP.BaseValue ) &&
                     ( (short)myDOP.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DOP myDOP )
        {
            return DOP.IsInRange( myDOP );
        }

        public static implicit operator DOP( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"DOP instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"DOP instantiated with baseValue ({baseValue}) < DOP.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new DOP();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator DOP( short baseValue )
        {
            var instance = new DOP();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DOP

    //////////////////////////////////////////////////////////////////////////
    // SEQUENCE ID
    //////////////////////////////////////////////////////////////////////////
    public class SequenceID : BaseNumericType
    {
        /* DD056: DF52: Integer, 8 bit unsigned
An upward counting number used to tie related information together
between different PGNs. For example, the SID would be used to tie together
the COG, SOG and RAIM values to a given position. 255=no valid position fix
to tie it to. Range 0 to 252 for valid position fixes. */
        public enum Values : byte
        {
            // 0xff
            Invalid = 255,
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
        public SequenceID()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public SequenceID( double initialValue )
        {
            this.Value = initialValue;
        }

        public SequenceID( Values initialValue )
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
                        case (byte)Values.Invalid:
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

            SequenceID t = obj as SequenceID;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( SequenceID t )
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

        public static bool IsInRange( SequenceID mySequenceID )
        {
            return ( ( _BaseMinimum <= (byte)mySequenceID.BaseValue ) &&
                     ( (byte)mySequenceID.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( SequenceID mySequenceID )
        {
            return SequenceID.IsInRange( mySequenceID );
        }

        public static implicit operator SequenceID( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"SequenceID instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new SequenceID();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator SequenceID( byte baseValue )
        {
            var instance = new SequenceID();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class SequenceID

    //////////////////////////////////////////////////////////////////////////
    // GEOIDAL SEPARATION
    //////////////////////////////////////////////////////////////////////////
    public class GeoidalSeparation : BaseNumericType
    {
        /* DD069: DF15 Distance, signed
Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution. */
        public enum Values : int
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        public const double MinimumValue = ( ( (double)-21470000 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)21470000 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -21470000;
        private const int _BaseMaximum = 21470000;
        public const int _DefaultBaseValue = 2147483647;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GeoidalSeparation()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GeoidalSeparation( double initialValue )
        {
            this.Value = initialValue;
        }

        public GeoidalSeparation( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-21470000 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)21470000 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " m";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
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
                        case (int)Values.Error:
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
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            GeoidalSeparation t = obj as GeoidalSeparation;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GeoidalSeparation t )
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

        public static bool IsInRange( GeoidalSeparation myGeoidalSeparation )
        {
            return ( ( _BaseMinimum <= (int)myGeoidalSeparation.BaseValue ) &&
                     ( (int)myGeoidalSeparation.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GeoidalSeparation myGeoidalSeparation )
        {
            return GeoidalSeparation.IsInRange( myGeoidalSeparation );
        }

        public static implicit operator GeoidalSeparation( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"GeoidalSeparation instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"GeoidalSeparation instantiated with baseValue ({baseValue}) < GeoidalSeparation.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new GeoidalSeparation();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator GeoidalSeparation( int baseValue )
        {
            var instance = new GeoidalSeparation();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GeoidalSeparation

    //////////////////////////////////////////////////////////////////////////
    // HEADING SENSOR READING
    //////////////////////////////////////////////////////////////////////////
    public class HeadingSensorReading : BaseNumericType
    {
        /* DD118: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)62832 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 62832;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public HeadingSensorReading()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public HeadingSensorReading( double initialValue )
        {
            this.Value = initialValue;
        }

        public HeadingSensorReading( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)62832 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " radian";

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

            HeadingSensorReading t = obj as HeadingSensorReading;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( HeadingSensorReading t )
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

        public static bool IsInRange( HeadingSensorReading myHeadingSensorReading )
        {
            return ( ( _BaseMinimum <= (ushort)myHeadingSensorReading.BaseValue ) &&
                     ( (ushort)myHeadingSensorReading.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( HeadingSensorReading myHeadingSensorReading )
        {
            return HeadingSensorReading.IsInRange( myHeadingSensorReading );
        }

        public static implicit operator HeadingSensorReading( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"HeadingSensorReading instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new HeadingSensorReading();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator HeadingSensorReading( ushort baseValue )
        {
            var instance = new HeadingSensorReading();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class HeadingSensorReading

    //////////////////////////////////////////////////////////////////////////
    // XTE
    //////////////////////////////////////////////////////////////////////////
    public class XTE : BaseNumericType
    {
        /* DD114: DF15 Distance, signed
Cross-track-error of a route. "-" = Left of track, need to steer right.
Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution. */
        public enum Values : int
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        public const double MinimumValue = ( ( (double)-21470000 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)21470000 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -21470000;
        private const int _BaseMaximum = 21470000;
        public const int _DefaultBaseValue = 2147483647;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public XTE()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public XTE( double initialValue )
        {
            this.Value = initialValue;
        }

        public XTE( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-21470000 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)21470000 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " m";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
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
                        case (int)Values.Error:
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
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            XTE t = obj as XTE;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( XTE t )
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

        public static bool IsInRange( XTE myXTE )
        {
            return ( ( _BaseMinimum <= (int)myXTE.BaseValue ) &&
                     ( (int)myXTE.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( XTE myXTE )
        {
            return XTE.IsInRange( myXTE );
        }

        public static implicit operator XTE( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"XTE instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"XTE instantiated with baseValue ({baseValue}) < XTE.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new XTE();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator XTE( int baseValue )
        {
            var instance = new XTE();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class XTE

    //////////////////////////////////////////////////////////////////////////
    // MAGNETIC HEADING CORRECTION
    //////////////////////////////////////////////////////////////////////////
    public class MagneticHeadingCorrection : BaseNumericType
    {
        /* DD151: DF04 Angle, Signed
Angle from -3.1416 radians to +3.1416 radians (~180 deg) with 0.0001 radian (~0.006 deg) resolution.
Positive values are Easterly and negative values are Westerly */
        public enum Values : short
        {
            // 0x7fff
            Error = 32767,
        };

        public const double MinimumValue = ( ( (double)-31416 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)31416 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -31416;
        private const short _BaseMaximum = 31416;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public MagneticHeadingCorrection()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public MagneticHeadingCorrection( double initialValue )
        {
            this.Value = initialValue;
        }

        public MagneticHeadingCorrection( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-31416 * (double)1 ) / (double)10000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)31416 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " radian";

        public override double Resolution => ( (double)1 / (double)10000 );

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

            MagneticHeadingCorrection t = obj as MagneticHeadingCorrection;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( MagneticHeadingCorrection t )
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

        public static bool IsInRange( MagneticHeadingCorrection myMagneticHeadingCorrection )
        {
            return ( ( _BaseMinimum <= (short)myMagneticHeadingCorrection.BaseValue ) &&
                     ( (short)myMagneticHeadingCorrection.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( MagneticHeadingCorrection myMagneticHeadingCorrection )
        {
            return MagneticHeadingCorrection.IsInRange( myMagneticHeadingCorrection );
        }

        public static implicit operator MagneticHeadingCorrection( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"MagneticHeadingCorrection instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"MagneticHeadingCorrection instantiated with baseValue ({baseValue}) < MagneticHeadingCorrection.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new MagneticHeadingCorrection();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator MagneticHeadingCorrection( short baseValue )
        {
            var instance = new MagneticHeadingCorrection();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class MagneticHeadingCorrection

    //////////////////////////////////////////////////////////////////////////
    // GENERIC TIME OF DAY
    //////////////////////////////////////////////////////////////////////////
    public class GenericTimeOfDay : BaseNumericType
    {
        /* DD158: DF06 Time of day
24 hour clock, 0 = midnight. Time is in UTC. */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)86401 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 86401;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericTimeOfDay()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericTimeOfDay( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericTimeOfDay( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)86401 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " seconds";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 32;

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

            GenericTimeOfDay t = obj as GenericTimeOfDay;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericTimeOfDay t )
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

        public static bool IsInRange( GenericTimeOfDay myGenericTimeOfDay )
        {
            return ( ( _BaseMinimum <= (uint)myGenericTimeOfDay.BaseValue ) &&
                     ( (uint)myGenericTimeOfDay.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericTimeOfDay myGenericTimeOfDay )
        {
            return GenericTimeOfDay.IsInRange( myGenericTimeOfDay );
        }

        public static implicit operator GenericTimeOfDay( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"GenericTimeOfDay instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new GenericTimeOfDay();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericTimeOfDay( uint baseValue )
        {
            var instance = new GenericTimeOfDay();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericTimeOfDay

    //////////////////////////////////////////////////////////////////////////
    // BEARING
    //////////////////////////////////////////////////////////////////////////
    public class Bearing : BaseNumericType
    {
        /* DD164: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)62831 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 62831;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Bearing()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Bearing( double initialValue )
        {
            this.Value = initialValue;
        }

        public Bearing( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)62831 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " radian";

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

            Bearing t = obj as Bearing;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Bearing t )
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

        public static bool IsInRange( Bearing myBearing )
        {
            return ( ( _BaseMinimum <= (ushort)myBearing.BaseValue ) &&
                     ( (ushort)myBearing.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Bearing myBearing )
        {
            return Bearing.IsInRange( myBearing );
        }

        public static implicit operator Bearing( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Bearing instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Bearing();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Bearing( ushort baseValue )
        {
            var instance = new Bearing();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Bearing

    //////////////////////////////////////////////////////////////////////////
    // COURSE-OVER-GROUND
    //////////////////////////////////////////////////////////////////////////
    public class CourseOverGround : BaseNumericType
    {
        /* DD165: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)62831 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 62831;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CourseOverGround()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CourseOverGround( double initialValue )
        {
            this.Value = initialValue;
        }

        public CourseOverGround( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)62831 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " radian";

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

            CourseOverGround t = obj as CourseOverGround;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CourseOverGround t )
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

        public static bool IsInRange( CourseOverGround myCourseOverGround )
        {
            return ( ( _BaseMinimum <= (ushort)myCourseOverGround.BaseValue ) &&
                     ( (ushort)myCourseOverGround.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CourseOverGround myCourseOverGround )
        {
            return CourseOverGround.IsInRange( myCourseOverGround );
        }

        public static implicit operator CourseOverGround( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"CourseOverGround instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new CourseOverGround();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator CourseOverGround( ushort baseValue )
        {
            var instance = new CourseOverGround();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CourseOverGround

    //////////////////////////////////////////////////////////////////////////
    // DISTANCE, UNSIGNED
    //////////////////////////////////////////////////////////////////////////
    public class DistanceUnsigned : BaseNumericType
    {
        /* DD199: DF09 Distance
Distance from 0 m to 4.295 *10^7 m with 10^-2 deg (1 cm) resolution. */
        public enum Values : uint
        {
            // 0xffffffff
            Error = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)42950000 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 42950000;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DistanceUnsigned()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DistanceUnsigned( double initialValue )
        {
            this.Value = initialValue;
        }

        public DistanceUnsigned( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)42950000 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " m";

        public override double Resolution => ( (double)1 / (double)100 );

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

            DistanceUnsigned t = obj as DistanceUnsigned;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DistanceUnsigned t )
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

        public static bool IsInRange( DistanceUnsigned myDistanceUnsigned )
        {
            return ( ( _BaseMinimum <= (uint)myDistanceUnsigned.BaseValue ) &&
                     ( (uint)myDistanceUnsigned.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DistanceUnsigned myDistanceUnsigned )
        {
            return DistanceUnsigned.IsInRange( myDistanceUnsigned );
        }

        public static implicit operator DistanceUnsigned( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"DistanceUnsigned instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new DistanceUnsigned();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator DistanceUnsigned( uint baseValue )
        {
            var instance = new DistanceUnsigned();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DistanceUnsigned

    //////////////////////////////////////////////////////////////////////////
    // LATITUDE (EXTENDED RESOLUTION)
    //////////////////////////////////////////////////////////////////////////
    public class LatitudeExtendedResolution : BaseNumericType
    {
        /* DD202: DF76 Latitude (Extended)
Latitude from -90 deg to +90 deg with 10^-16 deg ( ~0.01 nm ) resolution. */
        public enum Values : long
        {
            // 0x7fffffffffffffff
            Error = 9223372036854775807,
        };

        public const double MinimumValue = ( ( (double)-900000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)900000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const long _BaseMinimum = -900000000000000000;
        private const long _BaseMaximum = 900000000000000000;
        public const long _DefaultBaseValue = 9223372036854775807;

        private const long _ScaleMultiplier = 10000000000000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LatitudeExtendedResolution()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LatitudeExtendedResolution( double initialValue )
        {
            this.Value = initialValue;
        }

        public LatitudeExtendedResolution( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-900000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)900000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;

        public override string Units => " deg";

        public override double Resolution => ( (double)1 / (double)10000000000000000 );

        public override uint BaseWidth => 64;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                long baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (long)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (long)( Values.Error );
                    }
                    else
                    {
                        baseValue = (long)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (long)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                long baseValue = (long)value;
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
                        case (long)Values.Error:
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
            return ( ( _BaseMinimum <= (long)this.BaseValue ) &&
                     ( (long)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            LatitudeExtendedResolution t = obj as LatitudeExtendedResolution;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LatitudeExtendedResolution t )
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

        public static bool IsInRange( LatitudeExtendedResolution myLatitudeExtendedResolution )
        {
            return ( ( _BaseMinimum <= (long)myLatitudeExtendedResolution.BaseValue ) &&
                     ( (long)myLatitudeExtendedResolution.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LatitudeExtendedResolution myLatitudeExtendedResolution )
        {
            return LatitudeExtendedResolution.IsInRange( myLatitudeExtendedResolution );
        }

        public static implicit operator LatitudeExtendedResolution( Int64 baseValue )
        {
            if ( baseValue > long.MaxValue )
            {
                throw new InvalidCastException( $"LatitudeExtendedResolution instantiated with baseValue ({baseValue}) > long.MaxValue ({long.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"LatitudeExtendedResolution instantiated with baseValue ({baseValue}) < LatitudeExtendedResolution.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new LatitudeExtendedResolution();
                instance.BaseValue = (long)baseValue;
                return instance;
            }
        }

    } // class LatitudeExtendedResolution

    //////////////////////////////////////////////////////////////////////////
    // LONGITUDE (EXTENDED RESOLUTION)
    //////////////////////////////////////////////////////////////////////////
    public class LongitudeExtendedResolution : BaseNumericType
    {
        /* DD203: DF77 Longitude (Extended)
Longitude from -180 deg to +180 deg with 10^-16 deg ( ~0.01 nm ) resolution. */
        public enum Values : long
        {
            // 0x7fffffffffffffff
            Error = 9223372036854775807,
        };

        public const double MinimumValue = ( ( (double)-1800000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)1800000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const long _BaseMinimum = -1800000000000000000;
        private const long _BaseMaximum = 1800000000000000000;
        public const long _DefaultBaseValue = 9223372036854775807;

        private const long _ScaleMultiplier = 10000000000000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LongitudeExtendedResolution()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LongitudeExtendedResolution( double initialValue )
        {
            this.Value = initialValue;
        }

        public LongitudeExtendedResolution( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-1800000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)1800000000000000000 * (double)1 ) / (double)10000000000000000 ) + 0.0;

        public override string Units => " deg";

        public override double Resolution => ( (double)1 / (double)10000000000000000 );

        public override uint BaseWidth => 64;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                long baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (long)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (long)( Values.Error );
                    }
                    else
                    {
                        baseValue = (long)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (long)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                long baseValue = (long)value;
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
                        case (long)Values.Error:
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
            return ( ( _BaseMinimum <= (long)this.BaseValue ) &&
                     ( (long)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            LongitudeExtendedResolution t = obj as LongitudeExtendedResolution;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LongitudeExtendedResolution t )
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

        public static bool IsInRange( LongitudeExtendedResolution myLongitudeExtendedResolution )
        {
            return ( ( _BaseMinimum <= (long)myLongitudeExtendedResolution.BaseValue ) &&
                     ( (long)myLongitudeExtendedResolution.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LongitudeExtendedResolution myLongitudeExtendedResolution )
        {
            return LongitudeExtendedResolution.IsInRange( myLongitudeExtendedResolution );
        }

        public static implicit operator LongitudeExtendedResolution( Int64 baseValue )
        {
            if ( baseValue > long.MaxValue )
            {
                throw new InvalidCastException( $"LongitudeExtendedResolution instantiated with baseValue ({baseValue}) > long.MaxValue ({long.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"LongitudeExtendedResolution instantiated with baseValue ({baseValue}) < LongitudeExtendedResolution.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new LongitudeExtendedResolution();
                instance.BaseValue = (long)baseValue;
                return instance;
            }
        }

    } // class LongitudeExtendedResolution

    //////////////////////////////////////////////////////////////////////////
    // ALTITUDE (EXTENDED RESOLUTION)
    //////////////////////////////////////////////////////////////////////////
    public class AltitudeExtendedResolution : BaseNumericType
    {
        /* DD204: DF78 Distance (Extended)
Distance from -9.233 *10^12 m to 9.233 *10^12 m with 10^-6 deg ( 1 micro metre ) resolution. */
        public enum Values : long
        {
            // 0x7fffffffffffffff
            Error = 9223372036854775807,
        };

        public const double MinimumValue = ( ( (double)-9223000000000 * (double)1 ) / (double)1000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)9223000000000 * (double)1 ) / (double)1000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const long _BaseMinimum = -9223000000000;
        private const long _BaseMaximum = 9223000000000;
        public const long _DefaultBaseValue = 9223372036854775807;

        private const long _ScaleMultiplier = 1000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AltitudeExtendedResolution()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AltitudeExtendedResolution( double initialValue )
        {
            this.Value = initialValue;
        }

        public AltitudeExtendedResolution( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-9223000000000 * (double)1 ) / (double)1000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)9223000000000 * (double)1 ) / (double)1000000 ) + 0.0;

        public override string Units => " m";

        public override double Resolution => ( (double)1 / (double)1000000 );

        public override uint BaseWidth => 64;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                long baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (long)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (long)( Values.Error );
                    }
                    else
                    {
                        baseValue = (long)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (long)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                long baseValue = (long)value;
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
                        case (long)Values.Error:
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
            return ( ( _BaseMinimum <= (long)this.BaseValue ) &&
                     ( (long)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            AltitudeExtendedResolution t = obj as AltitudeExtendedResolution;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AltitudeExtendedResolution t )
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

        public static bool IsInRange( AltitudeExtendedResolution myAltitudeExtendedResolution )
        {
            return ( ( _BaseMinimum <= (long)myAltitudeExtendedResolution.BaseValue ) &&
                     ( (long)myAltitudeExtendedResolution.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AltitudeExtendedResolution myAltitudeExtendedResolution )
        {
            return AltitudeExtendedResolution.IsInRange( myAltitudeExtendedResolution );
        }

        public static implicit operator AltitudeExtendedResolution( Int64 baseValue )
        {
            if ( baseValue > long.MaxValue )
            {
                throw new InvalidCastException( $"AltitudeExtendedResolution instantiated with baseValue ({baseValue}) > long.MaxValue ({long.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"AltitudeExtendedResolution instantiated with baseValue ({baseValue}) < AltitudeExtendedResolution.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new AltitudeExtendedResolution();
                instance.BaseValue = (long)baseValue;
                return instance;
            }
        }

    } // class AltitudeExtendedResolution

    //////////////////////////////////////////////////////////////////////////
    // RATE OF TURN
    //////////////////////////////////////////////////////////////////////////
    public class RateofTurn : BaseNumericType
    {
        /* DD224: DF85: Angular rate, signed - Precise
Angular rate from -67.0 radians/second to +67.0 radians/second with 1/32 x 10E-6 rad/s resolution.
+ = Bow turning to starboard, 1 deg/min = .00029 rad/sec */
        public enum Values : int
        {
            // 0x7fffffff
            Error = 2147483647,
        };

        public const double MinimumValue = ( ( (double)-2144000000 * (double)1 ) / (double)32000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)2144000000 * (double)1 ) / (double)32000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -2144000000;
        private const int _BaseMaximum = 2144000000;
        public const int _DefaultBaseValue = 2147483647;

        private const long _ScaleMultiplier = 32000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RateofTurn()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RateofTurn( double initialValue )
        {
            this.Value = initialValue;
        }

        public RateofTurn( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-2144000000 * (double)1 ) / (double)32000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)2144000000 * (double)1 ) / (double)32000000 ) + 0.0;

        public override string Units => " rad/s";

        public override double Resolution => ( (double)1 / (double)32000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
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
                        case (int)Values.Error:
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
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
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

            RateofTurn t = obj as RateofTurn;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RateofTurn t )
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

        public static bool IsInRange( RateofTurn myRateofTurn )
        {
            return ( ( _BaseMinimum <= (int)myRateofTurn.BaseValue ) &&
                     ( (int)myRateofTurn.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RateofTurn myRateofTurn )
        {
            return RateofTurn.IsInRange( myRateofTurn );
        }

        public static implicit operator RateofTurn( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"RateofTurn instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"RateofTurn instantiated with baseValue ({baseValue}) < RateofTurn.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new RateofTurn();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator RateofTurn( int baseValue )
        {
            var instance = new RateofTurn();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RateofTurn

    //////////////////////////////////////////////////////////////////////////
    // GENERIC SPEED, SIGNED - LARGE
    //////////////////////////////////////////////////////////////////////////
    public class GenericSpeedSignedLarge : BaseNumericType
    {
        /* DD228: DF87 Speed, signed - large
Positive values represent ahead or starboard transverse speed and negative values represent astern or port transverse speed.
Speed from 327.66 m/s to +327.32 m/s with 0.01 m/s resolution. */
        public enum Values : short
        {
            // 0x7fff
            Error = 32767,
        };

        public const double MinimumValue = ( ( (double)-32766 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32766;
        private const short _BaseMaximum = 32766;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericSpeedSignedLarge()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericSpeedSignedLarge( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericSpeedSignedLarge( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-32766 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " m/s";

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

            GenericSpeedSignedLarge t = obj as GenericSpeedSignedLarge;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericSpeedSignedLarge t )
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

        public static bool IsInRange( GenericSpeedSignedLarge myGenericSpeedSignedLarge )
        {
            return ( ( _BaseMinimum <= (short)myGenericSpeedSignedLarge.BaseValue ) &&
                     ( (short)myGenericSpeedSignedLarge.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericSpeedSignedLarge myGenericSpeedSignedLarge )
        {
            return GenericSpeedSignedLarge.IsInRange( myGenericSpeedSignedLarge );
        }

        public static implicit operator GenericSpeedSignedLarge( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"GenericSpeedSignedLarge instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"GenericSpeedSignedLarge instantiated with baseValue ({baseValue}) < GenericSpeedSignedLarge.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new GenericSpeedSignedLarge();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericSpeedSignedLarge( short baseValue )
        {
            var instance = new GenericSpeedSignedLarge();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericSpeedSignedLarge

    //////////////////////////////////////////////////////////////////////////
    // LOAD EQUIVALENCY NUMBER
    //////////////////////////////////////////////////////////////////////////
    public class LoadEquivalencyNumber : BaseNumericType
    {
        /* DD257: DF53 Integer, 8 bit unsigned
The "Load Equivalency Number" is defined in the NMEA 2000 Standard's Main
Document in section 2.4.7 Interface Power. Please consult this for details */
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
        public LoadEquivalencyNumber()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LoadEquivalencyNumber( double initialValue )
        {
            this.Value = initialValue;
        }

        public LoadEquivalencyNumber( Values initialValue )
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

            LoadEquivalencyNumber t = obj as LoadEquivalencyNumber;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LoadEquivalencyNumber t )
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

        public static bool IsInRange( LoadEquivalencyNumber myLoadEquivalencyNumber )
        {
            return ( ( _BaseMinimum <= (byte)myLoadEquivalencyNumber.BaseValue ) &&
                     ( (byte)myLoadEquivalencyNumber.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LoadEquivalencyNumber myLoadEquivalencyNumber )
        {
            return LoadEquivalencyNumber.IsInRange( myLoadEquivalencyNumber );
        }

        public static implicit operator LoadEquivalencyNumber( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"LoadEquivalencyNumber instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new LoadEquivalencyNumber();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator LoadEquivalencyNumber( byte baseValue )
        {
            var instance = new LoadEquivalencyNumber();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LoadEquivalencyNumber

    //////////////////////////////////////////////////////////////////////////
    // DATA INTERVAL
    //////////////////////////////////////////////////////////////////////////
    public class DataInterval : BaseNumericType
    {
        /* DD383: DF116 Time Interval, .001 sec */
        public enum Values : ushort
        {
            // 0xffff
            DataNotAvailable = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Reserved = 65533,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1000 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)1000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DataInterval()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DataInterval( double initialValue )
        {
            this.Value = initialValue;
        }

        public DataInterval( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)1000 ) + 0.0;

        public override string Units => " seconds";

        public override double Resolution => ( (double)1 / (double)1000 );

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
                        case (ushort)Values.Reserved:
                        case (ushort)Values.Error:
                        case (ushort)Values.DataNotAvailable:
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
            case (ushort)Values.Reserved:
            case (ushort)Values.DataNotAvailable:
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

            DataInterval t = obj as DataInterval;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DataInterval t )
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

        public static bool IsInRange( DataInterval myDataInterval )
        {
            return ( ( _BaseMinimum <= (ushort)myDataInterval.BaseValue ) &&
                     ( (ushort)myDataInterval.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DataInterval myDataInterval )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myDataInterval.BaseValue)
            {
            case (ushort)Values.Reserved:
            case (ushort)Values.DataNotAvailable:
                return true;
            default:
                break;
            }

            return DataInterval.IsInRange( myDataInterval );
        }

        public static implicit operator DataInterval( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"DataInterval instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new DataInterval();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator DataInterval( ushort baseValue )
        {
            var instance = new DataInterval();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DataInterval

    //////////////////////////////////////////////////////////////////////////
    // RATE OF ROTATION
    //////////////////////////////////////////////////////////////////////////
    public class RateOfRotation : BaseNumericType
    {
        /* DD129: DF72 Rotational Rate, Unsigned */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)4 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)4 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 4;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RateOfRotation()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RateOfRotation( double initialValue )
        {
            this.Value = initialValue;
        }

        public RateOfRotation( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)4 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)4 );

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

            RateOfRotation t = obj as RateOfRotation;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RateOfRotation t )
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

        public static bool IsInRange( RateOfRotation myRateOfRotation )
        {
            return ( ( _BaseMinimum <= (ushort)myRateOfRotation.BaseValue ) &&
                     ( (ushort)myRateOfRotation.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RateOfRotation myRateOfRotation )
        {
            return RateOfRotation.IsInRange( myRateOfRotation );
        }

        public static implicit operator RateOfRotation( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RateOfRotation instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RateOfRotation();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RateOfRotation( ushort baseValue )
        {
            var instance = new RateOfRotation();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RateOfRotation

    //////////////////////////////////////////////////////////////////////////
    // GENERIC PRESSURE
    //////////////////////////////////////////////////////////////////////////
    public class GenericPressure : BaseNumericType
    {
        /* DD049: DF47 Pressure, Medium */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericPressure()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericPressure( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericPressure( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65532 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " Pa";

        public override double Resolution => ( (double)100 / (double)1 );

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

            GenericPressure t = obj as GenericPressure;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericPressure t )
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

        public static bool IsInRange( GenericPressure myGenericPressure )
        {
            return ( ( _BaseMinimum <= (ushort)myGenericPressure.BaseValue ) &&
                     ( (ushort)myGenericPressure.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericPressure myGenericPressure )
        {
            return GenericPressure.IsInRange( myGenericPressure );
        }

        public static implicit operator GenericPressure( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"GenericPressure instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new GenericPressure();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericPressure( ushort baseValue )
        {
            var instance = new GenericPressure();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericPressure

    //////////////////////////////////////////////////////////////////////////
    // GENERIC PRESSURE, HIGH
    //////////////////////////////////////////////////////////////////////////
    public class GenericPressureHigh : BaseNumericType
    {
        /* DD225: DF29 Pressure */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1000 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1000 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1000;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericPressureHigh()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericPressureHigh( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericPressureHigh( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1000 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65532 * (double)1000 ) / (double)1 ) + 0.0;

        public override string Units => " Pa";

        public override double Resolution => ( (double)1000 / (double)1 );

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

            GenericPressureHigh t = obj as GenericPressureHigh;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericPressureHigh t )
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

        public static bool IsInRange( GenericPressureHigh myGenericPressureHigh )
        {
            return ( ( _BaseMinimum <= (ushort)myGenericPressureHigh.BaseValue ) &&
                     ( (ushort)myGenericPressureHigh.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericPressureHigh myGenericPressureHigh )
        {
            return GenericPressureHigh.IsInRange( myGenericPressureHigh );
        }

        public static implicit operator GenericPressureHigh( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"GenericPressureHigh instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new GenericPressureHigh();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericPressureHigh( ushort baseValue )
        {
            var instance = new GenericPressureHigh();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericPressureHigh

    //////////////////////////////////////////////////////////////////////////
    // GENERIC PERCENT OF RANGE
    //////////////////////////////////////////////////////////////////////////
    public class GenericPercentOfRange : BaseNumericType
    {
        /* DD138: DF30 Percent, Relative Measure */
        public enum Values : sbyte
        {
            // 0x7f
            Error = 127,
        };

        public const double MinimumValue = ( ( (double)-124 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)124 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const sbyte _BaseMinimum = -124;
        private const sbyte _BaseMaximum = 124;
        public const sbyte _DefaultBaseValue = 127;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericPercentOfRange()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericPercentOfRange( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericPercentOfRange( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-124 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)124 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)1 );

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

            GenericPercentOfRange t = obj as GenericPercentOfRange;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericPercentOfRange t )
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

        public static bool IsInRange( GenericPercentOfRange myGenericPercentOfRange )
        {
            return ( ( _BaseMinimum <= (sbyte)myGenericPercentOfRange.BaseValue ) &&
                     ( (sbyte)myGenericPercentOfRange.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericPercentOfRange myGenericPercentOfRange )
        {
            return GenericPercentOfRange.IsInRange( myGenericPercentOfRange );
        }

        public static implicit operator GenericPercentOfRange( Int64 baseValue )
        {
            if ( baseValue > sbyte.MaxValue )
            {
                throw new InvalidCastException( $"GenericPercentOfRange instantiated with baseValue ({baseValue}) > sbyte.MaxValue ({sbyte.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"GenericPercentOfRange instantiated with baseValue ({baseValue}) < GenericPercentOfRange.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new GenericPercentOfRange();
                instance.BaseValue = (sbyte)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericPercentOfRange( sbyte baseValue )
        {
            var instance = new GenericPercentOfRange();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericPercentOfRange

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE, HIGH
    //////////////////////////////////////////////////////////////////////////
    public class TemperatureHigh : BaseNumericType
    {
        /* DD130: DF38 Temperature, High */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TemperatureHigh()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TemperatureHigh( double initialValue )
        {
            this.Value = initialValue;
        }

        public TemperatureHigh( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65532 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " K";

        public override double Resolution => ( (double)1 / (double)10 );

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

            TemperatureHigh t = obj as TemperatureHigh;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TemperatureHigh t )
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

        public static bool IsInRange( TemperatureHigh myTemperatureHigh )
        {
            return ( ( _BaseMinimum <= (ushort)myTemperatureHigh.BaseValue ) &&
                     ( (ushort)myTemperatureHigh.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TemperatureHigh myTemperatureHigh )
        {
            return TemperatureHigh.IsInRange( myTemperatureHigh );
        }

        public static implicit operator TemperatureHigh( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"TemperatureHigh instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new TemperatureHigh();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator TemperatureHigh( ushort baseValue )
        {
            var instance = new TemperatureHigh();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TemperatureHigh

    //////////////////////////////////////////////////////////////////////////
    // GENERIC TEMPERATURE
    //////////////////////////////////////////////////////////////////////////
    public class GenericTemperature : BaseNumericType
    {
        /* DD043: DF39 Temperature, Low */
        public enum Values : ushort
        {
            // 0xffff
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)65532 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65532;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GenericTemperature()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GenericTemperature( double initialValue )
        {
            this.Value = initialValue;
        }

        public GenericTemperature( Values initialValue )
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

        public override string Units => " K";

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

            GenericTemperature t = obj as GenericTemperature;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GenericTemperature t )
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

        public static bool IsInRange( GenericTemperature myGenericTemperature )
        {
            return ( ( _BaseMinimum <= (ushort)myGenericTemperature.BaseValue ) &&
                     ( (ushort)myGenericTemperature.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GenericTemperature myGenericTemperature )
        {
            return GenericTemperature.IsInRange( myGenericTemperature );
        }

        public static implicit operator GenericTemperature( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"GenericTemperature instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new GenericTemperature();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator GenericTemperature( ushort baseValue )
        {
            var instance = new GenericTemperature();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GenericTemperature

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, DC
    //////////////////////////////////////////////////////////////////////////
    public class VoltageDC : BaseNumericType
    {
        /* DD136: DF42 Voltage, High */
        public enum Values : short
        {
            // 0x7fff
            Error = 32767,
        };

        public const double MinimumValue = ( ( (double)-32764 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)32764 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32764;
        private const short _BaseMaximum = 32764;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageDC()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageDC( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageDC( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-32764 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32764 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " V";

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

            VoltageDC t = obj as VoltageDC;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageDC t )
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

        public static bool IsInRange( VoltageDC myVoltageDC )
        {
            return ( ( _BaseMinimum <= (short)myVoltageDC.BaseValue ) &&
                     ( (short)myVoltageDC.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageDC myVoltageDC )
        {
            return VoltageDC.IsInRange( myVoltageDC );
        }

        public static implicit operator VoltageDC( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"VoltageDC instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"VoltageDC instantiated with baseValue ({baseValue}) < VoltageDC.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new VoltageDC();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageDC( short baseValue )
        {
            var instance = new VoltageDC();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageDC

    //////////////////////////////////////////////////////////////////////////
    // FLOW RATE, LOW
    //////////////////////////////////////////////////////////////////////////
    public class FlowRateLow : BaseNumericType
    {
        /* DD131: DF18 Flow Rate, Low */
        public enum Values : short
        {
            // 0x7fff
            Error = 32767,
        };

        public const double MinimumValue = ( ( (double)-32764 * (double)1 ) / (double)10000 ) + 0.0;
        public const double MaximumValue = ( ( (double)32764 * (double)1 ) / (double)10000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32764;
        private const short _BaseMaximum = 32764;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 10000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FlowRateLow()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public FlowRateLow( double initialValue )
        {
            this.Value = initialValue;
        }

        public FlowRateLow( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)-32764 * (double)1 ) / (double)10000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32764 * (double)1 ) / (double)10000 ) + 0.0;

        public override string Units => " m^3/h";

        public override double Resolution => ( (double)1 / (double)10000 );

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

            FlowRateLow t = obj as FlowRateLow;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( FlowRateLow t )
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

        public static bool IsInRange( FlowRateLow myFlowRateLow )
        {
            return ( ( _BaseMinimum <= (short)myFlowRateLow.BaseValue ) &&
                     ( (short)myFlowRateLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( FlowRateLow myFlowRateLow )
        {
            return FlowRateLow.IsInRange( myFlowRateLow );
        }

        public static implicit operator FlowRateLow( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"FlowRateLow instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"FlowRateLow instantiated with baseValue ({baseValue}) < FlowRateLow.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new FlowRateLow();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator FlowRateLow( short baseValue )
        {
            var instance = new FlowRateLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class FlowRateLow

    //////////////////////////////////////////////////////////////////////////
    // RUN TIME, ENGINE
    //////////////////////////////////////////////////////////////////////////
    public class RunTimeEngine : BaseNumericType
    {
        /* DD132: DF67 Time Interval, Large */
        public enum Values : uint
        {
            // 0xffffffff
            Error = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294000000 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294000000;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RunTimeEngine()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RunTimeEngine( double initialValue )
        {
            this.Value = initialValue;
        }

        public RunTimeEngine( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)4294000000 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " seconds";

        public override double Resolution => ( (double)1 / (double)1 );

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

            RunTimeEngine t = obj as RunTimeEngine;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RunTimeEngine t )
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

        public static bool IsInRange( RunTimeEngine myRunTimeEngine )
        {
            return ( ( _BaseMinimum <= (uint)myRunTimeEngine.BaseValue ) &&
                     ( (uint)myRunTimeEngine.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RunTimeEngine myRunTimeEngine )
        {
            return RunTimeEngine.IsInRange( myRunTimeEngine );
        }

        public static implicit operator RunTimeEngine( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"RunTimeEngine instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new RunTimeEngine();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator RunTimeEngine( uint baseValue )
        {
            var instance = new RunTimeEngine();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RunTimeEngine


// Structs


    // Type Metadata:
    public static class GenericStatusPairMetadata
    {
        public const uint Width = 2;
    }

    public static class ModeDataMetadata
    {
        public const uint Width = 4;
    }

    public static class ErrorCodesAcknowledgementMetadata
    {
        public const uint Width = 4;
    }

    public static class ModeGNSSMetadata
    {
        public const uint Width = 3;
    }

    public static class TimeSourceMetadata
    {
        public const uint Width = 4;
    }

    public static class QualityGNSSMetadata
    {
        public const uint Width = 4;
    }

    public static class DirectionReferenceMetadata
    {
        public const uint Width = 2;
    }

    public static class CalculationTypeMetadata
    {
        public const uint Width = 2;
    }

    public static class ErrorCodesTransmitIntervalAcknowledgementMetadata
    {
        public const uint Width = 4;
    }

    public static class ErrorCodesCommandAcknowledgementMetadata
    {
        public const uint Width = 4;
    }

    public static class GroupFunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class PrioritySetMetadata
    {
        public const uint Width = 4;
    }

    public static class TypeOfSystemMetadata
    {
        public const uint Width = 4;
    }

    public static class GNSSIntegrityMetadata
    {
        public const uint Width = 2;
    }

    public static class NMEACertificationLevelMetadata
    {
        public const uint Width = 8;
    }

    public static class CANStateMetadata
    {
        public const uint Width = 2;
    }

    public static class DeviceStatusMetadata
    {
        public const uint Width = 2;
    }

    public static class TransmittedPGNGroupFunctionCodeMetadata
    {
        public const uint Width = 8;
    }

    public static class EngineDiscreteWarningStatus1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class EngineDiscreteWarningStatus2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class PGNMetadata
    {
        public const uint Width = 24;
    }

    public static class GenericCounterShortMetadata
    {
        public const uint Width = 8;
    }

    public static class GenericNumericIDMediumMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericNumericIDLargeMetadata
    {
        public const uint Width = 32;
    }

    public static class LatitudeWGS84Metadata
    {
        public const uint Width = 32;
    }

    public static class LongitudeWGS84Metadata
    {
        public const uint Width = 32;
    }

    public static class GenericDateMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericSpeedMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentFlowDirectionMetadata
    {
        public const uint Width = 16;
    }

    public static class DOPMetadata
    {
        public const uint Width = 16;
    }

    public static class SequenceIDMetadata
    {
        public const uint Width = 8;
    }

    public static class GeoidalSeparationMetadata
    {
        public const uint Width = 32;
    }

    public static class HeadingSensorReadingMetadata
    {
        public const uint Width = 16;
    }

    public static class XTEMetadata
    {
        public const uint Width = 32;
    }

    public static class MagneticHeadingCorrectionMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericTimeOfDayMetadata
    {
        public const uint Width = 32;
    }

    public static class BearingMetadata
    {
        public const uint Width = 16;
    }

    public static class CourseOverGroundMetadata
    {
        public const uint Width = 16;
    }

    public static class DistanceUnsignedMetadata
    {
        public const uint Width = 32;
    }

    public static class LatitudeExtendedResolutionMetadata
    {
        public const uint Width = 64;
    }

    public static class LongitudeExtendedResolutionMetadata
    {
        public const uint Width = 64;
    }

    public static class AltitudeExtendedResolutionMetadata
    {
        public const uint Width = 64;
    }

    public static class RateofTurnMetadata
    {
        public const uint Width = 32;
    }

    public static class GenericSpeedSignedLargeMetadata
    {
        public const uint Width = 16;
    }

    public static class LoadEquivalencyNumberMetadata
    {
        public const uint Width = 8;
    }

    public static class DataIntervalMetadata
    {
        public const uint Width = 16;
    }

    public static class RateOfRotationMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericPressureMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericPressureHighMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericPercentOfRangeMetadata
    {
        public const uint Width = 8;
    }

    public static class TemperatureHighMetadata
    {
        public const uint Width = 16;
    }

    public static class GenericTemperatureMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageDCMetadata
    {
        public const uint Width = 16;
    }

    public static class FlowRateLowMetadata
    {
        public const uint Width = 16;
    }

    public static class RunTimeEngineMetadata
    {
        public const uint Width = 32;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class NMEA2000TypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.NMEA2000Types.GenericStatusPair value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.GenericStatusPair value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA2000Types.GenericStatusPair)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.ModeData value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.ModeData value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.ModeData)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.ErrorCodesAcknowledgement)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.ModeGNSS value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.ModeGNSS value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.NMEA2000Types.ModeGNSS)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.TimeSource value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.TimeSource value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.TimeSource)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.QualityGNSS value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.QualityGNSS value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.QualityGNSS)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.DirectionReference value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.DirectionReference value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA2000Types.DirectionReference)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.CalculationType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.CalculationType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA2000Types.CalculationType)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.ErrorCodesTransmitIntervalAcknowledgement)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.ErrorCodesCommandAcknowledgement)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.GroupFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.GroupFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA2000Types.GroupFunction)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.PrioritySet value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.PrioritySet value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.PrioritySet)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.TypeOfSystem value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.TypeOfSystem value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA2000Types.TypeOfSystem)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.GNSSIntegrity value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.GNSSIntegrity value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA2000Types.GNSSIntegrity)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.NMEACertificationLevel value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.NMEACertificationLevel value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA2000Types.NMEACertificationLevel)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.CANState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.CANState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA2000Types.CANState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.DeviceStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.DeviceStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA2000Types.DeviceStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA2000Types.TransmittedPGNGroupFunctionCode)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.NMEA2000Types.EngineDiscreteWarningStatus2FlagID)( newValue );
        }

     }
}

