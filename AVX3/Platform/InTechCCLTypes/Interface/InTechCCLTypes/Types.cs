/// Protocol level InTechCCLTypes formats definition, version 0.21,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/InTechCCLTypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.InTechCCLTypes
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

            if ( value is HamJet.Types.InTechCCLTypes.Discrete myDiscrete )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myDiscrete );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ButtonState myButtonState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myButtonState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SleepRequest mySleepRequest )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( mySleepRequest );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SilentRequest mySilentRequest )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( mySilentRequest );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SwitchStateDemand mySwitchStateDemand )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( mySwitchStateDemand );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.RestartSignal myRestartSignal )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myRestartSignal );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SwitchStateFeedback mySwitchStateFeedback )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( mySwitchStateFeedback );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback myAggregatedSwitchStateFeedback )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myAggregatedSwitchStateFeedback );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.FakeDisconnectDemand myFakeDisconnectDemand )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myFakeDisconnectDemand );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.AirConditioningPrecondition myAirConditioningPrecondition )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myAirConditioningPrecondition );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.LockState myLockState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myLockState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.CCSPlugType myCCSPlugType )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myCCSPlugType );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber myEVSEIDSequenceNumber )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myEVSEIDSequenceNumber );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.CCLState myCCLState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myCCLState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.WakeupReason myWakeupReason )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myWakeupReason );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEACDCParameterID myEVSEACDCParameterID )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myEVSEACDCParameterID );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.HighVoltageSwitchState myHighVoltageSwitchState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myHighVoltageSwitchState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEStatus myEVSEStatus )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myEVSEStatus );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ChargingProtocol myChargingProtocol )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myChargingProtocol );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ChargingMode myChargingMode )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myChargingMode );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.PlugState myPlugState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myPlugState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEState myEVSEState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myEVSEState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID myVDV261VehicleConditioningParameterID )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myVDV261VehicleConditioningParameterID );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ControlPilotState myControlPilotState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myControlPilotState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.VCUErrorNumber myVCUErrorNumber )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myVCUErrorNumber );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEPrecondition myEVSEPrecondition )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myEVSEPrecondition );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.CCLErrorNumber myCCLErrorNumber )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myCCLErrorNumber );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.VDV261ChargeState myVDV261ChargeState )
            {
                isValid = HamJet.Types.InTechCCLTypes.TypeHelpers.IsValid( myVDV261ChargeState );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.InTechCCLTypes.Discrete myDiscrete )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myDiscrete );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ButtonState myButtonState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myButtonState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SleepRequest mySleepRequest )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( mySleepRequest );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SilentRequest mySilentRequest )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( mySilentRequest );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SwitchStateDemand mySwitchStateDemand )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( mySwitchStateDemand );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.RestartSignal myRestartSignal )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myRestartSignal );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.SwitchStateFeedback mySwitchStateFeedback )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( mySwitchStateFeedback );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback myAggregatedSwitchStateFeedback )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myAggregatedSwitchStateFeedback );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.FakeDisconnectDemand myFakeDisconnectDemand )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myFakeDisconnectDemand );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.AirConditioningPrecondition myAirConditioningPrecondition )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myAirConditioningPrecondition );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.LockState myLockState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myLockState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.CCSPlugType myCCSPlugType )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myCCSPlugType );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber myEVSEIDSequenceNumber )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myEVSEIDSequenceNumber );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.CCLState myCCLState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myCCLState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.WakeupReason myWakeupReason )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myWakeupReason );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEACDCParameterID myEVSEACDCParameterID )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myEVSEACDCParameterID );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.HighVoltageSwitchState myHighVoltageSwitchState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myHighVoltageSwitchState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEStatus myEVSEStatus )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myEVSEStatus );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ChargingProtocol myChargingProtocol )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myChargingProtocol );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ChargingMode myChargingMode )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myChargingMode );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.PlugState myPlugState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myPlugState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEState myEVSEState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myEVSEState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID myVDV261VehicleConditioningParameterID )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myVDV261VehicleConditioningParameterID );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.ControlPilotState myControlPilotState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myControlPilotState );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.VCUErrorNumber myVCUErrorNumber )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myVCUErrorNumber );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.EVSEPrecondition myEVSEPrecondition )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myEVSEPrecondition );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.CCLErrorNumber myCCLErrorNumber )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myCCLErrorNumber );
            }
            else if ( value is HamJet.Types.InTechCCLTypes.VDV261ChargeState myVDV261ChargeState )
            {
                isInRange = HamJet.Types.InTechCCLTypes.TypeHelpers.IsInRange( myVDV261ChargeState );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.InTechCCLTypes.Discrete myDiscrete )
        {
            switch ( myDiscrete )
            {
                case Discrete.False:
                case Discrete.True:
                case Discrete.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.Discrete myDiscrete )
        {
            switch ( myDiscrete )
            {
                case Discrete.False:
                case Discrete.True:
                case Discrete.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.ButtonState myButtonState )
        {
            switch ( myButtonState )
            {
                case ButtonState.NotPressed:
                case ButtonState.Pressed:
                case ButtonState.Error:
                case ButtonState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.ButtonState myButtonState )
        {
            switch ( myButtonState )
            {
                case ButtonState.NotPressed:
                case ButtonState.Pressed:
                case ButtonState.Error:
                case ButtonState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.SleepRequest mySleepRequest )
        {
            switch ( mySleepRequest )
            {
                case SleepRequest.None:
                case SleepRequest.PreventSleep:
                case SleepRequest.ForceSleep:
                case SleepRequest.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.SleepRequest mySleepRequest )
        {
            switch ( mySleepRequest )
            {
                case SleepRequest.None:
                case SleepRequest.PreventSleep:
                case SleepRequest.ForceSleep:
                case SleepRequest.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.SilentRequest mySilentRequest )
        {
            switch ( mySilentRequest )
            {
                case SilentRequest.None:
                case SilentRequest.ForceSilent:
                case SilentRequest.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.SilentRequest mySilentRequest )
        {
            switch ( mySilentRequest )
            {
                case SilentRequest.None:
                case SilentRequest.ForceSilent:
                case SilentRequest.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.SwitchStateDemand mySwitchStateDemand )
        {
            switch ( mySwitchStateDemand )
            {
                case SwitchStateDemand.Open:
                case SwitchStateDemand.Closed:
                case SwitchStateDemand.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.SwitchStateDemand mySwitchStateDemand )
        {
            switch ( mySwitchStateDemand )
            {
                case SwitchStateDemand.Open:
                case SwitchStateDemand.Closed:
                case SwitchStateDemand.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.RestartSignal myRestartSignal )
        {
            switch ( myRestartSignal )
            {
                case RestartSignal.False:
                case RestartSignal.True:
                case RestartSignal.Abort:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.RestartSignal myRestartSignal )
        {
            switch ( myRestartSignal )
            {
                case RestartSignal.False:
                case RestartSignal.True:
                case RestartSignal.Abort:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.SwitchStateFeedback mySwitchStateFeedback )
        {
            switch ( mySwitchStateFeedback )
            {
                case SwitchStateFeedback.Open:
                case SwitchStateFeedback.Closed:
                case SwitchStateFeedback.Error:
                case SwitchStateFeedback.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.SwitchStateFeedback mySwitchStateFeedback )
        {
            switch ( mySwitchStateFeedback )
            {
                case SwitchStateFeedback.Open:
                case SwitchStateFeedback.Closed:
                case SwitchStateFeedback.Error:
                case SwitchStateFeedback.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback myAggregatedSwitchStateFeedback )
        {
            switch ( myAggregatedSwitchStateFeedback )
            {
                case AggregatedSwitchStateFeedback.SignalNotAvailable0b00:
                case AggregatedSwitchStateFeedback.Low:
                case AggregatedSwitchStateFeedback.High:
                case AggregatedSwitchStateFeedback.SignalNotAvailable0b11:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback myAggregatedSwitchStateFeedback )
        {
            switch ( myAggregatedSwitchStateFeedback )
            {
                case AggregatedSwitchStateFeedback.SignalNotAvailable0b00:
                case AggregatedSwitchStateFeedback.Low:
                case AggregatedSwitchStateFeedback.High:
                case AggregatedSwitchStateFeedback.SignalNotAvailable0b11:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.FakeDisconnectDemand myFakeDisconnectDemand )
        {
            switch ( myFakeDisconnectDemand )
            {
                case FakeDisconnectDemand.SignalNotAvailable:
                case FakeDisconnectDemand.Default:
                case FakeDisconnectDemand.Disconnect:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.FakeDisconnectDemand myFakeDisconnectDemand )
        {
            switch ( myFakeDisconnectDemand )
            {
                case FakeDisconnectDemand.SignalNotAvailable:
                case FakeDisconnectDemand.Default:
                case FakeDisconnectDemand.Disconnect:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.AirConditioningPrecondition myAirConditioningPrecondition )
        {
            switch ( myAirConditioningPrecondition )
            {
                case AirConditioningPrecondition.OnlyWarmWaterandVentilation:
                case AirConditioningPrecondition.HotWaterandHeating:
                case AirConditioningPrecondition.NoHotWaterCoolingorVent:
                case AirConditioningPrecondition.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.AirConditioningPrecondition myAirConditioningPrecondition )
        {
            switch ( myAirConditioningPrecondition )
            {
                case AirConditioningPrecondition.OnlyWarmWaterandVentilation:
                case AirConditioningPrecondition.HotWaterandHeating:
                case AirConditioningPrecondition.NoHotWaterCoolingorVent:
                case AirConditioningPrecondition.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.LockState myLockState )
        {
            switch ( myLockState )
            {
                case LockState.LockOpen:
                case LockState.LockClosed:
                case LockState.Error:
                case LockState.Moving:
                case LockState.Unclear:
                case LockState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.LockState myLockState )
        {
            switch ( myLockState )
            {
                case LockState.LockOpen:
                case LockState.LockClosed:
                case LockState.Error:
                case LockState.Moving:
                case LockState.Unclear:
                case LockState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.CCSPlugType myCCSPlugType )
        {
            switch ( myCCSPlugType )
            {
                case CCSPlugType.NotConnected:
                case CCSPlugType.Type1NotLatched:
                case CCSPlugType.Type1Latched:
                case CCSPlugType.Type2Connected13A:
                case CCSPlugType.Type2Connected20A:
                case CCSPlugType.Type2Connected32A:
                case CCSPlugType.Type2Connected63A:
                case CCSPlugType.Invalid:
                case CCSPlugType.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.CCSPlugType myCCSPlugType )
        {
            switch ( myCCSPlugType )
            {
                case CCSPlugType.NotConnected:
                case CCSPlugType.Type1NotLatched:
                case CCSPlugType.Type1Latched:
                case CCSPlugType.Type2Connected13A:
                case CCSPlugType.Type2Connected20A:
                case CCSPlugType.Type2Connected32A:
                case CCSPlugType.Type2Connected63A:
                case CCSPlugType.Invalid:
                case CCSPlugType.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber myEVSEIDSequenceNumber )
        {
            switch ( myEVSEIDSequenceNumber )
            {
                case EVSEIDSequenceNumber.EVSEID1:
                case EVSEIDSequenceNumber.EVSEID2:
                case EVSEIDSequenceNumber.EVSEID3:
                case EVSEIDSequenceNumber.EVSEID4:
                case EVSEIDSequenceNumber.EVSEID5:
                case EVSEIDSequenceNumber.EVSEID6:
                case EVSEIDSequenceNumber.muxLen:
                case EVSEIDSequenceNumber.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber myEVSEIDSequenceNumber )
        {
            switch ( myEVSEIDSequenceNumber )
            {
                case EVSEIDSequenceNumber.EVSEID1:
                case EVSEIDSequenceNumber.EVSEID2:
                case EVSEIDSequenceNumber.EVSEID3:
                case EVSEIDSequenceNumber.EVSEID4:
                case EVSEIDSequenceNumber.EVSEID5:
                case EVSEIDSequenceNumber.EVSEID6:
                case EVSEIDSequenceNumber.muxLen:
                case EVSEIDSequenceNumber.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.CCLState myCCLState )
        {
            switch ( myCCLState )
            {
                case CCLState.StartUp:
                case CCLState.StandBy:
                case CCLState.Connected:
                case CCLState.Charging:
                case CCLState.SafeState:
                case CCLState.DiagnosticCCL:
                case CCLState.DiagnosticCMS:
                case CCLState.ACSleep:
                case CCLState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.CCLState myCCLState )
        {
            switch ( myCCLState )
            {
                case CCLState.StartUp:
                case CCLState.StandBy:
                case CCLState.Connected:
                case CCLState.Charging:
                case CCLState.SafeState:
                case CCLState.DiagnosticCCL:
                case CCLState.DiagnosticCMS:
                case CCLState.ACSleep:
                case CCLState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.WakeupReason myWakeupReason )
        {
            switch ( myWakeupReason )
            {
                case WakeupReason.Unknown:
                case WakeupReason.WU_IN:
                case WakeupReason.PlugConnectRelease:
                case WakeupReason.VCU_CAN:
                case WakeupReason.CHARGING_CAN:
                case WakeupReason.PlugConnect:
                case WakeupReason.PlugRelease:
                case WakeupReason.EVSE:
                case WakeupReason.MCUFaultPin:
                case WakeupReason.AutoWakeUp:
                case WakeupReason.LongDurationTimer:
                case WakeupReason.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.WakeupReason myWakeupReason )
        {
            switch ( myWakeupReason )
            {
                case WakeupReason.Unknown:
                case WakeupReason.WU_IN:
                case WakeupReason.PlugConnectRelease:
                case WakeupReason.VCU_CAN:
                case WakeupReason.CHARGING_CAN:
                case WakeupReason.PlugConnect:
                case WakeupReason.PlugRelease:
                case WakeupReason.EVSE:
                case WakeupReason.MCUFaultPin:
                case WakeupReason.AutoWakeUp:
                case WakeupReason.LongDurationTimer:
                case WakeupReason.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.EVSEACDCParameterID myEVSEACDCParameterID )
        {
            switch ( myEVSEACDCParameterID )
            {
                case EVSEACDCParameterID.DCMaxDischargeValues:
                case EVSEACDCParameterID.DCMinDischargeValues:
                case EVSEACDCParameterID.ACDCMinChargePower:
                case EVSEACDCParameterID.ACMaxChargePower:
                case EVSEACDCParameterID.ACPresentActivePower:
                case EVSEACDCParameterID.ACTargetActivePower:
                case EVSEACDCParameterID.ACTargetReactivePower:
                case EVSEACDCParameterID.muxLen:
                case EVSEACDCParameterID.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.EVSEACDCParameterID myEVSEACDCParameterID )
        {
            switch ( myEVSEACDCParameterID )
            {
                case EVSEACDCParameterID.DCMaxDischargeValues:
                case EVSEACDCParameterID.DCMinDischargeValues:
                case EVSEACDCParameterID.ACDCMinChargePower:
                case EVSEACDCParameterID.ACMaxChargePower:
                case EVSEACDCParameterID.ACPresentActivePower:
                case EVSEACDCParameterID.ACTargetActivePower:
                case EVSEACDCParameterID.ACTargetReactivePower:
                case EVSEACDCParameterID.muxLen:
                case EVSEACDCParameterID.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.HighVoltageSwitchState myHighVoltageSwitchState )
        {
            switch ( myHighVoltageSwitchState )
            {
                case HighVoltageSwitchState.Open:
                case HighVoltageSwitchState.ReadyToClose:
                case HighVoltageSwitchState.Closed:
                case HighVoltageSwitchState.Error:
                case HighVoltageSwitchState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.HighVoltageSwitchState myHighVoltageSwitchState )
        {
            switch ( myHighVoltageSwitchState )
            {
                case HighVoltageSwitchState.Open:
                case HighVoltageSwitchState.ReadyToClose:
                case HighVoltageSwitchState.Closed:
                case HighVoltageSwitchState.Error:
                case HighVoltageSwitchState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.EVSEStatus myEVSEStatus )
        {
            switch ( myEVSEStatus )
            {
                case EVSEStatus.EVSENotReady:
                case EVSEStatus.EVSEReady:
                case EVSEStatus.EVSEShutdown:
                case EVSEStatus.EVSEUtilityInterruptEvent:
                case EVSEStatus.EVSEIsolationMonitoringActive:
                case EVSEStatus.EVSEEmergencyShutdown:
                case EVSEStatus.EVSEMalfunction:
                case EVSEStatus.Invalid:
                case EVSEStatus.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.EVSEStatus myEVSEStatus )
        {
            switch ( myEVSEStatus )
            {
                case EVSEStatus.EVSENotReady:
                case EVSEStatus.EVSEReady:
                case EVSEStatus.EVSEShutdown:
                case EVSEStatus.EVSEUtilityInterruptEvent:
                case EVSEStatus.EVSEIsolationMonitoringActive:
                case EVSEStatus.EVSEEmergencyShutdown:
                case EVSEStatus.EVSEMalfunction:
                case EVSEStatus.Invalid:
                case EVSEStatus.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.ChargingProtocol myChargingProtocol )
        {
            switch ( myChargingProtocol )
            {
                case ChargingProtocol.NotDefined:
                case ChargingProtocol.DIN70121:
                case ChargingProtocol.ISO15118:
                case ChargingProtocol.NotSupported:
                case ChargingProtocol.ISO1511820DC:
                case ChargingProtocol.ISO1511820AC:
                case ChargingProtocol.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.ChargingProtocol myChargingProtocol )
        {
            switch ( myChargingProtocol )
            {
                case ChargingProtocol.NotDefined:
                case ChargingProtocol.DIN70121:
                case ChargingProtocol.ISO15118:
                case ChargingProtocol.NotSupported:
                case ChargingProtocol.ISO1511820DC:
                case ChargingProtocol.ISO1511820AC:
                case ChargingProtocol.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.ChargingMode myChargingMode )
        {
            switch ( myChargingMode )
            {
                case ChargingMode.None:
                case ChargingMode.NotSupported:
                case ChargingMode.Mode1:
                case ChargingMode.Mode2:
                case ChargingMode.Mode3:
                case ChargingMode.Mode4:
                case ChargingMode.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.ChargingMode myChargingMode )
        {
            switch ( myChargingMode )
            {
                case ChargingMode.None:
                case ChargingMode.NotSupported:
                case ChargingMode.Mode1:
                case ChargingMode.Mode2:
                case ChargingMode.Mode3:
                case ChargingMode.Mode4:
                case ChargingMode.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.PlugState myPlugState )
        {
            switch ( myPlugState )
            {
                case PlugState.NoPlug:
                case PlugState.PlugPresent:
                case PlugState.ACPlugPresent:
                case PlugState.Defect:
                case PlugState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.PlugState myPlugState )
        {
            switch ( myPlugState )
            {
                case PlugState.NoPlug:
                case PlugState.PlugPresent:
                case PlugState.ACPlugPresent:
                case PlugState.Defect:
                case PlugState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.EVSEState myEVSEState )
        {
            switch ( myEVSEState )
            {
                case EVSEState.Default:
                case EVSEState.Init:
                case EVSEState.Authentification:
                case EVSEState.Parameter:
                case EVSEState.Isolation:
                case EVSEState.PreCharge:
                case EVSEState.Charge:
                case EVSEState.Welding:
                case EVSEState.StopCharge:
                case EVSEState.SessionStop:
                case EVSEState.ShutOff:
                case EVSEState.Paused:
                case EVSEState.Error:
                case EVSEState.Resume:
                case EVSEState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.EVSEState myEVSEState )
        {
            switch ( myEVSEState )
            {
                case EVSEState.Default:
                case EVSEState.Init:
                case EVSEState.Authentification:
                case EVSEState.Parameter:
                case EVSEState.Isolation:
                case EVSEState.PreCharge:
                case EVSEState.Charge:
                case EVSEState.Welding:
                case EVSEState.StopCharge:
                case EVSEState.SessionStop:
                case EVSEState.ShutOff:
                case EVSEState.Paused:
                case EVSEState.Error:
                case EVSEState.Resume:
                case EVSEState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID myVDV261VehicleConditioningParameterID )
        {
            switch ( myVDV261VehicleConditioningParameterID )
            {
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo0:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo1:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo2:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo3:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo4:
                case VDV261VehicleConditioningParameterID.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID myVDV261VehicleConditioningParameterID )
        {
            switch ( myVDV261VehicleConditioningParameterID )
            {
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo0:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo1:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo2:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo3:
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo4:
                case VDV261VehicleConditioningParameterID.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.ControlPilotState myControlPilotState )
        {
            switch ( myControlPilotState )
            {
                case ControlPilotState.A:
                case ControlPilotState.B:
                case ControlPilotState.C:
                case ControlPilotState.D:
                case ControlPilotState.E:
                case ControlPilotState.F:
                case ControlPilotState.Invalid:
                case ControlPilotState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.ControlPilotState myControlPilotState )
        {
            switch ( myControlPilotState )
            {
                case ControlPilotState.A:
                case ControlPilotState.B:
                case ControlPilotState.C:
                case ControlPilotState.D:
                case ControlPilotState.E:
                case ControlPilotState.F:
                case ControlPilotState.Invalid:
                case ControlPilotState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.VCUErrorNumber myVCUErrorNumber )
        {
            switch ( myVCUErrorNumber )
            {
                case VCUErrorNumber.NoError:
                case VCUErrorNumber.FailedRESSTemperatureInhibit:
                case VCUErrorNumber.FailedEVShiftPosition:
                case VCUErrorNumber.FailedChargerConnectorLockFault:
                case VCUErrorNumber.FailedEVRESSMalfunction:
                case VCUErrorNumber.FailedChargingCurrentDiff:
                case VCUErrorNumber.FailedChargingVoltageOOR:
                case VCUErrorNumber.ReservedA:
                case VCUErrorNumber.ReservedB:
                case VCUErrorNumber.ReservedC:
                case VCUErrorNumber.FailedChargingSystemIncom:
                case VCUErrorNumber.NoData:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.VCUErrorNumber myVCUErrorNumber )
        {
            switch ( myVCUErrorNumber )
            {
                case VCUErrorNumber.NoError:
                case VCUErrorNumber.FailedRESSTemperatureInhibit:
                case VCUErrorNumber.FailedEVShiftPosition:
                case VCUErrorNumber.FailedChargerConnectorLockFault:
                case VCUErrorNumber.FailedEVRESSMalfunction:
                case VCUErrorNumber.FailedChargingCurrentDiff:
                case VCUErrorNumber.FailedChargingVoltageOOR:
                case VCUErrorNumber.ReservedA:
                case VCUErrorNumber.ReservedB:
                case VCUErrorNumber.ReservedC:
                case VCUErrorNumber.FailedChargingSystemIncom:
                case VCUErrorNumber.NoData:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.EVSEPrecondition myEVSEPrecondition )
        {
            switch ( myEVSEPrecondition )
            {
                case EVSEPrecondition.No:
                case EVSEPrecondition.Yes:
                case EVSEPrecondition.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.EVSEPrecondition myEVSEPrecondition )
        {
            switch ( myEVSEPrecondition )
            {
                case EVSEPrecondition.No:
                case EVSEPrecondition.Yes:
                case EVSEPrecondition.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.CCLErrorNumber myCCLErrorNumber )
        {
            switch ( myCCLErrorNumber )
            {
                case CCLErrorNumber.NoError:
                case CCLErrorNumber.CommnicationIncompatible:
                case CCLErrorNumber.CommunicationIntermitted:
                case CCLErrorNumber.PlugNotDetected:
                case CCLErrorNumber.TemperatureToHigh:
                case CCLErrorNumber.IsolationError:
                case CCLErrorNumber.PaymentIncompatible:
                case CCLErrorNumber.PreChargeError:
                case CCLErrorNumber.UnknownDCTemperature:
                case CCLErrorNumber.LockingNotPossible:
                case CCLErrorNumber.SECCError:
                case CCLErrorNumber.HVReadyTimeout:
                case CCLErrorNumber.IsolationTimeout:
                case CCLErrorNumber.HVSWTimeout:
                case CCLErrorNumber.UnknownACTemperature:
                case CCLErrorNumber.UnknownSwitchState:
                case CCLErrorNumber.UnknownStatemachineState:
                case CCLErrorNumber.LockLost:
                case CCLErrorNumber.ReverseCurrentFlowOverLimit:
                case CCLErrorNumber.EmergencyDisconnectReceived:
                case CCLErrorNumber.CPValueOutOfRange:
                case CCLErrorNumber.HVSWStartupError:
                case CCLErrorNumber.S2OpenRequestReceived:
                case CCLErrorNumber.MinCurrentIncompatible:
                case CCLErrorNumber.MinVoltageIncompatible:
                case CCLErrorNumber.MaxVoltageIncompatible:
                case CCLErrorNumber.StopReceivedByCommunication:
                case CCLErrorNumber.ExternalSwitchFailure:
                case CCLErrorNumber.MissingLockPermission:
                case CCLErrorNumber.MissingEVMaxCurrent:
                case CCLErrorNumber.MissingEVMaxVoltage:
                case CCLErrorNumber.MissingDCHighLevelCommunication:
                case CCLErrorNumber.MissingEVSELimits:
                case CCLErrorNumber.UnknownVehicleVoltage:
                case CCLErrorNumber.UnknownInletVoltage:
                case CCLErrorNumber.UnknownChargingCurrent:
                case CCLErrorNumber.VCUCANComIntermitted:
                case CCLErrorNumber.CHARGINGCANComIntermitted:
                case CCLErrorNumber.PPMeasuringError:
                case CCLErrorNumber.BCBNotSucessful:
                case CCLErrorNumber.NormalShutdownTimeout:
                case CCLErrorNumber.EVErrorDetected:
                case CCLErrorNumber.MissingCpSignal:
                case CCLErrorNumber.EVSEIncompatible:
                case CCLErrorNumber.MissingChargePermission:
                case CCLErrorNumber.WeldingSequenceError:
                case CCLErrorNumber.UnlockPermissionFailure:
                case CCLErrorNumber.WeldingTimeout:
                case CCLErrorNumber.LostOfHvReady:
                case CCLErrorNumber.ACUnintendedUnlockpermisson:
                case CCLErrorNumber.SwitchNotClosedWhileCharging:
                case CCLErrorNumber.LockError:
                case CCLErrorNumber.UnknownEVSOC:
                case CCLErrorNumber.EVSEBABNotSuccessful:
                case CCLErrorNumber.CMSCommunicationIntermitted:
                case CCLErrorNumber.HLCProtocolIssue:
                case CCLErrorNumber.SLACCommunicationError:
                case CCLErrorNumber.VDV261CommunicationIssue:
                case CCLErrorNumber.DutyCycleStartUpIssue:
                case CCLErrorNumber.CertificateIssue:
                case CCLErrorNumber.SafeStateApplStateError:
                case CCLErrorNumber.SafeStateSwitchCtrl:
                case CCLErrorNumber.SafeStateInletCtrl:
                case CCLErrorNumber.SafeStateTempCtrl:
                case CCLErrorNumber.SafeStateCPPlugCtrl:
                case CCLErrorNumber.SafeStateNoLockWhileHV:
                case CCLErrorNumber.SafeStateNegativeCurrentWhileCharging:
                case CCLErrorNumber.SafeStateOvertemp:
                case CCLErrorNumber.SafeStateNoPlugWhileCharging:
                case CCLErrorNumber.SafeStateOvervoltage:
                case CCLErrorNumber.SafeStateUndervoltage:
                case CCLErrorNumber.SafeStateOvercurrent:
                case CCLErrorNumber.SafeStateE2EProtectionCRC:
                case CCLErrorNumber.SafeStateE2EProtectionSEQ:
                case CCLErrorNumber.SafeStatePlatformOvertemperature:
                case CCLErrorNumber.SafeStateEmergencyDisconnect:
                case CCLErrorNumber.SafeStateParamCheck:
                case CCLErrorNumber.SafeStateOutDatedBootloader:
                case CCLErrorNumber.SafeStateInterlockCtrl:
                case CCLErrorNumber.SafeStateSafetySupervisor:
                case CCLErrorNumber.SafeStateInternalSupply:
                case CCLErrorNumber.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.CCLErrorNumber myCCLErrorNumber )
        {
            switch ( myCCLErrorNumber )
            {
                case CCLErrorNumber.NoError:
                case CCLErrorNumber.CommnicationIncompatible:
                case CCLErrorNumber.CommunicationIntermitted:
                case CCLErrorNumber.PlugNotDetected:
                case CCLErrorNumber.TemperatureToHigh:
                case CCLErrorNumber.IsolationError:
                case CCLErrorNumber.PaymentIncompatible:
                case CCLErrorNumber.PreChargeError:
                case CCLErrorNumber.UnknownDCTemperature:
                case CCLErrorNumber.LockingNotPossible:
                case CCLErrorNumber.SECCError:
                case CCLErrorNumber.HVReadyTimeout:
                case CCLErrorNumber.IsolationTimeout:
                case CCLErrorNumber.HVSWTimeout:
                case CCLErrorNumber.UnknownACTemperature:
                case CCLErrorNumber.UnknownSwitchState:
                case CCLErrorNumber.UnknownStatemachineState:
                case CCLErrorNumber.LockLost:
                case CCLErrorNumber.ReverseCurrentFlowOverLimit:
                case CCLErrorNumber.EmergencyDisconnectReceived:
                case CCLErrorNumber.CPValueOutOfRange:
                case CCLErrorNumber.HVSWStartupError:
                case CCLErrorNumber.S2OpenRequestReceived:
                case CCLErrorNumber.MinCurrentIncompatible:
                case CCLErrorNumber.MinVoltageIncompatible:
                case CCLErrorNumber.MaxVoltageIncompatible:
                case CCLErrorNumber.StopReceivedByCommunication:
                case CCLErrorNumber.ExternalSwitchFailure:
                case CCLErrorNumber.MissingLockPermission:
                case CCLErrorNumber.MissingEVMaxCurrent:
                case CCLErrorNumber.MissingEVMaxVoltage:
                case CCLErrorNumber.MissingDCHighLevelCommunication:
                case CCLErrorNumber.MissingEVSELimits:
                case CCLErrorNumber.UnknownVehicleVoltage:
                case CCLErrorNumber.UnknownInletVoltage:
                case CCLErrorNumber.UnknownChargingCurrent:
                case CCLErrorNumber.VCUCANComIntermitted:
                case CCLErrorNumber.CHARGINGCANComIntermitted:
                case CCLErrorNumber.PPMeasuringError:
                case CCLErrorNumber.BCBNotSucessful:
                case CCLErrorNumber.NormalShutdownTimeout:
                case CCLErrorNumber.EVErrorDetected:
                case CCLErrorNumber.MissingCpSignal:
                case CCLErrorNumber.EVSEIncompatible:
                case CCLErrorNumber.MissingChargePermission:
                case CCLErrorNumber.WeldingSequenceError:
                case CCLErrorNumber.UnlockPermissionFailure:
                case CCLErrorNumber.WeldingTimeout:
                case CCLErrorNumber.LostOfHvReady:
                case CCLErrorNumber.ACUnintendedUnlockpermisson:
                case CCLErrorNumber.SwitchNotClosedWhileCharging:
                case CCLErrorNumber.LockError:
                case CCLErrorNumber.UnknownEVSOC:
                case CCLErrorNumber.EVSEBABNotSuccessful:
                case CCLErrorNumber.CMSCommunicationIntermitted:
                case CCLErrorNumber.HLCProtocolIssue:
                case CCLErrorNumber.SLACCommunicationError:
                case CCLErrorNumber.VDV261CommunicationIssue:
                case CCLErrorNumber.DutyCycleStartUpIssue:
                case CCLErrorNumber.CertificateIssue:
                case CCLErrorNumber.SafeStateApplStateError:
                case CCLErrorNumber.SafeStateSwitchCtrl:
                case CCLErrorNumber.SafeStateInletCtrl:
                case CCLErrorNumber.SafeStateTempCtrl:
                case CCLErrorNumber.SafeStateCPPlugCtrl:
                case CCLErrorNumber.SafeStateNoLockWhileHV:
                case CCLErrorNumber.SafeStateNegativeCurrentWhileCharging:
                case CCLErrorNumber.SafeStateOvertemp:
                case CCLErrorNumber.SafeStateNoPlugWhileCharging:
                case CCLErrorNumber.SafeStateOvervoltage:
                case CCLErrorNumber.SafeStateUndervoltage:
                case CCLErrorNumber.SafeStateOvercurrent:
                case CCLErrorNumber.SafeStateE2EProtectionCRC:
                case CCLErrorNumber.SafeStateE2EProtectionSEQ:
                case CCLErrorNumber.SafeStatePlatformOvertemperature:
                case CCLErrorNumber.SafeStateEmergencyDisconnect:
                case CCLErrorNumber.SafeStateParamCheck:
                case CCLErrorNumber.SafeStateOutDatedBootloader:
                case CCLErrorNumber.SafeStateInterlockCtrl:
                case CCLErrorNumber.SafeStateSafetySupervisor:
                case CCLErrorNumber.SafeStateInternalSupply:
                case CCLErrorNumber.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.InTechCCLTypes.VDV261ChargeState myVDV261ChargeState )
        {
            switch ( myVDV261ChargeState )
            {
                case VDV261ChargeState.ReadyToCharge:
                case VDV261ChargeState.Charging:
                case VDV261ChargeState.ChargingImpossible:
                case VDV261ChargeState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.InTechCCLTypes.VDV261ChargeState myVDV261ChargeState )
        {
            switch ( myVDV261ChargeState )
            {
                case VDV261ChargeState.ReadyToCharge:
                case VDV261ChargeState.Charging:
                case VDV261ChargeState.ChargingImpossible:
                case VDV261ChargeState.SignalNotAvailable:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    public enum Discrete : uint
    {
        [Description("False")]
        // 0x0
        False = 0,
        [Description("True")]
        // 0x1
        True = 1,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class DiscreteExtensions
    {
        public static string ToString(this Discrete entry)
        {
            switch (entry)
            {
                case Discrete.False:
                    return "False";
                case Discrete.True:
                    return "True";
                case Discrete.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ButtonState : uint
    {
        [Description("Not Pressed")]
        // 0x0
        NotPressed = 0,
        [Description("Pressed")]
        // 0x1
        Pressed = 1,
        [Description("Error")]
        // 0x2
        Error = 2,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class ButtonStateExtensions
    {
        public static string ToString(this ButtonState entry)
        {
            switch (entry)
            {
                case ButtonState.NotPressed:
                    return "Not Pressed";
                case ButtonState.Pressed:
                    return "Pressed";
                case ButtonState.Error:
                    return "Error";
                case ButtonState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum SleepRequest : uint
    {
        [Description("None")]
        // 0x0
        None = 0,
        [Description("Prevent Sleep")]
        // 0x1
        PreventSleep = 1,
        [Description("Force Sleep")]
        // 0x2
        ForceSleep = 2,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class SleepRequestExtensions
    {
        public static string ToString(this SleepRequest entry)
        {
            switch (entry)
            {
                case SleepRequest.None:
                    return "None";
                case SleepRequest.PreventSleep:
                    return "Prevent Sleep";
                case SleepRequest.ForceSleep:
                    return "Force Sleep";
                case SleepRequest.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum SilentRequest : uint
    {
        [Description("None")]
        // 0x0
        None = 0,
        [Description("ForceSilent")]
        // 0x1
        ForceSilent = 1,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class SilentRequestExtensions
    {
        public static string ToString(this SilentRequest entry)
        {
            switch (entry)
            {
                case SilentRequest.None:
                    return "None";
                case SilentRequest.ForceSilent:
                    return "ForceSilent";
                case SilentRequest.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum SwitchStateDemand : uint
    {
        [Description("Open")]
        // 0x0
        Open = 0,
        [Description("Closed")]
        // 0x1
        Closed = 1,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class SwitchStateDemandExtensions
    {
        public static string ToString(this SwitchStateDemand entry)
        {
            switch (entry)
            {
                case SwitchStateDemand.Open:
                    return "Open";
                case SwitchStateDemand.Closed:
                    return "Closed";
                case SwitchStateDemand.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum RestartSignal : uint
    {
        [Description("False")]
        // 0x0
        False = 0,
        [Description("True")]
        // 0x1
        True = 1,
        [Description("Abort")]
        // 0x2
        Abort = 2,
    };

    public static class RestartSignalExtensions
    {
        public static string ToString(this RestartSignal entry)
        {
            switch (entry)
            {
                case RestartSignal.False:
                    return "False";
                case RestartSignal.True:
                    return "True";
                case RestartSignal.Abort:
                    return "Abort";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum SwitchStateFeedback : uint
    {
        [Description("Open")]
        // 0x0
        Open = 0,
        [Description("Closed")]
        // 0x1
        Closed = 1,
        [Description("Error")]
        // 0x2
        Error = 2,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class SwitchStateFeedbackExtensions
    {
        public static string ToString(this SwitchStateFeedback entry)
        {
            switch (entry)
            {
                case SwitchStateFeedback.Open:
                    return "Open";
                case SwitchStateFeedback.Closed:
                    return "Closed";
                case SwitchStateFeedback.Error:
                    return "Error";
                case SwitchStateFeedback.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AggregatedSwitchStateFeedback : uint
    {
        [Description("Signal Not Available (0b00)")]
        // 0x0: Both 0b00 and 0b11 are defined in the dbc as SNA.
        SignalNotAvailable0b00 = 0,
        [Description("Low")]
        // 0x1
        Low = 1,
        [Description("High")]
        // 0x2
        High = 2,
        [Description("Signal Not Available (0b11)")]
        // 0x3: Both 0b00 and 0b11 are defined in the dbc as SNA.
        SignalNotAvailable0b11 = 3,
    };

    public static class AggregatedSwitchStateFeedbackExtensions
    {
        public static string ToString(this AggregatedSwitchStateFeedback entry)
        {
            switch (entry)
            {
                case AggregatedSwitchStateFeedback.SignalNotAvailable0b00:
                    return "Signal Not Available (0b00)";
                case AggregatedSwitchStateFeedback.Low:
                    return "Low";
                case AggregatedSwitchStateFeedback.High:
                    return "High";
                case AggregatedSwitchStateFeedback.SignalNotAvailable0b11:
                    return "Signal Not Available (0b11)";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum FakeDisconnectDemand : uint
    {
        [Description("Signal Not Available")]
        // 0x0
        SignalNotAvailable = 0,
        [Description("Default")]
        // 0x1
        Default = 1,
        [Description("Disconnect")]
        // 0x2
        Disconnect = 2,
    };

    public static class FakeDisconnectDemandExtensions
    {
        public static string ToString(this FakeDisconnectDemand entry)
        {
            switch (entry)
            {
                case FakeDisconnectDemand.SignalNotAvailable:
                    return "Signal Not Available";
                case FakeDisconnectDemand.Default:
                    return "Default";
                case FakeDisconnectDemand.Disconnect:
                    return "Disconnect";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum AirConditioningPrecondition : uint
    {
        [Description("Only Warm Water and Ventilation")]
        // 0x0
        OnlyWarmWaterandVentilation = 0,
        [Description("Hot Water and Heating")]
        // 0x1
        HotWaterandHeating = 1,
        [Description("No Hot Water, Cooling or Vent")]
        // 0x2
        NoHotWaterCoolingorVent = 2,
        [Description("Signal Not Available")]
        // 0x3
        SignalNotAvailable = 3,
    };

    public static class AirConditioningPreconditionExtensions
    {
        public static string ToString(this AirConditioningPrecondition entry)
        {
            switch (entry)
            {
                case AirConditioningPrecondition.OnlyWarmWaterandVentilation:
                    return "Only Warm Water and Ventilation";
                case AirConditioningPrecondition.HotWaterandHeating:
                    return "Hot Water and Heating";
                case AirConditioningPrecondition.NoHotWaterCoolingorVent:
                    return "No Hot Water, Cooling or Vent";
                case AirConditioningPrecondition.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum LockState : uint
    {
        [Description("Lock Open")]
        // 0x0
        LockOpen = 0,
        [Description("Lock Closed")]
        // 0x1
        LockClosed = 1,
        [Description("Error")]
        // 0x2
        Error = 2,
        [Description("Moving")]
        // 0x3
        Moving = 3,
        [Description("Unclear")]
        // 0x4
        Unclear = 4,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class LockStateExtensions
    {
        public static string ToString(this LockState entry)
        {
            switch (entry)
            {
                case LockState.LockOpen:
                    return "Lock Open";
                case LockState.LockClosed:
                    return "Lock Closed";
                case LockState.Error:
                    return "Error";
                case LockState.Moving:
                    return "Moving";
                case LockState.Unclear:
                    return "Unclear";
                case LockState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum CCSPlugType : uint
    {
        [Description("Not Connected")]
        // 0x0
        NotConnected = 0,
        [Description("Type1 Not Latched")]
        // 0x1
        Type1NotLatched = 1,
        [Description("Type1 Latched")]
        // 0x2
        Type1Latched = 2,
        [Description("Type2 Connected 13A")]
        // 0x3
        Type2Connected13A = 3,
        [Description("Type2 Connected 20A")]
        // 0x4
        Type2Connected20A = 4,
        [Description("Type2 Connected 32A")]
        // 0x5
        Type2Connected32A = 5,
        [Description("Type2 Connected 63A")]
        // 0x6
        Type2Connected63A = 6,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class CCSPlugTypeExtensions
    {
        public static string ToString(this CCSPlugType entry)
        {
            switch (entry)
            {
                case CCSPlugType.NotConnected:
                    return "Not Connected";
                case CCSPlugType.Type1NotLatched:
                    return "Type1 Not Latched";
                case CCSPlugType.Type1Latched:
                    return "Type1 Latched";
                case CCSPlugType.Type2Connected13A:
                    return "Type2 Connected 13A";
                case CCSPlugType.Type2Connected20A:
                    return "Type2 Connected 20A";
                case CCSPlugType.Type2Connected32A:
                    return "Type2 Connected 32A";
                case CCSPlugType.Type2Connected63A:
                    return "Type2 Connected 63A";
                case CCSPlugType.Invalid:
                    return "Invalid";
                case CCSPlugType.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EVSEIDSequenceNumber : uint
    {
        [Description("EVSEID1")]
        // 0x0
        EVSEID1 = 0,
        [Description("EVSEID2")]
        // 0x1
        EVSEID2 = 1,
        [Description("EVSEID3")]
        // 0x2
        EVSEID3 = 2,
        [Description("EVSEID4")]
        // 0x3
        EVSEID4 = 3,
        [Description("EVSEID5")]
        // 0x4
        EVSEID5 = 4,
        [Description("EVSEID6")]
        // 0x5
        EVSEID6 = 5,
        [Description("muxLen")]
        // 0x6
        muxLen = 6,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class EVSEIDSequenceNumberExtensions
    {
        public static string ToString(this EVSEIDSequenceNumber entry)
        {
            switch (entry)
            {
                case EVSEIDSequenceNumber.EVSEID1:
                    return "EVSEID1";
                case EVSEIDSequenceNumber.EVSEID2:
                    return "EVSEID2";
                case EVSEIDSequenceNumber.EVSEID3:
                    return "EVSEID3";
                case EVSEIDSequenceNumber.EVSEID4:
                    return "EVSEID4";
                case EVSEIDSequenceNumber.EVSEID5:
                    return "EVSEID5";
                case EVSEIDSequenceNumber.EVSEID6:
                    return "EVSEID6";
                case EVSEIDSequenceNumber.muxLen:
                    return "muxLen";
                case EVSEIDSequenceNumber.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum CCLState : uint
    {
        [Description("Start Up")]
        // 0x0
        StartUp = 0,
        [Description("Stand By")]
        // 0x1
        StandBy = 1,
        [Description("Connected")]
        // 0x2
        Connected = 2,
        [Description("Charging")]
        // 0x3
        Charging = 3,
        [Description("Safe State")]
        // 0x4
        SafeState = 4,
        [Description("Diagnostic CCL")]
        // 0x5
        DiagnosticCCL = 5,
        [Description("Diagnostic CMS")]
        // 0x6
        DiagnosticCMS = 6,
        [Description("AC Sleep")]
        // 0x7
        ACSleep = 7,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class CCLStateExtensions
    {
        public static string ToString(this CCLState entry)
        {
            switch (entry)
            {
                case CCLState.StartUp:
                    return "Start Up";
                case CCLState.StandBy:
                    return "Stand By";
                case CCLState.Connected:
                    return "Connected";
                case CCLState.Charging:
                    return "Charging";
                case CCLState.SafeState:
                    return "Safe State";
                case CCLState.DiagnosticCCL:
                    return "Diagnostic CCL";
                case CCLState.DiagnosticCMS:
                    return "Diagnostic CMS";
                case CCLState.ACSleep:
                    return "AC Sleep";
                case CCLState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum WakeupReason : uint
    {
        [Description("Unknown")]
        // 0x0
        Unknown = 0,
        [Description("WU_IN")]
        // 0x1
        WU_IN = 1,
        [Description("Plug Connect/Release")]
        // 0x2
        PlugConnectRelease = 2,
        [Description("VCU_CAN")]
        // 0x3
        VCU_CAN = 3,
        [Description("CHARGING_CAN")]
        // 0x4
        CHARGING_CAN = 4,
        [Description("Plug Connect")]
        // 0x5
        PlugConnect = 5,
        [Description("Plug Release")]
        // 0x6
        PlugRelease = 6,
        [Description("EVSE")]
        // 0x7
        EVSE = 7,
        [Description("MCU Fault Pin")]
        // 0x8
        MCUFaultPin = 8,
        [Description("Auto Wake Up")]
        // 0x9
        AutoWakeUp = 9,
        [Description("Long Duration Timer")]
        // 0xa
        LongDurationTimer = 10,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class WakeupReasonExtensions
    {
        public static string ToString(this WakeupReason entry)
        {
            switch (entry)
            {
                case WakeupReason.Unknown:
                    return "Unknown";
                case WakeupReason.WU_IN:
                    return "WU_IN";
                case WakeupReason.PlugConnectRelease:
                    return "Plug Connect/Release";
                case WakeupReason.VCU_CAN:
                    return "VCU_CAN";
                case WakeupReason.CHARGING_CAN:
                    return "CHARGING_CAN";
                case WakeupReason.PlugConnect:
                    return "Plug Connect";
                case WakeupReason.PlugRelease:
                    return "Plug Release";
                case WakeupReason.EVSE:
                    return "EVSE";
                case WakeupReason.MCUFaultPin:
                    return "MCU Fault Pin";
                case WakeupReason.AutoWakeUp:
                    return "Auto Wake Up";
                case WakeupReason.LongDurationTimer:
                    return "Long Duration Timer";
                case WakeupReason.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EVSEACDCParameterID : uint
    {
        [Description("DC Max Discharge Values")]
        // 0x0
        DCMaxDischargeValues = 0,
        [Description("DC Min Discharge Values")]
        // 0x1
        DCMinDischargeValues = 1,
        [Description("AC/DC MinChargePower")]
        // 0x2
        ACDCMinChargePower = 2,
        [Description("AC Max ChargePower")]
        // 0x3
        ACMaxChargePower = 3,
        [Description("AC PresentActivePower")]
        // 0x4
        ACPresentActivePower = 4,
        [Description("AC TargetActivePower")]
        // 0x5
        ACTargetActivePower = 5,
        [Description("AC TargetReactivePower")]
        // 0x6
        ACTargetReactivePower = 6,
        [Description("muxLen")]
        // 0x7
        muxLen = 7,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class EVSEACDCParameterIDExtensions
    {
        public static string ToString(this EVSEACDCParameterID entry)
        {
            switch (entry)
            {
                case EVSEACDCParameterID.DCMaxDischargeValues:
                    return "DC Max Discharge Values";
                case EVSEACDCParameterID.DCMinDischargeValues:
                    return "DC Min Discharge Values";
                case EVSEACDCParameterID.ACDCMinChargePower:
                    return "AC/DC MinChargePower";
                case EVSEACDCParameterID.ACMaxChargePower:
                    return "AC Max ChargePower";
                case EVSEACDCParameterID.ACPresentActivePower:
                    return "AC PresentActivePower";
                case EVSEACDCParameterID.ACTargetActivePower:
                    return "AC TargetActivePower";
                case EVSEACDCParameterID.ACTargetReactivePower:
                    return "AC TargetReactivePower";
                case EVSEACDCParameterID.muxLen:
                    return "muxLen";
                case EVSEACDCParameterID.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HighVoltageSwitchState : uint
    {
        [Description("Open")]
        // 0x0
        Open = 0,
        [Description("Ready To Close")]
        // 0x1
        ReadyToClose = 1,
        [Description("Closed")]
        // 0x2
        Closed = 2,
        [Description("Error")]
        // 0x3
        Error = 3,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class HighVoltageSwitchStateExtensions
    {
        public static string ToString(this HighVoltageSwitchState entry)
        {
            switch (entry)
            {
                case HighVoltageSwitchState.Open:
                    return "Open";
                case HighVoltageSwitchState.ReadyToClose:
                    return "Ready To Close";
                case HighVoltageSwitchState.Closed:
                    return "Closed";
                case HighVoltageSwitchState.Error:
                    return "Error";
                case HighVoltageSwitchState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EVSEStatus : uint
    {
        [Description("EVSE Not Ready")]
        // 0x0
        EVSENotReady = 0,
        [Description("EVSE Ready")]
        // 0x1
        EVSEReady = 1,
        [Description("EVSE Shutdown")]
        // 0x2
        EVSEShutdown = 2,
        [Description("EVSE Utility Interrupt Event")]
        // 0x3
        EVSEUtilityInterruptEvent = 3,
        [Description("EVSE Isolation Monitoring Active")]
        // 0x4
        EVSEIsolationMonitoringActive = 4,
        [Description("EVSE Emergency Shutdown")]
        // 0x5
        EVSEEmergencyShutdown = 5,
        [Description("EVSE Malfunction")]
        // 0x6
        EVSEMalfunction = 6,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class EVSEStatusExtensions
    {
        public static string ToString(this EVSEStatus entry)
        {
            switch (entry)
            {
                case EVSEStatus.EVSENotReady:
                    return "EVSE Not Ready";
                case EVSEStatus.EVSEReady:
                    return "EVSE Ready";
                case EVSEStatus.EVSEShutdown:
                    return "EVSE Shutdown";
                case EVSEStatus.EVSEUtilityInterruptEvent:
                    return "EVSE Utility Interrupt Event";
                case EVSEStatus.EVSEIsolationMonitoringActive:
                    return "EVSE Isolation Monitoring Active";
                case EVSEStatus.EVSEEmergencyShutdown:
                    return "EVSE Emergency Shutdown";
                case EVSEStatus.EVSEMalfunction:
                    return "EVSE Malfunction";
                case EVSEStatus.Invalid:
                    return "Invalid";
                case EVSEStatus.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ChargingProtocol : uint
    {
        [Description("Not Defined")]
        // 0x0
        NotDefined = 0,
        [Description("DIN70121")]
        // 0x1
        DIN70121 = 1,
        [Description("ISO15118")]
        // 0x2
        ISO15118 = 2,
        [Description("Not Supported")]
        // 0x3
        NotSupported = 3,
        [Description("ISO15118-20 DC")]
        // 0x4
        ISO1511820DC = 4,
        [Description("ISO15118-20 AC")]
        // 0x5
        ISO1511820AC = 5,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class ChargingProtocolExtensions
    {
        public static string ToString(this ChargingProtocol entry)
        {
            switch (entry)
            {
                case ChargingProtocol.NotDefined:
                    return "Not Defined";
                case ChargingProtocol.DIN70121:
                    return "DIN70121";
                case ChargingProtocol.ISO15118:
                    return "ISO15118";
                case ChargingProtocol.NotSupported:
                    return "Not Supported";
                case ChargingProtocol.ISO1511820DC:
                    return "ISO15118-20 DC";
                case ChargingProtocol.ISO1511820AC:
                    return "ISO15118-20 AC";
                case ChargingProtocol.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ChargingMode : uint
    {
        [Description("None")]
        // 0x0
        None = 0,
        [Description("Not Supported")]
        // 0x1
        NotSupported = 1,
        [Description("Mode 1")]
        // 0x2
        Mode1 = 2,
        [Description("Mode 2")]
        // 0x3
        Mode2 = 3,
        [Description("Mode 3")]
        // 0x4
        Mode3 = 4,
        [Description("Mode 4")]
        // 0x5
        Mode4 = 5,
        [Description("Signal Not Available")]
        // 0x7
        SignalNotAvailable = 7,
    };

    public static class ChargingModeExtensions
    {
        public static string ToString(this ChargingMode entry)
        {
            switch (entry)
            {
                case ChargingMode.None:
                    return "None";
                case ChargingMode.NotSupported:
                    return "Not Supported";
                case ChargingMode.Mode1:
                    return "Mode 1";
                case ChargingMode.Mode2:
                    return "Mode 2";
                case ChargingMode.Mode3:
                    return "Mode 3";
                case ChargingMode.Mode4:
                    return "Mode 4";
                case ChargingMode.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PlugState : uint
    {
        [Description("No Plug")]
        // 0x0
        NoPlug = 0,
        [Description("Plug Present")]
        // 0x1
        PlugPresent = 1,
        [Description("AC Plug Present")]
        // 0x2
        ACPlugPresent = 2,
        [Description("Defect")]
        // 0x3
        Defect = 3,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class PlugStateExtensions
    {
        public static string ToString(this PlugState entry)
        {
            switch (entry)
            {
                case PlugState.NoPlug:
                    return "No Plug";
                case PlugState.PlugPresent:
                    return "Plug Present";
                case PlugState.ACPlugPresent:
                    return "AC Plug Present";
                case PlugState.Defect:
                    return "Defect";
                case PlugState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum EVSEState : uint
    {
        [Description("Default")]
        // 0x0
        Default = 0,
        [Description("Init")]
        // 0x1
        Init = 1,
        [Description("Authentification")]
        // 0x2
        Authentification = 2,
        [Description("Parameter")]
        // 0x3
        Parameter = 3,
        [Description("Isolation")]
        // 0x4
        Isolation = 4,
        [Description("Pre-Charge")]
        // 0x5
        PreCharge = 5,
        [Description("Charge")]
        // 0x6
        Charge = 6,
        [Description("Welding")]
        // 0x7
        Welding = 7,
        [Description("Stop Charge")]
        // 0x8
        StopCharge = 8,
        [Description("Session Stop")]
        // 0x9
        SessionStop = 9,
        [Description("Shut Off")]
        // 0xa
        ShutOff = 10,
        [Description("Paused")]
        // 0xb
        Paused = 11,
        [Description("Error")]
        // 0xc
        Error = 12,
        [Description("Resume")]
        // 0xd
        Resume = 13,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class EVSEStateExtensions
    {
        public static string ToString(this EVSEState entry)
        {
            switch (entry)
            {
                case EVSEState.Default:
                    return "Default";
                case EVSEState.Init:
                    return "Init";
                case EVSEState.Authentification:
                    return "Authentification";
                case EVSEState.Parameter:
                    return "Parameter";
                case EVSEState.Isolation:
                    return "Isolation";
                case EVSEState.PreCharge:
                    return "Pre-Charge";
                case EVSEState.Charge:
                    return "Charge";
                case EVSEState.Welding:
                    return "Welding";
                case EVSEState.StopCharge:
                    return "Stop Charge";
                case EVSEState.SessionStop:
                    return "Session Stop";
                case EVSEState.ShutOff:
                    return "Shut Off";
                case EVSEState.Paused:
                    return "Paused";
                case EVSEState.Error:
                    return "Error";
                case EVSEState.Resume:
                    return "Resume";
                case EVSEState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum VDV261VehicleConditioningParameterID : uint
    {
        [Description("Multiplexed Message No 0")]
        // 0x0
        MultiplexedMessageNo0 = 0,
        [Description("Multiplexed Message No 1")]
        // 0x1
        MultiplexedMessageNo1 = 1,
        [Description("Multiplexed Message No 2")]
        // 0x2
        MultiplexedMessageNo2 = 2,
        [Description("Multiplexed Message No 3")]
        // 0x3
        MultiplexedMessageNo3 = 3,
        [Description("Multiplexed Message No 4")]
        // 0x4
        MultiplexedMessageNo4 = 4,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class VDV261VehicleConditioningParameterIDExtensions
    {
        public static string ToString(this VDV261VehicleConditioningParameterID entry)
        {
            switch (entry)
            {
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo0:
                    return "Multiplexed Message No 0";
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo1:
                    return "Multiplexed Message No 1";
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo2:
                    return "Multiplexed Message No 2";
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo3:
                    return "Multiplexed Message No 3";
                case VDV261VehicleConditioningParameterID.MultiplexedMessageNo4:
                    return "Multiplexed Message No 4";
                case VDV261VehicleConditioningParameterID.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ControlPilotState : uint
    {
        [Description("A")]
        // 0x0
        A = 0,
        [Description("B")]
        // 0x1
        B = 1,
        [Description("C")]
        // 0x2
        C = 2,
        [Description("D")]
        // 0x3
        D = 3,
        [Description("E")]
        // 0x4
        E = 4,
        [Description("F")]
        // 0x5
        F = 5,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
        [Description("Signal Not Available")]
        // 0xf
        SignalNotAvailable = 15,
    };

    public static class ControlPilotStateExtensions
    {
        public static string ToString(this ControlPilotState entry)
        {
            switch (entry)
            {
                case ControlPilotState.A:
                    return "A";
                case ControlPilotState.B:
                    return "B";
                case ControlPilotState.C:
                    return "C";
                case ControlPilotState.D:
                    return "D";
                case ControlPilotState.E:
                    return "E";
                case ControlPilotState.F:
                    return "F";
                case ControlPilotState.Invalid:
                    return "Invalid";
                case ControlPilotState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum VCUErrorNumber : uint
    {
        [Description("No Error")]
        // 0x0
        NoError = 0,
        [Description("Failed RESS Temperature Inhibit")]
        // 0x1
        FailedRESSTemperatureInhibit = 1,
        [Description("Failed EV Shift Position")]
        // 0x2
        FailedEVShiftPosition = 2,
        [Description("Failed Charger Connector Lock Fault")]
        // 0x3
        FailedChargerConnectorLockFault = 3,
        [Description("Failed EV RESS Malfunction")]
        // 0x4
        FailedEVRESSMalfunction = 4,
        [Description("Failed Charging Current Diff")]
        // 0x5
        FailedChargingCurrentDiff = 5,
        [Description("Failed Charging Voltage OOR")]
        // 0x6
        FailedChargingVoltageOOR = 6,
        [Description("Reserved A")]
        // 0x7
        ReservedA = 7,
        [Description("Reserved B")]
        // 0x8
        ReservedB = 8,
        [Description("Reserved C")]
        // 0x9
        ReservedC = 9,
        [Description("Failed Charging System Incom")]
        // 0xa: Incom-patible? -plete?
        FailedChargingSystemIncom = 10,
        [Description("No Data")]
        // 0xb
        NoData = 11,
    };

    public static class VCUErrorNumberExtensions
    {
        public static string ToString(this VCUErrorNumber entry)
        {
            switch (entry)
            {
                case VCUErrorNumber.NoError:
                    return "No Error";
                case VCUErrorNumber.FailedRESSTemperatureInhibit:
                    return "Failed RESS Temperature Inhibit";
                case VCUErrorNumber.FailedEVShiftPosition:
                    return "Failed EV Shift Position";
                case VCUErrorNumber.FailedChargerConnectorLockFault:
                    return "Failed Charger Connector Lock Fault";
                case VCUErrorNumber.FailedEVRESSMalfunction:
                    return "Failed EV RESS Malfunction";
                case VCUErrorNumber.FailedChargingCurrentDiff:
                    return "Failed Charging Current Diff";
                case VCUErrorNumber.FailedChargingVoltageOOR:
                    return "Failed Charging Voltage OOR";
                case VCUErrorNumber.ReservedA:
                    return "Reserved A";
                case VCUErrorNumber.ReservedB:
                    return "Reserved B";
                case VCUErrorNumber.ReservedC:
                    return "Reserved C";
                case VCUErrorNumber.FailedChargingSystemIncom:
                    return "Failed Charging System Incom";
                case VCUErrorNumber.NoData:
                    return "No Data";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Precondition here is in the sense of VDV261, where the EVSE supplies power to "precondition" the vehicle for passengers: i.e. Hotel for Air Con/Heating, etc.
    // It is not Precondition in the usual logical sense of "A is a precondition for B"
    public enum EVSEPrecondition : uint
    {
        [Description("No")]
        // 0x0
        No = 0,
        [Description("Yes")]
        // 0x1
        Yes = 1,
        [Description("Signal Not Available")]
        // 0xff
        SignalNotAvailable = 255,
    };

    public static class EVSEPreconditionExtensions
    {
        public static string ToString(this EVSEPrecondition entry)
        {
            switch (entry)
            {
                case EVSEPrecondition.No:
                    return "No";
                case EVSEPrecondition.Yes:
                    return "Yes";
                case EVSEPrecondition.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum CCLErrorNumber : uint
    {
        [Description("No Error")]
        // 0x0
        NoError = 0,
        [Description("Commnication Incompatible")]
        // 0x1: [sic]
        CommnicationIncompatible = 1,
        [Description("Communication Intermitted")]
        // 0x2
        CommunicationIntermitted = 2,
        [Description("Plug Not Detected")]
        // 0x3
        PlugNotDetected = 3,
        [Description("Temperature To High")]
        // 0x4: [sic]
        TemperatureToHigh = 4,
        [Description("Isolation Error")]
        // 0x5
        IsolationError = 5,
        [Description("Payment Incompatible")]
        // 0x6
        PaymentIncompatible = 6,
        [Description("Pre-Charge Error")]
        // 0x7
        PreChargeError = 7,
        [Description("Unknown DC Temperature")]
        // 0x8
        UnknownDCTemperature = 8,
        [Description("Locking Not Possible")]
        // 0x9
        LockingNotPossible = 9,
        [Description("SECC Error")]
        // 0xa
        SECCError = 10,
        [Description("HV Ready Timeout")]
        // 0xb
        HVReadyTimeout = 11,
        [Description("Isolation Timeout")]
        // 0xc
        IsolationTimeout = 12,
        [Description("HV SW Timeout")]
        // 0xd
        HVSWTimeout = 13,
        [Description("Unknown AC Temperature")]
        // 0xe
        UnknownACTemperature = 14,
        [Description("Unknown Switch State")]
        // 0xf
        UnknownSwitchState = 15,
        [Description("Unknown Statemachine State")]
        // 0x10
        UnknownStatemachineState = 16,
        [Description("Lock Lost")]
        // 0x11
        LockLost = 17,
        [Description("Reverse Current Flow Over Limit")]
        // 0x12
        ReverseCurrentFlowOverLimit = 18,
        [Description("Emergency Disconnect Received")]
        // 0x13
        EmergencyDisconnectReceived = 19,
        [Description("CP Value Out Of Range")]
        // 0x14
        CPValueOutOfRange = 20,
        [Description("HV SW Startup Error")]
        // 0x15
        HVSWStartupError = 21,
        [Description("S2 Open Request Received")]
        // 0x16
        S2OpenRequestReceived = 22,
        [Description("Min Current Incompatible")]
        // 0x17
        MinCurrentIncompatible = 23,
        [Description("Min Voltage Incompatible")]
        // 0x18
        MinVoltageIncompatible = 24,
        [Description("Max Voltage Incompatible")]
        // 0x19
        MaxVoltageIncompatible = 25,
        [Description("Stop Received By Communication")]
        // 0x1a
        StopReceivedByCommunication = 26,
        [Description("External Switch Failure")]
        // 0x1b
        ExternalSwitchFailure = 27,
        [Description("Missing Lock Permission")]
        // 0x1c
        MissingLockPermission = 28,
        [Description("Missing EV Max Current")]
        // 0x1d
        MissingEVMaxCurrent = 29,
        [Description("Missing EV Max Voltage")]
        // 0x1e
        MissingEVMaxVoltage = 30,
        [Description("Missing DC High Level Communication")]
        // 0x1f
        MissingDCHighLevelCommunication = 31,
        [Description("Missing EVSE Limits")]
        // 0x20
        MissingEVSELimits = 32,
        [Description("Unknown Vehicle Voltage")]
        // 0x21
        UnknownVehicleVoltage = 33,
        [Description("Unknown Inlet Voltage")]
        // 0x22
        UnknownInletVoltage = 34,
        [Description("Unknown Charging Current")]
        // 0x23
        UnknownChargingCurrent = 35,
        [Description("VCU CAN Com Intermitted")]
        // 0x24
        VCUCANComIntermitted = 36,
        [Description("CHARGING CAN Com Intermitted")]
        // 0x25
        CHARGINGCANComIntermitted = 37,
        [Description("PP Measuring Error")]
        // 0x26
        PPMeasuringError = 38,
        [Description("BCB Not Sucessful")]
        // 0x27: [sic]
        BCBNotSucessful = 39,
        [Description("Normal Shutdown Timeout")]
        // 0x28
        NormalShutdownTimeout = 40,
        [Description("EV Error Detected")]
        // 0x29: Was Communication Stack Error
        EVErrorDetected = 41,
        [Description("Missing Cp Signal")]
        // 0x2a
        MissingCpSignal = 42,
        [Description("EVSE Incompatible")]
        // 0x2b
        EVSEIncompatible = 43,
        [Description("Missing Charge Permission")]
        // 0x2c
        MissingChargePermission = 44,
        [Description("Welding Sequence Error")]
        // 0x2d
        WeldingSequenceError = 45,
        [Description("Unlock Permission Failure")]
        // 0x2e
        UnlockPermissionFailure = 46,
        [Description("Welding Timeout")]
        // 0x2f
        WeldingTimeout = 47,
        [Description("Lost Of Hv Ready")]
        // 0x30: [sic]
        LostOfHvReady = 48,
        [Description("AC Unintended Unlock permisson")]
        // 0x31
        ACUnintendedUnlockpermisson = 49,
        [Description("Switch Not Closed While Charging")]
        // 0x32
        SwitchNotClosedWhileCharging = 50,
        [Description("Lock Error")]
        // 0x33
        LockError = 51,
        [Description("Unknown EV SOC")]
        // 0x34
        UnknownEVSOC = 52,
        [Description("EVSE BAB Not Successful")]
        // 0x35
        EVSEBABNotSuccessful = 53,
        [Description("CMS Communication Intermitted")]
        // 0x36
        CMSCommunicationIntermitted = 54,
        [Description("HLC Protocol Issue")]
        // 0x37
        HLCProtocolIssue = 55,
        [Description("SLAC Communication Error")]
        // 0x38
        SLACCommunicationError = 56,
        [Description("VDV261 Communication Issue")]
        // 0x39
        VDV261CommunicationIssue = 57,
        [Description("Duty Cycle Start Up Issue")]
        // 0x3a
        DutyCycleStartUpIssue = 58,
        [Description("Certificate Issue")]
        // 0x3b
        CertificateIssue = 59,
        [Description("Safe State Appl State Error")]
        // 0x63: Appl->Application?
        SafeStateApplStateError = 99,
        [Description("Safe State Switch Ctrl")]
        // 0x64
        SafeStateSwitchCtrl = 100,
        [Description("Safe State Inlet Ctrl")]
        // 0x65
        SafeStateInletCtrl = 101,
        [Description("Safe State Temp Ctrl")]
        // 0x66
        SafeStateTempCtrl = 102,
        [Description("Safe State CP Plug Ctrl")]
        // 0x67
        SafeStateCPPlugCtrl = 103,
        [Description("Safe State No Lock While HV")]
        // 0x68
        SafeStateNoLockWhileHV = 104,
        [Description("Safe State Negative Current While Charging")]
        // 0x69
        SafeStateNegativeCurrentWhileCharging = 105,
        [Description("Safe State Overtemp")]
        // 0x6a
        SafeStateOvertemp = 106,
        [Description("Safe State No Plug While Charging")]
        // 0x6b
        SafeStateNoPlugWhileCharging = 107,
        [Description("Safe State Overvoltage")]
        // 0x6c
        SafeStateOvervoltage = 108,
        [Description("Safe State Undervoltage")]
        // 0x6d
        SafeStateUndervoltage = 109,
        [Description("Safe State Overcurrent")]
        // 0x6e
        SafeStateOvercurrent = 110,
        [Description("Safe State E2E Protection CRC")]
        // 0x6f
        SafeStateE2EProtectionCRC = 111,
        [Description("Safe State E2E Protection SEQ")]
        // 0x70
        SafeStateE2EProtectionSEQ = 112,
        [Description("Safe State Platform Overtemperature")]
        // 0x71
        SafeStatePlatformOvertemperature = 113,
        [Description("Safe State Emergency Disconnect")]
        // 0x72
        SafeStateEmergencyDisconnect = 114,
        [Description("Safe State Param Check")]
        // 0x73
        SafeStateParamCheck = 115,
        [Description("Safe State Out-Dated Bootloader")]
        // 0x74
        SafeStateOutDatedBootloader = 116,
        [Description("Safe State Interlock Ctrl")]
        // 0x75
        SafeStateInterlockCtrl = 117,
        [Description("Safe State Safety Supervisor")]
        // 0x76
        SafeStateSafetySupervisor = 118,
        [Description("Safe State Internal Supply")]
        // 0x77
        SafeStateInternalSupply = 119,
        [Description("Signal Not Available")]
        // 0xffff
        SignalNotAvailable = 65535,
    };

    public static class CCLErrorNumberExtensions
    {
        public static string ToString(this CCLErrorNumber entry)
        {
            switch (entry)
            {
                case CCLErrorNumber.NoError:
                    return "No Error";
                case CCLErrorNumber.CommnicationIncompatible:
                    return "Commnication Incompatible";
                case CCLErrorNumber.CommunicationIntermitted:
                    return "Communication Intermitted";
                case CCLErrorNumber.PlugNotDetected:
                    return "Plug Not Detected";
                case CCLErrorNumber.TemperatureToHigh:
                    return "Temperature To High";
                case CCLErrorNumber.IsolationError:
                    return "Isolation Error";
                case CCLErrorNumber.PaymentIncompatible:
                    return "Payment Incompatible";
                case CCLErrorNumber.PreChargeError:
                    return "Pre-Charge Error";
                case CCLErrorNumber.UnknownDCTemperature:
                    return "Unknown DC Temperature";
                case CCLErrorNumber.LockingNotPossible:
                    return "Locking Not Possible";
                case CCLErrorNumber.SECCError:
                    return "SECC Error";
                case CCLErrorNumber.HVReadyTimeout:
                    return "HV Ready Timeout";
                case CCLErrorNumber.IsolationTimeout:
                    return "Isolation Timeout";
                case CCLErrorNumber.HVSWTimeout:
                    return "HV SW Timeout";
                case CCLErrorNumber.UnknownACTemperature:
                    return "Unknown AC Temperature";
                case CCLErrorNumber.UnknownSwitchState:
                    return "Unknown Switch State";
                case CCLErrorNumber.UnknownStatemachineState:
                    return "Unknown Statemachine State";
                case CCLErrorNumber.LockLost:
                    return "Lock Lost";
                case CCLErrorNumber.ReverseCurrentFlowOverLimit:
                    return "Reverse Current Flow Over Limit";
                case CCLErrorNumber.EmergencyDisconnectReceived:
                    return "Emergency Disconnect Received";
                case CCLErrorNumber.CPValueOutOfRange:
                    return "CP Value Out Of Range";
                case CCLErrorNumber.HVSWStartupError:
                    return "HV SW Startup Error";
                case CCLErrorNumber.S2OpenRequestReceived:
                    return "S2 Open Request Received";
                case CCLErrorNumber.MinCurrentIncompatible:
                    return "Min Current Incompatible";
                case CCLErrorNumber.MinVoltageIncompatible:
                    return "Min Voltage Incompatible";
                case CCLErrorNumber.MaxVoltageIncompatible:
                    return "Max Voltage Incompatible";
                case CCLErrorNumber.StopReceivedByCommunication:
                    return "Stop Received By Communication";
                case CCLErrorNumber.ExternalSwitchFailure:
                    return "External Switch Failure";
                case CCLErrorNumber.MissingLockPermission:
                    return "Missing Lock Permission";
                case CCLErrorNumber.MissingEVMaxCurrent:
                    return "Missing EV Max Current";
                case CCLErrorNumber.MissingEVMaxVoltage:
                    return "Missing EV Max Voltage";
                case CCLErrorNumber.MissingDCHighLevelCommunication:
                    return "Missing DC High Level Communication";
                case CCLErrorNumber.MissingEVSELimits:
                    return "Missing EVSE Limits";
                case CCLErrorNumber.UnknownVehicleVoltage:
                    return "Unknown Vehicle Voltage";
                case CCLErrorNumber.UnknownInletVoltage:
                    return "Unknown Inlet Voltage";
                case CCLErrorNumber.UnknownChargingCurrent:
                    return "Unknown Charging Current";
                case CCLErrorNumber.VCUCANComIntermitted:
                    return "VCU CAN Com Intermitted";
                case CCLErrorNumber.CHARGINGCANComIntermitted:
                    return "CHARGING CAN Com Intermitted";
                case CCLErrorNumber.PPMeasuringError:
                    return "PP Measuring Error";
                case CCLErrorNumber.BCBNotSucessful:
                    return "BCB Not Sucessful";
                case CCLErrorNumber.NormalShutdownTimeout:
                    return "Normal Shutdown Timeout";
                case CCLErrorNumber.EVErrorDetected:
                    return "EV Error Detected";
                case CCLErrorNumber.MissingCpSignal:
                    return "Missing Cp Signal";
                case CCLErrorNumber.EVSEIncompatible:
                    return "EVSE Incompatible";
                case CCLErrorNumber.MissingChargePermission:
                    return "Missing Charge Permission";
                case CCLErrorNumber.WeldingSequenceError:
                    return "Welding Sequence Error";
                case CCLErrorNumber.UnlockPermissionFailure:
                    return "Unlock Permission Failure";
                case CCLErrorNumber.WeldingTimeout:
                    return "Welding Timeout";
                case CCLErrorNumber.LostOfHvReady:
                    return "Lost Of Hv Ready";
                case CCLErrorNumber.ACUnintendedUnlockpermisson:
                    return "AC Unintended Unlock permisson";
                case CCLErrorNumber.SwitchNotClosedWhileCharging:
                    return "Switch Not Closed While Charging";
                case CCLErrorNumber.LockError:
                    return "Lock Error";
                case CCLErrorNumber.UnknownEVSOC:
                    return "Unknown EV SOC";
                case CCLErrorNumber.EVSEBABNotSuccessful:
                    return "EVSE BAB Not Successful";
                case CCLErrorNumber.CMSCommunicationIntermitted:
                    return "CMS Communication Intermitted";
                case CCLErrorNumber.HLCProtocolIssue:
                    return "HLC Protocol Issue";
                case CCLErrorNumber.SLACCommunicationError:
                    return "SLAC Communication Error";
                case CCLErrorNumber.VDV261CommunicationIssue:
                    return "VDV261 Communication Issue";
                case CCLErrorNumber.DutyCycleStartUpIssue:
                    return "Duty Cycle Start Up Issue";
                case CCLErrorNumber.CertificateIssue:
                    return "Certificate Issue";
                case CCLErrorNumber.SafeStateApplStateError:
                    return "Safe State Appl State Error";
                case CCLErrorNumber.SafeStateSwitchCtrl:
                    return "Safe State Switch Ctrl";
                case CCLErrorNumber.SafeStateInletCtrl:
                    return "Safe State Inlet Ctrl";
                case CCLErrorNumber.SafeStateTempCtrl:
                    return "Safe State Temp Ctrl";
                case CCLErrorNumber.SafeStateCPPlugCtrl:
                    return "Safe State CP Plug Ctrl";
                case CCLErrorNumber.SafeStateNoLockWhileHV:
                    return "Safe State No Lock While HV";
                case CCLErrorNumber.SafeStateNegativeCurrentWhileCharging:
                    return "Safe State Negative Current While Charging";
                case CCLErrorNumber.SafeStateOvertemp:
                    return "Safe State Overtemp";
                case CCLErrorNumber.SafeStateNoPlugWhileCharging:
                    return "Safe State No Plug While Charging";
                case CCLErrorNumber.SafeStateOvervoltage:
                    return "Safe State Overvoltage";
                case CCLErrorNumber.SafeStateUndervoltage:
                    return "Safe State Undervoltage";
                case CCLErrorNumber.SafeStateOvercurrent:
                    return "Safe State Overcurrent";
                case CCLErrorNumber.SafeStateE2EProtectionCRC:
                    return "Safe State E2E Protection CRC";
                case CCLErrorNumber.SafeStateE2EProtectionSEQ:
                    return "Safe State E2E Protection SEQ";
                case CCLErrorNumber.SafeStatePlatformOvertemperature:
                    return "Safe State Platform Overtemperature";
                case CCLErrorNumber.SafeStateEmergencyDisconnect:
                    return "Safe State Emergency Disconnect";
                case CCLErrorNumber.SafeStateParamCheck:
                    return "Safe State Param Check";
                case CCLErrorNumber.SafeStateOutDatedBootloader:
                    return "Safe State Out-Dated Bootloader";
                case CCLErrorNumber.SafeStateInterlockCtrl:
                    return "Safe State Interlock Ctrl";
                case CCLErrorNumber.SafeStateSafetySupervisor:
                    return "Safe State Safety Supervisor";
                case CCLErrorNumber.SafeStateInternalSupply:
                    return "Safe State Internal Supply";
                case CCLErrorNumber.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum VDV261ChargeState : uint
    {
        [Description("Ready To Charge")]
        // 0x0
        ReadyToCharge = 0,
        [Description("Charging")]
        // 0x1
        Charging = 1,
        [Description("Charging Impossible")]
        // 0x2
        ChargingImpossible = 2,
        [Description("Signal Not Available")]
        // 0xff
        SignalNotAvailable = 255,
    };

    public static class VDV261ChargeStateExtensions
    {
        public static string ToString(this VDV261ChargeState entry)
        {
            switch (entry)
            {
                case VDV261ChargeState.ReadyToCharge:
                    return "Ready To Charge";
                case VDV261ChargeState.Charging:
                    return "Charging";
                case VDV261ChargeState.ChargingImpossible:
                    return "Charging Impossible";
                case VDV261ChargeState.SignalNotAvailable:
                    return "Signal Not Available";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // ISO15118-20 LIMIT SETTINGS PARAMETER ID
    //////////////////////////////////////////////////////////////////////////
    public class ISO1511820LimitSettingsParameterID : BaseNumericType
    {
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 4;
        public const byte _DefaultBaseValue = 7;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ISO1511820LimitSettingsParameterID()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ISO1511820LimitSettingsParameterID( double initialValue )
        {
            this.Value = initialValue;
        }

        public ISO1511820LimitSettingsParameterID( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)4 * (double)1 ) / (double)1 ) + 0.0;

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

            ISO1511820LimitSettingsParameterID t = obj as ISO1511820LimitSettingsParameterID;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ISO1511820LimitSettingsParameterID t )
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

        public static bool IsInRange( ISO1511820LimitSettingsParameterID myISO1511820LimitSettingsParameterID )
        {
            return ( ( _BaseMinimum <= (byte)myISO1511820LimitSettingsParameterID.BaseValue ) &&
                     ( (byte)myISO1511820LimitSettingsParameterID.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ISO1511820LimitSettingsParameterID myISO1511820LimitSettingsParameterID )
        {
            return ISO1511820LimitSettingsParameterID.IsInRange( myISO1511820LimitSettingsParameterID );
        }

        public static implicit operator ISO1511820LimitSettingsParameterID( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ISO1511820LimitSettingsParameterID instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ISO1511820LimitSettingsParameterID();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ISO1511820LimitSettingsParameterID( byte baseValue )
        {
            var instance = new ISO1511820LimitSettingsParameterID();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ISO1511820LimitSettingsParameterID

    //////////////////////////////////////////////////////////////////////////
    // COUNTER, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class CounterShort : BaseNumericType
    {
        /* A value from 0 to 15, usually as a wrapping sequence counter */
        public enum Values : byte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)15 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 15;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CounterShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CounterShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public CounterShort( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)15 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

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

            CounterShort t = obj as CounterShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CounterShort t )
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

        public static bool IsInRange( CounterShort myCounterShort )
        {
            return ( ( _BaseMinimum <= (byte)myCounterShort.BaseValue ) &&
                     ( (byte)myCounterShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CounterShort myCounterShort )
        {
            return CounterShort.IsInRange( myCounterShort );
        }

        public static implicit operator CounterShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"CounterShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new CounterShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator CounterShort( byte baseValue )
        {
            var instance = new CounterShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CounterShort

    //////////////////////////////////////////////////////////////////////////
    // POWER SCHEDULE INDEX
    //////////////////////////////////////////////////////////////////////////
    public class PowerScheduleIndex : BaseNumericType
    {
        /* Actually works like a bitmask, but the values aren't defined in the dbc. */
        public enum Values : byte
        {
            // 0x1: 0b01
            Scheduled = 1,
            // 0x2: 0b10
            Dynamic = 2,
            // 0x3: 0b11
            Both = 3,
            // 0xff: was: Description for the value '0x0'
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerScheduleIndex()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerScheduleIndex( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerScheduleIndex( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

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
                        case (byte)Values.Scheduled:
                        case (byte)Values.Dynamic:
                        case (byte)Values.Both:
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.Scheduled:
            case (byte)Values.Dynamic:
            case (byte)Values.Both:
            case (byte)Values.SignalNotAvailable:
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

            PowerScheduleIndex t = obj as PowerScheduleIndex;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerScheduleIndex t )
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

        public static bool IsInRange( PowerScheduleIndex myPowerScheduleIndex )
        {
            return ( ( _BaseMinimum <= (byte)myPowerScheduleIndex.BaseValue ) &&
                     ( (byte)myPowerScheduleIndex.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerScheduleIndex myPowerScheduleIndex )
        {
            // return true for any type entries marked as valid
            switch ((byte)myPowerScheduleIndex.BaseValue)
            {
            case (byte)Values.Scheduled:
            case (byte)Values.Dynamic:
            case (byte)Values.Both:
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return PowerScheduleIndex.IsInRange( myPowerScheduleIndex );
        }

        public static implicit operator PowerScheduleIndex( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"PowerScheduleIndex instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new PowerScheduleIndex();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerScheduleIndex( byte baseValue )
        {
            var instance = new PowerScheduleIndex();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerScheduleIndex

    //////////////////////////////////////////////////////////////////////////
    // EVSE FINAL ID SEGMENT, TRUNCATED
    //////////////////////////////////////////////////////////////////////////
    public class EVSEFinalIDSegmentTruncated : BaseNumericType
    {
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
        public EVSEFinalIDSegmentTruncated()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public EVSEFinalIDSegmentTruncated( double initialValue )
        {
            this.Value = initialValue;
        }

        public EVSEFinalIDSegmentTruncated( Values initialValue )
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

            EVSEFinalIDSegmentTruncated t = obj as EVSEFinalIDSegmentTruncated;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( EVSEFinalIDSegmentTruncated t )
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

        public static bool IsInRange( EVSEFinalIDSegmentTruncated myEVSEFinalIDSegmentTruncated )
        {
            return ( ( _BaseMinimum <= (uint)myEVSEFinalIDSegmentTruncated.BaseValue ) &&
                     ( (uint)myEVSEFinalIDSegmentTruncated.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( EVSEFinalIDSegmentTruncated myEVSEFinalIDSegmentTruncated )
        {
            return EVSEFinalIDSegmentTruncated.IsInRange( myEVSEFinalIDSegmentTruncated );
        }

        public static implicit operator EVSEFinalIDSegmentTruncated( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"EVSEFinalIDSegmentTruncated instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new EVSEFinalIDSegmentTruncated();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator EVSEFinalIDSegmentTruncated( uint baseValue )
        {
            var instance = new EVSEFinalIDSegmentTruncated();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class EVSEFinalIDSegmentTruncated

    //////////////////////////////////////////////////////////////////////////
    // VDC261 FINAL ID SEGMENT, TRUNCATED
    //////////////////////////////////////////////////////////////////////////
    public class VDC261FinalIDSegmentTruncated : BaseNumericType
    {
        public enum Values : uint
        {
            // 0xffffff
            SignalNotAvailable = 16777215,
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
        public VDC261FinalIDSegmentTruncated()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VDC261FinalIDSegmentTruncated( double initialValue )
        {
            this.Value = initialValue;
        }

        public VDC261FinalIDSegmentTruncated( Values initialValue )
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
                        case (uint)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.SignalNotAvailable:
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

            VDC261FinalIDSegmentTruncated t = obj as VDC261FinalIDSegmentTruncated;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VDC261FinalIDSegmentTruncated t )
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

        public static bool IsInRange( VDC261FinalIDSegmentTruncated myVDC261FinalIDSegmentTruncated )
        {
            return ( ( _BaseMinimum <= (uint)myVDC261FinalIDSegmentTruncated.BaseValue ) &&
                     ( (uint)myVDC261FinalIDSegmentTruncated.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VDC261FinalIDSegmentTruncated myVDC261FinalIDSegmentTruncated )
        {
            // return true for any type entries marked as valid
            switch ((uint)myVDC261FinalIDSegmentTruncated.BaseValue)
            {
            case (uint)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return VDC261FinalIDSegmentTruncated.IsInRange( myVDC261FinalIDSegmentTruncated );
        }

        public static implicit operator VDC261FinalIDSegmentTruncated( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"VDC261FinalIDSegmentTruncated instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new VDC261FinalIDSegmentTruncated();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator VDC261FinalIDSegmentTruncated( uint baseValue )
        {
            var instance = new VDC261FinalIDSegmentTruncated();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VDC261FinalIDSegmentTruncated

    //////////////////////////////////////////////////////////////////////////
    // CHECKSUM, 32
    //////////////////////////////////////////////////////////////////////////
    public class Checksum32 : BaseNumericType
    {
        public enum Values : uint
        {
            // 0xffffffff
            SignalNotAvailable = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967295;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Checksum32()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Checksum32( double initialValue )
        {
            this.Value = initialValue;
        }

        public Checksum32( Values initialValue )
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
                        case (uint)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.SignalNotAvailable:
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

            Checksum32 t = obj as Checksum32;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Checksum32 t )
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

        public static bool IsInRange( Checksum32 myChecksum32 )
        {
            return ( ( _BaseMinimum <= (uint)myChecksum32.BaseValue ) &&
                     ( (uint)myChecksum32.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Checksum32 myChecksum32 )
        {
            // return true for any type entries marked as valid
            switch ((uint)myChecksum32.BaseValue)
            {
            case (uint)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return Checksum32.IsInRange( myChecksum32 );
        }

        public static implicit operator Checksum32( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"Checksum32 instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new Checksum32();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator Checksum32( uint baseValue )
        {
            var instance = new Checksum32();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Checksum32

    //////////////////////////////////////////////////////////////////////////
    // UNIX TIME
    //////////////////////////////////////////////////////////////////////////
    public class UnixTime : BaseNumericType
    {
        public enum Values : ulong
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)281474976710655 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ulong _BaseMinimum = 0;
        private const ulong _BaseMaximum = 281474976710655;
        public const ulong _DefaultBaseValue = 281474976710655;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public UnixTime()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public UnixTime( double initialValue )
        {
            this.Value = initialValue;
        }

        public UnixTime( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)281474976710655 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 48;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ulong baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ulong)( stateValue );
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
                        baseValue = (ulong)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                ulong baseValue = (ulong)value;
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
            return ( ( _BaseMinimum <= (ulong)this.BaseValue ) &&
                     ( (ulong)this.BaseValue <= _BaseMaximum ) );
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

            UnixTime t = obj as UnixTime;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( UnixTime t )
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

        public static bool IsInRange( UnixTime myUnixTime )
        {
            return ( ( _BaseMinimum <= (ulong)myUnixTime.BaseValue ) &&
                     ( (ulong)myUnixTime.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( UnixTime myUnixTime )
        {
            return UnixTime.IsInRange( myUnixTime );
        }

        public static implicit operator UnixTime( UInt64 baseValue )
        {
            if ( baseValue > ulong.MaxValue )
            {
                throw new InvalidCastException( $"UnixTime instantiated with baseValue ({baseValue}) > ulong.MaxValue ({ulong.MaxValue})" );
            }
            else
            {
                var instance = new UnixTime();
                instance.BaseValue = (long)(ulong)baseValue;
                return instance;
            }
        }

    } // class UnixTime

    //////////////////////////////////////////////////////////////////////////
    // ID SEGMENT
    //////////////////////////////////////////////////////////////////////////
    public class IDSegment : BaseNumericType
    {
        public enum Values : ulong
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)72057594037927904 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ulong _BaseMinimum = 0;
        private const ulong _BaseMaximum = 72057594037927904;
        public const ulong _DefaultBaseValue = 72057594037927935;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public IDSegment()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public IDSegment( double initialValue )
        {
            this.Value = initialValue;
        }

        public IDSegment( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)72057594037927904 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 56;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ulong baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ulong)( stateValue );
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
                        baseValue = (ulong)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                ulong baseValue = (ulong)value;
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
            return ( ( _BaseMinimum <= (ulong)this.BaseValue ) &&
                     ( (ulong)this.BaseValue <= _BaseMaximum ) );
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

            IDSegment t = obj as IDSegment;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( IDSegment t )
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

        public static bool IsInRange( IDSegment myIDSegment )
        {
            return ( ( _BaseMinimum <= (ulong)myIDSegment.BaseValue ) &&
                     ( (ulong)myIDSegment.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( IDSegment myIDSegment )
        {
            return IDSegment.IsInRange( myIDSegment );
        }

        public static implicit operator IDSegment( UInt64 baseValue )
        {
            if ( baseValue > ulong.MaxValue )
            {
                throw new InvalidCastException( $"IDSegment instantiated with baseValue ({baseValue}) > ulong.MaxValue ({ulong.MaxValue})" );
            }
            else
            {
                var instance = new IDSegment();
                instance.BaseValue = (long)(ulong)baseValue;
                return instance;
            }
        }

    } // class IDSegment

    //////////////////////////////////////////////////////////////////////////
    // DUTY CYCLE
    //////////////////////////////////////////////////////////////////////////
    public class DutyCycle : BaseNumericType
    {
        /* Duty Cycle from 0% to 100% with 1% resolution. */
        public enum Values : byte
        {
            // 0x7e
            Invalid = 126,
            // 0x7f
            SignalNotAvailable = 127,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 100;
        public const byte _DefaultBaseValue = 127;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DutyCycle()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DutyCycle( double initialValue )
        {
            this.Value = initialValue;
        }

        public DutyCycle( Values initialValue )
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

        public override uint BaseWidth => 7;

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.Invalid:
            case (byte)Values.SignalNotAvailable:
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

            DutyCycle t = obj as DutyCycle;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DutyCycle t )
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

        public static bool IsInRange( DutyCycle myDutyCycle )
        {
            return ( ( _BaseMinimum <= (byte)myDutyCycle.BaseValue ) &&
                     ( (byte)myDutyCycle.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DutyCycle myDutyCycle )
        {
            // return true for any type entries marked as valid
            switch ((byte)myDutyCycle.BaseValue)
            {
            case (byte)Values.Invalid:
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return DutyCycle.IsInRange( myDutyCycle );
        }

        public static implicit operator DutyCycle( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"DutyCycle instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new DutyCycle();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator DutyCycle( byte baseValue )
        {
            var instance = new DutyCycle();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DutyCycle

    //////////////////////////////////////////////////////////////////////////
    // STATE OF CHARGE
    //////////////////////////////////////////////////////////////////////////
    public class StateOfCharge : BaseNumericType
    {
        /* Percentage of SoC from 0% to 100% with 0.5% resolution. */
        public enum Values : byte
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)2 ) + 0.0;
        public const double MaximumValue = ( ( (double)200 * (double)1 ) / (double)2 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 200;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 2;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public StateOfCharge()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public StateOfCharge( double initialValue )
        {
            this.Value = initialValue;
        }

        public StateOfCharge( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)2 ) + 0.0;

        public override double NominalMaximum => ( ( (double)200 * (double)1 ) / (double)2 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)2 );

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.SignalNotAvailable:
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

            StateOfCharge t = obj as StateOfCharge;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( StateOfCharge t )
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

        public static bool IsInRange( StateOfCharge myStateOfCharge )
        {
            return ( ( _BaseMinimum <= (byte)myStateOfCharge.BaseValue ) &&
                     ( (byte)myStateOfCharge.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( StateOfCharge myStateOfCharge )
        {
            // return true for any type entries marked as valid
            switch ((byte)myStateOfCharge.BaseValue)
            {
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return StateOfCharge.IsInRange( myStateOfCharge );
        }

        public static implicit operator StateOfCharge( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"StateOfCharge instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new StateOfCharge();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator StateOfCharge( byte baseValue )
        {
            var instance = new StateOfCharge();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class StateOfCharge

    //////////////////////////////////////////////////////////////////////////
    // LED BRIGHTNESS
    //////////////////////////////////////////////////////////////////////////
    public class LEDBrightness : BaseNumericType
    {
        /* LED Brightness from 0% to 100% with 0.1% resolution. */
        public enum Values : ushort
        {
            // 0x3ff
            SignalNotAvailable = 1023,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)1000 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 1000;
        public const ushort _DefaultBaseValue = 1023;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LEDBrightness()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LEDBrightness( double initialValue )
        {
            this.Value = initialValue;
        }

        public LEDBrightness( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)1000 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 10;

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            LEDBrightness t = obj as LEDBrightness;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LEDBrightness t )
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

        public static bool IsInRange( LEDBrightness myLEDBrightness )
        {
            return ( ( _BaseMinimum <= (ushort)myLEDBrightness.BaseValue ) &&
                     ( (ushort)myLEDBrightness.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LEDBrightness myLEDBrightness )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myLEDBrightness.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return LEDBrightness.IsInRange( myLEDBrightness );
        }

        public static implicit operator LEDBrightness( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"LEDBrightness instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new LEDBrightness();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator LEDBrightness( ushort baseValue )
        {
            var instance = new LEDBrightness();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LEDBrightness

    //////////////////////////////////////////////////////////////////////////
    // RAMP RATE
    //////////////////////////////////////////////////////////////////////////
    public class RampRate : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xff: was: Description for the value '0x0'
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RampRate()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RampRate( double initialValue )
        {
            this.Value = initialValue;
        }

        public RampRate( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %/min";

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.SignalNotAvailable:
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

            RampRate t = obj as RampRate;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RampRate t )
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

        public static bool IsInRange( RampRate myRampRate )
        {
            return ( ( _BaseMinimum <= (byte)myRampRate.BaseValue ) &&
                     ( (byte)myRampRate.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RampRate myRampRate )
        {
            // return true for any type entries marked as valid
            switch ((byte)myRampRate.BaseValue)
            {
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return RampRate.IsInRange( myRampRate );
        }

        public static implicit operator RampRate( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"RampRate instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new RampRate();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator RampRate( byte baseValue )
        {
            var instance = new RampRate();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RampRate

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, VERY LOW, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class CurrentVeryLowShort : BaseNumericType
    {
        /* Current from 0A to 50A with 200mA resolution. */
        public enum Values : byte
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)5 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)5 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 5;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentVeryLowShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentVeryLowShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentVeryLowShort( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)5 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)5 ) + 0.0;

        public override string Units => " A";

        public override double Resolution => ( (double)1 / (double)5 );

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.SignalNotAvailable:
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

            CurrentVeryLowShort t = obj as CurrentVeryLowShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentVeryLowShort t )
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

        public static bool IsInRange( CurrentVeryLowShort myCurrentVeryLowShort )
        {
            return ( ( _BaseMinimum <= (byte)myCurrentVeryLowShort.BaseValue ) &&
                     ( (byte)myCurrentVeryLowShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentVeryLowShort myCurrentVeryLowShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myCurrentVeryLowShort.BaseValue)
            {
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return CurrentVeryLowShort.IsInRange( myCurrentVeryLowShort );
        }

        public static implicit operator CurrentVeryLowShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"CurrentVeryLowShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new CurrentVeryLowShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentVeryLowShort( byte baseValue )
        {
            var instance = new CurrentVeryLowShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentVeryLowShort

    //////////////////////////////////////////////////////////////////////////
    // CURRENT
    //////////////////////////////////////////////////////////////////////////
    public class Current : BaseNumericType
    {
        /* Current from 0A to 3,276A with 100mA resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)32760 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 32760;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Current()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Current( double initialValue )
        {
            this.Value = initialValue;
        }

        public Current( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)32760 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " A";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            Current t = obj as Current;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Current t )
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

        public static bool IsInRange( Current myCurrent )
        {
            return ( ( _BaseMinimum <= (ushort)myCurrent.BaseValue ) &&
                     ( (ushort)myCurrent.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Current myCurrent )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myCurrent.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return Current.IsInRange( myCurrent );
        }

        public static implicit operator Current( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Current instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Current();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Current( ushort baseValue )
        {
            var instance = new Current();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Current

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class CurrentBipolar : BaseNumericType
    {
        /* Current from -3,250A to 3,250A with 100mA resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + -3250.0;
        public const double MaximumValue = ( ( (double)65000 * (double)1 ) / (double)10 ) + -3250.0;

        private const int _BaseOffset = -32500;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65000;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentBipolar( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + -3250.0;

        public override double NominalMaximum => ( ( (double)65000 * (double)1 ) / (double)10 ) + -3250.0;

        public override string Units => " A";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            CurrentBipolar t = obj as CurrentBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentBipolar t )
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

        public static bool IsInRange( CurrentBipolar myCurrentBipolar )
        {
            return ( ( _BaseMinimum <= (ushort)myCurrentBipolar.BaseValue ) &&
                     ( (ushort)myCurrentBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentBipolar myCurrentBipolar )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myCurrentBipolar.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return CurrentBipolar.IsInRange( myCurrentBipolar );
        }

        public static implicit operator CurrentBipolar( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"CurrentBipolar instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new CurrentBipolar();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentBipolar( ushort baseValue )
        {
            var instance = new CurrentBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentBipolar

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, HIGH
    //////////////////////////////////////////////////////////////////////////
    public class CurrentHigh : BaseNumericType
    {
        /* Current from 0A to 6,500A with 100mA resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)65000 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65000;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentHigh()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentHigh( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentHigh( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65000 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " A";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            CurrentHigh t = obj as CurrentHigh;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentHigh t )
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

        public static bool IsInRange( CurrentHigh myCurrentHigh )
        {
            return ( ( _BaseMinimum <= (ushort)myCurrentHigh.BaseValue ) &&
                     ( (ushort)myCurrentHigh.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentHigh myCurrentHigh )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myCurrentHigh.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return CurrentHigh.IsInRange( myCurrentHigh );
        }

        public static implicit operator CurrentHigh( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"CurrentHigh instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new CurrentHigh();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentHigh( ushort baseValue )
        {
            var instance = new CurrentHigh();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentHigh

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, DISCHARGE
    //////////////////////////////////////////////////////////////////////////
    public class CurrentDischarge : BaseNumericType
    {
        /* Current from 0 to 3,250A with 100mA resolution.

Not standard HJ convention naming, but this has the same range as the negative values as Current, Bipolar, and is only used for Discharge.
It seems like this type has been deliberately chosen to be convenient like this, so this naming reflects that. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)32500 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 32500;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentDischarge()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentDischarge( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentDischarge( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)32500 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " A";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            CurrentDischarge t = obj as CurrentDischarge;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentDischarge t )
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

        public static bool IsInRange( CurrentDischarge myCurrentDischarge )
        {
            return ( ( _BaseMinimum <= (ushort)myCurrentDischarge.BaseValue ) &&
                     ( (ushort)myCurrentDischarge.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentDischarge myCurrentDischarge )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myCurrentDischarge.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return CurrentDischarge.IsInRange( myCurrentDischarge );
        }

        public static implicit operator CurrentDischarge( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"CurrentDischarge instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new CurrentDischarge();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentDischarge( ushort baseValue )
        {
            var instance = new CurrentDischarge();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentDischarge

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE, AMBIENT
    //////////////////////////////////////////////////////////////////////////
    public class TemperatureAmbient : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + -50.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + -50.0;

        private const int _BaseOffset = -50;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TemperatureAmbient()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TemperatureAmbient( double initialValue )
        {
            this.Value = initialValue;
        }

        public TemperatureAmbient( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + -50.0;

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + -50.0;

        public override string Units => " °C";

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.SignalNotAvailable:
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

            TemperatureAmbient t = obj as TemperatureAmbient;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TemperatureAmbient t )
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

        public static bool IsInRange( TemperatureAmbient myTemperatureAmbient )
        {
            return ( ( _BaseMinimum <= (byte)myTemperatureAmbient.BaseValue ) &&
                     ( (byte)myTemperatureAmbient.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TemperatureAmbient myTemperatureAmbient )
        {
            // return true for any type entries marked as valid
            switch ((byte)myTemperatureAmbient.BaseValue)
            {
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return TemperatureAmbient.IsInRange( myTemperatureAmbient );
        }

        public static implicit operator TemperatureAmbient( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"TemperatureAmbient instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new TemperatureAmbient();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator TemperatureAmbient( byte baseValue )
        {
            var instance = new TemperatureAmbient();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TemperatureAmbient

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE
    //////////////////////////////////////////////////////////////////////////
    public class Temperature : BaseNumericType
    {
        /* Temperature from -50 degrees-Celsius to 150 degrees-Celsius with 0.1 degrees-Celsius resolution. */
        public enum Values : ushort
        {
            // 0xffe1
            High = 65505,
            // 0xfff0
            Low = 65520,
            // 0xfffe
            Error = 65534,
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + -50.0;
        public const double MaximumValue = ( ( (double)2000 * (double)1 ) / (double)10 ) + -50.0;

        private const int _BaseOffset = -500;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 2000;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Temperature()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Temperature( double initialValue )
        {
            this.Value = initialValue;
        }

        public Temperature( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + -50.0;

        public override double NominalMaximum => ( ( (double)2000 * (double)1 ) / (double)10 ) + -50.0;

        public override string Units => " °C";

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
                        case (ushort)Values.High:
                        case (ushort)Values.Low:
                        case (ushort)Values.Error:
                        case (ushort)Values.SignalNotAvailable:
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
            case (ushort)Values.High:
            case (ushort)Values.Low:
            case (ushort)Values.Error:
            case (ushort)Values.SignalNotAvailable:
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

            Temperature t = obj as Temperature;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Temperature t )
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

        public static bool IsInRange( Temperature myTemperature )
        {
            return ( ( _BaseMinimum <= (ushort)myTemperature.BaseValue ) &&
                     ( (ushort)myTemperature.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Temperature myTemperature )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myTemperature.BaseValue)
            {
            case (ushort)Values.High:
            case (ushort)Values.Low:
            case (ushort)Values.Error:
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return Temperature.IsInRange( myTemperature );
        }

        public static implicit operator Temperature( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Temperature instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Temperature();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Temperature( ushort baseValue )
        {
            var instance = new Temperature();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Temperature

    //////////////////////////////////////////////////////////////////////////
    // FREQUENCY
    //////////////////////////////////////////////////////////////////////////
    public class Frequency : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xfff
            SignalNotAvailable = 4095,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)4094 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 4094;
        public const ushort _DefaultBaseValue = 4095;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Frequency()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Frequency( double initialValue )
        {
            this.Value = initialValue;
        }

        public Frequency( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)4094 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " Hz";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 12;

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            Frequency t = obj as Frequency;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Frequency t )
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

        public static bool IsInRange( Frequency myFrequency )
        {
            return ( ( _BaseMinimum <= (ushort)myFrequency.BaseValue ) &&
                     ( (ushort)myFrequency.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Frequency myFrequency )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myFrequency.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return Frequency.IsInRange( myFrequency );
        }

        public static implicit operator Frequency( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Frequency instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Frequency();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Frequency( ushort baseValue )
        {
            var instance = new Frequency();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Frequency

    //////////////////////////////////////////////////////////////////////////
    // RESISTANCE, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class ResistanceShort : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)20 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)20 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 20;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ResistanceShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ResistanceShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public ResistanceShort( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)20 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)20 ) / (double)1 ) + 0.0;

        public override string Units => " Ohm";

        public override double Resolution => ( (double)20 / (double)1 );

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.SignalNotAvailable:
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

            ResistanceShort t = obj as ResistanceShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ResistanceShort t )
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

        public static bool IsInRange( ResistanceShort myResistanceShort )
        {
            return ( ( _BaseMinimum <= (byte)myResistanceShort.BaseValue ) &&
                     ( (byte)myResistanceShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ResistanceShort myResistanceShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myResistanceShort.BaseValue)
            {
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return ResistanceShort.IsInRange( myResistanceShort );
        }

        public static implicit operator ResistanceShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ResistanceShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ResistanceShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ResistanceShort( byte baseValue )
        {
            var instance = new ResistanceShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ResistanceShort

    //////////////////////////////////////////////////////////////////////////
    // RESISTANCE
    //////////////////////////////////////////////////////////////////////////
    public class Resistance : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xfffd
            VALIDHIGH = 65533,
            // 0xfffe
            Error = 65534,
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)1600 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 1600;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Resistance()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Resistance( double initialValue )
        {
            this.Value = initialValue;
        }

        public Resistance( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)1600 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " Ohm";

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
                        case (ushort)Values.VALIDHIGH:
                        case (ushort)Values.Error:
                        case (ushort)Values.SignalNotAvailable:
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
            case (ushort)Values.VALIDHIGH:
            case (ushort)Values.Error:
            case (ushort)Values.SignalNotAvailable:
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

            Resistance t = obj as Resistance;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Resistance t )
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

        public static bool IsInRange( Resistance myResistance )
        {
            return ( ( _BaseMinimum <= (ushort)myResistance.BaseValue ) &&
                     ( (ushort)myResistance.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Resistance myResistance )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myResistance.BaseValue)
            {
            case (ushort)Values.VALIDHIGH:
            case (ushort)Values.Error:
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return Resistance.IsInRange( myResistance );
        }

        public static implicit operator Resistance( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Resistance instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Resistance();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Resistance( ushort baseValue )
        {
            var instance = new Resistance();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Resistance

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Voltage : BaseNumericType
    {
        /* Voltage from 0A to 6,500V with 100mV resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)65000 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65000;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Voltage()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Voltage( double initialValue )
        {
            this.Value = initialValue;
        }

        public Voltage( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65000 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " V";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            Voltage t = obj as Voltage;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Voltage t )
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

        public static bool IsInRange( Voltage myVoltage )
        {
            return ( ( _BaseMinimum <= (ushort)myVoltage.BaseValue ) &&
                     ( (ushort)myVoltage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Voltage myVoltage )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVoltage.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return Voltage.IsInRange( myVoltage );
        }

        public static implicit operator Voltage( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Voltage instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Voltage();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Voltage( ushort baseValue )
        {
            var instance = new Voltage();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Voltage

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, REDUCED RANGE
    //////////////////////////////////////////////////////////////////////////
    public class VoltageReducedRange : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)32760 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 32760;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageReducedRange()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageReducedRange( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageReducedRange( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)32760 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " V";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            VoltageReducedRange t = obj as VoltageReducedRange;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageReducedRange t )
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

        public static bool IsInRange( VoltageReducedRange myVoltageReducedRange )
        {
            return ( ( _BaseMinimum <= (ushort)myVoltageReducedRange.BaseValue ) &&
                     ( (ushort)myVoltageReducedRange.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageReducedRange myVoltageReducedRange )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVoltageReducedRange.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return VoltageReducedRange.IsInRange( myVoltageReducedRange );
        }

        public static implicit operator VoltageReducedRange( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"VoltageReducedRange instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new VoltageReducedRange();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageReducedRange( ushort baseValue )
        {
            var instance = new VoltageReducedRange();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageReducedRange

    //////////////////////////////////////////////////////////////////////////
    // POWER, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class PowerShortish : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xfff
            SignalNotAvailable = 4095,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4094 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 4094;
        public const ushort _DefaultBaseValue = 4095;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerShortish( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4094 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " W";

        public override double Resolution => ( (double)100 / (double)1 );

        public override uint BaseWidth => 12;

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            PowerShortish t = obj as PowerShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerShortish t )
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

        public static bool IsInRange( PowerShortish myPowerShortish )
        {
            return ( ( _BaseMinimum <= (ushort)myPowerShortish.BaseValue ) &&
                     ( (ushort)myPowerShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerShortish myPowerShortish )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPowerShortish.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return PowerShortish.IsInRange( myPowerShortish );
        }

        public static implicit operator PowerShortish( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PowerShortish instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PowerShortish();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerShortish( ushort baseValue )
        {
            var instance = new PowerShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerShortish

    //////////////////////////////////////////////////////////////////////////
    // POWER, HIGH
    //////////////////////////////////////////////////////////////////////////
    public class PowerHigh : BaseNumericType
    {
        /* Power from 0W to 3,276,700W with 100W resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32768 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 32768;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerHigh()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerHigh( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerHigh( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32768 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " W";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            PowerHigh t = obj as PowerHigh;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerHigh t )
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

        public static bool IsInRange( PowerHigh myPowerHigh )
        {
            return ( ( _BaseMinimum <= (ushort)myPowerHigh.BaseValue ) &&
                     ( (ushort)myPowerHigh.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerHigh myPowerHigh )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPowerHigh.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return PowerHigh.IsInRange( myPowerHigh );
        }

        public static implicit operator PowerHigh( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PowerHigh instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PowerHigh();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerHigh( ushort baseValue )
        {
            var instance = new PowerHigh();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerHigh

    //////////////////////////////////////////////////////////////////////////
    // POWER, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class PowerBipolar : BaseNumericType
    {
        /* Power from -3,276,700W to 3,276,700W with 100W resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + -3276700.0;
        public const double MaximumValue = ( ( (double)65534 * (double)100 ) / (double)1 ) + -3276700.0;

        private const int _BaseOffset = -32767;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerBipolar( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + -3276700.0;

        public override double NominalMaximum => ( ( (double)65534 * (double)100 ) / (double)1 ) + -3276700.0;

        public override string Units => " W";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            PowerBipolar t = obj as PowerBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerBipolar t )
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

        public static bool IsInRange( PowerBipolar myPowerBipolar )
        {
            return ( ( _BaseMinimum <= (ushort)myPowerBipolar.BaseValue ) &&
                     ( (ushort)myPowerBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerBipolar myPowerBipolar )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPowerBipolar.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return PowerBipolar.IsInRange( myPowerBipolar );
        }

        public static implicit operator PowerBipolar( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PowerBipolar instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PowerBipolar();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerBipolar( ushort baseValue )
        {
            var instance = new PowerBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerBipolar

    //////////////////////////////////////////////////////////////////////////
    // BATTERY ENERGY, BIPOLAR, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class BatteryEnergyBipolarShortish : BaseNumericType
    {
        /* Energy from -1,638.3kWh to 1,638.3kWh with 100Wh resolution. */
        public enum Values : ushort
        {
            // 0x7fff
            SignalNotAvailable = 32767,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + -1638.3;
        public const double MaximumValue = ( ( (double)32766 * (double)1 ) / (double)10 ) + -1638.3;

        private const int _BaseOffset = -16383;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 32766;
        public const ushort _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryEnergyBipolarShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryEnergyBipolarShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryEnergyBipolarShortish( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + -1638.3;

        public override double NominalMaximum => ( ( (double)32766 * (double)1 ) / (double)10 ) + -1638.3;

        public override string Units => " kWh";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 15;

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            BatteryEnergyBipolarShortish t = obj as BatteryEnergyBipolarShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryEnergyBipolarShortish t )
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

        public static bool IsInRange( BatteryEnergyBipolarShortish myBatteryEnergyBipolarShortish )
        {
            return ( ( _BaseMinimum <= (ushort)myBatteryEnergyBipolarShortish.BaseValue ) &&
                     ( (ushort)myBatteryEnergyBipolarShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryEnergyBipolarShortish myBatteryEnergyBipolarShortish )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myBatteryEnergyBipolarShortish.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return BatteryEnergyBipolarShortish.IsInRange( myBatteryEnergyBipolarShortish );
        }

        public static implicit operator BatteryEnergyBipolarShortish( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"BatteryEnergyBipolarShortish instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new BatteryEnergyBipolarShortish();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryEnergyBipolarShortish( ushort baseValue )
        {
            var instance = new BatteryEnergyBipolarShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryEnergyBipolarShortish

    //////////////////////////////////////////////////////////////////////////
    // BATTERY ENERGY
    //////////////////////////////////////////////////////////////////////////
    public class BatteryEnergy : BaseNumericType
    {
        /* Energy from 0kWh to 3,276.7kWh with 100Wh resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 32767;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryEnergy()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryEnergy( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryEnergy( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)32767 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " kWh";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            BatteryEnergy t = obj as BatteryEnergy;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryEnergy t )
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

        public static bool IsInRange( BatteryEnergy myBatteryEnergy )
        {
            return ( ( _BaseMinimum <= (ushort)myBatteryEnergy.BaseValue ) &&
                     ( (ushort)myBatteryEnergy.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryEnergy myBatteryEnergy )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myBatteryEnergy.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return BatteryEnergy.IsInRange( myBatteryEnergy );
        }

        public static implicit operator BatteryEnergy( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"BatteryEnergy instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new BatteryEnergy();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryEnergy( ushort baseValue )
        {
            var instance = new BatteryEnergy();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryEnergy

    //////////////////////////////////////////////////////////////////////////
    // BATTERY ENERGY, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class BatteryEnergyBipolar : BaseNumericType
    {
        /* Energy from -3,276.7kWh to 3,276.7kWh with 100Wh resolution. */
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + -3276.7;
        public const double MaximumValue = ( ( (double)65534 * (double)1 ) / (double)10 ) + -3276.7;

        private const int _BaseOffset = -32767;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryEnergyBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryEnergyBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryEnergyBipolar( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + -3276.7;

        public override double NominalMaximum => ( ( (double)65534 * (double)1 ) / (double)10 ) + -3276.7;

        public override string Units => " kWh";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            BatteryEnergyBipolar t = obj as BatteryEnergyBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryEnergyBipolar t )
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

        public static bool IsInRange( BatteryEnergyBipolar myBatteryEnergyBipolar )
        {
            return ( ( _BaseMinimum <= (ushort)myBatteryEnergyBipolar.BaseValue ) &&
                     ( (ushort)myBatteryEnergyBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryEnergyBipolar myBatteryEnergyBipolar )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myBatteryEnergyBipolar.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return BatteryEnergyBipolar.IsInRange( myBatteryEnergyBipolar );
        }

        public static implicit operator BatteryEnergyBipolar( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"BatteryEnergyBipolar instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new BatteryEnergyBipolar();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryEnergyBipolar( ushort baseValue )
        {
            var instance = new BatteryEnergyBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryEnergyBipolar

    //////////////////////////////////////////////////////////////////////////
    // BATTERY ENERGY, COARSE
    //////////////////////////////////////////////////////////////////////////
    public class BatteryEnergyCoarse : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65534 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryEnergyCoarse()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryEnergyCoarse( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryEnergyCoarse( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65534 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " kWh";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            BatteryEnergyCoarse t = obj as BatteryEnergyCoarse;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryEnergyCoarse t )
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

        public static bool IsInRange( BatteryEnergyCoarse myBatteryEnergyCoarse )
        {
            return ( ( _BaseMinimum <= (ushort)myBatteryEnergyCoarse.BaseValue ) &&
                     ( (ushort)myBatteryEnergyCoarse.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryEnergyCoarse myBatteryEnergyCoarse )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myBatteryEnergyCoarse.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return BatteryEnergyCoarse.IsInRange( myBatteryEnergyCoarse );
        }

        public static implicit operator BatteryEnergyCoarse( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"BatteryEnergyCoarse instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new BatteryEnergyCoarse();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryEnergyCoarse( ushort baseValue )
        {
            var instance = new BatteryEnergyCoarse();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryEnergyCoarse

    //////////////////////////////////////////////////////////////////////////
    // DISTANCE, ODOMETER
    //////////////////////////////////////////////////////////////////////////
    public class DistanceOdometer : BaseNumericType
    {
        public enum Values : uint
        {
            // 0xffffffff
            SignalNotAvailable = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967294 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967294;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DistanceOdometer()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DistanceOdometer( double initialValue )
        {
            this.Value = initialValue;
        }

        public DistanceOdometer( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)4294967294 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " km";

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
                        case (uint)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.SignalNotAvailable:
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

            DistanceOdometer t = obj as DistanceOdometer;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DistanceOdometer t )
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

        public static bool IsInRange( DistanceOdometer myDistanceOdometer )
        {
            return ( ( _BaseMinimum <= (uint)myDistanceOdometer.BaseValue ) &&
                     ( (uint)myDistanceOdometer.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DistanceOdometer myDistanceOdometer )
        {
            // return true for any type entries marked as valid
            switch ((uint)myDistanceOdometer.BaseValue)
            {
            case (uint)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return DistanceOdometer.IsInRange( myDistanceOdometer );
        }

        public static implicit operator DistanceOdometer( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"DistanceOdometer instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new DistanceOdometer();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator DistanceOdometer( uint baseValue )
        {
            var instance = new DistanceOdometer();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DistanceOdometer

    //////////////////////////////////////////////////////////////////////////
    // TIME INTERVAL, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class TimeIntervalShort : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xff
            SignalNotAvailable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)60 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)60 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 60;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeIntervalShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeIntervalShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeIntervalShort( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)60 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)60 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)60 / (double)1 );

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
                        case (byte)Values.SignalNotAvailable:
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
            case (byte)Values.SignalNotAvailable:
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

            TimeIntervalShort t = obj as TimeIntervalShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeIntervalShort t )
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

        public static bool IsInRange( TimeIntervalShort myTimeIntervalShort )
        {
            return ( ( _BaseMinimum <= (byte)myTimeIntervalShort.BaseValue ) &&
                     ( (byte)myTimeIntervalShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeIntervalShort myTimeIntervalShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myTimeIntervalShort.BaseValue)
            {
            case (byte)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return TimeIntervalShort.IsInRange( myTimeIntervalShort );
        }

        public static implicit operator TimeIntervalShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"TimeIntervalShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new TimeIntervalShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeIntervalShort( byte baseValue )
        {
            var instance = new TimeIntervalShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeIntervalShort

    //////////////////////////////////////////////////////////////////////////
    // TIME INTERVAL
    //////////////////////////////////////////////////////////////////////////
    public class TimeInterval : BaseNumericType
    {
        public enum Values : ushort
        {
            // 0xffff
            SignalNotAvailable = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65534 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeInterval()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeInterval( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeInterval( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65534 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " s";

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
                        case (ushort)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.SignalNotAvailable:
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

            TimeInterval t = obj as TimeInterval;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeInterval t )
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

        public static bool IsInRange( TimeInterval myTimeInterval )
        {
            return ( ( _BaseMinimum <= (ushort)myTimeInterval.BaseValue ) &&
                     ( (ushort)myTimeInterval.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeInterval myTimeInterval )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myTimeInterval.BaseValue)
            {
            case (ushort)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return TimeInterval.IsInRange( myTimeInterval );
        }

        public static implicit operator TimeInterval( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"TimeInterval instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new TimeInterval();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeInterval( ushort baseValue )
        {
            var instance = new TimeInterval();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeInterval

    //////////////////////////////////////////////////////////////////////////
    // TIME INTERVAL, LONGISH
    //////////////////////////////////////////////////////////////////////////
    public class TimeIntervalLongish : BaseNumericType
    {
        /* Time from 0s to 48hrs with 1s resolution. */
        public enum Values : uint
        {
            // 0x3ffff
            SignalNotAvailable = 262143,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)172800 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 172800;
        public const uint _DefaultBaseValue = 262143;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeIntervalLongish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeIntervalLongish( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeIntervalLongish( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)172800 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 18;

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
                        case (uint)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.SignalNotAvailable:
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

            TimeIntervalLongish t = obj as TimeIntervalLongish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeIntervalLongish t )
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

        public static bool IsInRange( TimeIntervalLongish myTimeIntervalLongish )
        {
            return ( ( _BaseMinimum <= (uint)myTimeIntervalLongish.BaseValue ) &&
                     ( (uint)myTimeIntervalLongish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeIntervalLongish myTimeIntervalLongish )
        {
            // return true for any type entries marked as valid
            switch ((uint)myTimeIntervalLongish.BaseValue)
            {
            case (uint)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return TimeIntervalLongish.IsInRange( myTimeIntervalLongish );
        }

        public static implicit operator TimeIntervalLongish( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"TimeIntervalLongish instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new TimeIntervalLongish();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeIntervalLongish( uint baseValue )
        {
            var instance = new TimeIntervalLongish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeIntervalLongish

    //////////////////////////////////////////////////////////////////////////
    // TIME INTERVAL, LONG
    //////////////////////////////////////////////////////////////////////////
    public class TimeIntervalLong : BaseNumericType
    {
        public enum Values : uint
        {
            // 0xffffffff
            SignalNotAvailable = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1000 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967294 * (double)1 ) / (double)1000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967294;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeIntervalLong()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeIntervalLong( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeIntervalLong( Values initialValue )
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

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4294967294 * (double)1 ) / (double)1000 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)1000 );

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
                        case (uint)Values.SignalNotAvailable:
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
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.SignalNotAvailable:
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

            TimeIntervalLong t = obj as TimeIntervalLong;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeIntervalLong t )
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

        public static bool IsInRange( TimeIntervalLong myTimeIntervalLong )
        {
            return ( ( _BaseMinimum <= (uint)myTimeIntervalLong.BaseValue ) &&
                     ( (uint)myTimeIntervalLong.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeIntervalLong myTimeIntervalLong )
        {
            // return true for any type entries marked as valid
            switch ((uint)myTimeIntervalLong.BaseValue)
            {
            case (uint)Values.SignalNotAvailable:
                return true;
            default:
                break;
            }

            return TimeIntervalLong.IsInRange( myTimeIntervalLong );
        }

        public static implicit operator TimeIntervalLong( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"TimeIntervalLong instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new TimeIntervalLong();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeIntervalLong( uint baseValue )
        {
            var instance = new TimeIntervalLong();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeIntervalLong


// Structs


    // Type Metadata:
    public static class DiscreteMetadata
    {
        public const uint Width = 2;
    }

    public static class ButtonStateMetadata
    {
        public const uint Width = 2;
    }

    public static class SleepRequestMetadata
    {
        public const uint Width = 2;
    }

    public static class SilentRequestMetadata
    {
        public const uint Width = 2;
    }

    public static class SwitchStateDemandMetadata
    {
        public const uint Width = 2;
    }

    public static class RestartSignalMetadata
    {
        public const uint Width = 2;
    }

    public static class SwitchStateFeedbackMetadata
    {
        public const uint Width = 2;
    }

    public static class AggregatedSwitchStateFeedbackMetadata
    {
        public const uint Width = 2;
    }

    public static class FakeDisconnectDemandMetadata
    {
        public const uint Width = 2;
    }

    public static class AirConditioningPreconditionMetadata
    {
        public const uint Width = 2;
    }

    public static class LockStateMetadata
    {
        public const uint Width = 4;
    }

    public static class CCSPlugTypeMetadata
    {
        public const uint Width = 4;
    }

    public static class EVSEIDSequenceNumberMetadata
    {
        public const uint Width = 4;
    }

    public static class CCLStateMetadata
    {
        public const uint Width = 4;
    }

    public static class WakeupReasonMetadata
    {
        public const uint Width = 4;
    }

    public static class EVSEACDCParameterIDMetadata
    {
        public const uint Width = 4;
    }

    public static class HighVoltageSwitchStateMetadata
    {
        public const uint Width = 4;
    }

    public static class EVSEStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class ChargingProtocolMetadata
    {
        public const uint Width = 4;
    }

    public static class ChargingModeMetadata
    {
        public const uint Width = 4;
    }

    public static class PlugStateMetadata
    {
        public const uint Width = 4;
    }

    public static class EVSEStateMetadata
    {
        public const uint Width = 4;
    }

    public static class VDV261VehicleConditioningParameterIDMetadata
    {
        public const uint Width = 4;
    }

    public static class ControlPilotStateMetadata
    {
        public const uint Width = 4;
    }

    public static class VCUErrorNumberMetadata
    {
        public const uint Width = 4;
    }

    public static class EVSEPreconditionMetadata
    {
        public const uint Width = 8;
    }

    public static class CCLErrorNumberMetadata
    {
        public const uint Width = 16;
    }

    public static class VDV261ChargeStateMetadata
    {
        public const uint Width = 16;
    }

    public static class ISO1511820LimitSettingsParameterIDMetadata
    {
        public const uint Width = 3;
    }

    public static class CounterShortMetadata
    {
        public const uint Width = 4;
    }

    public static class PowerScheduleIndexMetadata
    {
        public const uint Width = 8;
    }

    public static class EVSEFinalIDSegmentTruncatedMetadata
    {
        public const uint Width = 24;
    }

    public static class VDC261FinalIDSegmentTruncatedMetadata
    {
        public const uint Width = 24;
    }

    public static class Checksum32Metadata
    {
        public const uint Width = 32;
    }

    public static class UnixTimeMetadata
    {
        public const uint Width = 48;
    }

    public static class IDSegmentMetadata
    {
        public const uint Width = 56;
    }

    public static class DutyCycleMetadata
    {
        public const uint Width = 7;
    }

    public static class StateOfChargeMetadata
    {
        public const uint Width = 8;
    }

    public static class LEDBrightnessMetadata
    {
        public const uint Width = 10;
    }

    public static class RampRateMetadata
    {
        public const uint Width = 8;
    }

    public static class CurrentVeryLowShortMetadata
    {
        public const uint Width = 8;
    }

    public static class CurrentMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentHighMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentDischargeMetadata
    {
        public const uint Width = 16;
    }

    public static class TemperatureAmbientMetadata
    {
        public const uint Width = 8;
    }

    public static class TemperatureMetadata
    {
        public const uint Width = 16;
    }

    public static class FrequencyMetadata
    {
        public const uint Width = 12;
    }

    public static class ResistanceShortMetadata
    {
        public const uint Width = 8;
    }

    public static class ResistanceMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageReducedRangeMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerShortishMetadata
    {
        public const uint Width = 12;
    }

    public static class PowerHighMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryEnergyBipolarShortishMetadata
    {
        public const uint Width = 15;
    }

    public static class BatteryEnergyMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryEnergyBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryEnergyCoarseMetadata
    {
        public const uint Width = 16;
    }

    public static class DistanceOdometerMetadata
    {
        public const uint Width = 32;
    }

    public static class TimeIntervalShortMetadata
    {
        public const uint Width = 8;
    }

    public static class TimeIntervalMetadata
    {
        public const uint Width = 16;
    }

    public static class TimeIntervalLongishMetadata
    {
        public const uint Width = 18;
    }

    public static class TimeIntervalLongMetadata
    {
        public const uint Width = 32;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class InTechCCLTypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.InTechCCLTypes.Discrete value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.Discrete value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.Discrete)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.ButtonState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.ButtonState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.ButtonState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.SleepRequest value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.SleepRequest value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.SleepRequest)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.SilentRequest value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.SilentRequest value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.SilentRequest)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.SwitchStateDemand value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.SwitchStateDemand value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.SwitchStateDemand)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.RestartSignal value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.RestartSignal value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.RestartSignal)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.SwitchStateFeedback value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.SwitchStateFeedback value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.SwitchStateFeedback)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.AggregatedSwitchStateFeedback)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.FakeDisconnectDemand value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.FakeDisconnectDemand value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.FakeDisconnectDemand)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.AirConditioningPrecondition value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.AirConditioningPrecondition value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.AirConditioningPrecondition)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.LockState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.LockState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.LockState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.CCSPlugType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.CCSPlugType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.CCSPlugType)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.EVSEIDSequenceNumber)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.CCLState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.CCLState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.CCLState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.WakeupReason value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.WakeupReason value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.WakeupReason)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.EVSEACDCParameterID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.EVSEACDCParameterID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.EVSEACDCParameterID)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.HighVoltageSwitchState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.HighVoltageSwitchState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.HighVoltageSwitchState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.EVSEStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.EVSEStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.EVSEStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.ChargingProtocol value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.ChargingProtocol value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.ChargingProtocol)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.ChargingMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.ChargingMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.ChargingMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.PlugState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.PlugState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.PlugState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.EVSEState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.EVSEState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.EVSEState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.VDV261VehicleConditioningParameterID)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.ControlPilotState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.ControlPilotState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.ControlPilotState)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.VCUErrorNumber value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.VCUErrorNumber value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.VCUErrorNumber)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.EVSEPrecondition value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.EVSEPrecondition value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.EVSEPrecondition)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.CCLErrorNumber value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.CCLErrorNumber value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.CCLErrorNumber)( newValue );
        }

        public static void PackInto( this HamJet.Types.InTechCCLTypes.VDV261ChargeState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.InTechCCLTypes.VDV261ChargeState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.InTechCCLTypes.VDV261ChargeState)( newValue );
        }

     }
}

