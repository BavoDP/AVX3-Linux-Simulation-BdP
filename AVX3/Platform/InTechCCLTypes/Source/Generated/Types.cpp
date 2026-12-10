/// Protocol level InTechCCLTypes formats definition, version 0.21
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cpp.tmpl -o ./Source/Generated/Types.cpp -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

// Includes

#include <string.h>
#include "InTechCCLTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::InTechCCLTypes {

    // Enums

    const char* ToString(Discrete myDiscrete, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDiscrete)
        {
        case Discrete::False:
            return "False";
        case Discrete::True:
            return "True";
        case Discrete::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    Discrete StringTo(const char* pinput, Discrete fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "False" ) == 0)
           )
        {
            return Discrete::False;
        }
        if((strcmp(pinput, "True" ) == 0)
           )
        {
            return Discrete::True;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return Discrete::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(ButtonState myButtonState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myButtonState)
        {
        case ButtonState::NotPressed:
            return "Not Pressed";
        case ButtonState::Pressed:
            return "Pressed";
        case ButtonState::Error:
            return "Error";
        case ButtonState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    ButtonState StringTo(const char* pinput, ButtonState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Pressed" ) == 0)
           )
        {
            return ButtonState::NotPressed;
        }
        if((strcmp(pinput, "Pressed" ) == 0)
           )
        {
            return ButtonState::Pressed;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ButtonState::Error;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return ButtonState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(SleepRequest mySleepRequest, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySleepRequest)
        {
        case SleepRequest::None:
            return "None";
        case SleepRequest::PreventSleep:
            return "Prevent Sleep";
        case SleepRequest::ForceSleep:
            return "Force Sleep";
        case SleepRequest::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    SleepRequest StringTo(const char* pinput, SleepRequest fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return SleepRequest::None;
        }
        if((strcmp(pinput, "Prevent Sleep" ) == 0)
           )
        {
            return SleepRequest::PreventSleep;
        }
        if((strcmp(pinput, "Force Sleep" ) == 0)
           )
        {
            return SleepRequest::ForceSleep;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return SleepRequest::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(SilentRequest mySilentRequest, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySilentRequest)
        {
        case SilentRequest::None:
            return "None";
        case SilentRequest::ForceSilent:
            return "ForceSilent";
        case SilentRequest::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    SilentRequest StringTo(const char* pinput, SilentRequest fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return SilentRequest::None;
        }
        if((strcmp(pinput, "ForceSilent" ) == 0)
           )
        {
            return SilentRequest::ForceSilent;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return SilentRequest::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(SwitchStateDemand mySwitchStateDemand, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySwitchStateDemand)
        {
        case SwitchStateDemand::Open:
            return "Open";
        case SwitchStateDemand::Closed:
            return "Closed";
        case SwitchStateDemand::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    SwitchStateDemand StringTo(const char* pinput, SwitchStateDemand fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Open" ) == 0)
           )
        {
            return SwitchStateDemand::Open;
        }
        if((strcmp(pinput, "Closed" ) == 0)
           )
        {
            return SwitchStateDemand::Closed;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return SwitchStateDemand::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(RestartSignal myRestartSignal, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myRestartSignal)
        {
        case RestartSignal::False:
            return "False";
        case RestartSignal::True:
            return "True";
        case RestartSignal::Abort:
            return "Abort";
        default:
            return nullptr;
        }
    }

    RestartSignal StringTo(const char* pinput, RestartSignal fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "False" ) == 0)
           )
        {
            return RestartSignal::False;
        }
        if((strcmp(pinput, "True" ) == 0)
           )
        {
            return RestartSignal::True;
        }
        if((strcmp(pinput, "Abort" ) == 0)
           )
        {
            return RestartSignal::Abort;
        }
        return fallback;

    }

    const char* ToString(SwitchStateFeedback mySwitchStateFeedback, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySwitchStateFeedback)
        {
        case SwitchStateFeedback::Open:
            return "Open";
        case SwitchStateFeedback::Closed:
            return "Closed";
        case SwitchStateFeedback::Error:
            return "Error";
        case SwitchStateFeedback::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    SwitchStateFeedback StringTo(const char* pinput, SwitchStateFeedback fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Open" ) == 0)
           )
        {
            return SwitchStateFeedback::Open;
        }
        if((strcmp(pinput, "Closed" ) == 0)
           )
        {
            return SwitchStateFeedback::Closed;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return SwitchStateFeedback::Error;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return SwitchStateFeedback::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(AggregatedSwitchStateFeedback myAggregatedSwitchStateFeedback, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAggregatedSwitchStateFeedback)
        {
        case AggregatedSwitchStateFeedback::SignalNotAvailable0b00:
            return "Signal Not Available (0b00)";
        case AggregatedSwitchStateFeedback::Low:
            return "Low";
        case AggregatedSwitchStateFeedback::High:
            return "High";
        case AggregatedSwitchStateFeedback::SignalNotAvailable0b11:
            return "Signal Not Available (0b11)";
        default:
            return nullptr;
        }
    }

    AggregatedSwitchStateFeedback StringTo(const char* pinput, AggregatedSwitchStateFeedback fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Signal Not Available (0b00)" ) == 0)
           )
        {
            return AggregatedSwitchStateFeedback::SignalNotAvailable0b00;
        }
        if((strcmp(pinput, "Low" ) == 0)
           )
        {
            return AggregatedSwitchStateFeedback::Low;
        }
        if((strcmp(pinput, "High" ) == 0)
           )
        {
            return AggregatedSwitchStateFeedback::High;
        }
        if((strcmp(pinput, "Signal Not Available (0b11)" ) == 0)
           )
        {
            return AggregatedSwitchStateFeedback::SignalNotAvailable0b11;
        }
        return fallback;

    }

    const char* ToString(FakeDisconnectDemand myFakeDisconnectDemand, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFakeDisconnectDemand)
        {
        case FakeDisconnectDemand::SignalNotAvailable:
            return "Signal Not Available";
        case FakeDisconnectDemand::Default:
            return "Default";
        case FakeDisconnectDemand::Disconnect:
            return "Disconnect";
        default:
            return nullptr;
        }
    }

    FakeDisconnectDemand StringTo(const char* pinput, FakeDisconnectDemand fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return FakeDisconnectDemand::SignalNotAvailable;
        }
        if((strcmp(pinput, "Default" ) == 0)
           )
        {
            return FakeDisconnectDemand::Default;
        }
        if((strcmp(pinput, "Disconnect" ) == 0)
           )
        {
            return FakeDisconnectDemand::Disconnect;
        }
        return fallback;

    }

    const char* ToString(AirConditioningPrecondition myAirConditioningPrecondition, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAirConditioningPrecondition)
        {
        case AirConditioningPrecondition::OnlyWarmWaterandVentilation:
            return "Only Warm Water and Ventilation";
        case AirConditioningPrecondition::HotWaterandHeating:
            return "Hot Water and Heating";
        case AirConditioningPrecondition::NoHotWaterCoolingorVent:
            return "No Hot Water, Cooling or Vent";
        case AirConditioningPrecondition::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    AirConditioningPrecondition StringTo(const char* pinput, AirConditioningPrecondition fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Only Warm Water and Ventilation" ) == 0)
           )
        {
            return AirConditioningPrecondition::OnlyWarmWaterandVentilation;
        }
        if((strcmp(pinput, "Hot Water and Heating" ) == 0)
           )
        {
            return AirConditioningPrecondition::HotWaterandHeating;
        }
        if((strcmp(pinput, "No Hot Water, Cooling or Vent" ) == 0)
           )
        {
            return AirConditioningPrecondition::NoHotWaterCoolingorVent;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return AirConditioningPrecondition::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(LockState myLockState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myLockState)
        {
        case LockState::LockOpen:
            return "Lock Open";
        case LockState::LockClosed:
            return "Lock Closed";
        case LockState::Error:
            return "Error";
        case LockState::Moving:
            return "Moving";
        case LockState::Unclear:
            return "Unclear";
        case LockState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    LockState StringTo(const char* pinput, LockState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Lock Open" ) == 0)
           )
        {
            return LockState::LockOpen;
        }
        if((strcmp(pinput, "Lock Closed" ) == 0)
           )
        {
            return LockState::LockClosed;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return LockState::Error;
        }
        if((strcmp(pinput, "Moving" ) == 0)
           )
        {
            return LockState::Moving;
        }
        if((strcmp(pinput, "Unclear" ) == 0)
           )
        {
            return LockState::Unclear;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return LockState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(CCSPlugType myCCSPlugType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myCCSPlugType)
        {
        case CCSPlugType::NotConnected:
            return "Not Connected";
        case CCSPlugType::Type1NotLatched:
            return "Type1 Not Latched";
        case CCSPlugType::Type1Latched:
            return "Type1 Latched";
        case CCSPlugType::Type2Connected13A:
            return "Type2 Connected 13A";
        case CCSPlugType::Type2Connected20A:
            return "Type2 Connected 20A";
        case CCSPlugType::Type2Connected32A:
            return "Type2 Connected 32A";
        case CCSPlugType::Type2Connected63A:
            return "Type2 Connected 63A";
        case CCSPlugType::Invalid:
            return "Invalid";
        case CCSPlugType::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    CCSPlugType StringTo(const char* pinput, CCSPlugType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Connected" ) == 0)
           )
        {
            return CCSPlugType::NotConnected;
        }
        if((strcmp(pinput, "Type1 Not Latched" ) == 0)
           )
        {
            return CCSPlugType::Type1NotLatched;
        }
        if((strcmp(pinput, "Type1 Latched" ) == 0)
           )
        {
            return CCSPlugType::Type1Latched;
        }
        if((strcmp(pinput, "Type2 Connected 13A" ) == 0)
           )
        {
            return CCSPlugType::Type2Connected13A;
        }
        if((strcmp(pinput, "Type2 Connected 20A" ) == 0)
           )
        {
            return CCSPlugType::Type2Connected20A;
        }
        if((strcmp(pinput, "Type2 Connected 32A" ) == 0)
           )
        {
            return CCSPlugType::Type2Connected32A;
        }
        if((strcmp(pinput, "Type2 Connected 63A" ) == 0)
           )
        {
            return CCSPlugType::Type2Connected63A;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return CCSPlugType::Invalid;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return CCSPlugType::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(EVSEIDSequenceNumber myEVSEIDSequenceNumber, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEVSEIDSequenceNumber)
        {
        case EVSEIDSequenceNumber::EVSEID1:
            return "EVSEID1";
        case EVSEIDSequenceNumber::EVSEID2:
            return "EVSEID2";
        case EVSEIDSequenceNumber::EVSEID3:
            return "EVSEID3";
        case EVSEIDSequenceNumber::EVSEID4:
            return "EVSEID4";
        case EVSEIDSequenceNumber::EVSEID5:
            return "EVSEID5";
        case EVSEIDSequenceNumber::EVSEID6:
            return "EVSEID6";
        case EVSEIDSequenceNumber::muxLen:
            return "muxLen";
        case EVSEIDSequenceNumber::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    EVSEIDSequenceNumber StringTo(const char* pinput, EVSEIDSequenceNumber fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "EVSEID1" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::EVSEID1;
        }
        if((strcmp(pinput, "EVSEID2" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::EVSEID2;
        }
        if((strcmp(pinput, "EVSEID3" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::EVSEID3;
        }
        if((strcmp(pinput, "EVSEID4" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::EVSEID4;
        }
        if((strcmp(pinput, "EVSEID5" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::EVSEID5;
        }
        if((strcmp(pinput, "EVSEID6" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::EVSEID6;
        }
        if((strcmp(pinput, "muxLen" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::muxLen;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return EVSEIDSequenceNumber::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(CCLState myCCLState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myCCLState)
        {
        case CCLState::StartUp:
            return "Start Up";
        case CCLState::StandBy:
            return "Stand By";
        case CCLState::Connected:
            return "Connected";
        case CCLState::Charging:
            return "Charging";
        case CCLState::SafeState:
            return "Safe State";
        case CCLState::DiagnosticCCL:
            return "Diagnostic CCL";
        case CCLState::DiagnosticCMS:
            return "Diagnostic CMS";
        case CCLState::ACSleep:
            return "AC Sleep";
        case CCLState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    CCLState StringTo(const char* pinput, CCLState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Start Up" ) == 0)
           )
        {
            return CCLState::StartUp;
        }
        if((strcmp(pinput, "Stand By" ) == 0)
           )
        {
            return CCLState::StandBy;
        }
        if((strcmp(pinput, "Connected" ) == 0)
           )
        {
            return CCLState::Connected;
        }
        if((strcmp(pinput, "Charging" ) == 0)
           )
        {
            return CCLState::Charging;
        }
        if((strcmp(pinput, "Safe State" ) == 0)
           )
        {
            return CCLState::SafeState;
        }
        if((strcmp(pinput, "Diagnostic CCL" ) == 0)
           )
        {
            return CCLState::DiagnosticCCL;
        }
        if((strcmp(pinput, "Diagnostic CMS" ) == 0)
           )
        {
            return CCLState::DiagnosticCMS;
        }
        if((strcmp(pinput, "AC Sleep" ) == 0)
           )
        {
            return CCLState::ACSleep;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return CCLState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(WakeupReason myWakeupReason, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myWakeupReason)
        {
        case WakeupReason::Unknown:
            return "Unknown";
        case WakeupReason::WU_IN:
            return "WU_IN";
        case WakeupReason::PlugConnectRelease:
            return "Plug Connect/Release";
        case WakeupReason::VCU_CAN:
            return "VCU_CAN";
        case WakeupReason::CHARGING_CAN:
            return "CHARGING_CAN";
        case WakeupReason::PlugConnect:
            return "Plug Connect";
        case WakeupReason::PlugRelease:
            return "Plug Release";
        case WakeupReason::EVSE:
            return "EVSE";
        case WakeupReason::MCUFaultPin:
            return "MCU Fault Pin";
        case WakeupReason::AutoWakeUp:
            return "Auto Wake Up";
        case WakeupReason::LongDurationTimer:
            return "Long Duration Timer";
        case WakeupReason::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    WakeupReason StringTo(const char* pinput, WakeupReason fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return WakeupReason::Unknown;
        }
        if((strcmp(pinput, "WU_IN" ) == 0)
           )
        {
            return WakeupReason::WU_IN;
        }
        if((strcmp(pinput, "Plug Connect/Release" ) == 0)
           )
        {
            return WakeupReason::PlugConnectRelease;
        }
        if((strcmp(pinput, "VCU_CAN" ) == 0)
           )
        {
            return WakeupReason::VCU_CAN;
        }
        if((strcmp(pinput, "CHARGING_CAN" ) == 0)
           )
        {
            return WakeupReason::CHARGING_CAN;
        }
        if((strcmp(pinput, "Plug Connect" ) == 0)
           )
        {
            return WakeupReason::PlugConnect;
        }
        if((strcmp(pinput, "Plug Release" ) == 0)
           )
        {
            return WakeupReason::PlugRelease;
        }
        if((strcmp(pinput, "EVSE" ) == 0)
           )
        {
            return WakeupReason::EVSE;
        }
        if((strcmp(pinput, "MCU Fault Pin" ) == 0)
           )
        {
            return WakeupReason::MCUFaultPin;
        }
        if((strcmp(pinput, "Auto Wake Up" ) == 0)
           )
        {
            return WakeupReason::AutoWakeUp;
        }
        if((strcmp(pinput, "Long Duration Timer" ) == 0)
           )
        {
            return WakeupReason::LongDurationTimer;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return WakeupReason::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(EVSEACDCParameterID myEVSEACDCParameterID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEVSEACDCParameterID)
        {
        case EVSEACDCParameterID::DCMaxDischargeValues:
            return "DC Max Discharge Values";
        case EVSEACDCParameterID::DCMinDischargeValues:
            return "DC Min Discharge Values";
        case EVSEACDCParameterID::ACDCMinChargePower:
            return "AC/DC MinChargePower";
        case EVSEACDCParameterID::ACMaxChargePower:
            return "AC Max ChargePower";
        case EVSEACDCParameterID::ACPresentActivePower:
            return "AC PresentActivePower";
        case EVSEACDCParameterID::ACTargetActivePower:
            return "AC TargetActivePower";
        case EVSEACDCParameterID::ACTargetReactivePower:
            return "AC TargetReactivePower";
        case EVSEACDCParameterID::muxLen:
            return "muxLen";
        case EVSEACDCParameterID::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    EVSEACDCParameterID StringTo(const char* pinput, EVSEACDCParameterID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "DC Max Discharge Values" ) == 0)
           )
        {
            return EVSEACDCParameterID::DCMaxDischargeValues;
        }
        if((strcmp(pinput, "DC Min Discharge Values" ) == 0)
           )
        {
            return EVSEACDCParameterID::DCMinDischargeValues;
        }
        if((strcmp(pinput, "AC/DC MinChargePower" ) == 0)
           )
        {
            return EVSEACDCParameterID::ACDCMinChargePower;
        }
        if((strcmp(pinput, "AC Max ChargePower" ) == 0)
           )
        {
            return EVSEACDCParameterID::ACMaxChargePower;
        }
        if((strcmp(pinput, "AC PresentActivePower" ) == 0)
           )
        {
            return EVSEACDCParameterID::ACPresentActivePower;
        }
        if((strcmp(pinput, "AC TargetActivePower" ) == 0)
           )
        {
            return EVSEACDCParameterID::ACTargetActivePower;
        }
        if((strcmp(pinput, "AC TargetReactivePower" ) == 0)
           )
        {
            return EVSEACDCParameterID::ACTargetReactivePower;
        }
        if((strcmp(pinput, "muxLen" ) == 0)
           )
        {
            return EVSEACDCParameterID::muxLen;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return EVSEACDCParameterID::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(HighVoltageSwitchState myHighVoltageSwitchState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHighVoltageSwitchState)
        {
        case HighVoltageSwitchState::Open:
            return "Open";
        case HighVoltageSwitchState::ReadyToClose:
            return "Ready To Close";
        case HighVoltageSwitchState::Closed:
            return "Closed";
        case HighVoltageSwitchState::Error:
            return "Error";
        case HighVoltageSwitchState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    HighVoltageSwitchState StringTo(const char* pinput, HighVoltageSwitchState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Open" ) == 0)
           )
        {
            return HighVoltageSwitchState::Open;
        }
        if((strcmp(pinput, "Ready To Close" ) == 0)
           )
        {
            return HighVoltageSwitchState::ReadyToClose;
        }
        if((strcmp(pinput, "Closed" ) == 0)
           )
        {
            return HighVoltageSwitchState::Closed;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return HighVoltageSwitchState::Error;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return HighVoltageSwitchState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(EVSEStatus myEVSEStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEVSEStatus)
        {
        case EVSEStatus::EVSENotReady:
            return "EVSE Not Ready";
        case EVSEStatus::EVSEReady:
            return "EVSE Ready";
        case EVSEStatus::EVSEShutdown:
            return "EVSE Shutdown";
        case EVSEStatus::EVSEUtilityInterruptEvent:
            return "EVSE Utility Interrupt Event";
        case EVSEStatus::EVSEIsolationMonitoringActive:
            return "EVSE Isolation Monitoring Active";
        case EVSEStatus::EVSEEmergencyShutdown:
            return "EVSE Emergency Shutdown";
        case EVSEStatus::EVSEMalfunction:
            return "EVSE Malfunction";
        case EVSEStatus::Invalid:
            return "Invalid";
        case EVSEStatus::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    EVSEStatus StringTo(const char* pinput, EVSEStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "EVSE Not Ready" ) == 0)
           )
        {
            return EVSEStatus::EVSENotReady;
        }
        if((strcmp(pinput, "EVSE Ready" ) == 0)
           )
        {
            return EVSEStatus::EVSEReady;
        }
        if((strcmp(pinput, "EVSE Shutdown" ) == 0)
           )
        {
            return EVSEStatus::EVSEShutdown;
        }
        if((strcmp(pinput, "EVSE Utility Interrupt Event" ) == 0)
           )
        {
            return EVSEStatus::EVSEUtilityInterruptEvent;
        }
        if((strcmp(pinput, "EVSE Isolation Monitoring Active" ) == 0)
           )
        {
            return EVSEStatus::EVSEIsolationMonitoringActive;
        }
        if((strcmp(pinput, "EVSE Emergency Shutdown" ) == 0)
           )
        {
            return EVSEStatus::EVSEEmergencyShutdown;
        }
        if((strcmp(pinput, "EVSE Malfunction" ) == 0)
           )
        {
            return EVSEStatus::EVSEMalfunction;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return EVSEStatus::Invalid;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return EVSEStatus::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(ChargingProtocol myChargingProtocol, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myChargingProtocol)
        {
        case ChargingProtocol::NotDefined:
            return "Not Defined";
        case ChargingProtocol::DIN70121:
            return "DIN70121";
        case ChargingProtocol::ISO15118:
            return "ISO15118";
        case ChargingProtocol::NotSupported:
            return "Not Supported";
        case ChargingProtocol::ISO1511820DC:
            return "ISO15118-20 DC";
        case ChargingProtocol::ISO1511820AC:
            return "ISO15118-20 AC";
        case ChargingProtocol::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    ChargingProtocol StringTo(const char* pinput, ChargingProtocol fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Defined" ) == 0)
           )
        {
            return ChargingProtocol::NotDefined;
        }
        if((strcmp(pinput, "DIN70121" ) == 0)
           )
        {
            return ChargingProtocol::DIN70121;
        }
        if((strcmp(pinput, "ISO15118" ) == 0)
           )
        {
            return ChargingProtocol::ISO15118;
        }
        if((strcmp(pinput, "Not Supported" ) == 0)
           )
        {
            return ChargingProtocol::NotSupported;
        }
        if((strcmp(pinput, "ISO15118-20 DC" ) == 0)
           )
        {
            return ChargingProtocol::ISO1511820DC;
        }
        if((strcmp(pinput, "ISO15118-20 AC" ) == 0)
           )
        {
            return ChargingProtocol::ISO1511820AC;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return ChargingProtocol::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(ChargingMode myChargingMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myChargingMode)
        {
        case ChargingMode::None:
            return "None";
        case ChargingMode::NotSupported:
            return "Not Supported";
        case ChargingMode::Mode1:
            return "Mode 1";
        case ChargingMode::Mode2:
            return "Mode 2";
        case ChargingMode::Mode3:
            return "Mode 3";
        case ChargingMode::Mode4:
            return "Mode 4";
        case ChargingMode::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    ChargingMode StringTo(const char* pinput, ChargingMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ChargingMode::None;
        }
        if((strcmp(pinput, "Not Supported" ) == 0)
           )
        {
            return ChargingMode::NotSupported;
        }
        if((strcmp(pinput, "Mode 1" ) == 0)
           )
        {
            return ChargingMode::Mode1;
        }
        if((strcmp(pinput, "Mode 2" ) == 0)
           )
        {
            return ChargingMode::Mode2;
        }
        if((strcmp(pinput, "Mode 3" ) == 0)
           )
        {
            return ChargingMode::Mode3;
        }
        if((strcmp(pinput, "Mode 4" ) == 0)
           )
        {
            return ChargingMode::Mode4;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return ChargingMode::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(PlugState myPlugState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPlugState)
        {
        case PlugState::NoPlug:
            return "No Plug";
        case PlugState::PlugPresent:
            return "Plug Present";
        case PlugState::ACPlugPresent:
            return "AC Plug Present";
        case PlugState::Defect:
            return "Defect";
        case PlugState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    PlugState StringTo(const char* pinput, PlugState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Plug" ) == 0)
           )
        {
            return PlugState::NoPlug;
        }
        if((strcmp(pinput, "Plug Present" ) == 0)
           )
        {
            return PlugState::PlugPresent;
        }
        if((strcmp(pinput, "AC Plug Present" ) == 0)
           )
        {
            return PlugState::ACPlugPresent;
        }
        if((strcmp(pinput, "Defect" ) == 0)
           )
        {
            return PlugState::Defect;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return PlugState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(EVSEState myEVSEState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEVSEState)
        {
        case EVSEState::Default:
            return "Default";
        case EVSEState::Init:
            return "Init";
        case EVSEState::Authentification:
            return "Authentification";
        case EVSEState::Parameter:
            return "Parameter";
        case EVSEState::Isolation:
            return "Isolation";
        case EVSEState::PreCharge:
            return "Pre-Charge";
        case EVSEState::Charge:
            return "Charge";
        case EVSEState::Welding:
            return "Welding";
        case EVSEState::StopCharge:
            return "Stop Charge";
        case EVSEState::SessionStop:
            return "Session Stop";
        case EVSEState::ShutOff:
            return "Shut Off";
        case EVSEState::Paused:
            return "Paused";
        case EVSEState::Error:
            return "Error";
        case EVSEState::Resume:
            return "Resume";
        case EVSEState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    EVSEState StringTo(const char* pinput, EVSEState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Default" ) == 0)
           )
        {
            return EVSEState::Default;
        }
        if((strcmp(pinput, "Init" ) == 0)
           )
        {
            return EVSEState::Init;
        }
        if((strcmp(pinput, "Authentification" ) == 0)
           )
        {
            return EVSEState::Authentification;
        }
        if((strcmp(pinput, "Parameter" ) == 0)
           )
        {
            return EVSEState::Parameter;
        }
        if((strcmp(pinput, "Isolation" ) == 0)
           )
        {
            return EVSEState::Isolation;
        }
        if((strcmp(pinput, "Pre-Charge" ) == 0)
           )
        {
            return EVSEState::PreCharge;
        }
        if((strcmp(pinput, "Charge" ) == 0)
           )
        {
            return EVSEState::Charge;
        }
        if((strcmp(pinput, "Welding" ) == 0)
           )
        {
            return EVSEState::Welding;
        }
        if((strcmp(pinput, "Stop Charge" ) == 0)
           )
        {
            return EVSEState::StopCharge;
        }
        if((strcmp(pinput, "Session Stop" ) == 0)
           )
        {
            return EVSEState::SessionStop;
        }
        if((strcmp(pinput, "Shut Off" ) == 0)
           )
        {
            return EVSEState::ShutOff;
        }
        if((strcmp(pinput, "Paused" ) == 0)
           )
        {
            return EVSEState::Paused;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return EVSEState::Error;
        }
        if((strcmp(pinput, "Resume" ) == 0)
           )
        {
            return EVSEState::Resume;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return EVSEState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(VDV261VehicleConditioningParameterID myVDV261VehicleConditioningParameterID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVDV261VehicleConditioningParameterID)
        {
        case VDV261VehicleConditioningParameterID::MultiplexedMessageNo0:
            return "Multiplexed Message No 0";
        case VDV261VehicleConditioningParameterID::MultiplexedMessageNo1:
            return "Multiplexed Message No 1";
        case VDV261VehicleConditioningParameterID::MultiplexedMessageNo2:
            return "Multiplexed Message No 2";
        case VDV261VehicleConditioningParameterID::MultiplexedMessageNo3:
            return "Multiplexed Message No 3";
        case VDV261VehicleConditioningParameterID::MultiplexedMessageNo4:
            return "Multiplexed Message No 4";
        case VDV261VehicleConditioningParameterID::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    VDV261VehicleConditioningParameterID StringTo(const char* pinput, VDV261VehicleConditioningParameterID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Multiplexed Message No 0" ) == 0)
           )
        {
            return VDV261VehicleConditioningParameterID::MultiplexedMessageNo0;
        }
        if((strcmp(pinput, "Multiplexed Message No 1" ) == 0)
           )
        {
            return VDV261VehicleConditioningParameterID::MultiplexedMessageNo1;
        }
        if((strcmp(pinput, "Multiplexed Message No 2" ) == 0)
           )
        {
            return VDV261VehicleConditioningParameterID::MultiplexedMessageNo2;
        }
        if((strcmp(pinput, "Multiplexed Message No 3" ) == 0)
           )
        {
            return VDV261VehicleConditioningParameterID::MultiplexedMessageNo3;
        }
        if((strcmp(pinput, "Multiplexed Message No 4" ) == 0)
           )
        {
            return VDV261VehicleConditioningParameterID::MultiplexedMessageNo4;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return VDV261VehicleConditioningParameterID::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(ControlPilotState myControlPilotState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlPilotState)
        {
        case ControlPilotState::A:
            return "A";
        case ControlPilotState::B:
            return "B";
        case ControlPilotState::C:
            return "C";
        case ControlPilotState::D:
            return "D";
        case ControlPilotState::E:
            return "E";
        case ControlPilotState::F:
            return "F";
        case ControlPilotState::Invalid:
            return "Invalid";
        case ControlPilotState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    ControlPilotState StringTo(const char* pinput, ControlPilotState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "A" ) == 0)
           )
        {
            return ControlPilotState::A;
        }
        if((strcmp(pinput, "B" ) == 0)
           )
        {
            return ControlPilotState::B;
        }
        if((strcmp(pinput, "C" ) == 0)
           )
        {
            return ControlPilotState::C;
        }
        if((strcmp(pinput, "D" ) == 0)
           )
        {
            return ControlPilotState::D;
        }
        if((strcmp(pinput, "E" ) == 0)
           )
        {
            return ControlPilotState::E;
        }
        if((strcmp(pinput, "F" ) == 0)
           )
        {
            return ControlPilotState::F;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ControlPilotState::Invalid;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return ControlPilotState::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(VCUErrorNumber myVCUErrorNumber, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVCUErrorNumber)
        {
        case VCUErrorNumber::NoError:
            return "No Error";
        case VCUErrorNumber::FailedRESSTemperatureInhibit:
            return "Failed RESS Temperature Inhibit";
        case VCUErrorNumber::FailedEVShiftPosition:
            return "Failed EV Shift Position";
        case VCUErrorNumber::FailedChargerConnectorLockFault:
            return "Failed Charger Connector Lock Fault";
        case VCUErrorNumber::FailedEVRESSMalfunction:
            return "Failed EV RESS Malfunction";
        case VCUErrorNumber::FailedChargingCurrentDiff:
            return "Failed Charging Current Diff";
        case VCUErrorNumber::FailedChargingVoltageOOR:
            return "Failed Charging Voltage OOR";
        case VCUErrorNumber::ReservedA:
            return "Reserved A";
        case VCUErrorNumber::ReservedB:
            return "Reserved B";
        case VCUErrorNumber::ReservedC:
            return "Reserved C";
        case VCUErrorNumber::FailedChargingSystemIncom:
            return "Failed Charging System Incom";
        case VCUErrorNumber::NoData:
            return "No Data";
        default:
            return nullptr;
        }
    }

    VCUErrorNumber StringTo(const char* pinput, VCUErrorNumber fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Error" ) == 0)
           )
        {
            return VCUErrorNumber::NoError;
        }
        if((strcmp(pinput, "Failed RESS Temperature Inhibit" ) == 0)
           )
        {
            return VCUErrorNumber::FailedRESSTemperatureInhibit;
        }
        if((strcmp(pinput, "Failed EV Shift Position" ) == 0)
           )
        {
            return VCUErrorNumber::FailedEVShiftPosition;
        }
        if((strcmp(pinput, "Failed Charger Connector Lock Fault" ) == 0)
           )
        {
            return VCUErrorNumber::FailedChargerConnectorLockFault;
        }
        if((strcmp(pinput, "Failed EV RESS Malfunction" ) == 0)
           )
        {
            return VCUErrorNumber::FailedEVRESSMalfunction;
        }
        if((strcmp(pinput, "Failed Charging Current Diff" ) == 0)
           )
        {
            return VCUErrorNumber::FailedChargingCurrentDiff;
        }
        if((strcmp(pinput, "Failed Charging Voltage OOR" ) == 0)
           )
        {
            return VCUErrorNumber::FailedChargingVoltageOOR;
        }
        if((strcmp(pinput, "Reserved A" ) == 0)
           )
        {
            return VCUErrorNumber::ReservedA;
        }
        if((strcmp(pinput, "Reserved B" ) == 0)
           )
        {
            return VCUErrorNumber::ReservedB;
        }
        if((strcmp(pinput, "Reserved C" ) == 0)
           )
        {
            return VCUErrorNumber::ReservedC;
        }
        if((strcmp(pinput, "Failed Charging System Incom" ) == 0)
           )
        {
            return VCUErrorNumber::FailedChargingSystemIncom;
        }
        if((strcmp(pinput, "No Data" ) == 0)
           )
        {
            return VCUErrorNumber::NoData;
        }
        return fallback;

    }

    // Precondition here is in the sense of VDV261, where the EVSE supplies power to "precondition" the vehicle for passengers: i.e. Hotel for Air Con/Heating, etc.
    // It is not Precondition in the usual logical sense of "A is a precondition for B"
    const char* ToString(EVSEPrecondition myEVSEPrecondition, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEVSEPrecondition)
        {
        case EVSEPrecondition::No:
            return "No";
        case EVSEPrecondition::Yes:
            return "Yes";
        case EVSEPrecondition::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    EVSEPrecondition StringTo(const char* pinput, EVSEPrecondition fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No" ) == 0)
           )
        {
            return EVSEPrecondition::No;
        }
        if((strcmp(pinput, "Yes" ) == 0)
           )
        {
            return EVSEPrecondition::Yes;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return EVSEPrecondition::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(CCLErrorNumber myCCLErrorNumber, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myCCLErrorNumber)
        {
        case CCLErrorNumber::NoError:
            return "No Error";
        case CCLErrorNumber::CommnicationIncompatible:
            return "Commnication Incompatible";
        case CCLErrorNumber::CommunicationIntermitted:
            return "Communication Intermitted";
        case CCLErrorNumber::PlugNotDetected:
            return "Plug Not Detected";
        case CCLErrorNumber::TemperatureToHigh:
            return "Temperature To High";
        case CCLErrorNumber::IsolationError:
            return "Isolation Error";
        case CCLErrorNumber::PaymentIncompatible:
            return "Payment Incompatible";
        case CCLErrorNumber::PreChargeError:
            return "Pre-Charge Error";
        case CCLErrorNumber::UnknownDCTemperature:
            return "Unknown DC Temperature";
        case CCLErrorNumber::LockingNotPossible:
            return "Locking Not Possible";
        case CCLErrorNumber::SECCError:
            return "SECC Error";
        case CCLErrorNumber::HVReadyTimeout:
            return "HV Ready Timeout";
        case CCLErrorNumber::IsolationTimeout:
            return "Isolation Timeout";
        case CCLErrorNumber::HVSWTimeout:
            return "HV SW Timeout";
        case CCLErrorNumber::UnknownACTemperature:
            return "Unknown AC Temperature";
        case CCLErrorNumber::UnknownSwitchState:
            return "Unknown Switch State";
        case CCLErrorNumber::UnknownStatemachineState:
            return "Unknown Statemachine State";
        case CCLErrorNumber::LockLost:
            return "Lock Lost";
        case CCLErrorNumber::ReverseCurrentFlowOverLimit:
            return "Reverse Current Flow Over Limit";
        case CCLErrorNumber::EmergencyDisconnectReceived:
            return "Emergency Disconnect Received";
        case CCLErrorNumber::CPValueOutOfRange:
            return "CP Value Out Of Range";
        case CCLErrorNumber::HVSWStartupError:
            return "HV SW Startup Error";
        case CCLErrorNumber::S2OpenRequestReceived:
            return "S2 Open Request Received";
        case CCLErrorNumber::MinCurrentIncompatible:
            return "Min Current Incompatible";
        case CCLErrorNumber::MinVoltageIncompatible:
            return "Min Voltage Incompatible";
        case CCLErrorNumber::MaxVoltageIncompatible:
            return "Max Voltage Incompatible";
        case CCLErrorNumber::StopReceivedByCommunication:
            return "Stop Received By Communication";
        case CCLErrorNumber::ExternalSwitchFailure:
            return "External Switch Failure";
        case CCLErrorNumber::MissingLockPermission:
            return "Missing Lock Permission";
        case CCLErrorNumber::MissingEVMaxCurrent:
            return "Missing EV Max Current";
        case CCLErrorNumber::MissingEVMaxVoltage:
            return "Missing EV Max Voltage";
        case CCLErrorNumber::MissingDCHighLevelCommunication:
            return "Missing DC High Level Communication";
        case CCLErrorNumber::MissingEVSELimits:
            return "Missing EVSE Limits";
        case CCLErrorNumber::UnknownVehicleVoltage:
            return "Unknown Vehicle Voltage";
        case CCLErrorNumber::UnknownInletVoltage:
            return "Unknown Inlet Voltage";
        case CCLErrorNumber::UnknownChargingCurrent:
            return "Unknown Charging Current";
        case CCLErrorNumber::VCUCANComIntermitted:
            return "VCU CAN Com Intermitted";
        case CCLErrorNumber::CHARGINGCANComIntermitted:
            return "CHARGING CAN Com Intermitted";
        case CCLErrorNumber::PPMeasuringError:
            return "PP Measuring Error";
        case CCLErrorNumber::BCBNotSucessful:
            return "BCB Not Sucessful";
        case CCLErrorNumber::NormalShutdownTimeout:
            return "Normal Shutdown Timeout";
        case CCLErrorNumber::EVErrorDetected:
            return "EV Error Detected";
        case CCLErrorNumber::MissingCpSignal:
            return "Missing Cp Signal";
        case CCLErrorNumber::EVSEIncompatible:
            return "EVSE Incompatible";
        case CCLErrorNumber::MissingChargePermission:
            return "Missing Charge Permission";
        case CCLErrorNumber::WeldingSequenceError:
            return "Welding Sequence Error";
        case CCLErrorNumber::UnlockPermissionFailure:
            return "Unlock Permission Failure";
        case CCLErrorNumber::WeldingTimeout:
            return "Welding Timeout";
        case CCLErrorNumber::LostOfHvReady:
            return "Lost Of Hv Ready";
        case CCLErrorNumber::ACUnintendedUnlockpermisson:
            return "AC Unintended Unlock permisson";
        case CCLErrorNumber::SwitchNotClosedWhileCharging:
            return "Switch Not Closed While Charging";
        case CCLErrorNumber::LockError:
            return "Lock Error";
        case CCLErrorNumber::UnknownEVSOC:
            return "Unknown EV SOC";
        case CCLErrorNumber::EVSEBABNotSuccessful:
            return "EVSE BAB Not Successful";
        case CCLErrorNumber::CMSCommunicationIntermitted:
            return "CMS Communication Intermitted";
        case CCLErrorNumber::HLCProtocolIssue:
            return "HLC Protocol Issue";
        case CCLErrorNumber::SLACCommunicationError:
            return "SLAC Communication Error";
        case CCLErrorNumber::VDV261CommunicationIssue:
            return "VDV261 Communication Issue";
        case CCLErrorNumber::DutyCycleStartUpIssue:
            return "Duty Cycle Start Up Issue";
        case CCLErrorNumber::CertificateIssue:
            return "Certificate Issue";
        case CCLErrorNumber::SafeStateApplStateError:
            return "Safe State Appl State Error";
        case CCLErrorNumber::SafeStateSwitchCtrl:
            return "Safe State Switch Ctrl";
        case CCLErrorNumber::SafeStateInletCtrl:
            return "Safe State Inlet Ctrl";
        case CCLErrorNumber::SafeStateTempCtrl:
            return "Safe State Temp Ctrl";
        case CCLErrorNumber::SafeStateCPPlugCtrl:
            return "Safe State CP Plug Ctrl";
        case CCLErrorNumber::SafeStateNoLockWhileHV:
            return "Safe State No Lock While HV";
        case CCLErrorNumber::SafeStateNegativeCurrentWhileCharging:
            return "Safe State Negative Current While Charging";
        case CCLErrorNumber::SafeStateOvertemp:
            return "Safe State Overtemp";
        case CCLErrorNumber::SafeStateNoPlugWhileCharging:
            return "Safe State No Plug While Charging";
        case CCLErrorNumber::SafeStateOvervoltage:
            return "Safe State Overvoltage";
        case CCLErrorNumber::SafeStateUndervoltage:
            return "Safe State Undervoltage";
        case CCLErrorNumber::SafeStateOvercurrent:
            return "Safe State Overcurrent";
        case CCLErrorNumber::SafeStateE2EProtectionCRC:
            return "Safe State E2E Protection CRC";
        case CCLErrorNumber::SafeStateE2EProtectionSEQ:
            return "Safe State E2E Protection SEQ";
        case CCLErrorNumber::SafeStatePlatformOvertemperature:
            return "Safe State Platform Overtemperature";
        case CCLErrorNumber::SafeStateEmergencyDisconnect:
            return "Safe State Emergency Disconnect";
        case CCLErrorNumber::SafeStateParamCheck:
            return "Safe State Param Check";
        case CCLErrorNumber::SafeStateOutDatedBootloader:
            return "Safe State Out-Dated Bootloader";
        case CCLErrorNumber::SafeStateInterlockCtrl:
            return "Safe State Interlock Ctrl";
        case CCLErrorNumber::SafeStateSafetySupervisor:
            return "Safe State Safety Supervisor";
        case CCLErrorNumber::SafeStateInternalSupply:
            return "Safe State Internal Supply";
        case CCLErrorNumber::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    CCLErrorNumber StringTo(const char* pinput, CCLErrorNumber fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Error" ) == 0)
           )
        {
            return CCLErrorNumber::NoError;
        }
        if((strcmp(pinput, "Commnication Incompatible" ) == 0)
           )
        {
            return CCLErrorNumber::CommnicationIncompatible;
        }
        if((strcmp(pinput, "Communication Intermitted" ) == 0)
           )
        {
            return CCLErrorNumber::CommunicationIntermitted;
        }
        if((strcmp(pinput, "Plug Not Detected" ) == 0)
           )
        {
            return CCLErrorNumber::PlugNotDetected;
        }
        if((strcmp(pinput, "Temperature To High" ) == 0)
           )
        {
            return CCLErrorNumber::TemperatureToHigh;
        }
        if((strcmp(pinput, "Isolation Error" ) == 0)
           )
        {
            return CCLErrorNumber::IsolationError;
        }
        if((strcmp(pinput, "Payment Incompatible" ) == 0)
           )
        {
            return CCLErrorNumber::PaymentIncompatible;
        }
        if((strcmp(pinput, "Pre-Charge Error" ) == 0)
           )
        {
            return CCLErrorNumber::PreChargeError;
        }
        if((strcmp(pinput, "Unknown DC Temperature" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownDCTemperature;
        }
        if((strcmp(pinput, "Locking Not Possible" ) == 0)
           )
        {
            return CCLErrorNumber::LockingNotPossible;
        }
        if((strcmp(pinput, "SECC Error" ) == 0)
           )
        {
            return CCLErrorNumber::SECCError;
        }
        if((strcmp(pinput, "HV Ready Timeout" ) == 0)
           )
        {
            return CCLErrorNumber::HVReadyTimeout;
        }
        if((strcmp(pinput, "Isolation Timeout" ) == 0)
           )
        {
            return CCLErrorNumber::IsolationTimeout;
        }
        if((strcmp(pinput, "HV SW Timeout" ) == 0)
           )
        {
            return CCLErrorNumber::HVSWTimeout;
        }
        if((strcmp(pinput, "Unknown AC Temperature" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownACTemperature;
        }
        if((strcmp(pinput, "Unknown Switch State" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownSwitchState;
        }
        if((strcmp(pinput, "Unknown Statemachine State" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownStatemachineState;
        }
        if((strcmp(pinput, "Lock Lost" ) == 0)
           )
        {
            return CCLErrorNumber::LockLost;
        }
        if((strcmp(pinput, "Reverse Current Flow Over Limit" ) == 0)
           )
        {
            return CCLErrorNumber::ReverseCurrentFlowOverLimit;
        }
        if((strcmp(pinput, "Emergency Disconnect Received" ) == 0)
           )
        {
            return CCLErrorNumber::EmergencyDisconnectReceived;
        }
        if((strcmp(pinput, "CP Value Out Of Range" ) == 0)
           )
        {
            return CCLErrorNumber::CPValueOutOfRange;
        }
        if((strcmp(pinput, "HV SW Startup Error" ) == 0)
           )
        {
            return CCLErrorNumber::HVSWStartupError;
        }
        if((strcmp(pinput, "S2 Open Request Received" ) == 0)
           )
        {
            return CCLErrorNumber::S2OpenRequestReceived;
        }
        if((strcmp(pinput, "Min Current Incompatible" ) == 0)
           )
        {
            return CCLErrorNumber::MinCurrentIncompatible;
        }
        if((strcmp(pinput, "Min Voltage Incompatible" ) == 0)
           )
        {
            return CCLErrorNumber::MinVoltageIncompatible;
        }
        if((strcmp(pinput, "Max Voltage Incompatible" ) == 0)
           )
        {
            return CCLErrorNumber::MaxVoltageIncompatible;
        }
        if((strcmp(pinput, "Stop Received By Communication" ) == 0)
           )
        {
            return CCLErrorNumber::StopReceivedByCommunication;
        }
        if((strcmp(pinput, "External Switch Failure" ) == 0)
           )
        {
            return CCLErrorNumber::ExternalSwitchFailure;
        }
        if((strcmp(pinput, "Missing Lock Permission" ) == 0)
           )
        {
            return CCLErrorNumber::MissingLockPermission;
        }
        if((strcmp(pinput, "Missing EV Max Current" ) == 0)
           )
        {
            return CCLErrorNumber::MissingEVMaxCurrent;
        }
        if((strcmp(pinput, "Missing EV Max Voltage" ) == 0)
           )
        {
            return CCLErrorNumber::MissingEVMaxVoltage;
        }
        if((strcmp(pinput, "Missing DC High Level Communication" ) == 0)
           )
        {
            return CCLErrorNumber::MissingDCHighLevelCommunication;
        }
        if((strcmp(pinput, "Missing EVSE Limits" ) == 0)
           )
        {
            return CCLErrorNumber::MissingEVSELimits;
        }
        if((strcmp(pinput, "Unknown Vehicle Voltage" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownVehicleVoltage;
        }
        if((strcmp(pinput, "Unknown Inlet Voltage" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownInletVoltage;
        }
        if((strcmp(pinput, "Unknown Charging Current" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownChargingCurrent;
        }
        if((strcmp(pinput, "VCU CAN Com Intermitted" ) == 0)
           )
        {
            return CCLErrorNumber::VCUCANComIntermitted;
        }
        if((strcmp(pinput, "CHARGING CAN Com Intermitted" ) == 0)
           )
        {
            return CCLErrorNumber::CHARGINGCANComIntermitted;
        }
        if((strcmp(pinput, "PP Measuring Error" ) == 0)
           )
        {
            return CCLErrorNumber::PPMeasuringError;
        }
        if((strcmp(pinput, "BCB Not Sucessful" ) == 0)
           )
        {
            return CCLErrorNumber::BCBNotSucessful;
        }
        if((strcmp(pinput, "Normal Shutdown Timeout" ) == 0)
           )
        {
            return CCLErrorNumber::NormalShutdownTimeout;
        }
        if((strcmp(pinput, "EV Error Detected" ) == 0)
           )
        {
            return CCLErrorNumber::EVErrorDetected;
        }
        if((strcmp(pinput, "Missing Cp Signal" ) == 0)
           )
        {
            return CCLErrorNumber::MissingCpSignal;
        }
        if((strcmp(pinput, "EVSE Incompatible" ) == 0)
           )
        {
            return CCLErrorNumber::EVSEIncompatible;
        }
        if((strcmp(pinput, "Missing Charge Permission" ) == 0)
           )
        {
            return CCLErrorNumber::MissingChargePermission;
        }
        if((strcmp(pinput, "Welding Sequence Error" ) == 0)
           )
        {
            return CCLErrorNumber::WeldingSequenceError;
        }
        if((strcmp(pinput, "Unlock Permission Failure" ) == 0)
           )
        {
            return CCLErrorNumber::UnlockPermissionFailure;
        }
        if((strcmp(pinput, "Welding Timeout" ) == 0)
           )
        {
            return CCLErrorNumber::WeldingTimeout;
        }
        if((strcmp(pinput, "Lost Of Hv Ready" ) == 0)
           )
        {
            return CCLErrorNumber::LostOfHvReady;
        }
        if((strcmp(pinput, "AC Unintended Unlock permisson" ) == 0)
           )
        {
            return CCLErrorNumber::ACUnintendedUnlockpermisson;
        }
        if((strcmp(pinput, "Switch Not Closed While Charging" ) == 0)
           )
        {
            return CCLErrorNumber::SwitchNotClosedWhileCharging;
        }
        if((strcmp(pinput, "Lock Error" ) == 0)
           )
        {
            return CCLErrorNumber::LockError;
        }
        if((strcmp(pinput, "Unknown EV SOC" ) == 0)
           )
        {
            return CCLErrorNumber::UnknownEVSOC;
        }
        if((strcmp(pinput, "EVSE BAB Not Successful" ) == 0)
           )
        {
            return CCLErrorNumber::EVSEBABNotSuccessful;
        }
        if((strcmp(pinput, "CMS Communication Intermitted" ) == 0)
           )
        {
            return CCLErrorNumber::CMSCommunicationIntermitted;
        }
        if((strcmp(pinput, "HLC Protocol Issue" ) == 0)
           )
        {
            return CCLErrorNumber::HLCProtocolIssue;
        }
        if((strcmp(pinput, "SLAC Communication Error" ) == 0)
           )
        {
            return CCLErrorNumber::SLACCommunicationError;
        }
        if((strcmp(pinput, "VDV261 Communication Issue" ) == 0)
           )
        {
            return CCLErrorNumber::VDV261CommunicationIssue;
        }
        if((strcmp(pinput, "Duty Cycle Start Up Issue" ) == 0)
           )
        {
            return CCLErrorNumber::DutyCycleStartUpIssue;
        }
        if((strcmp(pinput, "Certificate Issue" ) == 0)
           )
        {
            return CCLErrorNumber::CertificateIssue;
        }
        if((strcmp(pinput, "Safe State Appl State Error" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateApplStateError;
        }
        if((strcmp(pinput, "Safe State Switch Ctrl" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateSwitchCtrl;
        }
        if((strcmp(pinput, "Safe State Inlet Ctrl" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateInletCtrl;
        }
        if((strcmp(pinput, "Safe State Temp Ctrl" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateTempCtrl;
        }
        if((strcmp(pinput, "Safe State CP Plug Ctrl" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateCPPlugCtrl;
        }
        if((strcmp(pinput, "Safe State No Lock While HV" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateNoLockWhileHV;
        }
        if((strcmp(pinput, "Safe State Negative Current While Charging" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateNegativeCurrentWhileCharging;
        }
        if((strcmp(pinput, "Safe State Overtemp" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateOvertemp;
        }
        if((strcmp(pinput, "Safe State No Plug While Charging" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateNoPlugWhileCharging;
        }
        if((strcmp(pinput, "Safe State Overvoltage" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateOvervoltage;
        }
        if((strcmp(pinput, "Safe State Undervoltage" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateUndervoltage;
        }
        if((strcmp(pinput, "Safe State Overcurrent" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateOvercurrent;
        }
        if((strcmp(pinput, "Safe State E2E Protection CRC" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateE2EProtectionCRC;
        }
        if((strcmp(pinput, "Safe State E2E Protection SEQ" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateE2EProtectionSEQ;
        }
        if((strcmp(pinput, "Safe State Platform Overtemperature" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStatePlatformOvertemperature;
        }
        if((strcmp(pinput, "Safe State Emergency Disconnect" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateEmergencyDisconnect;
        }
        if((strcmp(pinput, "Safe State Param Check" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateParamCheck;
        }
        if((strcmp(pinput, "Safe State Out-Dated Bootloader" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateOutDatedBootloader;
        }
        if((strcmp(pinput, "Safe State Interlock Ctrl" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateInterlockCtrl;
        }
        if((strcmp(pinput, "Safe State Safety Supervisor" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateSafetySupervisor;
        }
        if((strcmp(pinput, "Safe State Internal Supply" ) == 0)
           )
        {
            return CCLErrorNumber::SafeStateInternalSupply;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return CCLErrorNumber::SignalNotAvailable;
        }
        return fallback;

    }

    const char* ToString(VDV261ChargeState myVDV261ChargeState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVDV261ChargeState)
        {
        case VDV261ChargeState::ReadyToCharge:
            return "Ready To Charge";
        case VDV261ChargeState::Charging:
            return "Charging";
        case VDV261ChargeState::ChargingImpossible:
            return "Charging Impossible";
        case VDV261ChargeState::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    VDV261ChargeState StringTo(const char* pinput, VDV261ChargeState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Ready To Charge" ) == 0)
           )
        {
            return VDV261ChargeState::ReadyToCharge;
        }
        if((strcmp(pinput, "Charging" ) == 0)
           )
        {
            return VDV261ChargeState::Charging;
        }
        if((strcmp(pinput, "Charging Impossible" ) == 0)
           )
        {
            return VDV261ChargeState::ChargingImpossible;
        }
        if((strcmp(pinput, "Signal Not Available" ) == 0)
           )
        {
            return VDV261ChargeState::SignalNotAvailable;
        }
        return fallback;

    }


    // Other stuff

    //****************ISO15118-20 LIMIT SETTINGS PARAMETER ID******************

    const char* ISO1511820LimitSettingsParameterID::ToString(ISO1511820LimitSettingsParameterID myISO1511820LimitSettingsParameterID)
    {
        // ISO15118-20 Limit Settings Parameter ID does not have any special values
        (void)myISO1511820LimitSettingsParameterID;
        return nullptr;
    }

    //****************COUNTER, SHORT******************

    // A value from 0 to 15, usually as a wrapping sequence counter
    const char* CounterShort::ToString(CounterShort myCounterShort)
    {
        // Counter, Short does not have any special values
        (void)myCounterShort;
        return nullptr;
    }

    //****************POWER SCHEDULE INDEX******************

    // Actually works like a bitmask, but the values aren't defined in the dbc.
    const char* PowerScheduleIndex::ToString(PowerScheduleIndex myPowerScheduleIndex)
    {
        switch(myPowerScheduleIndex.BaseValue())
        {
        case Values::Scheduled:
            return "Scheduled";
        case Values::Dynamic:
            return "Dynamic";
        case Values::Both:
            return "Both";
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************EVSE FINAL ID SEGMENT, TRUNCATED******************

    const char* EVSEFinalIDSegmentTruncated::ToString(EVSEFinalIDSegmentTruncated myEVSEFinalIDSegmentTruncated)
    {
        // EVSE Final ID Segment, Truncated does not have any special values
        (void)myEVSEFinalIDSegmentTruncated;
        return nullptr;
    }

    //****************VDC261 FINAL ID SEGMENT, TRUNCATED******************

    const char* VDC261FinalIDSegmentTruncated::ToString(VDC261FinalIDSegmentTruncated myVDC261FinalIDSegmentTruncated)
    {
        switch(myVDC261FinalIDSegmentTruncated.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************CHECKSUM, 32******************

    const char* Checksum32::ToString(Checksum32 myChecksum32)
    {
        switch(myChecksum32.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************UNIX TIME******************

    const char* UnixTime::ToString(UnixTime myUnixTime)
    {
        // Unix Time does not have any special values
        (void)myUnixTime;
        return nullptr;
    }

    //****************ID SEGMENT******************

    const char* IDSegment::ToString(IDSegment myIDSegment)
    {
        // ID Segment does not have any special values
        (void)myIDSegment;
        return nullptr;
    }

    //****************DUTY CYCLE******************

    // Duty Cycle from 0% to 100% with 1% resolution.
    const char* DutyCycle::ToString(DutyCycle myDutyCycle)
    {
        switch(myDutyCycle.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************STATE OF CHARGE******************

    // Percentage of SoC from 0% to 100% with 0.5% resolution.
    const char* StateOfCharge::ToString(StateOfCharge myStateOfCharge)
    {
        switch(myStateOfCharge.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************LED BRIGHTNESS******************

    // LED Brightness from 0% to 100% with 0.1% resolution.
    const char* LEDBrightness::ToString(LEDBrightness myLEDBrightness)
    {
        switch(myLEDBrightness.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************RAMP RATE******************

    const char* RampRate::ToString(RampRate myRampRate)
    {
        switch(myRampRate.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, VERY LOW, SHORT******************

    // Current from 0A to 50A with 200mA resolution.
    const char* CurrentVeryLowShort::ToString(CurrentVeryLowShort myCurrentVeryLowShort)
    {
        switch(myCurrentVeryLowShort.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************CURRENT******************

    // Current from 0A to 3,276A with 100mA resolution.
    const char* Current::ToString(Current myCurrent)
    {
        switch(myCurrent.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, BIPOLAR******************

    // Current from -3,250A to 3,250A with 100mA resolution.
    const char* CurrentBipolar::ToString(CurrentBipolar myCurrentBipolar)
    {
        switch(myCurrentBipolar.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, HIGH******************

    // Current from 0A to 6,500A with 100mA resolution.
    const char* CurrentHigh::ToString(CurrentHigh myCurrentHigh)
    {
        switch(myCurrentHigh.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, DISCHARGE******************

    // Current from 0 to 3,250A with 100mA resolution.
    // 
    // Not standard HJ convention naming, but this has the same range as the negative values as Current, Bipolar, and is only used for Discharge.
    // It seems like this type has been deliberately chosen to be convenient like this, so this naming reflects that.
    const char* CurrentDischarge::ToString(CurrentDischarge myCurrentDischarge)
    {
        switch(myCurrentDischarge.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE, AMBIENT******************

    const char* TemperatureAmbient::ToString(TemperatureAmbient myTemperatureAmbient)
    {
        switch(myTemperatureAmbient.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE******************

    // Temperature from -50 degrees-Celsius to 150 degrees-Celsius with 0.1 degrees-Celsius resolution.
    const char* Temperature::ToString(Temperature myTemperature)
    {
        switch(myTemperature.BaseValue())
        {
        case Values::High:
            return "High";
        case Values::Low:
            return "Low";
        case Values::Error:
            return "Error";
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************FREQUENCY******************

    const char* Frequency::ToString(Frequency myFrequency)
    {
        switch(myFrequency.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************RESISTANCE, SHORT******************

    const char* ResistanceShort::ToString(ResistanceShort myResistanceShort)
    {
        switch(myResistanceShort.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************RESISTANCE******************

    const char* Resistance::ToString(Resistance myResistance)
    {
        switch(myResistance.BaseValue())
        {
        case Values::VALIDHIGH:
            return "VALID HIGH";
        case Values::Error:
            return "Error";
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE******************

    // Voltage from 0A to 6,500V with 100mV resolution.
    const char* Voltage::ToString(Voltage myVoltage)
    {
        switch(myVoltage.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, REDUCED RANGE******************

    const char* VoltageReducedRange::ToString(VoltageReducedRange myVoltageReducedRange)
    {
        switch(myVoltageReducedRange.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************POWER, SHORTISH******************

    const char* PowerShortish::ToString(PowerShortish myPowerShortish)
    {
        switch(myPowerShortish.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************POWER, HIGH******************

    // Power from 0W to 3,276,700W with 100W resolution.
    const char* PowerHigh::ToString(PowerHigh myPowerHigh)
    {
        switch(myPowerHigh.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************POWER, BIPOLAR******************

    // Power from -3,276,700W to 3,276,700W with 100W resolution.
    const char* PowerBipolar::ToString(PowerBipolar myPowerBipolar)
    {
        switch(myPowerBipolar.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************BATTERY ENERGY, BIPOLAR, SHORTISH******************

    // Energy from -1,638.3kWh to 1,638.3kWh with 100Wh resolution.
    const char* BatteryEnergyBipolarShortish::ToString(BatteryEnergyBipolarShortish myBatteryEnergyBipolarShortish)
    {
        switch(myBatteryEnergyBipolarShortish.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************BATTERY ENERGY******************

    // Energy from 0kWh to 3,276.7kWh with 100Wh resolution.
    const char* BatteryEnergy::ToString(BatteryEnergy myBatteryEnergy)
    {
        switch(myBatteryEnergy.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************BATTERY ENERGY, BIPOLAR******************

    // Energy from -3,276.7kWh to 3,276.7kWh with 100Wh resolution.
    const char* BatteryEnergyBipolar::ToString(BatteryEnergyBipolar myBatteryEnergyBipolar)
    {
        switch(myBatteryEnergyBipolar.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************BATTERY ENERGY, COARSE******************

    const char* BatteryEnergyCoarse::ToString(BatteryEnergyCoarse myBatteryEnergyCoarse)
    {
        switch(myBatteryEnergyCoarse.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************DISTANCE, ODOMETER******************

    const char* DistanceOdometer::ToString(DistanceOdometer myDistanceOdometer)
    {
        switch(myDistanceOdometer.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, SHORT******************

    const char* TimeIntervalShort::ToString(TimeIntervalShort myTimeIntervalShort)
    {
        switch(myTimeIntervalShort.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL******************

    const char* TimeInterval::ToString(TimeInterval myTimeInterval)
    {
        switch(myTimeInterval.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, LONGISH******************

    // Time from 0s to 48hrs with 1s resolution.
    const char* TimeIntervalLongish::ToString(TimeIntervalLongish myTimeIntervalLongish)
    {
        switch(myTimeIntervalLongish.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, LONG******************

    const char* TimeIntervalLong::ToString(TimeIntervalLong myTimeIntervalLong)
    {
        switch(myTimeIntervalLong.BaseValue())
        {
        case Values::SignalNotAvailable:
            return "Signal Not Available";
        default:
            return nullptr;
        }
    }



}
