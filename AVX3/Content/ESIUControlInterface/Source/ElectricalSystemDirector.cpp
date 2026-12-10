#include "ElectricalSystemDirector.h"
#include "HJTypes/Types.h"
#include "ESIUControlInterface.h"
#include "HamRTime/Collections/Flags.h"
#include "AVX3Types/Types.h"
#include "FaultMonitor.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Collections;

using HamJet::Types::AVX3Types::ElectricalSystemControlStrategy;
using HamJet::Types::AVX3Types::ESIUControlInterfaceFaultFlagID;


void AVX3::ElectricalSystemDirector::HandleNewNodeRecordLoaded()
{
    _builder.Destroy();
    if ( ESIUControlInterface::NodeRecordExists() )
    {
        switch ( ESIUControlInterface::Configuration().ElectricalControlSystem.Interface.Type )
        {
        case ElectricalSystemInterfaceType::DanfossEditronControlSystem:
        {
            switch ( ESIUControlInterface::Configuration().ElectricalControlSystem.Control.Strategy )
            {
            case ElectricalSystemControlStrategy::ParallelHybrid:
                _builder.Emplace<DanfossParallelElectricalSystemManager>();
                break;
            case ElectricalSystemControlStrategy::SeriesHybrid:
                _builder.Emplace<DanfossSeriesElectricalSystemManager>();
                break;
            case ElectricalSystemControlStrategy::ElectricMachineOnly:
                _builder.Emplace<DanfossElectricMachineOnlyElectricalSystemManager>();
                break;
            default:
                // Leave un-built
                // Node record checks should have indicated an invalid node record
                break;
            }
            break;
        }
        case ElectricalSystemInterfaceType::XCP:
        case ElectricalSystemInterfaceType::XCPFlagBased:
            _builder.Emplace<XCPElectricalSystemManager>();
            break;
        case ElectricalSystemInterfaceType::HJECS:
            _builder.Emplace<HJECSElectricalSystemManager>();
            break;
        default:
            // Leave un-built
            // Node record checks should have indicated an invalid node record
            break;
        }
    }
}

bool ElectricalSystemDirector::ExternalCommunicationsLost()
{
    // This is the same check as the PropulsionLineErrorControllerData uses for
    // PropulsionLineErrorID::ElectricMachineControlComms, just implemented locally.
    // We don't want to wait for a PropulsionController to tell us something we already know.
    constexpr Flags ecsCommsFaults(
        {
            ESIUControlInterfaceFaultFlagID::ECSDataConnection,
            ESIUControlInterfaceFaultFlagID::ECSModbusConnection,
            ESIUControlInterfaceFaultFlagID::ECSEthernetCommunication,
            ESIUControlInterfaceFaultFlagID::ECSModbusCommunication,
            ESIUControlInterfaceFaultFlagID::ECSTimeout,
        } );
    return FaultMonitor::Faults()
        .Cast<ESIUControlInterfaceFaultFlagID>()
        .ContainsAny( ecsCommsFaults );
}

void ElectricalSystemDirector::Tick()
{
    if ( Exists() )
    {
        Instance().Tick();
    }
}

void ElectricalSystemDirector::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                        OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( Exists() )
    {
        Instance().HandleOperatingConditionSTMStateChanged( psignallingSTM, previous, current );
    }
}

void ElectricalSystemDirector::HandleElectricMachineModeOutputUpdated( PropulsionLineLocation location, ElectricMachineMode currentMode )
{
    if ( Exists() )
    {
        Instance().HandleElectricMachineModeOutputUpdated( location, currentMode );
    }
}

void ElectricalSystemDirector::HandleElectricalSystemDemandUpdated( ElectricalSystemController& electricalSystemController,
                                                                    const SourceEvents& eventFlags )
{
    if ( Exists() )
    {
        Instance().HandleElectricalSystemDemandUpdated( electricalSystemController, eventFlags );
    }
}

