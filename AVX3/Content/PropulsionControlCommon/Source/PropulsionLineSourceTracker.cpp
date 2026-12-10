/// Propulsion-Line Source Tracker
///
/// Static class to report source dysfunctionality
///

// Includes
#include "PropulsionLineSourceTracker.h"
#include "PropulsionControlParameters.h"
#include "Context.h"

#include "MembershipManager.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

void PropulsionLineSourceTracker::HandleJetControlSteeringFeedbackUpdated( SystemModels::AVX3::JetSteering& owner,
                                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    // OutOfRangeHigh/OutOfRangeLow Feedback will result in the Source being Dysfunctional because they are invalid.
    // A Feedback of 'Not Fitted' is *NOT* considered as Dysfunctional...
    _steeringFeedbackIsDysfunctional = ( owner.LinearSteeringFeedback().IsDysfunctional() );
}

void PropulsionLineSourceTracker::HandleJetControlReverseFeedbackUpdated( SystemModels::AVX3::JetReverse& owner,
                                                                          const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    // OutOfRangeHigh/OutOfRangeLow Feedback will result in the Source being Dysfunctional because they are invalid.
    // A Feedback of 'Not Fitted' is *NOT* considered as Dysfunctional...
    _reverseFeedbackIsDysfunctional = ( owner.LinearReverseFeedback().IsDysfunctional() );
}

void PropulsionLineSourceTracker::HandleElectricMachineFeedbackUpdated( SystemModels::AVX3::ElectricMachineInterface& owner,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    // Feedback may go OutOfRangeHigh/OutOfRangeLow without the Source being Dysfunctional, but that is handled via the
    // ElectricMachine[RPM/Power/Torque]Unknown Electrical System Errors.
    _electricMachineFeedbackIsDysfunctional = ( owner.ModeFeedback().IsDysfunctional() ||
                                                owner.OffModeIsAvailable().IsDysfunctional() ||
                                                owner.RPMModeIsAvailable().IsDysfunctional() ||
                                                owner.PowerModeIsAvailable().IsDysfunctional() ||
                                                owner.TorqueModeIsAvailable().IsDysfunctional() ||
                                                owner.RPMFeedback().IsDysfunctional() ||
                                                owner.PowerFeedback().IsDysfunctional() ||
                                                owner.TorqueFeedback().IsDysfunctional() );
}

void PropulsionLineSourceTracker::HandleRemoteDemandUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                             const SystemModels::AVX3::SourceEvents& eventFlags )
{
    PropulsionLineLocation localLocation = Context::PropulsionLineLocation();
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteDemandController.BoundUnit() ) )
    {
        _remoteSteeringDemandIsDysfunctional = remoteDemandController.RemoteSteeringDemand( localLocation ).IsDysfunctional();
        _remoteReverseDemandIsDysfunctional = remoteDemandController.RemoteReverseDemand( localLocation ).IsDysfunctional();
        _remoteThrottleDemandIsDysfunctional = remoteDemandController.RemoteThrottleDemand( localLocation ).IsDysfunctional();

        _remoteVectorDemandIsDysfunctional = remoteDemandController.RemoteXDemand( localLocation ).IsDysfunctional() ||
                                             remoteDemandController.RemoteYDemand( localLocation ).IsDysfunctional();

        _remoteGearboxDemandIsDysfunctional = remoteDemandController.RemoteGearboxDemand( localLocation ).IsDysfunctional();
    }
}

void PropulsionLineSourceTracker::HandleExtendedDigitalInputUpdated( SystemModels::AVX3::IOExpander& owner,
                                                                     const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }
    // If we don't have IOExpander fitted, we won't reach this point and dysfunctional is default to false.

    _extendedDigitalInputIsDysfunctional = false;
    for ( uint_fast8_t i = 0; ( i < SystemModels::AVX3::IOExpander::NumOfDigitalInputs ) && !_extendedDigitalInputIsDysfunctional; i++ )
    {
        // An Input of 'Not Fitted' is *NOT* considered as Dysfunctional...
        _extendedDigitalInputIsDysfunctional = _extendedDigitalInputIsDysfunctional || owner.DigitalInputIsActive( i ).IsDysfunctional();
    }
}

void PropulsionLineSourceTracker::HandleExtendedAnalogInputUpdated( SystemModels::AVX3::IOExpander& owner,
                                                                    const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
        ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }
    // If we don't have IOExpander fitted, we won't reach this point and dysfunctional is default to false.

    _extendedAnalogInputIsDysfunctional = false;
    for ( uint_fast8_t i = 0; ( i < SystemModels::AVX3::IOExpander::NumOfAnalogInputs ) && !_extendedAnalogInputIsDysfunctional; i++ )
    {
        // OutOfRangeHigh/OutOfRangeLow Input will result in the Source being Dysfunctional because they are invalid.
        // An Input of 'Not Fitted' is *NOT* considered as Dysfunctional...
        _extendedAnalogInputIsDysfunctional = _extendedAnalogInputIsDysfunctional || owner.AnalogInput( i ).IsDysfunctional();
    }
}


void PropulsionLineSourceTracker::HandleDirectPropulsionControlDemandUpdated( SystemModels::AVX3::DirectPropulsionController& owner,
                                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }
    // If we don't have DP fitted, we won't reach this point and "Is Dysfunctional" flags default to false.

    // We use the Priority enum to map to our index P1 = 0, P2 = 1, etc.
    const uint_fast8_t index = static_cast<uint8_t>( owner.ControlPriority );
    if ( index >= _MaximumDPs )
    {
        return;
    }
    // OutOfRangeHigh/OutOfRangeLow Input will result in the Source being Dysfunctional because they are invalid.
    // An Input of 'Not Fitted' is *NOT* considered as Dysfunctional...
    _dpxDemandIsDysfunctional[index] = owner.AzimuthDemand().IsDysfunctional() ||
                                       owner.MagnitudeDemand().IsDysfunctional();
}
