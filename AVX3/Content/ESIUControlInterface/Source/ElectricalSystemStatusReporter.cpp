#include "AVX3Protocol/Protocol.h"
#include "ElectricalSystemStatusReporter.h"
#include "HJNetworkComms/NetworkService.h"
#include "ElectricalSystemDirector.h"
#include "ChargeControllerDirector.h"
#include "HJTypes/Convert.h"


using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Diagnostics;

void ElectricalSystemStatusReporter::HandleAllInternalNetworksEstablished( NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void ElectricalSystemStatusReporter::Tick()
{
    // PENDING - if Electrical System is fitted
    AVX3Protocol::ElectricalSystemStatus electricalSystemStatusMessage
    {
        ElectricalSystemDirector::Scope(),
        ChargeControllerDirector::InletStatusFlags().Value(),
        ShoreChargingChargeState::NotFitted,
        ChargeControllerDirector::Exists() ? ChargeControllerDirector::Instance().TotalChargePower() : PowerUltraHighBipolar::NotFitted,
        Discrete::NotFitted,
        Discrete::NotFitted,
        Discrete::NotFitted,
        ElectricalSystemStartStopStatus::NotFitted,
        ElectricalSystemPowerMode::Invalid,
        Discrete::NotFitted,
    };

    if ( ElectricalSystemDirector::Exists() )
    {
        const auto& electricalSystemManager = ElectricalSystemDirector::Instance();
        static auto lastPowerMode = ElectricalSystemPowerMode::Invalid;
        const auto powerMode = electricalSystemManager.ElectricalSystemPowerModeFeedback();
        if ( powerMode != lastPowerMode )
        {
            Trace::WriteLineIf( _Trace, "%s: Power Mode Feedback: %s -> %s", __FUNCTION__,
                                ToString( lastPowerMode ), ToString( powerMode ) );
            lastPowerMode = powerMode;
        }

        electricalSystemStatusMessage.DCLinkStatus = Convert::ToDiscrete( electricalSystemManager.DCLinkStatus() );
        electricalSystemStatusMessage.SwitchboardAvailability = electricalSystemManager.SwitchboardAvailability();
        electricalSystemStatusMessage.GensetAvailability = electricalSystemManager.GensetAvailability();
        electricalSystemStatusMessage.StartStopStatus = electricalSystemManager.StartStopStatus();
        electricalSystemStatusMessage.PowerMode = powerMode;
        electricalSystemStatusMessage.GensetWarmUpStatus = electricalSystemManager.GensetWarmUpStatus();
    }

    if ( ChargeControllerDirector::Exists() )
    {
        const auto& manager = ChargeControllerDirector::Instance();
        // Currently the AVX3SystemModel/Protocol only supports a single inlet per Electrical System, even though internally
        // and via XCProtocol we can support multiple (but only as to force the design to not preclude extension in future).
        // If this changes, this code (and this comment) will need to change to populate the AVX3Protocol with all the fitted inlets.
        // This same static assert is used to protect the ESIU Node App from being configured for more than 1 inlet, so by checking it
        // we can validly assume we have either 0 or 1 inlet.
        static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem == 1 );
        if ( manager.InletCount() > 0 )
        {
            electricalSystemStatusMessage.ShoreChargingState = manager.ChargeState( 0 );
        }
    }

    if ( _networkReference == NoNetwork )
    {
        return;
    }

    HamJet::Comms::Network::NetworkService::Send( &electricalSystemStatusMessage, _networkReference );
}
