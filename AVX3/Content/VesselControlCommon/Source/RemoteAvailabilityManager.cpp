/// Manages the availability indication for all remote control set
///

// Includes
#include "RemoteAvailabilityManager.h"
#include "ControlModeManager.h"
#include "RateLimitedSender.h"
#include "VesselControlParameters.h"

#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"

#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "VesselPowerDirector.h"
#include "RemoteElectricalSystemController.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;

using HamJet::Types::AVX3Types::VesselPowerMode;
using HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup;

// Defines & Macros

// Local Data
namespace
{
    HamJet::RTE::Utilities::ChangeDetector<AVX3Protocol::RemoteAvailabilityIndication> _indicationMessage;
    RateLimitedSender _remoteAvailabilityIndicationSender;
}

// Implementation
void RemoteAvailabilityManager::SendRemoteAvailabilityIndication()
{
    // Don't send anything if not Operational and the active Leader for the Vessel
    if ( ( !OperatingConditionManager::IsOperational() ) || ( !LeadershipManager::IsLeading( Group::Vessel ) ) )
    {
        return;
    }

    const auto powerModeInputAvailability = VesselPowerDirector::InputsAvailableToOperator();

    // Guaranteed to never overflow the destination PG fields:
    static_assert( ElectricalSystemLookup::MaximumElectricalSystemCount ==
                   RemoteElectricalSystemController::MaximumElectricalSystemCount );
    static_assert( AVX3Protocol::RemoteAvailabilityIndication::ElectricalSystemStopIsAvailableCapacity ==
                   RemoteElectricalSystemController::MaximumElectricalSystemCount );
    static_assert( AVX3Protocol::RemoteAvailabilityIndication::ElectricalSystemSwitchboardStartIsAvailableCapacity ==
                   RemoteElectricalSystemController::MaximumElectricalSystemCount );
    static_assert( AVX3Protocol::RemoteAvailabilityIndication::ElectricalSystemGensetStartIsAvailableCapacity ==
                   RemoteElectricalSystemController::MaximumElectricalSystemCount );
    static_assert( AVX3Protocol::RemoteAvailabilityIndication::BeginGensetWarmUpIsAvailableCapacity ==
                   RemoteElectricalSystemController::MaximumElectricalSystemCount );
    static_assert( AVX3Protocol::RemoteAvailabilityIndication::CancelGensetWarmUpIsAvailableCapacity ==
                   RemoteElectricalSystemController::MaximumElectricalSystemCount );
    // Because of the Protocol interface being a little different to the internal representation, we need a bit of transformation here.
    // Default these fields to false, then only populate the fitted inputs.
    bool electricalSystemStopIsAvailable[RemoteElectricalSystemController::MaximumElectricalSystemCount]{};
    bool electricalSystemSwitchboardStartIsAvailable[RemoteElectricalSystemController::MaximumElectricalSystemCount]{};
    bool electricalSystemGensetStartIsAvailable[RemoteElectricalSystemController::MaximumElectricalSystemCount]{};
    bool gensetWarmUpBeginIsAvailable[RemoteElectricalSystemController::MaximumElectricalSystemCount]{};
    bool gensetWarmUpCancelIsAvailable[RemoteElectricalSystemController::MaximumElectricalSystemCount]{};
    uint32_t index = 0;
    for ( const auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        const auto [stop, switchboardStart, gensetStart] = RemoteElectricalSystemController::ElectricalSystemStartStopInputsAvailable( scope );
        electricalSystemStopIsAvailable[index] = stop;
        electricalSystemSwitchboardStartIsAvailable[index] = switchboardStart;
        electricalSystemGensetStartIsAvailable[index] = gensetStart;

        const auto [gensetWarmUpBegin, gensetWarmUpCancel] = RemoteElectricalSystemController::GensetWarmUpInputsAvailable( scope );
        gensetWarmUpBeginIsAvailable[index] = gensetWarmUpBegin;
        gensetWarmUpCancelIsAvailable[index] = gensetWarmUpCancel;
        index++;
    }

    AVX3Protocol::RemoteAvailabilityIndication indicationMessage( ControlModeManager::StationKeepingIsAvailable(),
                                                                  ControlModeManager::VirtualAnchorIsAvailable(),
                                                                  ControlModeManager::HeadingAndVelocityIsAvailable(),
                                                                  ControlModeManager::PropulsionLineCriteriaIsMet(),
                                                                  powerModeInputAvailability.Automatic,
                                                                  powerModeInputAvailability.Electric,
                                                                  powerModeInputAvailability.Boost,
                                                                  powerModeInputAvailability.Diesel,
                                                                  powerModeInputAvailability.Generation,
                                                                  DEPRECATEDVesselControlParameters::NightVisionModeIsAllowed(),
                                                                  RemoteElectricalSystemController::ShoreChargingStartButtonIsAvailable(),
                                                                  RemoteElectricalSystemController::ShoreChargingStopButtonIsAvailable(),
                                                                  electricalSystemStopIsAvailable, RemoteElectricalSystemController::MaximumElectricalSystemCount,
                                                                  electricalSystemSwitchboardStartIsAvailable, RemoteElectricalSystemController::MaximumElectricalSystemCount,
                                                                  electricalSystemGensetStartIsAvailable, RemoteElectricalSystemController::MaximumElectricalSystemCount,
                                                                  gensetWarmUpBeginIsAvailable, RemoteElectricalSystemController::MaximumElectricalSystemCount,
                                                                  gensetWarmUpCancelIsAvailable, RemoteElectricalSystemController::MaximumElectricalSystemCount );

    bool changed = false;
    _indicationMessage.DetectChange( changed, indicationMessage );
    if ( _remoteAvailabilityIndicationSender.Send( &indicationMessage, changed ) )
    {
        // PENDING: Count success
    }
    else
    {
        // PENDING: Count failure
    }
}
