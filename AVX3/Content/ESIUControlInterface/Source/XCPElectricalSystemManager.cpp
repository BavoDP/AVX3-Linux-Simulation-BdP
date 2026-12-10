#include "NMEA2000Types/Types.h"
#include "XCPElectricalSystemManager.h"
#include "XCPElectricalSystemModelManager.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;

void XCPElectricalSystemManager::Tick()
{
    // No action required
}

bool XCPElectricalSystemManager::ECSTimeout() const
{
    if ( !XCPElectricalSystemModelManager::Exists() )
    {
        return true;
    }

    // Will return true if ANY of the sources are expired OR invalid OR were never functional
    // This may be a bit sensitive, but is a robust way of determining functionality
    return XCPElectricalSystemModelManager::Instance().AnySourceDysfunctional();
}

HJTypes::ElectricMachineModeFlags XCPElectricalSystemManager::AvailableElectricMachineModes( HJTypes::PropulsionLineLocation location )
{
    HJTypes::ElectricMachineModeFlags flags{};

    XCPElectricalSystemModel::ElectricPropulsionLine* ppline = nullptr;
    if ( XCPElectricalSystemModelManager::Exists() )
    {
        ppline = XCPElectricalSystemModelManager::Instance().SystemModel().FindElectricPropulsionLine( location );
    }

    if ( ppline == nullptr )
    {
        flags.Add( HJTypes::ElectricMachineMode::Unknown );
        return flags;
    }

    flags.Add( HJTypes::ElectricMachineMode::Off );
    if ( ppline->ElectricModeAvailable().Value( false ) )
    {
        flags.Add( HJTypes::ElectricMachineMode::RPM );
    }
    if ( ppline->GenerationModeAvailable().Value( false ) )
    {
        flags.Add( HJTypes::ElectricMachineMode::Power );
    }
    return flags;
}

HJTypes::OperationalStatus XCPElectricalSystemManager::DCLinkStatus() const
{
    // PENDING - What should be use to determine this? For a Parallel Hybrid Danfoss system this is true whenever the battery is connected.
    // For a Series Hybrid Danfoss system, where the DC-Link can be brought up by Gensets or the battery, this checks for either the battery or the genset.
    // This affects availability of manual start/stop Electrical System Operations, otherwise it is not used in the XCP implementation.
    return HJTypes::OperationalStatus::NotFitted;
}

HJTypes::ElectricalSystemScope XCPElectricalSystemManager::Scope() const
{
    if ( !XCPElectricalSystemModelManager::Exists() )
    {
        return HJTypes::ElectricalSystemScope::Unknown;
    }
    return XCPElectricalSystemModelManager::Instance().SystemModel().Scope();
}

HJTypes::Discrete XCPElectricalSystemManager::InsulationMonitorState() const
{
    return HJTypes::Discrete::NotFitted;
}

void XCPElectricalSystemManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                          OperatingConditionSTM::State previous,
                                                                          OperatingConditionSTM::State current )
{
    // No action required
}

void XCPElectricalSystemManager::HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                                         HamJet::Types::HJTypes::ElectricMachineMode currentMode )
{
    // No action required
}
