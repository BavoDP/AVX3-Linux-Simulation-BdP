#include "AVX3Protocol/Protocol.h"
#include "PropulsionLineElectricalSystemController.h"
#include "LeadershipManager.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;

void PropulsionLineElectricalSystemController::HandleElectricalSystemDemandUpdated( const ElectricalSystemController& electricalSystemController,
                                                                                    const SourceEvents& eventFlags )
{
    // Only care about updates. At present, we're just re-presenting the information from the VCU to the ESIU
    // If it stops sending, we can too
    if ( eventFlags.LatchedSourceUpdated )
    {
        // Only send if we are the Leader
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
        {
            // If this is ever sent with an Expired value (ie, not gated on LatchedSourceUpdated) this should fail set rather than to 0.
            RemoteElectricalSystemDemand message
            {
                // Electrical System Reset Sequence is deprecated
                0b11,
                electricalSystemController.ShoreChargingInletLockIsAllowed().Value( false ),
                electricalSystemController.BatteryDischargeIsAllowed().Value( HJTypes::Discrete::Error ),
                electricalSystemController.GensetContributionDemand().Value( AVX3Types::GensetContributionStrategy::Error )
            };

            // PENDING - We only really want to send this on the Propulsion-Line bus, however there currently
            // isn't an easy way to do that, without hand-creating a CANFrame like PCULocalUnitIdentityReporter does.
            // However there is no harm in doing so, beyond sending a few unnecessary slow-rate PGNs.

            // Since we're just forwarding messages from the Vessel Controller, we rely on it to do change detection, so always
            // pass "true" for changed here
            _demandSender.Send( &message, true );
        }
    }
}

void PropulsionLineElectricalSystemController::HandleElectricalSystemOperationUpdated( const ElectricalSystemController& electricalSystemController,
                                                                                       const SourceEvents& eventFlags )
{
    // Only care about updates. At present, we're just re-presenting the information from the VCU to the ESIU
    // If it stops sending, we can too
    if ( eventFlags.LatchedSourceUpdated )
    {
        // Only send if we are the Leader
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
        {
            ElectricalSystemOperation message
            {
                electricalSystemController.Operation().Value( AVX3Types::ElectricalSystemOperation::None ),
                electricalSystemController.OperationComponent().Value( HJTypes::ElectricalSystemComponent::None ),
                electricalSystemController.OperationScope().Value( HJTypes::ElectricalSystemScope::Unknown ),
                electricalSystemController.OperationInstance().Value( HJTypes::InstanceLonger::None ),
                electricalSystemController.OperationSystemInstance().Value( HJTypes::SystemInstance::None ),
                electricalSystemController.OperationSubSystemInstance().Value( HJTypes::SubSystemInstance::None )
            };

            // PENDING - We only really want to send this on the Propulsion-Line bus, however there currently
            // isn't an easy way to do that, without hand-creating a CANFrame like PCULocalUnitIdentityReporter does.
            // However there is no harm in doing so, beyond sending a few unnecessary slow-rate PGNs.

            // Since we're just forwarding messages from the Vessel Controller, we rely on it to do change detection, so always
            // pass "true" for changed here
            _operationSender.Send( &message, true );
        }
    }
}
