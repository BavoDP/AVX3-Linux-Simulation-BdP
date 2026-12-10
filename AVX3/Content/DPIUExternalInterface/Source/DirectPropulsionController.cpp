/// A static class that provides the interface between external equipment and "Direct" control of the Propulsion Controller.
///

// Includes
#include "DirectPropulsionController.h"
#include "DPIUExternalInterface.h"
#include "DPIUExternalInterfaceParameters.h"
#include "DPIUExternalInterfaceMeasurements.h"

#include "OperatingConditionManager.h"
#include "MuxManager.h"
#include "RateLimitedSender.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Flags.h"

#include "HamRTime/Utilities/MovingMedianFilter.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Timing;
using HamJet::RTE::Diagnostics::Trace;


// Class Implementation
Signal DirectPropulsionController::_rawAzimuthInput{};
Signal DirectPropulsionController::_rawMagnitudeInput{};
bool DirectPropulsionController::_isInControl = false;
bool DirectPropulsionController::_dpIsAvailable = false;
bool DirectPropulsionController::_thisDPIsOverridden = false;
bool DirectPropulsionController::_thisDPIsAllowed = false;


void DirectPropulsionController::Init()
{
    static MovingMedianFilter analogInputFilters[GPIUInputOutputManager::AnalogInputCount];
    static_assert( GPIUInputOutputManager::AnalogInputCount == 4, "Hard-coded expectation that AnalogInputCount = 4" );
    IFilter* panalogInputFilters[GPIUInputOutputManager::AnalogInputCount] =
    {
        &analogInputFilters[0],
        &analogInputFilters[1],
        &analogInputFilters[2],
        &analogInputFilters[3]
    };

    GPIUInputOutputManager::Init( panalogInputFilters );
}

DirectPropulsionControlPriority DirectPropulsionController::Priority()
{
    if ( DPIUExternalInterface::NodeRecordExists() )
    {
        // There is a Node Record Check that this is not 'None'
        return DPIUExternalInterface::Context().Local.ControlPriority;
    }
    return DirectPropulsionControlPriority::None;
}

uint_fast8_t DirectPropulsionController::PriorityFlag()
{
    if ( DPIUExternalInterface::NodeRecordExists() )
    {
        // There is a Node Record Check that this is not 'None'
        DPPriorityFlags result( DPIUExternalInterface::Context().Local.ControlPriority );
        return result.Value();
    }
    return 0;
}


void DirectPropulsionController::HandleNewParametersLoaded()
{
    using DigitalIOID = AVX3::GPIUInputOutputManager::DigitalIOID;
    using RelayID = AVX3::GPIUInputOutputManager::RelayID;

    _dpIsAvailable = false;
    _thisDPIsAllowed = false;

    // Initialise the 'Enable' to Input and ALL OTHERS to Output OFF.
    // That way we know if we get a 'dinHasChanged' it definitely was our 'Enable' pin
    for ( DigitalIOID dioID = DigitalIOID::IO1; dioID < DigitalIOID::Count; dioID = (DigitalIOID)( (uint_fast8_t)dioID + 1 ) )
    {
        if ( dioID == DPIUExternalInterfaceParameters::EnableInputDIO() )
        {
            GPIUInputOutputManager::UpdateOutput( dioID, Discrete::NotFitted );
        }
        else
        {
            GPIUInputOutputManager::UpdateOutput( dioID, Discrete::Off );
        }
    }
    // Initialise un-used Relays to 'Off' and the Input Power Source one to 'On' (if required)
    for ( RelayID relayID = RelayID::Relay1; relayID < RelayID::Count; relayID = (RelayID)( (uint_fast8_t)relayID + 1 ) )
    {
        if ( relayID == DPIUExternalInterfaceParameters::InputPowerSourceRelay() )
        {
            GPIUInputOutputManager::UpdateOutput( relayID, true );
        }
        else
        {
            GPIUInputOutputManager::UpdateOutput( relayID, false );
        }
    }

    // Init DIO and force a read immediately
    GPIUInputOutputManager::SetDIOIsInitialised();
    GPIUInputOutputManager::Tick();
}


void DirectPropulsionController::HandleGPIUInputsUpdated( bool dinHasChanged )
{
    // When we're NOT Operational AND we have the Mux - we send the `DirectPropulsionControlSetup` message every 500 ms.
    // NOTE that it will only have valid data if we have a valid I/O configuration.
    // Due to the specific rate (specifically for use with Field Support) we don't use a RateLimitedSender - we use an ExpiryTimer instead...
    static constexpr uint32_t SetupMessageSendPeriod = 500;
    static ExpiryTimer setupMessageRateLimiter;

    bool changed = dinHasChanged;

    // PENDING: DP: The Signal Values here may be OOR High/Low - we need some way of indicating that to higher layers...
    _rawAzimuthInput = GPIUInputOutputManager::InputValue( DPIUExternalInterfaceParameters::AzimuthDemandAIN() );
    _rawMagnitudeInput = GPIUInputOutputManager::InputValue( DPIUExternalInterfaceParameters::MagnitudeDemandAIN() );

    if ( OperatingConditionManager::IsOperational() )
    {
        // When operational, this should be called every time a value changes that might affect the state of the
        // 'Available' output. In this case it's whether or not our Analog Inputs are OK...
        // UpdateDPAvailableOutput() shouldn't be called when not operational, as it will
        // overwrite any commanded values from FieldSupport DP Setup
        UpdateDPAvailableOutput();

        static RateLimitedSender sender;
        static DirectPropulsionControlDemand messageToSend;

        setupMessageRateLimiter.Stop();

        // PENDING: DP: Do we keep this???
        messageToSend.RequestPriority = Priority();

        // NOTE: We request 'Enable DP' regardless of the state of Az/Mag (i.e. whether or not they're OOR) or anything else for that matter.
        // This helps with debuggering to always put the "rawest" state practical onto the bus.
        // The other end can sort out whether it wants to listen to this or not...
        DetectChange<Discrete>( changed, messageToSend.EnableDP, GPIUInputOutputManager::InputState( DPIUExternalInterfaceParameters::EnableInputDIO() ) );

        // Analog Demands
        {
            Signal calibratedValue = Signal::Error;
            if ( IsInRange( _rawAzimuthInput ) )
            {
                const auto midPoint = DPIUExternalInterfaceMeasurements::AzimuthInputCentre();
                if ( _rawAzimuthInput <= midPoint )
                {
                    calibratedValue = Convert::ScaleTo<Signal>( _rawAzimuthInput, DPIUExternalInterfaceMeasurements::AzimuthInputLowPoint(), midPoint,
                                                                                  Signal{ Signal::NominalMinimum }, Signal::FromConstant( 50 ) );
                }
                else
                {
                    calibratedValue = Convert::ScaleTo<Signal>( _rawAzimuthInput, midPoint, DPIUExternalInterfaceMeasurements::AzimuthInputHighPoint(),
                                                                                  Signal::FromConstant( 50 ), Signal{ Signal::NominalMaximum } );
                }
            }
            // `Convert::Polarise<>()` retains 'NotFitted'; results in 'Error' for other OOR values;
            //                         and clamps to Nominal for in-range values that are beyond the ToT Nominal limits.
            // `ScaleTo<>()` results in 'Error' for ALL OOR values (including 'Not Fitted').
            DetectChange<AngleDegreesBipolar>( changed, messageToSend.Azimuth,
                                               Convert::ScaleTo<AngleDegreesBipolar>( Convert::Polarise<SignalBipolar>( calibratedValue ) ),
                                               AngleDegreesBipolar::FromConstant( 1 ), IsInRange );

            calibratedValue = Signal::Error;
            if ( IsInRange( _rawMagnitudeInput ) )
            {
                calibratedValue = Convert::ScaleTo<Signal>( _rawMagnitudeInput, DPIUExternalInterfaceMeasurements::MagnitudeInputLowPoint(),
                                                                                DPIUExternalInterfaceMeasurements::MagnitudeInputHighPoint(),
                                                                                Signal{ Signal::NominalMinimum }, Signal{ Signal::NominalMaximum } );
            }
            // `ClampToNominalLimits<>()` will preserve OOR values verbatim.
            DetectChange<PercentageUnipolar>( changed, messageToSend.Magnitude,
                                              Convert::ScaleTo<PercentageUnipolar>( ClampToNominalLimits( calibratedValue ) ),
                                              PercentageUnipolar::FromConstant( 1 ), IsInRange );
        }
        // Output State Feedbacks
        {
            // The receiver could read this from the Node's Mux State but this message will probably get updated faster than that.
            // And we have the room, so we'll double-up and include it here (like LinearJetFeedback does).
            DetectChange<bool>( changed, messageToSend.HasOutputControl, MuxManager::HaveMux() );

            // NOTE: These Output States come from the Output class - they may or may not be what is actually being physically output.
            // We cannot measure what is actually being output so this is the best we can do.
            // However, it means the values returned from `GPIUInputOutputManager` can only be Error if the ID is invalid - which means
            // that the Output is "Not Fitted" - and 'false' is a correct value to use.
            // So there's no dual-redundancy issue here like there was with Ticket #9808 (http://hamctl/trac/ticket/9808).
            DetectChange<bool>( changed, messageToSend.AvailableOutputIsOn,
                                GPIUInputOutputManager::OutputState( DPIUExternalInterfaceParameters::AvailableOutputDIO() ) == Discrete::On );
            DetectChange<bool>( changed, messageToSend.ReadyOutputIsOn,
                                GPIUInputOutputManager::OutputState( DPIUExternalInterfaceParameters::ReadyOutputDIO() ) == Discrete::On );
            DetectChange<bool>( changed, messageToSend.AllowedOutputIsOn,
                                GPIUInputOutputManager::OutputState( DPIUExternalInterfaceParameters::AllowedOutputDIO() ) == Discrete::On );
        }

        if ( sender.Send( &messageToSend, changed || _isInControl ) )
        {
            Trace::WriteLineIf( _Trace, "%s: az = %0.1fdeg; mag = %0.1f%%", __FUNCTION__, messageToSend.Azimuth.ToFloat(),
                                                                                          messageToSend.Magnitude.ToFloat() );
        }
    }
    else if ( MuxManager::HaveMux() )
    {
        // Not Operational AND we have the Mux - send the `DirectPropulsionControlSetup` message every 500 ms.
        setupMessageRateLimiter.StartIfNotAlreadyRunning( SetupMessageSendPeriod );
        if ( setupMessageRateLimiter.IsExpired() )
        {
            DirectPropulsionControlSetup messageToSend;

            if ( DPIUExternalInterface::NodeRecordExists() )
            {
                messageToSend.AvailableOutput = GPIUInputOutputManager::OutputState( DPIUExternalInterfaceParameters::AvailableOutputDIO() );
                messageToSend.ReadyOutput = GPIUInputOutputManager::OutputState( DPIUExternalInterfaceParameters::ReadyOutputDIO() );
                messageToSend.AllowedOutput = GPIUInputOutputManager::OutputState( DPIUExternalInterfaceParameters::AllowedOutputDIO() );

                messageToSend.EnableInput = GPIUInputOutputManager::InputState( DPIUExternalInterfaceParameters::EnableInputDIO() );
                // This preserves all Error values - OOR High/Low and Invalid Calibration
                messageToSend.AzimuthInput = Convert::TypeToWithOutOfRange<SignalShortishish>( _rawAzimuthInput );
                messageToSend.MagnitudeInput = Convert::TypeToWithOutOfRange<SignalShortishish>( _rawMagnitudeInput );

                messageToSend.AzimuthOutput = Convert::TypeToWithOutOfRange<SignalShortishish>
                                                    ( GPIUInputOutputManager::OutputValue( DPIUExternalInterfaceParameters::AzimuthFeedbackAOUT() ) );
                messageToSend.MagnitudeOutput = Convert::TypeToWithOutOfRange<SignalShortishish>
                                                    ( GPIUInputOutputManager::OutputValue( DPIUExternalInterfaceParameters::MagnitudeFeedbackAOUT() ) );
            }
            if ( HamJet::Comms::Network::NetworkService::Send( &messageToSend ) )
            {
                setupMessageRateLimiter.Start( SetupMessageSendPeriod );
            }
        }
    }
    else
    {
        // Not Operational and we DON'T have the Mux - reset the setup-message Timer...
        setupMessageRateLimiter.Stop();
    }
}

void DirectPropulsionController::HandleModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                    const SystemModels::AVX3::SourceEvents & eventFlags )
{
    // NOTE: This Handler will only get triggered when we're Operational...

    // Update from Mode / Priority Source updates...
    UpdateState( propulsionLine );

    if (OperatingConditionManager::IsOperational())
    {
        // 'Ready' is ONLY affected by the in-control state - update it NOW...
        GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::ReadyOutputDIO(), _isInControl ? Discrete::On
                                                                                                              : Discrete::Off );

        // This should be called every time a value changes that might affect the state of the 'Available' output.
        // UpdateDPAvailableOutput() shouldn't be called when not operational, as it will
        // overwrite any commanded values from FieldSupport DP Setup
        UpdateDPAvailableOutput();
    }
}

void DirectPropulsionController::HandleDPInterfaceUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // NOTE: This Handler will only get triggered when we're Operational...

    // Update from 'DP Is Overridden' Source update...
    UpdateState( propulsionLine );

    // Is *THIS* P-Line Available for DP as far as the Propulsion Controller is concerned?
    // See the PoO Doc - this is everything *EXCEPT* for 'Allowed' and 'Overruled' and whether or not the inputs are in-range (that is for the
    // DPIU to determine).
    // We DON'T add in the input in-range checks here - they get updated separately so we determine the overall 'Available' state each time
    // someone calls `DirectPropulsionController::ThisDPIsAvailable()`...
    _dpIsAvailable = propulsionLine.DPIsAvailable().Value( false );

    // Is the Remote System allowing *THIS* DP? This applies across *ALL* P-Lines.
    // See the PoO doc - 'DPx Allowed' Flags come direct from the Remote System - determined by Station In-Control and Autopilot...
    const auto allowedFlags = DPPriorityFlags( propulsionLine.DPxIsAllowedFlags().Value( 0 ) );
    _thisDPIsAllowed = allowedFlags.Contains( Priority() );
    GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::AllowedOutputDIO(), _thisDPIsAllowed ? Discrete::On
                                                                                                                : Discrete::Off );

    // This should be called every time a value changes that might affect the state of the 'Available' output.
    UpdateDPAvailableOutput();

    // Update the Analog Feedback
    {
        const auto azimuth = Convert::Depolarise<PercentageUnipolar>( propulsionLine.AzimuthFeedback().Value( AngleDegreesBipolar::Error ) );
        Signal azimuthOutputValue;
        if ( IsInRange( azimuth ) )
        {
            if ( azimuth <= PercentageUnipolar::FromConstant( 50 ) )
            {
                // 0 - 50% - Don't worry about Inversion - that's handled by the actual DAC Output thing..
                azimuthOutputValue = Convert::ScaleTo<Signal>( azimuth, { PercentageUnipolar::NominalMinimum }, PercentageUnipolar::FromConstant( 50 ),
                                                               DPIUExternalInterfaceMeasurements::AzimuthFeedbackLowPoint(),
                                                               DPIUExternalInterfaceMeasurements::AzimuthFeedbackCentre() );
            }
            else
            {
                // 50.x - 100% - Don't worry about Inversion - that's handled by the actual DAC Output thing..
                azimuthOutputValue = Convert::ScaleTo<Signal>( azimuth, PercentageUnipolar::FromConstant( 50 ), { PercentageUnipolar::NominalMaximum },
                                                               DPIUExternalInterfaceMeasurements::AzimuthFeedbackCentre(),
                                                               DPIUExternalInterfaceMeasurements::AzimuthFeedbackHighPoint() );
            }
        }
        else
        {
            // http://hamctl/trac/ticket/10062
            // Ensure Azimuth/Magnitude Feedback go to 0/0 when PCU produces Error or when the source times-out.
            // The rational is that AVX will produce appropriate faults and alarms to assist diagnostics,
            // so there's no need to invalidate the signal to DPCS and set off it's fault handling system.
            azimuthOutputValue = Signal::FromConstant( 0 );
        }
        GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::AzimuthFeedbackAOUT(), azimuthOutputValue );

        const auto magnitude = propulsionLine.MagnitudeFeedback().Value( Signal::Error );
        Signal magnitudeOutputValue;
        if ( IsInRange( magnitude ) )
        {
            // Don't worry about Inversion - that's handled by the actual DAC Output thing..
            magnitudeOutputValue = Convert::ScaleTo<Signal>( magnitude, { Signal::NominalMinimum }, { Signal::NominalMaximum },
                                                             DPIUExternalInterfaceMeasurements::MagnitudeFeedbackLowPoint(),
                                                             DPIUExternalInterfaceMeasurements::MagnitudeFeedbackHighPoint() );
        }
        else
        {
            // http://hamctl/trac/ticket/10062
            // Ensure Azimuth/Magnitude Feedback go to 0/0 when PCU produces Error or when the source times-out.
            // The rational is that AVX will produce appropriate faults and alarms to assist diagnostics,
            // so there's no need to invalidate the signal to DPCS and set off it's fault handling system.
            magnitudeOutputValue = Signal::FromConstant( 0 );
        }
        GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::MagnitudeFeedbackAOUT(), magnitudeOutputValue );
    }
}


void DirectPropulsionController::UpdateState( SystemModels::AVX3::PropulsionLine& propulsionLine )
{
    // Strictly speaking the check for "Is In DP" is irrelevant as we could also determine that from the DP Priority ('None' == "Not in DP")
    // But I've left it in for completeness and to make it explicitly obvious...
    const bool plineIsInDP = propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Direct );
    const auto plineDPPriority = propulsionLine.DirectPropulsionInControlPriority().Value( DirectPropulsionControlPriority::None );
    // Is *THIS* P-Line overriding *ALL* of its DPs?
    const bool allDPIsOverridden = propulsionLine.DPIsOverridden().Value( false );

    _isInControl = !allDPIsOverridden && plineIsInDP && ( plineDPPriority == Priority() );

    // See the PoO Doc - this is all of 'Overruled', and *HERE* is where we add in being overridden by a HIGHER-priority DP.
    _thisDPIsOverridden = _isInControl ? false
                                       : allDPIsOverridden ||
                                         ( plineIsInDP && ( DPPriorityFlags( plineDPPriority ).Value() < PriorityFlag() ) );
}


bool DirectPropulsionController::HandleCommand( const DirectPropulsionControlSetupParameterPairs& fields,
                                                NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( OperatingConditionManager::IsOperational() )
    {
        // Don't allow while we're Operational!!! That would be BAD!!!
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !Node::NodeRecordExists() )
    {
        // Don't have a valid configuration - can't set anything!!!
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
    }
    //
    // NOTE: Even tho' we can't affect the physical output unless we have the Mux, we still accept Commands
    // without it as that keeps our internal state correct.
    // This is especially relevant to the Digital Outputs as they are all physically updated on a Tick from
    // this Node's internal state. So if we swap Nodes we probably don't want the outputs changing on the next Tick...
    //
    else if ( ( fields.AllowedOutput.IsRelevant() && !IsValid( fields.AllowedOutput.GetValue() ) ) ||
              ( fields.AvailableOutput.IsRelevant() && !IsValid( fields.AvailableOutput.GetValue() ) ) ||
              ( fields.ReadyOutput.IsRelevant() && !IsValid( fields.ReadyOutput.GetValue() ) ) ||
              ( fields.AzimuthOutput.IsRelevant() && !IsInRange( fields.AzimuthOutput.GetValue() ) ) ||
              ( fields.MagnitudeOutput.IsRelevant() && !IsInRange( fields.MagnitudeOutput.GetValue() ) ) )
    {
        // Something out-of-range - ignore EVERYTHING!!!
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else
    {
        if ( fields.AllowedOutput.IsRelevant() )
        {
            GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::AllowedOutputDIO(), fields.AllowedOutput.GetValue() );
        }
        if ( fields.AvailableOutput.IsRelevant() )
        {
            GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::AvailableOutputDIO(), fields.AvailableOutput.GetValue() );
        }
        if ( fields.ReadyOutput.IsRelevant() )
        {
            GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::ReadyOutputDIO(), fields.ReadyOutput.GetValue() );
        }
        if ( fields.AzimuthOutput.IsRelevant() )
        {
            GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::AzimuthFeedbackAOUT(),
                                                  Convert::TypeTo<Signal>( fields.AzimuthOutput.GetValue() ) );
        }
        if ( fields.MagnitudeOutput.IsRelevant() )
        {
            GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::MagnitudeFeedbackAOUT(),
                                                  Convert::TypeTo<Signal>( fields.MagnitudeOutput.GetValue() ) );
        }
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

void DirectPropulsionController::UpdateDPAvailableOutput()
{
    // We only ever turn the 'Available' on if the DPCS is going to get control if it asks for it.
    // If there is ANYTHING in the way, anything at all, we de-assert the output.
    const bool available = ThisDPIsAvailable() && !ThisDPIsOverridden() && ThisDPIsAllowed();
    GPIUInputOutputManager::UpdateOutput( DPIUExternalInterfaceParameters::AvailableOutputDIO(), available ? Discrete::On
                                                                                                           : Discrete::Off );
}
