/// Manages the XCP messages that come IN from the J1939/ISO11783 External Network.
///
/// From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
///     External control is assumed to be lost if no [in-range] control messages are received for that function for five seconds.
///     Loss of control is handled by stopping in the current position for steering and reverse, staying in the current gear for the gearbox, and
///     returning to idle for throttle.
///     Control loss on one function does not propagate to other functions. For example, engine control will continue if steering control
///     disappears but engine demand remains.
///
///     An invalid signal shall be ignored for steering, reverse, and transmission demands.
///     An invalid signal will cause an immediate throttle shutdown to idle for any throttle demands.
///
///     Any invalid signal will prevent transfer to external control.
///
///     The system will automatically unlock on loss of all external control.
///
/// See also: 'JACM XCI integration (version 0.6)' : 2.1 State Diagram
///
/// From 'JACM XCI integration (version 0.6)' : 2.5.31 Station Keeping Enable (520311) + 2.5.32 Virtual Anchor Enable (520312)
///     Once in this mode:
///         (a) The JETanchor Demand( PGN 65307 ) must continually be transmitted with this SPN enabled for the system to remain in
///             [virtual anchor / station keeping] mode and if no JETanchor demand PGN is received for five seconds the XCI will return to normal
///             steering / reverse and throttle controls.
///
/// PENDING:(WLF:) [NEXT-ToDo] - Make this configurable between Fail-Safe (Fail to Idle) / Fail-Set (Fail to Maintain) / Fail-SK (Station Keep)
/// Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2021-02 XCP in AVX\Work\References\MECS XCP Application notes.pdf"
///


// Includes
// Make sure we #include this one FIRST!!!
#include "TransfluidTypes/Types.h"
#include "XCTypes/Types.h"
#include "XCPTypeConvert.h"
#include "TransfluidTypeConvert.h"
#include "XCPInputManager.h"
#include "XCPAddressManager.h"
#include "XCPOutputManager.h"
#include "Generated/NetworkMap.h"

#include "XCIUControlInterface.h"
#include "XCIUControlInterfaceParameters.h"

#include "TransferRules.h"

#include "SystemModelManager.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::XCProtocol;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::RTE;
using HamJet::RTE::Utilities::ChangeDetector;
using HamJet::RTE::Timing::ExpiryTimer;

using namespace HamJet::RTE::Diagnostics;


// Types

// External Functions & Data

// Global data

// Local data
bool XCPInputManager::_externalControlStationIsFitted = false;

bool XCPInputManager::_navigationInControl;
bool XCPInputManager::_threeAxisInControl;
bool XCPInputManager::_targetedInControl;
bool XCPInputManager::_standardInControl;
bool XCPInputManager::_controlLocked;

XCPInputManager::ControlInputType XCPInputManager::_lastReceivedDemandType = ControlInputType::None;

XCPInputManager::ControlInputTracker XCPInputManager::_navigationControlInput( HJTypes::ControlSetType::Navigation );
XCPInputManager::ControlInputTracker XCPInputManager::_vesselThrustInput( HJTypes::ControlSetType::ThreeAxis );

uint8_t XCPInputManager::_targetedInputTrackerMemory[_RequiredTargetedInputTrackerHeapSize];
Memory::Heap XCPInputManager::_targetedInputTrackerHeap( _targetedInputTrackerMemory, _RequiredTargetedInputTrackerHeapSize );
XCPInputManager::TrackerVector XCPInputManager::_perJetInput;
XCPInputManager::ControlInputTracker* XCPInputManager::_ptargetedTakeControlInput;

XCPInputManager::ControlInputTracker XCPInputManager::_standardControlInput( HJTypes::ControlSetType::Standard );
XCPInputManager::ControlInputTracker XCPInputManager::_throttleControlInput( HJTypes::ControlSetType::Throttle );

ChangeDetector<bool> XCPInputManager::_externalTakeControlTracker;
ChangeDetector<bool> XCPInputManager::_externalLockControlTracker;
ChangeDetector<bool> XCPInputManager::_externalSKTracker;
ChangeDetector<bool> XCPInputManager::_externalVATracker;
ChangeDetector<bool> XCPInputManager::_externalAutopilotAllowedTracker;
ChangeDetector<HJTypes::PercentageShort> XCPInputManager::_externalIdleRPMTracker;
bool XCPInputManager::_stationOverridesChanged;

// Use a smaller than normal 'Target Change Threshold' for our Velocity Ramp - the default of 5% of span is way too big.
// That would correlate to a change of 6.55 m/s (~12.7 knots!). A 0.76% change correlates to 0.5 m/s (~1 knots).
XCPInputManager::RampableVelocity XCPInputManager::_velocityRamp( HJTypes::SignalBipolar::FromConstant( 0.76 ) );
XCPInputManager::HamJetRampType XCPInputManager::_currentVelocity( HamJetRampType::Error );
ExpiryTimer XCPInputManager::_navigationControlInputTimer;
ExpiryTimer XCPInputManager::_vesselInputTimer;
ExpiryTimer XCPInputManager::_targetedInputTimer;
ExpiryTimer XCPInputManager::_transferDemandTimer;
ExpiryTimer XCPInputManager::_jetAnchorDemandTimer;
ExpiryTimer XCPInputManager::_initialDemandGraceTimer;

VirtualButton XCPInputManager::_skButton;
VirtualButton XCPInputManager::_vaButton;
HamJet::Models::System::PropulsionLineSpecific<XCPInputManager::GearboxButtonInput> XCPInputManager::_gearboxButtons;
HamJet::Models::System::PropulsionLineSpecific<XCTypes::TransmissionGear> XCPInputManager::_gearboxRequestedStates;
HamJet::Models::System::PropulsionLineSpecific<XCTypes::PercentageSingleSided> XCPInputManager::_engineRequestedThrottles;


RateLimitedSender XCPInputManager::_buttonSender;
RateLimitedSender XCPInputManager::_stationOverridesSender;


// Constant data

// Local Functions

// Class Implementation

void XCPInputManager::HandleSystemModelUpdated()
{
    _externalControlStationIsFitted = XCIUControlInterface::NodeRecordExists() &&
                                      XCIUControlInterface::Configuration().ExternalControlStationIsFitted;

    for ( auto& button : _gearboxButtons )
    {
        button.UnfitButton();
    }
    for ( auto& state : _gearboxRequestedStates )
    {
        state = XCTypes::TransmissionGear::Unknown;
    }

    if ( SystemModelManager::Instance().SystemModel().AdvancedControllers().Count() > 0 )
    {
        _skButton.ReleaseButton();
        _vaButton.ReleaseButton();
    }
    else
    {
        _skButton.UnfitButton();
        _vaButton.UnfitButton();
    }
    // Initialise ALL Axes (to something that won't allow Transfer) and re-set the Button
    // NOTE - we deliberately set these to VALID but Out-Of-Range values.
    // This means that for Nodes using these values, the Sources will stay 'Functional' (Condition is set to 'OK' based on `IsValid()`),
    // BUT control will be lost and Transfer will be blocked (with a "Transfer Denied" Warning) because the values are Out-Of-Range.
    _navigationControlInput.Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
    // 'Thrust' Mode is valid but non-functional for Navigation Control Sets - so equivalent to "Not Fitted"...
    _navigationControlInput.Set( HJTypes::ControlMode::Thrust );
    _navigationControlInput.ReleaseButton();

    _vesselThrustInput.Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
    _vesselThrustInput.ReleaseButton();

    _perJetInput.Clear();

    _standardControlInput.Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
    _standardControlInput.ReleaseButton();
    _throttleControlInput.Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
    _throttleControlInput.UnfitButton();

    _ptargetedTakeControlInput = nullptr;

    // Cancel any dangling Timers
    _navigationControlInputTimer.Stop();
    _vesselInputTimer.Stop();
    _targetedInputTimer.Stop();
    _transferDemandTimer.Stop();
    _jetAnchorDemandTimer.Stop();

    _targetedInputTrackerHeap.Clear();

    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( uint_fast8_t i = 0; i< systemModel.PropulsionLines().Count(); i++ )
    {
        // NOTE: These are created in XCP-Instance Order!!! XCP-side Demands are mapped to the correct one as they come in...
        auto targetLocation = XCPAddressManager::ToLocation( i );

        _gearboxRequestedStates[targetLocation] = XCTypes::TransmissionGear::Neutral;
        _gearboxButtons[targetLocation].ReleaseButton();

        if ( ExternalControlStationIsFitted() )
        {
            auto* ptracker = new( _targetedInputTrackerHeap ) ControlInputTracker( HJTypes::ControlSetType::Targeted, targetLocation );
            if ( nullptr != ptracker )
            {
                // Initialise ALL Axes (to something that won't allow Transfer) and re-set the Button
                // NOTE - we deliberately set these to VALID but Out-Of-Range values.
                // This means that for Nodes using these values, the Sources will stay 'Functional' (Condition is set to 'OK' based on `IsValid()`),
                // BUT control will be lost and Transfer will be blocked (with a "Transfer Denied" Warning) because the values are Out-Of-Range.
                ptracker->Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
                ptracker->ReleaseButton();

                _perJetInput.Add( *ptracker );
                // Determine which one of these will control the RemoteControlSet 'Take Control' Button (only the first added ( '0'th ) Item)
                //
                // NOTE!!! This relies on the XCIUControlInterface Node Record and VCUControl Node Record having their Binding::PropulsionLine[] items
                // in the SAME ORDER!!! This is currently guaranteed by the Node Record Generator as it iterates over the Propulsion-Lines in the
                // Layout...
                //
                if ( ( nullptr == _ptargetedTakeControlInput ) &&
                     ( XCIUControlInterface::Binding().PropulsionLine[0].Location == targetLocation ) )
                {
                    _ptargetedTakeControlInput = ptracker;
                }
            }
        }
    }
    // Reset all stored System Model attributes, these are now invalid
    _navigationInControl = false;
    _threeAxisInControl = false;
    _targetedInControl = false;
    _standardInControl = false;
    _controlLocked = false;

    // Set these up to detect a change if we see any message from now on with a 'true' value
    bool dummy;
    _externalTakeControlTracker.DetectChange( dummy, true );
    _externalLockControlTracker.DetectChange( dummy, false );
    _externalSKTracker.DetectChange( dummy, true );
    _externalVATracker.DetectChange( dummy, true );
    _externalAutopilotAllowedTracker.DetectChange( dummy, false );
    // Set this to '0' to say "No Idle Adjustment" - NOTE that 'Not-Fitted' or 'Not-Received' result in using a '0' Idle Adjustment Override
    // See X-Functional Meeting Minutes 28 Apr 21 :
    //  "Absence of "Idle RPM" Demand - not fitted and not sent will default to a "0" idle adjust setting."
    _externalIdleRPMTracker.DetectChange( dummy, HJTypes::PercentageShort::NominalMinimum );
    _stationOverridesChanged = false;
}


void XCPInputManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                               OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( !psignallingSTM->InOperational() )
    {
        // Not Operational - cancel the Initial Grace Timer
        _initialDemandGraceTimer.Stop();
    }
    else if ( !psignallingSTM->SubstateOfOperational( previous ) )
    {
        // In Operational now, but we weren't previously (we just transitioned) - start the Initial Grace Timer
        _initialDemandGraceTimer.Start( _InitialDemandLostGraceTime );
    }
    else
    {
        // Not anything we're interested in - ignore...
    }
}


// ========== "Receive"-triggered 'Handle' Functions ==========

void XCPInputManager::HandleVesselThrustDemand( const VesselThrustDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        _vesselThrustInput.Update( ControlInputTracker::AxisMapping::Surge, ToNumericNonXCType<HJTypes::SignalBipolar>( message.Surge ) );
        _vesselThrustInput.Update( ControlInputTracker::AxisMapping::Sway, ToNumericNonXCType<HJTypes::SignalBipolar>( message.Sway ) );
        _vesselThrustInput.Update( ControlInputTracker::AxisMapping::Yaw, ToNumericNonXCType<HJTypes::SignalBipolar>( message.Yaw ) );
        // Track expiry so we know when to swap control to Targeted OR Navigation
        _vesselInputTimer.Start( _InputTimerExpiryTime );
        _lastReceivedDemandType = ControlInputType::ThreeAxis;
    }
}

void XCPInputManager::HandleSteeringDemand( const WaterjetSteeringDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        if ( message.Target == XCTypes::Address::Global )
        {
            // Try to apply the Demanded Steering Position to ALL jets
            for ( auto& targetedInput : _perJetInput )
            {
                targetedInput.Item().Update( ControlInputTracker::AxisMapping::Steering,
                                             ToNumericNonXCType<HJTypes::SignalBipolar>( message.Position ) );
            }
        }
        else
        {
            // Map to the right XCP Function & Instance.
            // Checking the Function ensures the sender has used a valid Waterjet Address...
            XCTypes::Function xcpFunction;
            auto xcpInstance = XCPAddressManager::ToFunctionAndInstance( (ISO11783Protocol::Address)message.Target.BaseValue(), xcpFunction );
            if ( XCTypes::Function::WaterjetController == xcpFunction )
            {
                auto* ptargetedInput = _perJetInput.ItemIfExists( xcpInstance );
                if ( ptargetedInput != nullptr )
                {
                    ptargetedInput->Update( ControlInputTracker::AxisMapping::Steering,
                                            ToNumericNonXCType<HJTypes::SignalBipolar>( message.Position ) );
                }
            }
        }
        // Track expiry so we know when to swap control to Navigation OR Three-Axis
        _targetedInputTimer.Start( _InputTimerExpiryTime );
        if ( (ControlInputType::Targeted != _lastReceivedDemandType) && (_initialDemandGraceTimer.Remaining() < _InputTimerExpiryTime) )
        {
            // This is the FIRST of the 'Targeted' Demands that we've seen - These Demands come in several messages that may get staggered in time.
            // So we'll give the other end some grace time to get their shit together...
            _initialDemandGraceTimer.Start( _InputTimerExpiryTime );
        }
        _lastReceivedDemandType = ControlInputType::Targeted;
    }
}

void XCPInputManager::HandleReverseDemand( const WaterjetReverseDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        if ( message.Target == XCTypes::Address::Global )
        {
            // Try to apply the Demanded Reverse Position to ALL jets
            for ( auto& targetedInput : _perJetInput )
            {
                targetedInput.Item().Update( ControlInputTracker::AxisMapping::Reverse,
                                             ToNumericNonXCType<HJTypes::SignalBipolar>( message.Position ) );
            }
        }
        else
        {
            // Map to the right XCP Function & Instance.
            // Checking the Function ensures the sender has used a valid Waterjet Address...
            XCTypes::Function xcpFunction;
            auto xcpInstance = XCPAddressManager::ToFunctionAndInstance( (ISO11783Protocol::Address)message.Target.BaseValue(), xcpFunction );
            if ( XCTypes::Function::WaterjetController == xcpFunction )
            {
                auto* ptargetedInput = _perJetInput.ItemIfExists( xcpInstance );
                if ( ptargetedInput != nullptr )
                {
                    ptargetedInput->Update( ControlInputTracker::AxisMapping::Reverse,
                                            ToNumericNonXCType<HJTypes::SignalBipolar>( message.Position ) );
                }
            }
        }
        // Track expiry so we know when to swap control to Navigation OR Three-Axis
        _targetedInputTimer.Start( _InputTimerExpiryTime );
        if ( (ControlInputType::Targeted != _lastReceivedDemandType) && (_initialDemandGraceTimer.Remaining() < _InputTimerExpiryTime) )
        {
            // This is the FIRST of the 'Targeted' Demands that we've seen - These Demands come in several messages that may get staggered in time.
            // So we'll give the other end some grace time to get their shit together...
            _initialDemandGraceTimer.Start( _InputTimerExpiryTime );
        }
        _lastReceivedDemandType = ControlInputType::Targeted;
    }
}

void XCPInputManager::HandleEngineDemand( const EngineDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        if ( message.Target == XCTypes::Address::Global )
        {
            // Try to apply the Demanded Throttle to ALL engines
            for ( auto& targetedInput : _perJetInput )
            {
                targetedInput.Item().Update( ControlInputTracker::AxisMapping::Throttle,
                                             ToNumericNonXCType<HJTypes::SignalBipolar>( Polarise<XCTypes::Percentage>( message.Position ) ) );
            }

            // Try to apply the Demanded Throttle to ALL engines
            auto& systemModel = SystemModelManager::Instance().SystemModel();
            for ( uint_fast8_t xcpInstance = 0; xcpInstance < systemModel.PropulsionLines().Count(); xcpInstance++ )
            {
                UpdateEngineDemand( xcpInstance, message.Position );
            }
        }
        else
        {
            // Map to the right XCP Function & Instance.
            // Checking the Function ensures the sender has used a valid Engine Address...
            XCTypes::Function xcpFunction;
            auto xcpInstance = XCPAddressManager::ToFunctionAndInstance( (ISO11783Protocol::Address)message.Target.BaseValue(), xcpFunction );
            if ( XCTypes::Function::EngineController == xcpFunction )
            {
                auto* ptargetedInput = _perJetInput.ItemIfExists( xcpInstance );
                if ( ptargetedInput != nullptr )
                {
                    ptargetedInput->Update( ControlInputTracker::AxisMapping::Throttle,
                                            ToNumericNonXCType<HJTypes::SignalBipolar>( Polarise<XCTypes::Percentage>( message.Position ) ) );
                }

                UpdateEngineDemand( xcpInstance, message.Position );
            }
        }
        // Track expiry so we know when to swap control to Navigation OR Three-Axis
        _targetedInputTimer.Start( _InputTimerExpiryTime );
        if ( (ControlInputType::Targeted != _lastReceivedDemandType) && (_initialDemandGraceTimer.Remaining() < _InputTimerExpiryTime) )
        {
            // This is the FIRST of the 'Targeted' Demands that we've seen - These Demands come in several messages that may get staggered in time.
            // So we'll give the other end some grace time to get their shit together...
            _initialDemandGraceTimer.Start( _InputTimerExpiryTime );
        }
        _lastReceivedDemandType = ControlInputType::Targeted;
    }
}


void XCPInputManager::HandleTransmissionDemand( const TransmissionDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        if ( message.Target == XCTypes::Address::Global )
        {
            // Try to apply the Demanded Gear to ALL gearboxes
            auto& systemModel = SystemModelManager::Instance().SystemModel();
            for ( uint_fast8_t xcpInstance = 0; xcpInstance < systemModel.PropulsionLines().Count(); xcpInstance++ )
            {
                UpdateTransmissionDemand( xcpInstance, message.Position );
            }
        }
        else
        {
            // Map to the right XCP Function & Instance.
            // Checking the Function ensures the sender has used a valid Engine Address...
            XCTypes::Function xcpFunction;
            auto xcpInstance = XCPAddressManager::ToFunctionAndInstance( (ISO11783Protocol::Address)message.Target.BaseValue(), xcpFunction );
            if ( XCTypes::Function::EngineController == xcpFunction )
            {
                UpdateTransmissionDemand( xcpInstance, message.Position );
            }
        }
    }
}


void XCPInputManager::HandleTransferDemand( const TransferDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        bool takeControlChanged = false;
        _externalTakeControlTracker.DetectChange( takeControlChanged, message.TakeControl );
        bool lockChanged = false;
        // Only trigger Lock/Unlock Action if 'Take Control' is also set AND it is stable (hasn't changed)
        _externalLockControlTracker.DetectChange( lockChanged, message.LockControl && message.TakeControl && !takeControlChanged );
        // This one we will send separately - so just record if it's changed or not...
        _externalAutopilotAllowedTracker.DetectChange( _stationOverridesChanged, message.AutopilotAllowed );

        // Here we deal purely with changes in 'Take-Control' or 'Lock'
        // Switching between Navigation / Three-Axis / Targeted and vice versa is actioned in Tick()

        if ( _navigationInControl )
        {
            if ( lockChanged && ( _controlLocked != _externalLockControlTracker ) )
            {
                bool held = _navigationControlInput.HoldButton();
                Trace::WriteLineIf( _Trace && held, "%s: Navigation LOCK", __FUNCTION__ );
            }
        }
        else if ( _threeAxisInControl )
        {
            if ( lockChanged && ( _controlLocked != _externalLockControlTracker ) )
            {
                bool held = _vesselThrustInput.HoldButton();
                Trace::WriteLineIf( _Trace && held, "%s: Three-Axis LOCK", __FUNCTION__ );
            }
        }
        else if ( _targetedInControl )
        {
            if ( lockChanged && ( _controlLocked != _externalLockControlTracker ) )
            {
                // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
                if ( nullptr != _ptargetedTakeControlInput )
                {
                    bool held = _ptargetedTakeControlInput->HoldButton();
                    Trace::WriteLineIf( _Trace && held, "%s: Targeted LOCK", __FUNCTION__ );
                }
            }
        }
        else
        {
            // XCIU NOT In-Control
            // Contrary to '86218_b HamiltonJet External Control Protocol' : 3.9.2 Transfer Demand, attempts to Take Control via XCP are
            // implemented as "Rising-edge triggered" rather than "Level triggered". I.e. - if an interlock stops control from transferring,
            // the external system will need to toggle the 'In Control' field to gain control once the interlock clears.
            // From '86216_c HamiltonJet External Control Protocol - J1939 Binding' : Application Notes :
            //      14.5 What is the recommended way of taking control?
            //      Control may transfer back to a normal station at any time. To take control back, the external controller must send a
            //      'Transfer Demand' PGN with 'In control' cleared to acknowledge the loss of control, and then one with 'In control' set
            //      to take control back
            if ( takeControlChanged && message.TakeControl )
            {
                if ( _navigationControlInputTimer.IsActive() && (ControlInputType::HeadingAndVelocity == _lastReceivedDemandType) )
                {
                    // We have received Navigation Control Input recently, and it's been seen MOST recently
                    bool pressed = _navigationControlInput.PressButton();
                    // Start a Ramp from the Vessel's current velocity to what is currently being demanded by the JETlink side.
                    // NOTE that this may artificially kick the Timer for this Input - which is a bit undesirable,
                    // but I think we can get away with it as we fail of ANY of the Inputs expire...
                    if ( !_velocityRamp.IsRamping() )
                    {
                        UpdateNavigationVelocityInputViaRamp( &_currentVelocity, nullptr, true );
                    }
                    Trace::WriteLineIf( _Trace && pressed, "%s: Navigation TAKE CONTROL", __FUNCTION__ );
                }
                else if ( _vesselInputTimer.IsActive() && (ControlInputType::ThreeAxis == _lastReceivedDemandType) )
                {
                    // We have received Three-Axis Input recently, and it's been seen MOST recently
                    bool pressed = _vesselThrustInput.PressButton();
                    Trace::WriteLineIf( _Trace && pressed, "%s: Three-Axis TAKE CONTROL", __FUNCTION__ );
                }
                else if ( _targetedInputTimer.IsActive() )
                {
                    // We have received Targeted Input recently
                    // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
                    if ( nullptr != _ptargetedTakeControlInput )
                    {
                        bool pressed = _ptargetedTakeControlInput->PressButton();
                        Trace::WriteLineIf( _Trace && pressed, "%s: Targeted TAKE CONTROL", __FUNCTION__ );
                    }
                }
                else
                {
                    // We haven't seen ANY Input for a while...
                    // CANNOT TAKE CONTROL!!!
                }
            }
        }
        _transferDemandTimer.Start( ControlInputTracker::ControlLostExpiryTime );
    }
}

void XCPInputManager::HandleAdvancedControlsDemand( const AdvancedControlDemand& message, NetworkPortReference sourceNetwork )
{
    // From 'JACM XCI integration (version 0.6)' : 2.5.31 Station Keeping Enable (520311) + 2.5.32 Virtual Anchor Enable (520312)
    //  Once in this mode:
    //  (a) The JETanchor Demand( PGN 65307 ) must continually be transmitted with this SPN enabled for the system to remain in
    //      [virtual anchor / station keeping] mode and if no JETanchor demand PGN is received for five seconds the XCI will return to normal
    //      steering / reverse and throttle controls.
    //
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        if ( SystemModelManager::Instance().SystemModel().AdvancedControllers().Count() > 0 )
        {
            bool skChanged = false;
            _externalSKTracker.DetectChange( skChanged, message.EnableStationKeeping );
            bool vaChanged = false;
            _externalVATracker.DetectChange( vaChanged, message.EnableVirtualAnchor );

            if ( skChanged && message.EnableStationKeeping &&
                 ( XCPOutputManager::ReportedAdvancedControlMode() != XCTypes::AdvancedControlMode::StationKeeping ) )
            {
                // Attempting to ENTER SK, and we're NOT there already - Treat as a "Button Push"
                bool pressed = _skButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: ENTERING SK...", __FUNCTION__ );
            }
            else if ( vaChanged && message.EnableVirtualAnchor &&
                      ( XCPOutputManager::ReportedAdvancedControlMode() != XCTypes::AdvancedControlMode::VirtualAnchor ) )
            {
                // Attempting to ENTER VA, and we're NOT there already - Treat as a "Button Push"
                bool pressed = _vaButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: ENTERING VA...", __FUNCTION__ );
            }
            else if ( skChanged && !message.EnableStationKeeping && message.EnableVirtualAnchor &&
                      ( XCPOutputManager::ReportedAdvancedControlMode() != XCTypes::AdvancedControlMode::VirtualAnchor ) )
            {
                // Attempting to ENTER VA from SK, and we're NOT there already - Treat as a "Button Push"
                bool pressed = _vaButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: ENTERING VA...", __FUNCTION__ );
            }
            else if ( vaChanged && !message.EnableVirtualAnchor && message.EnableStationKeeping &&
                      ( XCPOutputManager::ReportedAdvancedControlMode() != XCTypes::AdvancedControlMode::StationKeeping ) )
            {
                // Attempting to ENTER SK from VA, and we're NOT there already - Treat as a "Button Push"
                bool pressed = _skButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: ENTERING SK...", __FUNCTION__ );
            }
            else if ( skChanged && !message.EnableStationKeeping &&
                      ( XCPOutputManager::ReportedAdvancedControlMode() == XCTypes::AdvancedControlMode::StationKeeping ) )
            {
                // Attempting to EXIT SK, and we're currently there - Treat as a "Button Push"
                bool pressed = _skButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: EXITING SK...", __FUNCTION__ );
            }
            else if ( vaChanged && !message.EnableVirtualAnchor &&
                      ( XCPOutputManager::ReportedAdvancedControlMode() == XCTypes::AdvancedControlMode::VirtualAnchor ) )
            {
                // Attempting to EXIT VA, and we're currently there - Treat as a "Button Push"
                bool pressed = _vaButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: EXITING VA...", __FUNCTION__ );
            }
            else
            {
                // For all other transitions and states - DO NOTHING!!!
                // NOTE that the External Controller CANNOT put AVX into "Velocity Mode" as it has no "Hold" Button...
            }
            _jetAnchorDemandTimer.Start( ControlInputTracker::ControlLostExpiryTime );
        }
        // else - leave the VA/SK Buttons alone - they will remain as "Not Fitted"
    }
}

void XCPInputManager::HandleIdleRPMDemand( const IdleRPMDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        // Yes, that's right - we detect a change of the HJ 'Percentage, Short' - NOT the XCP 'Percentage, Single Sided'
        // This is 'cos we use it to trigger an 'on-change' send of StationOverrides - so we should only trigger that if the value we
        // are *sending* has changed
        _externalIdleRPMTracker.DetectChange( _stationOverridesChanged, ToNumericNonXCType<HJTypes::PercentageShort>( message.Idle ) );
    }
}

void XCPInputManager::HandleVesselHeadingAndVelocityDemand( const VesselHeadingAndVelocityDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        // Always do the mode FIRST as it may have side effects below...
        _navigationControlInput.Update( HJTypes::ControlMode::HeadingAndVelocity );

        // Surge Acceleration is handled here in the XCIU...
        // First, re-calculate the Max Ramp Time WRT Velocity Bipolar Type (-65.5 m/s to +65.5 m.s)
        auto maxRampTime = IsInRange( message.MaximumSurgeAcceleration ) ? (HJTypes::VelocityBipolar::Span * 1000 / HJTypes::VelocityBipolar::Scale) * XCTypes::MaximumAcceleration::Scale /
                                                                                message.MaximumSurgeAcceleration
                                                                         : 0u;
        _velocityRamp.SetMaxRampTime( maxRampTime );

        // First convert to the HJTypes the Advanced Controller will use; then scale that as a Bipolar Signal from -100 to +100 %
        auto hjVelocity = ToNumericNonXCType<HJTypes::VelocityBipolar>( message.Velocity );
        auto velocityDemand = Convert::ScaleTo<HJTypes::SignalBipolar>( hjVelocity );
        // We need to limit our Acceleration / Deceleration - Apply a 'Ramp' *IF* the Navigation Control Set is in-control *OR* we're already
        // Ramping (probably just about to take control)
        UpdateNavigationVelocityInputViaRamp( nullptr, &velocityDemand, _navigationInControl || _velocityRamp.IsRamping() );

        auto hjRateOfTurnLimit = ToNumericNonXCType<HJTypes::AngularVelocity>( message.MaximumRateOfTurn );
        _navigationControlInput.Update( ControlInputTracker::AxisMapping::RateOfTurnLimit, Convert::ScaleTo<HJTypes::SignalBipolar>( hjRateOfTurnLimit ) );

        // NOTE: XCTypes Heading is 0.0-359.99 degrees : HJTypes Angle Degrees is 0.0-360.0 degrees
        auto hjHeading = ToNumericNonXCType<HJTypes::AngleDegrees>( message.Heading );
        // This scales 0 => -100% and 360.00 => +100% BUT we will never exceed 359.99 so Max = 99.994 %
        _navigationControlInput.Update( ControlInputTracker::AxisMapping::Heading, Convert::ScaleTo<HJTypes::SignalBipolar>( hjHeading ) );

        // Track expiry so we know when to swap control to Targeted OR Three-Axis
        _navigationControlInputTimer.Start( _InputTimerExpiryTime );
        _lastReceivedDemandType = ControlInputType::HeadingAndVelocity;
    }
}

void XCPInputManager::HandleVesselHeadingAndSurgeThrustDemand( const VesselHeadingAndSurgeThrustDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        // Always do the mode FIRST as it may have side effects below...
        _navigationControlInput.Update( HJTypes::ControlMode::HeadingAndSurgeThrust );

        // Surge Thrust is a straight 1:1 into the Navigation Control Input (uses the same slot as 'Velocity')
        _navigationControlInput.Update( ControlInputTracker::AxisMapping::Velocity, ToNumericNonXCType<HJTypes::SignalBipolar>( message.SurgeThrust ) );

        // First convert to the HJTypes the Advanced Controller will use; then scale that as a Bipolar Signal from -100 to +100 %
        auto hjRateOfTurnLimit = ToNumericNonXCType<HJTypes::AngularVelocity>( message.MaximumRateOfTurn );
        _navigationControlInput.Update( ControlInputTracker::AxisMapping::RateOfTurnLimit, Convert::ScaleTo<HJTypes::SignalBipolar>( hjRateOfTurnLimit ) );

        // NOTE: XCTypes Heading is 0.0-359.99 degrees : HJTypes Angle Degrees is 0.0-360.0 degrees
        auto hjHeading = ToNumericNonXCType<HJTypes::AngleDegrees>( message.Heading );
        // This scales 0 => -100% and 360.00 => +100% BUT we will never exceed 359.99 so Max = 99.994 %
        _navigationControlInput.Update( ControlInputTracker::AxisMapping::Heading, Convert::ScaleTo<HJTypes::SignalBipolar>( hjHeading ) );

        // Track expiry so we know when to swap control to Targeted OR Three-Axis
        _navigationControlInputTimer.Start( _InputTimerExpiryTime );
        _lastReceivedDemandType = ControlInputType::HeadingAndVelocity;
    }
}

void XCPInputManager::HandleVesselYawThrustAndVelocityDemand( const VesselYawThrustAndVelocityDemand& message, NetworkPortReference sourceNetwork )
{
    if ( OperatingConditionManager::IsOperational() && ExternalControlStationIsFitted() &&
         ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) ) )
    {
        // Always do the mode FIRST as it may have side effects below...
        _navigationControlInput.Update( HJTypes::ControlMode::YawThrustAndVelocity );

        // Surge Acceleration is handled here in the XCIU...
        // First, re-calculate the Max Ramp Time WRT Velocity Bipolar Type (-65.5 m/s to +65.5 m.s)
        auto maxRampTime = IsInRange( message.MaximumSurgeAcceleration ) ? (HJTypes::VelocityBipolar::Span * 1000 / HJTypes::VelocityBipolar::Scale) * XCTypes::MaximumAcceleration::Scale /
                                                                                message.MaximumSurgeAcceleration
                                                                         : 0u;
        _velocityRamp.SetMaxRampTime( maxRampTime );

        // First convert to the HJTypes the Advanced Controller will use; then scale that as a Bipolar Signal from -100 to +100 %
        auto hjVelocity = ToNumericNonXCType<HJTypes::VelocityBipolar>( message.Velocity );
        auto velocityDemand = Convert::ScaleTo<HJTypes::SignalBipolar>( hjVelocity );
        // We need to limit our Acceleration / Deceleration - Apply a 'Ramp' *IF* the Navigation Control Set is in-control *OR* we're already
        // Ramping (probably just about to take control)
        UpdateNavigationVelocityInputViaRamp( nullptr, &velocityDemand, _navigationInControl || _velocityRamp.IsRamping() );

        _navigationControlInput.Update( ControlInputTracker::AxisMapping::RateOfTurnLimit, HJTypes::SignalBipolar::NotFitted );

        // Yaw Thrust is a straight 1:1 into the Navigation Control Input (uses the same slot as 'Heading')
        _navigationControlInput.Update( ControlInputTracker::AxisMapping::Heading, ToNumericNonXCType<HJTypes::SignalBipolar>( message.YawThrust ) );

        // Track expiry so we know when to swap control to Targeted OR Three-Axis
        _navigationControlInputTimer.Start( _InputTimerExpiryTime );
        _lastReceivedDemandType = ControlInputType::HeadingAndVelocity;
    }
}


// ========== Triggered 'Send' (on the AVX-side) Functions ==========

void XCPInputManager::TickControlInputs()
{
    if ( !ExternalControlStationIsFitted() )
    {
        return;
    }

    // 'Tick' all Inputs to expire any lost Control Positions
    _navigationControlInput.Tick();
    _vesselThrustInput.Tick();
    for ( auto& targetedInput : _perJetInput )
    {
        targetedInput.Item().Tick();
    }
    // Do not Tick() these ones - their expiry is managed by the Transfluid System Model
    // PENDING:(WLF:)-XCPSystemModel: Make the others like this too - then remove the Tick() function from the ControlInputTracker - Use the XCPSystemModel instead
    // _standardControlInput.Tick();
    // _throttleControlInput.Tick();

    if ( _navigationInControl )
    {
        // Check to see if we should swap to another Control Set Type...
        if ( !_navigationControlInputTimer.IsActive() && _targetedInputTimer.IsActive() && ( nullptr != _ptargetedTakeControlInput ) )
        {
            // We're on Navigation, but we don't have any Input, but we DO have some Targeted Input - switch to that!
            // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
            bool pressed = _ptargetedTakeControlInput->PressButton();
            Trace::WriteLineIf( _Trace && pressed, "%s: Navigation Swapping => Targeted", __FUNCTION__ );
        }
        else if ( !_navigationControlInputTimer.IsActive() && _vesselInputTimer.IsActive() && !_vesselThrustInput.AllControlLost() )
        {
            // We're on Navigation, but we don't have any Input, but we DO have good Three-Axis Input - switch to that!
            bool pressed = _vesselThrustInput.PressButton();
            Trace::WriteLineIf( _Trace && pressed, "%s: Navigation Swapping => Three-Axis", __FUNCTION__ );
        }
        // Check for "Loss of Control"...
        //  From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      External control is assumed to be lost if no [in-range] control messages are received for that function for five seconds.
        else if ( _navigationControlInput.AllControlLost() )
        {
            // We're on Navigation, but we don't have any Input - AT ALL!!!
            // Unlock FIRST, then Transfer to S/R/T - we Unlock first just in case the Transfer doesn't work...
            // See 'JACM XCI integration (version 0.6)' : 2.1 State Diagram
            if ( _controlLocked )
            {
                bool held = _navigationControlInput.HoldButton();
                Trace::WriteLineIf( _Trace && held, "%s: Navigation Lost Control => UNLOCKING", __FUNCTION__ );
            }
            else
            {
                // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
                // NOTE ALSO that we have free transfer between External Control Sets so we don't need to 'match' anything...
                // We can even revert to the TargetedControlSet when it's in Error - e.g. not being received AT ALL!
                // In this case nothing will move, and the Throttle will drop to Idle (Throttle Shutdown) - which is exactly what we want!
                if ( nullptr != _ptargetedTakeControlInput )
                {
                    bool pressed = _ptargetedTakeControlInput->PressButton();
                    Trace::WriteLineIf( _Trace && pressed, "%s: Navigation Lost Control => Swapping => Targeted", __FUNCTION__ );
                }
            }
        }
        else
        {
            if ( _transferDemandTimer.IsExpired() && _controlLocked )
            {
                // From '86216_c HamiltonJet External Control Protocol - J1939 Binding' :
                //      Application Notes : 14.2 What happens if I don't send all demands periodically?
                //          "If you stop sending transfer demands then the XCI will automatically unlock. Control
                //          will stay at the XCI and any other demands will continue to get through."
                // From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
                //     "The system will automatically unlock on loss of all external control."
                bool held = _navigationControlInput.HoldButton();
                Trace::WriteLineIf( _Trace && held, "%s: Navigation Lost Transfer Demand! => UNLOCKING", __FUNCTION__ );
            }
        }
    }
    else if ( _threeAxisInControl )
    {
        // Check to see if we should swap to another Control Set Type...
        if ( !_vesselInputTimer.IsActive() && _targetedInputTimer.IsActive() && ( nullptr != _ptargetedTakeControlInput ) )
        {
            // We're on Three-Axis, but we don't have any Input, but we DO have some Targeted Input - switch to that!
            // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
            bool pressed = _ptargetedTakeControlInput->PressButton();
            Trace::WriteLineIf( _Trace && pressed, "%s: Three-Axis Swapping => Targeted", __FUNCTION__ );
        }
        else if ( !_vesselInputTimer.IsActive() && _navigationControlInputTimer.IsActive() && !_navigationControlInput.AllControlLost() )
        {
            // We're on Three-Axis, but we don't have any Input, but we DO have good Navigation Control Input - switch to that!
            bool pressed = _navigationControlInput.PressButton();
            // Start a Ramp from the Vessel's current velocity to what is currently being demanded by the JETlink side.
            // NOTE that this may artificially kick the Timer for this Input - which is a bit undesirable,
            // but I think we can get away with it as we fail of ANY of the Inputs expire...
            if ( !_velocityRamp.IsRamping() )
            {
                UpdateNavigationVelocityInputViaRamp( &_currentVelocity, nullptr, true );
            }
            Trace::WriteLineIf( _Trace && pressed, "%s: Three-Axis Swapping => Navigation", __FUNCTION__ );
        }
        // Check for "Loss of Control"...
        //  From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      External control is assumed to be lost if no [in-range] control messages are received for that function for five seconds.
        else if ( _vesselThrustInput.AllControlLost() )
        {
            // We're on Three-Axis, but we don't have any Input - AT ALL!!!
            // Unlock FIRST, then Transfer to S/R/T - we Unlock first just in case the Transfer doesn't work...
            // See 'JACM XCI integration (version 0.6)' : 2.1 State Diagram
            if ( _controlLocked )
            {
                bool held = _vesselThrustInput.HoldButton();
                Trace::WriteLineIf( _Trace && held, "%s: Three-Axis Lost Control => UNLOCKING", __FUNCTION__ );
            }
            else
            {
                // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
                // NOTE ALSO that we have free transfer between External Control Sets so we don't need to 'match' anything...
                // We can even revert to the TargetedControlSet when it's in Error - e.g. not being received AT ALL!
                // In this case nothing will move, and the Throttle will drop to Idle (Throttle Shutdown) - which is exactly what we want!
                if ( nullptr != _ptargetedTakeControlInput )
                {
                    bool pressed = _ptargetedTakeControlInput->PressButton();
                    Trace::WriteLineIf( _Trace && pressed, "%s: Three-Axis Lost Control => Swapping => Targeted", __FUNCTION__ );
                }
            }
        }
        else
        {
            if ( _transferDemandTimer.IsExpired() && _controlLocked )
            {
                // From '86216_c HamiltonJet External Control Protocol - J1939 Binding' :
                //      Application Notes : 14.2 What happens if I don't send all demands periodically?
                //          "If you stop sending transfer demands then the XCI will automatically unlock. Control
                //          will stay at the XCI and any other demands will continue to get through."
                // From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
                //     "The system will automatically unlock on loss of all external control."
                bool held = _vesselThrustInput.HoldButton();
                Trace::WriteLineIf( _Trace && held, "%s: Three-Axis Lost Transfer Demand! => UNLOCKING", __FUNCTION__ );
            }
        }
    }
    else if ( _targetedInControl )
    {
        // Check to see if we should swap to another Control Set Type...
        if ( !_targetedInputTimer.IsActive() && _vesselInputTimer.IsActive() && !_vesselThrustInput.AllControlLost() )
        {
            // We're on Targeted, but we don't have any Input, but we DO have good Three-Axis Input - switch to that!
            bool pressed = _vesselThrustInput.PressButton();
            Trace::WriteLineIf( _Trace && pressed, "%s: Targeted Swapping => Three-Axis", __FUNCTION__ );
        }
        else if ( !_targetedInputTimer.IsActive() && _navigationControlInputTimer.IsActive() && !_navigationControlInput.AllControlLost() )
        {
            // We're on Targeted, but we don't have any Input, but we DO have good Navigation Control Input - switch to that!
            bool pressed = _navigationControlInput.PressButton();
            // Start a Ramp from the Vessel's current velocity to what is currently being demanded by the JETlink side.
            // NOTE that this may artificially kick the Timer for this Input - which is a bit undesirable,
            // but I think we can get away with it as we fail of ANY of the Inputs expire...
            if ( !_velocityRamp.IsRamping() )
            {
                UpdateNavigationVelocityInputViaRamp( &_currentVelocity, nullptr, true );
            }
            Trace::WriteLineIf( _Trace && pressed, "%s: Targeted Swapping => Navigation", __FUNCTION__ );
        }
        // Check for "Loss of Control"...
        else
        {
            bool allControlLost = false;
            for ( auto& targetedInput : _perJetInput )
            {
                auto& input = targetedInput.Item();
                allControlLost = input.AllControlLost() ? true : allControlLost;
            }
            if ( (allControlLost || _transferDemandTimer.IsExpired()) && _controlLocked )
            {
                // From '86216_c HamiltonJet External Control Protocol - J1939 Binding' :
                //      Application Notes : 14.2 What happens if I don't send all demands periodically?
                //          "If you stop sending transfer demands then the XCI will automatically unlock. Control
                //          will stay at the XCI and any other demands will continue to get through."
                // From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
                //     "The system will automatically unlock on loss of all external control."
                // NOTE that for TargetedControlSet only the [0] item TakeControl button works...
                if ( nullptr != _ptargetedTakeControlInput )
                {
                    bool held = _ptargetedTakeControlInput->HoldButton();
                    Trace::WriteLineIf( _Trace && held, "%s: Targeted Lost Control OR Transfer Demand => UNLOCKING", __FUNCTION__ );
                }
            }
        }
    }
    else
    {
        // We're not in-control - Do NOTHING!!!
    }

    _navigationControlInput.Send();
    _vesselThrustInput.Send();
    for ( auto& targetedInput : _perJetInput )
    {
        targetedInput.Item().Send();
    }
    _standardControlInput.Send();
    _throttleControlInput.Send();
}

void XCPInputManager::TickButtonInputs()
{
    if ( !ExternalControlStationIsFitted() )
    {
        return;
    }

    // PENDING:(WLF:) We could / should switch this to use "Operator HMI Button Input" instead and map the Soft Buttons to VA / SK / etc.
    AVX3Protocol::RemoteButtonInput message;

    // Fill in the Area + Station
    message.Area = XCIUControlInterface::Configuration().ExternalControlStation.AreaIndex;
    message.ControlStation = XCIUControlInterface::Configuration().ExternalControlStation.ControlStationIndex;

    // Default everything to "Not Fitted"
    for ( auto& button : message.FixedButton )
    {
        button = HJTypes::ButtonState::IsNotFitted;
    }
    for ( auto& function : message.BoundFunction )
    {
        function = AVX3Types::BoundButtonFunction::NoFunction;
    }
    for ( auto& button : message.BoundButton )
    {
        button = HJTypes::ButtonState::IsNotFitted;
    }

    // From 'JACM XCI integration (version 0.6)' : 2.5.31 Station Keeping Enable (520311) + 2.5.32 Virtual Anchor Enable (520312)
    //  Once in this mode:
    //  (a) The JETanchor Demand( PGN 65307 ) must continually be transmitted with this SPN enabled for the system to remain in
    //      [virtual anchor / station keeping] mode and if no JETanchor demand PGN is received for five seconds the XCI will return to normal
    //      steering / reverse and throttle controls.
    //
    if ( _jetAnchorDemandTimer.IsExpired() )
    {
        switch ( XCPOutputManager::ReportedAdvancedControlMode() )
        {
        case XCTypes::AdvancedControlMode::StationKeeping:
            {
                // Attempt to EXIT SK
                bool pressed = _skButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: LOST JETanchor Control! Exiting SK...", __FUNCTION__ );
                break;
            }
        case XCTypes::AdvancedControlMode::VirtualAnchor:
            {
                // Attempt to EXIT VA
                bool pressed = _vaButton.PressButton();
                Trace::WriteLineIf( _Trace && pressed, "%s: LOST JETanchor Control! Exiting VA...", __FUNCTION__ );
                break;
            }
        default:
            // No action required - stop coming down this code path...
            Trace::WriteLineIf( _Trace, "%s: LOST JETanchor Control...", __FUNCTION__ );
            _jetAnchorDemandTimer.Stop();
            break;
        }
    }

    // Fill in the message with what we need to send, and work out whether or not any Button values are 'on-change'
    bool hasChanged = false;
    // These will always report "Not Fitted" if Advanced Controls is not fitted (button is disabled).
    message.BoundFunction[0] = AVX3Types::BoundButtonFunction::VirtualAnchor;
    _vaButton.Read( message.BoundButton[0], hasChanged );
    message.BoundFunction[1] = AVX3Types::BoundButtonFunction::StationKeeping;
    _skButton.Read( message.BoundButton[1], hasChanged );
    uint_fast8_t nextBoundButton = 2;

    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( uint_fast8_t i = 0; i < systemModel.PropulsionLines().Count(); i++ )
    {
        auto targetLocation = XCPAddressManager::ToLocation( i );
        switch ( targetLocation )
        {
        // These first 4 are in the "Fixed Function" Buttons...
        case HJTypes::PropulsionLineLocation::PortOuter:
        case HJTypes::PropulsionLineLocation::PortInner:
        case HJTypes::PropulsionLineLocation::StarboardInner:
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            _gearboxButtons[targetLocation].Read( message.FixedButton[ToGearboxButtonIndex( targetLocation )], hasChanged );
            break;
        // These 3 go in the "Bound Function" Buttons (if they're present at all)...
        case HJTypes::PropulsionLineLocation::Centre:
        case HJTypes::PropulsionLineLocation::CentrePort:
        case HJTypes::PropulsionLineLocation::CentreStarboard:
            message.BoundFunction[nextBoundButton] = ToGearboxButtonFunction( targetLocation );
            _gearboxButtons[targetLocation].Read( message.BoundButton[nextBoundButton], hasChanged );
            nextBoundButton++;
            break;
        default:
            // WTF ???
            break;
        }
    }

    if ( _buttonSender.Send( &message, hasChanged, MembershipManager::MembershipTxNetwork() ) )
    {
        _vaButton.RegisterSend();
        _skButton.RegisterSend();
        for ( auto& button : _gearboxButtons )
        {
            button.RegisterSend();
        }
    }
}

void XCPInputManager::TickStationOverrides()
{
    if ( !ExternalControlStationIsFitted() )
    {
        return;
    }

    AVX3Protocol::StationOverrides message;

    // WAS: ALWAYS at FULL VOLUME!!!
    //      Refer: SID-3-29090 - Text="The XCIU shall always request a max gain setting."
    // IS:  "XCIU Vessel Thrust ... should perform three-axis control in a "Gain-Off" mode allowing the full range of mouse-boat throttle demands
    //          (idle throttle to max ahead throttle)"
    //      Refer: #7764 : http://hamctl/trac/ticket/7764
    message.ThreeAxisGainOverride = HJTypes::PercentageShort::NotFitted;
    message.IdleAdjustmentOverride = _externalIdleRPMTracker;
    // "Idle RPM" Demand - 'Not-Fitted' and 'Not-Sent' will default to a "0" Idle Adjust setting.
    if ( message.IdleAdjustmentOverride == HJTypes::PercentageShort::NotFitted )
    {
        message.IdleAdjustmentOverride = HJTypes::PercentageShort::Minimum;
    }
    message.AutopilotEnable = _externalAutopilotAllowedTracker ? HJTypes::Discrete::On
                                                               : HJTypes::Discrete::Off;
    if ( _stationOverridesSender.Send( &message, _stationOverridesChanged, MembershipManager::MembershipTxNetwork() ) )
    {
        _stationOverridesChanged = false;
    }
}

void XCPInputManager::HandleFeedbackSync( RemoteController& remoteController )
{
    if ( OperatingConditionManager::IsOperational() )
    {
        if ( _navigationInControl )
        {
            // Heading & Velocity is IN-CONTROL RFN!!! Send the Navigation Control Input...
            if ( _velocityRamp.IsRamping() )
            {
                // NOTE that this may artificially kick the Timer for this Input - which is a bit undesirable,
                // but I think we can get away with it as we fail of ANY of the Inputs expire...
                _navigationControlInput.Update( ControlInputTracker::AxisMapping::Velocity, _velocityRamp.Value() );
            }
            _navigationControlInput.Send( true );
        }
        else if ( _threeAxisInControl )
        {
            // Three-Axis is IN-CONTROL RFN!!! Send the Three-Axis Input...
            _vesselThrustInput.Send( true );
        }
        else if ( _targetedInControl )
        {
            // SRT is IN-CONTROL RFN!!! Send all the SRT Inputs...
            for ( auto& targetedInput : _perJetInput )
            {
                targetedInput.Item().Send( true );
            }
        }
        else if ( _standardInControl )
        {
            // 'Standard' Control Set is IN-CONTROL RFN!!! Send the required Control Input(s)...
            _standardControlInput.Send( true );
            _throttleControlInput.Send( true );
        }
        else
        {
            // Something else in control - send NOTHING
        }
    }
}


// ========== System Model 'Update' Handlers ==========

void XCPInputManager::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    if ( XCIUControlInterface::NodeRecordExists() )
    {
        const auto& inControlSet = remoteController.InControlSetContext().Latched();
        bool isXCIControlSet = inControlSet.has_value() &&
                               inControlSet.value().ControlStationMatches( XCIUControlInterface::Configuration().ExternalControlStation.AreaIndex,
                                                                           XCIUControlInterface::Configuration().ExternalControlStation.ControlStationIndex );
        auto inControlSetType = inControlSet.has_value() ? inControlSet.value().Type() : HJTypes::ControlSetType::None;

        bool navigationWasInControl = _navigationInControl;
        bool xciWasInControl = _navigationInControl || _threeAxisInControl || _targetedInControl || _standardInControl;
        _navigationInControl = isXCIControlSet && inControlSetType == HJTypes::ControlSetType::Navigation;
        _threeAxisInControl = isXCIControlSet && inControlSetType == HJTypes::ControlSetType::ThreeAxis;
        _targetedInControl = isXCIControlSet && inControlSetType == HJTypes::ControlSetType::Targeted;
        _standardInControl = isXCIControlSet && inControlSetType == HJTypes::ControlSetType::Standard;
        if ( !xciWasInControl && (_navigationInControl || _threeAxisInControl || _targetedInControl || _standardInControl) )
        {
            // If we weren't in-control, but we are now, reset some things...
            bool dummy;
            for ( auto& button : _gearboxButtons )
            {
                button.Value.DetectChange( dummy, HJTypes::GearboxState::Unknown );
            }
        }
        if ( navigationWasInControl && !_navigationInControl )
        {
            // Navigation has gone out-of-favour - CANCEL any Ramping that's going on...
            // NOTE that this may artificially kick the Timer for this Input - which is a bit undesirable,
            // but I think we can get away with it as we fail of ANY of the Inputs expire...
            UpdateNavigationVelocityInputViaRamp( nullptr, nullptr, false );
        }
    }
}

void XCPInputManager::HandleControlTransferLockedUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _controlLocked = remoteController.ControlTransferLocked().Value( false );
    }
}

void XCPInputManager::HandleHeadingAndVelocityFeedbackUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags )
{
    // PENDING:(WLF:-XCIU-:) Support for TWO Advanced Controllers not implemented yet - we assume only one is reporting Velocity...
    const auto surgeVelocity = advancedController.SurgeVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Error );
    // Scale the Velocity to a Bipolar Signal from -100 to +100 %
    // If the feedback is bad or expired (!InRange) - this will set `_currentVelocity` to `SignalBipolar::Error` - which will
    // mean that we can't start a Velocity Ramp!!!
    _currentVelocity = Convert::ScaleTo<HJTypes::SignalBipolar>( surgeVelocity );
}


void XCPInputManager::HandleCommandStationUpdated( Transfluid::CommandStation& updatee, const SourceEvents& eventFlags )
{
    if ( OperatingConditionManager::IsOperational() && updatee.IsExternalStation() )
    {
        if ( eventFlags.LatchedSourceInvalidated || eventFlags.LatchedSourceExpired )
        {
            _standardControlInput.Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
            _standardControlInput.UnfitButton();

            _throttleControlInput.Set( HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted, HJTypes::SignalBipolar::NotFitted );
        }
        else if ( eventFlags.LatchedSourceUpdated )
        {
            _lastReceivedDemandType = ControlInputType::Standard;

            _standardControlInput.Update( ControlInputTracker::AxisMapping::PortLever, HJTypes::SignalBipolar::FromConstant( 0 ) );
            _standardControlInput.Update( ControlInputTracker::AxisMapping::StarboardLever, HJTypes::SignalBipolar::FromConstant( 0 ) );
            _standardControlInput.Update( ControlInputTracker::AxisMapping::StandardSteering, HJTypes::SignalBipolar::FromConstant( 0 ) );

            // Not used by Transfluid - but we need to Update() it to avoid JETlink Demand Timeouts...
            _throttleControlInput.Update( ControlInputTracker::AxisMapping::StandardSteering, HJTypes::SignalBipolar::FromConstant( 0 ) );

            if ( updatee.IsRequestingCommand().Equals( true ) )
            {
                _standardControlInput.PressButton();
            }
            else
            {
                _standardControlInput.ReleaseButton();
            }

            {
                const auto value = updatee.ThrottleDemand( HJTypes::PropulsionLineLocation::PortOuter ).Value( TransfluidTypes::Percent::FromConstant( 0 ) );
                const auto asSignal = TypeTo<HJTypes::Signal>( ToNumericNonTransfluidType<HJTypes::PercentageUnipolar>( value ) );
                _throttleControlInput.Update( ControlInputTracker::AxisMapping::PortLever, Convert::Polarise<HJTypes::SignalBipolar>( asSignal ) );
            }
            {
                const auto value = updatee.ThrottleDemand( HJTypes::PropulsionLineLocation::StarboardOuter ).Value( TransfluidTypes::Percent::FromConstant( 0 ) );
                const auto asSignal = TypeTo<HJTypes::Signal>( ToNumericNonTransfluidType<HJTypes::PercentageUnipolar>( value ) );
                _throttleControlInput.Update( ControlInputTracker::AxisMapping::StarboardLever, Convert::Polarise<HJTypes::SignalBipolar>( asSignal ) );
            }
            {
                const auto value = updatee.GearboxDemand( HJTypes::PropulsionLineLocation::PortOuter ).Value( TransfluidTypes::GearState::Neutral );
                const auto requestedState = ToGearboxState( value );
                UpdateTransmissionDemand( HJTypes::PropulsionLineLocation::PortOuter, requestedState );
            }
            {
                const auto value = updatee.GearboxDemand( HJTypes::PropulsionLineLocation::StarboardOuter ).Value( TransfluidTypes::GearState::Neutral );
                const auto requestedState = ToGearboxState( value );
                UpdateTransmissionDemand( HJTypes::PropulsionLineLocation::StarboardOuter, requestedState );
            }
        }
        else
        {
            // Nothing to do
        }
    }
}


bool XCPInputManager::EngineDemandIsExpired( ISO11783Protocol::Address xcpAddress )
{
    if ( _targetedInControl )
    {
        // Check the Targeted Input...
        // Map to the right XCP Function & Instance.
        XCTypes::Function xcpFunction;
        auto xcpInstance = XCPAddressManager::ToFunctionAndInstance( xcpAddress, xcpFunction );
        // Checking the Function ensures the sender has used a valid Engine Address...
        if ( XCTypes::Function::EngineController == xcpFunction )
        {
            auto* ptargetedInput = _perJetInput.ItemIfExists( xcpInstance );
            if ( ptargetedInput != nullptr )
            {
                return ptargetedInput->IsExpired( ControlInputTracker::AxisMapping::Throttle );
            }
        }
        return true;
    }
    // Not using Targeted - treat as "Not Expired"...
    return false;
}


// ========== ControlInputTracker Implementation ==========

void XCPInputManager::ControlInputTracker::Update( uint_fast8_t axisIndex, HJTypes::SignalBipolar newValue )
{
    // Ignore anything out-of-range - if we receive it for long enough, we will invalidate ourselves..
    if ( (axisIndex < _message.PositionCapacity) && IsInRange( newValue ) )
    {
        DetectChange( _axisHasChanged, _message.Position[axisIndex], newValue );
        _message.Position[axisIndex] = newValue;
        _controlLostTimers[axisIndex].Start( ControlLostExpiryTime );
    }
}

bool XCPInputManager::ControlInputTracker::IsExpired( uint_fast8_t axisIndex )
{
    if ( axisIndex < _message.PositionCapacity )
    {
        return ( _controlLostTimers[axisIndex].IsExpired() );
    }
    return true;
}

void XCPInputManager::ControlInputTracker::Set( HJTypes::SignalBipolar axis0, HJTypes::SignalBipolar axis1, HJTypes::SignalBipolar axis2 )
{
    // NOTE that this DOES NOT re-start the 'Lost' Timers - this is intended for internal control of the values
    DetectChange( _axisHasChanged, _message.Position[0], axis0 );
    _message.Position[0] = axis0;
    DetectChange( _axisHasChanged, _message.Position[1], axis1 );
    _message.Position[1] = axis1;
    DetectChange( _axisHasChanged, _message.Position[2], axis2 );
    _message.Position[2] = axis2;
}

HJTypes::SignalBipolar XCPInputManager::ControlInputTracker::Value( uint_fast8_t axisIndex ) const
{
    if ( axisIndex < _message.PositionCapacity )
    {
        return _message.Position[axisIndex];
    }
    return HJTypes::SignalBipolar( HJTypes::SignalBipolar::Values::Error );
}


void XCPInputManager::ControlInputTracker::Tick()
{
    // Cycle through all the Inputs and invalidate any that have expired
    uint_fast8_t i = 0;
    for ( auto& position : _message.Position )
    {
        if ( _controlLostTimers[i].IsExpired() )
        {
            // NOTE - we deliberately set this to a VALID but Out-Of-Range value.
            // This means that for Nodes using this value, the Source will stay 'Functional' (Condition is set to 'OK' based on `IsValid()`),
            // BUT control will be lost and Transfer will be blocked (with a "Transfer Denied" Warning) because the value is Out-Of-Range.
            position = HJTypes::SignalBipolar::NotFitted;
        }
        i++;
    }
    if ( (_message.ControlType == HJTypes::ControlSetType::Navigation) && AllControlLost() )
    {
        // 'Thrust' Mode is valid but non-functional for Navigation Control Sets - so equivalent to "Not Fitted"...
        _message.InputControlMode = HJTypes::ControlMode::Thrust;
    }
}


bool XCPInputManager::ControlInputTracker::DemandIsInRange() const
{
    for ( auto position : _message.Position )
    {
        if ( !IsInRange( position ) )
        {
            // Fail on ANYTHING not In-Range
            return false;
        }
    }
    // ALL are In-Range
    return true;
}

bool XCPInputManager::ControlInputTracker::TargetedDemandIsZeroSpeedIdle() const
{
    if ( Type() == HJTypes::ControlSetType::Targeted )
    {
        // Depolarise the Input Demand to match to be single-sided (i.e. a Signal)
        auto throttleDemand = Convert::Depolarise<HJTypes::Signal>( _message.Position[AxisMapping::Throttle] );

        return TransferRules::ReverseIsAtZeroSpeed( _message.Position[AxisMapping::Reverse] ) &&
               TransferRules::ThrottleIsAtIdle( throttleDemand );
    }
    return false;
}

bool XCPInputManager::ControlInputTracker::ThreeAxisDemandIsCentered() const
{
    if ( Type() == HJTypes::ControlSetType::ThreeAxis )
    {
        bool demandIsCenter = true;
        for ( auto& position : _message.Position )
        {
            demandIsCenter = demandIsCenter &&
                             TransferRules::ThreeAxisInputIsAtCenter( position, XCIUControlInterfaceParameters::ZeroInputDeadband() );
        }
        return demandIsCenter;
    }
    return false;
}

bool XCPInputManager::ControlInputTracker::TargetedDemandIsMatched( HJTypes::PercentageBipolarShortish reverseFeedback, HJTypes::Signal throttleFeedback ) const
{
    if ( Type() == HJTypes::ControlSetType::Targeted )
    {
        bool demandIsMatched = TransferRules::ReverseIsAligned( _message.Position[AxisMapping::Reverse],
                                                                Convert::TypeTo<HJTypes::SignalBipolar>( reverseFeedback ) );
        // Depolarise the Input Demand to match to the Throttle Feedback (which is a Signal)
        auto throttleDemand = Convert::Depolarise<HJTypes::Signal>( _message.Position[AxisMapping::Throttle] );
        demandIsMatched = demandIsMatched && TransferRules::ThrottleIsAligned( throttleDemand, throttleFeedback );
        return demandIsMatched;
    }
    return false;
}

bool XCPInputManager::ControlInputTracker::NavigationDemandIsMatched( HJTypes::AngleDegreesShortish headingFeedback, HJTypes::VelocityBipolar velocityFeedback ) const
{
    if ( Type() == HJTypes::ControlSetType::Navigation )
    {
        if ( _message.InputControlMode == HJTypes::ControlMode::HeadingAndVelocity )
        {
            // Scale back from the Bipolar Signals of -100 to +100 % to a Velocity and Heading...
            auto velocityInput = Convert::ScaleTo<HJTypes::VelocityBipolar>( _message.Position[AxisMapping::Velocity] );
            // NOTE: XCTypes Heading is 0.0-359.99 degrees : HJTypes Angle Degrees is 0.0-360.0 degrees
            auto headingInput = Convert::ScaleTo<HJTypes::AngleDegrees>( _message.Position[AxisMapping::Heading] );

            return TransferRules::VelocityIsAligned( velocityInput, velocityFeedback ) &&
                   TransferRules::HeadingIsAligned( headingInput, headingFeedback );
        }
    }
    return false;
}


bool XCPInputManager::ControlInputTracker::ControlLost( uint_fast8_t axisIndex ) const
{
    if ( axisIndex < _message.PositionCapacity )
    {
        return !_controlLostTimers[axisIndex].IsActive();
    }
    return false;
}

bool XCPInputManager::ControlInputTracker::AllControlLost() const
{
    for ( auto& timer : _controlLostTimers )
    {
        if ( timer.IsActive() )
        {
            // SOMETHING is still valid...
            return false;
        }
    }
    return true;
}

bool XCPInputManager::ControlInputTracker::AnyControlLost() const
{
    for ( auto& timer : _controlLostTimers )
    {
        if ( !timer.IsActive() )
        {
            // SOMETHING is NOT valid...
            return true;
        }
    }
    return false;
}

void XCPInputManager::ControlInputTracker::Send( bool immediately /*= false*/ )
{
    _message.TakeControl = VirtualButton::State();
    if ( _sender.SendAsRequired( &_message, immediately, ( _axisHasChanged || VirtualButton::SendRequired() ),
                                 MembershipManager::MembershipTxNetwork() ) )
    {
        _axisHasChanged = false;
        VirtualButton::RegisterSend();
    }
}


void XCPInputManager::ControlInputTracker::DetectChange( bool& changedFlag, HJTypes::SignalBipolar value, HJTypes::SignalBipolar newValue )
{
    if ( IsInRange( value ) && IsInRange( newValue ) )
    {
        // Both values are In-range - perform a moved-by-tolerance check
        if ( ( newValue <= ( value - _MovedLimit ) ) || ( ( value + _MovedLimit ) <= newValue ) )
        {
            changedFlag = true;
        }
    }
    else
    {
        // One of the values is a 'special' - just perform a straight up equality check
        if ( value != newValue )
        {
            changedFlag = true;
        }
    }
}


void XCPInputManager::ControlInputTracker::Update( HJTypes::ControlMode inputMode )
{
    // Ignore anything invalid
    if ( IsValid( inputMode ) )
    {
        _axisHasChanged = _axisHasChanged || ( inputMode != _message.InputControlMode );
        _message.InputControlMode = inputMode;
    }
}

void XCPInputManager::ControlInputTracker::Set( HJTypes::ControlMode inputMode )
{
    // Allow ANYTHING!!! And don't count as a change...
    _message.InputControlMode = inputMode;
}



// ========== Private Functions ==========

XCTypes::TransmissionGear XCPInputManager::RequestedGearboxState( HJTypes::PropulsionLineLocation location )
{
    if ( IsValid( location ) )
    {
        return _gearboxRequestedStates[location];
    }
    return XCTypes::TransmissionGear::Unknown;
}

XCTypes::PercentageSingleSided XCPInputManager::RequestedEngineThrottle( HJTypes::PropulsionLineLocation location )
{
    if ( IsValid( location ) )
    {
        return _engineRequestedThrottles[location];
    }
    return XCTypes::PercentageSingleSided::Error;
}

bool XCPInputManager::DemandIsInRange()
{
    bool result = true;
    if ( _navigationControlInputTimer.IsActive() && (ControlInputType::HeadingAndVelocity == _lastReceivedDemandType) )
    {
        // We have received Navigation Control Input recently, and it's been seen MOST recently
        result = _navigationControlInput.DemandIsInRange();
    }
    else if ( _vesselInputTimer.IsActive() && (ControlInputType::ThreeAxis == _lastReceivedDemandType) )
    {
        // We have received Three-Axis Input recently, and it's been seen MOST recently
        result = _vesselThrustInput.DemandIsInRange();
    }
    else if ( _targetedInputTimer.IsActive() )
    {
        // We have received Targeted Input recently
        for ( auto& targetedInput : _perJetInput )
        {
            // NOTE that we short-circuit and don't check anything after the first failure...
            result = result && targetedInput.Item().DemandIsInRange();
        }
    }
    else
    {
        // We haven't seen ANY Input for a while...
        result = false;
    }
    return result;
}

bool XCPInputManager::TransferDemandWillBeDenied()
{
    bool result = false;
    if ( _navigationControlInputTimer.IsActive() && (ControlInputType::HeadingAndVelocity == _lastReceivedDemandType) )
    {
        // We have received Navigation Control Input recently, and it's been seen MOST recently...
        // Check that we are capable of Heading & Velocity Control Modes...
        if ( !XCPOutputManager::HeadingAndVelocityIsAvailable() )
        {
            // Cannot do H&V - Transfer will be Denied...
            result = true;
        }
        else
        {
            // Check that the JETlink side Gearbox Demand won't cause an instant drop-out from Heading & Velocity to "Holding Zero Thrust"
            // by disengaging the gearboxes.
            // Even though the Transfer won't actually get 'Denied' if the other end is demanding 'Neutral', it's not really
            // a good thing to do and we'd like to discourage it...

            // PENDING:(WLF:) Re-visit and improve this later.
            // For H&V control to work after transfer we need the gearboxes in 'Drive'. Currently we check ALL Propulsion-Lines,
            // even though some of them may not be required for Advanced Control modes.
            // NOTE that A MECS customer using H&V control on a quin-jet crew boat uses two of the five under most operating condition.
            //
            auto& systemModel = SystemModelManager::Instance().SystemModel();
            for ( uint_fast8_t i = 0; i < systemModel.PropulsionLines().Count(); i++ )
            {
                // Count a propulsion-line with no shaft-engagement control as being perpetually in 'Drive'
                if ( systemModel.PropulsionLines().Item( i ).ShaftEngagementControlIsFitted() &&
                     ( _gearboxRequestedStates[XCPAddressManager::ToLocation( i )] != XCTypes::TransmissionGear::Drive ) )
                {
                    // NOT demanding Drive - pretend that Transfer will be Denied...
                    result = true;
                }
            }
        }
    }
    return result;
}

bool XCPInputManager::DemandAtZeroSpeedIdleOrCentred()
{
    bool result = true;
    if ( _navigationControlInputTimer.IsActive() && (ControlInputType::HeadingAndVelocity == _lastReceivedDemandType) )
    {
        // We have received Navigation Control Input recently, and it's been seen MOST recently
        // NEVER considered to be 'Centred' - MUST be 'matched'
        result = false;
    }
    else if ( _vesselInputTimer.IsActive() && (ControlInputType::ThreeAxis == _lastReceivedDemandType) )
    {
        // We have received Three-Axis Input recently, and it's been seen MOST recently
        result = _vesselThrustInput.ThreeAxisDemandIsCentered();
    }
    else if ( _targetedInputTimer.IsActive() )
    {
        // We have received Targeted Input recently
        for ( auto& targetedInput : _perJetInput )
        {
            // NOTE that we short-circuit and don't check anything after the first failure...
            result = result && targetedInput.Item().TargetedDemandIsZeroSpeedIdle();
        }
    }
    else
    {
        // We haven't seen ANY Input for a while...
        result = false;
    }
    return result;
}

bool XCPInputManager::DemandMatchesFeedback( XCTypes::TransferDetail& detail )
{
    bool result = true;
    detail = XCTypes::TransferDetail::IncorrectDemands;

    if ( _navigationControlInputTimer.IsActive() && (ControlInputType::HeadingAndVelocity == _lastReceivedDemandType) )
    {
        // We have received Navigation Control Input recently, and it's been seen MOST recently
        if ( auto* padvancedController = SystemModelManager::Instance().SystemModel().FindAdvancedController( 0 );
             padvancedController == nullptr )
        {
            // No Advanced Controller - cannot match...
            detail = XCTypes::TransferDetail::Denied;
            result = false;
        }
        else
        {
            auto vesselHeading = padvancedController->Heading().Value( HJTypes::AngleDegreesShortish::Error );
            auto vesselVelocity = padvancedController->SurgeVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Error );
            result = _navigationControlInput.NavigationDemandIsMatched( vesselHeading, vesselVelocity );
            if ( result )
            {
                detail = XCTypes::TransferDetail::MatchedHeadingAndVelocity;
            }
        }
    }
    else if ( _vesselInputTimer.IsActive() && (ControlInputType::ThreeAxis == _lastReceivedDemandType) )
    {
        // We have received Three-Axis Input recently, and it's been seen MOST recently
        // Three-Axis Input CANNOT be matched to the current Feedback - always return false
        result = false;
    }
    else if ( _targetedInputTimer.IsActive() )
    {
        // We have received Targeted Input recently
        auto& systemModel = SystemModelManager::Instance().SystemModel();
        for ( const auto& iterator : systemModel.PropulsionLines() )
        {
            auto& propulsionLine = iterator.Item();
            auto index = XCPAddressManager::ToInstance( propulsionLine.BoundLocation() );
            // NOTE that we short-circuit and don't check anything after the first failure...
            result = result &&
                     _perJetInput.Item( index ).TargetedDemandIsMatched(
                                // Use 'Indication' Reverse Feedback as that is ALWAYS available - regardless of Control Mode
                                propulsionLine.IndicationReverseFeedback().Value( HJTypes::PercentageBipolarShortish::Error ),
                                // 'Control' Throttle Feedback is ALWAYS available - regardless of Control Mode - and is in % form rather than RPM
                                propulsionLine.ControlThrottleFeedback().Value( HJTypes::Signal::Error ) );
        }
        if ( result )
        {
            detail = XCTypes::TransferDetail::Matched;
        }
    }
    else
    {
        // We haven't seen ANY Input for a while...
        result = false;
    }
    return result;
}

bool XCPInputManager::AnyControlSignalLost()
{
    bool result = false;

    // NOTE that the order of these is important - we need to check the Targeted Inputs LAST as there are several messages required
    // for that and they may come in staggered in time.
    // By only checking once the other Input Timers are inactive we are aligning this check with the Transfer timing between XCIU
    // Control Sets (which only happens when the currently in-control Mode expires).
    // HOWEVER we can't use `_targetedInControl` et al. as this check needs to be independent of actually being in-control at the XCIU...

    if ( _navigationControlInputTimer.IsActive() || ( ControlInputType::HeadingAndVelocity == _lastReceivedDemandType ) )
    {
        result = _navigationControlInput.AnyControlLost();
    }
    else if ( _vesselInputTimer.IsActive() || ( ControlInputType::ThreeAxis == _lastReceivedDemandType ) )
    {
        result = _vesselThrustInput.AnyControlLost();
    }
    // Check this one LAST!
    else if ( ControlInputType::Targeted == _lastReceivedDemandType )
    {
        for ( auto& targetedInput : _perJetInput )
        {
            if ( targetedInput.Item().AnyControlLost() )
            {
                // Lost something - Fail *IF* the initial Grace Timer has expired.
                // These Demands come in several messages that may get staggered in time.
                // So we'll give the other end some grace time to get their shit together...
                result = _initialDemandGraceTimer.IsExpired();
                break;
            }
        }
    }
    else if ( ControlInputType::Standard == _lastReceivedDemandType )
    {
        result = _standardControlInput.AnyControlLost() || _throttleControlInput.AnyControlLost();
    }
    else
    {
        // Never received nuffink - Return the result of the initial grace timer
        result = _initialDemandGraceTimer.IsExpired();
    }
    return result;
}


void XCPInputManager::UpdateTransmissionDemand( uint_fast8_t instance, XCTypes::TransmissionGear requestedGear )
{
    auto location = XCPAddressManager::ToLocation( instance );
    HJTypes::GearboxState requestedState = ToGearboxState( requestedGear );

    auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( location );
    auto* pbutton = IsValid( location ) ? &( _gearboxButtons[location] ) : nullptr;

    if ( ( nullptr != ppropulsionLine ) && ( nullptr != pbutton ) )
    {
        _gearboxRequestedStates[location] = requestedGear;
        UpdateTransmissionDemand( location, requestedState );
    }
}

void XCPInputManager::UpdateTransmissionDemand( HJTypes::PropulsionLineLocation location, HJTypes::GearboxState requestedState )
{
    auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( location );
    auto* pbutton = IsValid( location ) ? &(_gearboxButtons[location]) : nullptr;

    if ( ( nullptr != ppropulsionLine ) && ( nullptr != pbutton ) )
    {
        HJTypes::GearboxState currentState = ppropulsionLine->ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown );

        bool hasChanged = false;
        pbutton->Value.DetectChange( hasChanged, requestedState );

        switch ( currentState )
        {
        case HJTypes::GearboxState::Backflush:
            if ( requestedState == HJTypes::GearboxState::Backflush )
            {
                pbutton->HoldButton( true );
            }
            else
            {
                // For ANYTHING else - Exit Backflush...
                pbutton->ReleaseButton();
                Trace::WriteLineIf( _Trace && hasChanged, "%s: Backflush => ???", __FUNCTION__ );
            }
            break;
        case HJTypes::GearboxState::Drive:
            if ( hasChanged && requestedState == HJTypes::GearboxState::Neutral )
            {
                // Trigger a change to N
                pbutton->PressButton();
                Trace::WriteLineIf( _Trace, "%s: => Neutral", __FUNCTION__ );
            }
            // For ANYTHING else - Leave as-is...
            break;
        case HJTypes::GearboxState::Neutral:
            if ( hasChanged && requestedState == HJTypes::GearboxState::Drive )
            {
                // Trigger a change to D
                pbutton->PressButton();
                Trace::WriteLineIf( _Trace, "%s: => Drive", __FUNCTION__ );
            }
            else if ( requestedState == HJTypes::GearboxState::Backflush )
            {
                // Trigger a change to B
                pbutton->HoldButton( true );
                Trace::WriteLineIf( _Trace && hasChanged, "%s: => Backflush", __FUNCTION__ );
            }
            else
            {
                // For ANYTHING else - Leave as-is...
            }
            break;
        default:
            // Gearbox is in a state we don't recognise or can't make a good decision about
            // Something went wrong :-(
            break;
        }
    }
}

void XCPInputManager::UpdateEngineDemand( uint_fast8_t instance, XCTypes::PercentageSingleSided requestedThrottle )
{
    auto location = XCPAddressManager::ToLocation( instance );
    auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( location );

    if ( nullptr != ppropulsionLine )
    {
        _engineRequestedThrottles[location] = requestedThrottle;
    }
}

uint_fast8_t XCPInputManager::ToGearboxButtonIndex( HJTypes::PropulsionLineLocation location )
{
    switch ( location )
    {
        case HJTypes::PropulsionLineLocation::PortOuter:
            return (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::PortOuterGearboxControl;
        case HJTypes::PropulsionLineLocation::PortInner:
            return (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::PortInnerGearboxControl;
        case HJTypes::PropulsionLineLocation::StarboardInner:
            return (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::StbdInnerGearboxControl;
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            return (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::StbdOuterGearboxControl;
        case HJTypes::PropulsionLineLocation::Centre:
        case HJTypes::PropulsionLineLocation::CentrePort:
        case HJTypes::PropulsionLineLocation::CentreStarboard:
        case HJTypes::PropulsionLineLocation::Unknown:
        default:
            break;
    }
    _TRACE_ASSERT_INFO_( false, "Illegal location for Fixed Gearbox Button Index");
    return 0;
}

AVX3Types::BoundButtonFunction XCPInputManager::ToGearboxButtonFunction( HJTypes::PropulsionLineLocation location )
{
    switch ( location )
    {
    case HJTypes::PropulsionLineLocation::Centre:
        return AVX3Types::BoundButtonFunction::CentreGearboxControl;
    case HJTypes::PropulsionLineLocation::CentrePort:
        return AVX3Types::BoundButtonFunction::CentrePortGearboxControl;
    case HJTypes::PropulsionLineLocation::CentreStarboard:
        return AVX3Types::BoundButtonFunction::CentreStarboardGearboxControl;
    case HJTypes::PropulsionLineLocation::PortOuter:
    case HJTypes::PropulsionLineLocation::PortInner:
    case HJTypes::PropulsionLineLocation::StarboardInner:
    case HJTypes::PropulsionLineLocation::StarboardOuter:
    case HJTypes::PropulsionLineLocation::Unknown:
    default:
        break;
    }
    _TRACE_ASSERT_INFO_( false, "Illegal location for Bound Gearbox Button Function");
    return AVX3Types::BoundButtonFunction::NoFunction;
}

void XCPInputManager::UpdateNavigationVelocityInputViaRamp( HJTypes::SignalBipolar* pstartValue, HJTypes::SignalBipolar* ptargetValue,
                                                            bool rampOn )
{
    // This is only applicable if we're receiving *Velocity* Input
    // Otherwise - don't touch nuffink!
    if ( (_navigationControlInput.InputMode() != HJTypes::ControlMode::HeadingAndVelocity) &&
         (_navigationControlInput.InputMode() != HJTypes::ControlMode::YawThrustAndVelocity) )
    {
        return;
    }

    auto currentValue = _navigationControlInput.Value( ControlInputTracker::AxisMapping::Velocity );
    if ( pstartValue == nullptr )
    {
        pstartValue = &currentValue;
    }
    if ( ptargetValue == nullptr )
    {
        ptargetValue = &currentValue;
    }

    auto newValue = _velocityRamp.Update( *pstartValue, *ptargetValue, rampOn );
    if ( !_velocityRamp.IsRamping() )
    {
        // Just in case we've started a new Ramp - kick it NOW so it goes to "Is Ramping".
        // After the first Update the Ramp hasn't actually started yet - and we want it to ALWAYS be ON when using Velocity with Acceleration Limiting...
        // Calling this immediately after Update() will effectively have NO EFFECT except to switch it to "Is Ramping".
        (void)_velocityRamp.Value();
    }
    // NOTE that this may artificially kick the Timer for this Input - which is a bit undesirable,
    // but I think we can get away with it as we fail of ANY of the Inputs expire...
    _navigationControlInput.Update( ControlInputTracker::AxisMapping::Velocity, newValue );
}
