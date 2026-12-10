#include "AVX3Protocol/Protocol.h"
#include "EnergyStorageSystemStatusReporter.h"
#include "HJNetworkComms/NetworkService.h"
#include "EnergyStorageSystemDirector.h"
#include "ElectricalSystemDirector.h"
#include "BatteryStateOfCharge.h"
#include "ESIUControlInterfaceParameters.h"
#include "HJDataUtilities/Convert.h"


using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;

namespace
{
    AVX3::BatteryStateOfCharge _batterySoC{ };
}

void EnergyStorageSystemStatusReporter::HandleAllInternalNetworksEstablished( NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void EnergyStorageSystemStatusReporter::HandleNewParametersLoaded()
{
    _batterySoC.Init( ESIUControlInterfaceParameters::BatteryDeadFlatIfBelowReportedSOC(),
                      ESIUControlInterfaceParameters::BatteryFlatIfBelowReportedSOC(),
                      ESIUControlInterfaceParameters::BatteryFullIfBelowReportedSOC(),
                      ESIUControlInterfaceParameters::BatteryLowIfBelowUserSOC(),
                      ESIUControlInterfaceParameters::BatteryMediumIfBelowUserSOC() );
}

void EnergyStorageSystemStatusReporter::Tick()
{
    // PENDING - if energy storage system is fitted
    auto essMessage = AVX3Protocol::EnergyStorageSystemStatus
    {
        PercentageShorter::Unknown,
        PowerUltraHighBipolar::NotFitted,
        ElectricalSystemScope::Unknown,
        EnergyStorageSystemStatus::NotFitted,
        TimeIntervalSuperHighShortish::Error,
        TimeIntervalSuperHighShortish::Error,
        BatteryChargeLevel::Unknown,
        false
    };

    if ( EnergyStorageSystemDirector::Exists() )
    {
        auto& essManager = EnergyStorageSystemDirector::Instance();
        auto scope = essManager.Scope();
        auto stateOfCharge = essManager.StateOfCharge();

        essMessage.Scope = scope;
        essMessage.Status = essManager.Status();
        essMessage.StateOfCharge = Convert::TypeTo<PercentageShorter>( stateOfCharge );
        essMessage.DischargePower = essManager.Power();
        essMessage.TimeRemainingAtCurrentDischargePower = essManager.TimeRemainingAtCurrentDischargePower();
        essMessage.TimeToFullCharge = Convert::TypeToWithOutOfRange<TimeIntervalSuperHighShortisher>( essManager.TimeToFullCharge() );
        essMessage.ChargeLevel = _batterySoC.StateOfChargeToLevel( stateOfCharge );
        essMessage.HasFault = essManager.EnergyStorageSystemHasFault();
    }

    if (ElectricalSystemDirector::Exists() )
    {
        const auto& electricalSystemManager = ElectricalSystemDirector::Instance();

        essMessage.HasFault = essMessage.HasFault || electricalSystemManager.EnergyStorageSystemHasFault();
    }

    if ( _networkReference == NoNetwork )
    {
        return;
    }

    HamJet::Comms::Network::NetworkService::Send( &essMessage, _networkReference );
}
