#include "XCPEnergyStorageSystemManager.h"
#include "XCPElectricalSystemModelManager.h"
#include "XCPTypeConvert.h"

using namespace AVX3;
using namespace HamJet::Types;

static_assert( XCPElectricalSystemModel::MaximumEnergyStorageSystems == 1,
               "XCPEnergyStorageSystemManager only supports the ESIU interfacing to a single EnergyStorageSystem" );

HJTypes::ElectricalSystemScope XCPEnergyStorageSystemManager::Scope() const
{
    if ( XCPElectricalSystemModelManager::Exists() )
    {
        return HJTypes::ElectricalSystemScope::Unknown;
    }
    return XCPElectricalSystemModelManager::Instance().SystemModel().Scope();
}

HJTypes::Discrete AVX3::XCPEnergyStorageSystemManager::ConnectionState() const
{
    const auto* pess = XCPElectricalSystemModelManager::Exists() ?
        XCPElectricalSystemModelManager::Instance().SystemModel().EnergyStorageSystem() :
        nullptr;

    if ( pess == nullptr )
    {
        return HJTypes::Discrete::Error;
    }
    const auto status = pess->Status().Value( XCTypes::EnergyStorageSystemStatus::Unknown );
    bool isConnected = ( ( status == XCTypes::EnergyStorageSystemStatus::Discharging ) ||
                         ( status == XCTypes::EnergyStorageSystemStatus::VesselCharging ) ||
                         ( status == XCTypes::EnergyStorageSystemStatus::ShoreCharging ) );
    return isConnected ? HJTypes::Discrete::On : HJTypes::Discrete::Off;
}

HJTypes::Signal AVX3::XCPEnergyStorageSystemManager::StateOfCharge() const
{
    const auto* pess = XCPElectricalSystemModelManager::Exists() ?
        XCPElectricalSystemModelManager::Instance().SystemModel().EnergyStorageSystem() :
        nullptr;

    if ( pess == nullptr )
    {
        return HJTypes::Signal::Error;
    }
    return ToNumericNonXCType<HJTypes::Signal>( pess->StateOfCharge().Value( XCTypes::PercentageShort::Error ) );
}

HJTypes::PowerUltraHighBipolar AVX3::XCPEnergyStorageSystemManager::Power() const
{
    const auto* pess = XCPElectricalSystemModelManager::Exists() ?
        XCPElectricalSystemModelManager::Instance().SystemModel().EnergyStorageSystem() :
        nullptr;

    if ( pess == nullptr )
    {
        return HJTypes::PowerUltraHighBipolar::Error;
    }
    return ToNumericNonXCType<HJTypes::PowerUltraHighBipolar>( pess->DischargePower().Value( XCTypes::PercentageShort::Error ) );
}

HJTypes::EnergyStorageSystemStatus XCPEnergyStorageSystemManager::Status() const
{
    const auto* pess = XCPElectricalSystemModelManager::Exists() ?
        XCPElectricalSystemModelManager::Instance().SystemModel().EnergyStorageSystem() :
        nullptr;

    if ( pess == nullptr )
    {
        return HJTypes::EnergyStorageSystemStatus::Unknown;
    }
    const auto status = pess->Status().Value( XCTypes::EnergyStorageSystemStatus::Unknown );
    return ToEnergyStorageSystemStatus( status );
}

bool XCPEnergyStorageSystemManager::StatusIsDysfunctional() const
{
    return !IsInRange( Status() ) ||
        !IsInRange( Power() ) ||
        !IsInRange( StateOfCharge() );
}

bool AVX3::XCPEnergyStorageSystemManager::HasCommsToAnyBatterySystemController() const
{
    // This one is a little tricky as XC talks over CAN
    // We could use the absence of any faults on the XC CAN bus here, but that just tells us
    // the bus is OK, not that there's a BSC on it.

    // Instead, check for the functionality of any of the expected source - if any are
    // functional we must have comms to a BSC.

    const auto* pess = XCPElectricalSystemModelManager::Exists() ?
        XCPElectricalSystemModelManager::Instance().SystemModel().EnergyStorageSystem() :
        nullptr;

    if ( pess == nullptr )
    {
        return false;
    }
    return !pess->Status().IsDysfunctional() ||
           !pess->StateOfCharge().IsDysfunctional() ||
           !pess->DischargePower().IsDysfunctional();
}
