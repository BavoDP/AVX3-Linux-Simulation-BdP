/// Class that models battery state of charge and charging state for display on the GUI
///

// Includes
#include "BatteryStatusViewModel.h"
#include "Utilities.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Timing/TimeConverters.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataUtilities/Convert.h"

// Class Implementation

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

using HamJet::RTE::Utilities::StringHelper;

namespace
{
    const char* MakeName( uint32_t index )
    {
        switch ( index )
        {
            case 0:
                return "batterystatus_0";
            case 1:
                return "batterystatus_1";
            default:
                _DEBUG_ASSERT_( false );
                return nullptr;
        }
    }

    ShoreChargingState ToViewModelType( HJTypes::ShoreChargingChargeState chargeState )
    {
        // The combination of this mapping here, and the mapping of the ViewModel type to the View in the SDUQTGUI,
        // must match exactly the implementation in the ESIU's InletLED::FromShoreChargeState
        switch ( chargeState )
        {
            case HJTypes::ShoreChargingChargeState::IdlePreCharge:
            case HJTypes::ShoreChargingChargeState::IdlePostCharge:
                return ShoreChargingState::PlugNotConnected;
            case HJTypes::ShoreChargingChargeState::SignalToConnectPlug:
                return ShoreChargingState::SignalToConnectPlug;
            case HJTypes::ShoreChargingChargeState::ConnectedWithPermissionToCharge:
                return ShoreChargingState::ConnectedWithPermissionToCharge;
            case HJTypes::ShoreChargingChargeState::LockedAndStartCharging:
            case HJTypes::ShoreChargingChargeState::LockedAndCharging:
            case HJTypes::ShoreChargingChargeState::LockedAndChargingComplete:
            case HJTypes::ShoreChargingChargeState::LockedAndStopCharging:
                return ShoreChargingState::Charging;
            case HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete:
            case HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped:
            case HJTypes::ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge:
                return ShoreChargingState::SignalToRemovePlug;
            case HJTypes::ShoreChargingChargeState::ChargingFault:
            case HJTypes::ShoreChargingChargeState::Error:
                return ShoreChargingState::ChargingFault;
                // PENDING - Charging Warning is defined in the ViewModel type but is never triggered
            case HJTypes::ShoreChargingChargeState::NotFitted:
                return ShoreChargingState::NotFitted;
                // No Default, exhaustive enum
        }
        _DEBUG_ASSERT_( false );
        return ShoreChargingState::NotFitted;
    }
}

BatteryStatusViewModel::BatteryStatusViewModel() : BatteryStatusViewModel( _Name )
{}

BatteryStatusViewModel::BatteryStatusViewModel( uint32_t index ) : BatteryStatusViewModel( MakeName( index ) )
{}

BatteryStatusViewModel::BatteryStatusViewModel( const char* pname ) :
    _isFitted( pname, "isFitted", false ),
    _chargeLevel( pname, "chargeLevel", static_cast<uint8_t>( BatteryCharge::Unknown ) ),
    _chargePercentage( pname, "chargePercentage", UINT8_MAX ),
    _dischargePower( pname, "dischargePower", INT32_MAX ),
    _batteryStatus( pname, "batteryStatus", BatteryStatus::Unknown ),
    _powerSupplyStatus( pname, "powerSupplyStatus", PowerSupplyStatus::None ),
    _shoreChargingState( pname, "shoreChargingState", ShoreChargingState::NotFitted ),
    _hasFault( pname, "hasFault", false),
    _timeToFullCharge( pname, "timeToFull", "-" )
{

}

void BatteryStatusViewModel::Refresh()
{
    _isFitted.NotifyChanged();
    _chargeLevel.NotifyChanged();
    _chargePercentage.NotifyChanged();
    _dischargePower.NotifyChanged();
    _batteryStatus.NotifyChanged();
    _powerSupplyStatus.NotifyChanged();
    _shoreChargingState.NotifyChanged();
    _hasFault.NotifyChanged();
    _timeToFullCharge.NotifyChanged();
}

bool BatteryStatusViewModel::SetBatteryIsFitted( bool isFitted )
{
    return _isFitted.SetValue( isFitted );
}

bool BatteryStatusViewModel::SetChargeLevel( HJTypes::BatteryChargeLevel value )
{
    const BatteryCharge charge = [&]()
    {
        switch ( value )
        {
        case HJTypes::BatteryChargeLevel::Full:
        case HJTypes::BatteryChargeLevel::High:
            return BatteryCharge::High;
        case HJTypes::BatteryChargeLevel::Medium:
            return BatteryCharge::Medium;
        case HJTypes::BatteryChargeLevel::Low:
        case HJTypes::BatteryChargeLevel::Flat:
            return BatteryCharge::Low;
        case HJTypes::BatteryChargeLevel::Unknown:
        default:
            return BatteryCharge::Unknown;
        }
    }();
    return _chargeLevel.SetValue( static_cast<uint8_t>( charge ) );
}

bool BatteryStatusViewModel::SetChargePercentage( HJTypes::PercentageShorter value )
{
    return _chargePercentage.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool BatteryStatusViewModel::SetDischargePower( HJTypes::PowerUltraHighBipolar value )
{
    int32_t intValue = INT32_MAX;
    if ( IsInRange( value ) )
    {
        // Divide by 1000 as the base type for power is W but we want to show kW
        // Only need kW resolution
        intValue = Divide( Convert::ToInteger<int32_t>( value ), 1000 );
    }
    return _dischargePower.SetValue( intValue );
}

bool BatteryStatusViewModel::SetTimeToFullCharge( HJTypes::TimeIntervalSuperHighShortisher value )
{
    if ( !IsInRange( value ) )
    {
        return _timeToFullCharge.SetValue( "-" );
    }
    const auto hoursMinutes = HamJet::RTE::Timing::TimeConverters::ToHoursAndMinutes( Convert::ToInteger<uint32_t>( value ) );
    int32_t result = -1;
    if ( hoursMinutes.Hours == 0 )
    {
        result = StringHelper::Format( _timeToFullChargeString, _MaxTimeStringLength, "%2d min", hoursMinutes.Minutes );
    }
    else
    {
        result = StringHelper::Format( _timeToFullChargeString, _MaxTimeStringLength, "%d hr %2d min", hoursMinutes.Hours, hoursMinutes.Minutes );
    }
    _DEBUG_ASSERT_INFO_( result > 0 && (uint32_t)result < _MaxTimeStringLength,
                         "Need to increase _MaxTimeStringLength " );
    return _timeToFullCharge.SetValue( _timeToFullChargeString );
}

bool BatteryStatusViewModel::SetBatteryStatus( BatteryStatus batteryStatus )
{
    return _batteryStatus.SetValue( batteryStatus );
}

bool BatteryStatusViewModel::SetPowerSupplyStatus( PowerSupplyStatus powerSupply )
{
    return _powerSupplyStatus.SetValue( powerSupply );
}

bool BatteryStatusViewModel::SetShoreChargingState( HJTypes::ShoreChargingChargeState chargeState )
{
    return _shoreChargingState.SetValue( ToViewModelType( chargeState ) );
}

bool BatteryStatusViewModel::SetHasFault( bool value )
{
    return _hasFault.SetValue( value );
}
