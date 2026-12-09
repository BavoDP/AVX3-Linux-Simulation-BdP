// Includes
#include "ElectricAndHybridButtonMonitor.h"
#include "SDUDisplayParameters.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "HamRTime/Collections/Span.h"


using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Collections;

using HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup;

namespace
{
    constexpr ElectricAndHybridButtonMonitor::VesselFunction ToFunction( SettingsModel::VesselPowerModeSetting powerMode )
    {
        switch ( powerMode )
        {
            case SettingsModel::VesselPowerModeSetting::Automatic:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeAutomatic;
            case SettingsModel::VesselPowerModeSetting::Electric:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeElectric;
            case SettingsModel::VesselPowerModeSetting::Diesel:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeDiesel;
            case SettingsModel::VesselPowerModeSetting::Generation:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeGeneration;
            case SettingsModel::VesselPowerModeSetting::Boost:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeBoost;
            case SettingsModel::VesselPowerModeSetting::GensetNominal:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeGensetNominal;
            case SettingsModel::VesselPowerModeSetting::GensetMaximum:
                return ElectricAndHybridButtonMonitor::VesselFunction::VesselPowerModeGensetMaximum;
            default:
                _DEBUG_ASSERT_( false );
                return ElectricAndHybridButtonMonitor::VesselFunction::None;
        }
    }

    constexpr ElectricAndHybridButtonMonitor::ElectricalSystemFunction ToFunction( SettingsModel::ElectricalSystemOperationSelection selection )
    {
        switch ( selection )
        {
            case SettingsModel::ElectricalSystemOperationSelection::SwitchboardStart:
                return ElectricAndHybridButtonMonitor::ElectricalSystemFunction::ElectricalSystemSwitchboardStart;
            case SettingsModel::ElectricalSystemOperationSelection::GensetStart:
                return ElectricAndHybridButtonMonitor::ElectricalSystemFunction::ElectricalSystemGensetStart;
            case SettingsModel::ElectricalSystemOperationSelection::Stop:
                return ElectricAndHybridButtonMonitor::ElectricalSystemFunction::ElectricalSystemStop;
            case SettingsModel::ElectricalSystemOperationSelection::BeginGensetWarmUp:
                return ElectricAndHybridButtonMonitor::ElectricalSystemFunction::BeginGensetWarmUp;
            case SettingsModel::ElectricalSystemOperationSelection::CancelGensetWarmUp:
                return ElectricAndHybridButtonMonitor::ElectricalSystemFunction::CancelGensetWarmUp;
            case SettingsModel::ElectricalSystemOperationSelection::Count:
            default:
                return ElectricAndHybridButtonMonitor::ElectricalSystemFunction::None;
        }
    }

    void ConfigureButtonIsFitted( DiscreteVirtualButton& button, bool isFitted )
    {
        if ( isFitted )
        {
            button.ReleaseButton();
        }
        else
        {
            button.UnfitButton();
        }
    }

    bool IsFitted( const DiscreteVirtualButton& button )
    {
        return button.State() != Discrete::NotFitted;
    };

    template<typename T>
    bool AnyAreFitted( const T& buttons )
    {
        return std::any_of( buttons.begin(), buttons.end(), IsFitted );
    };

    // PENDING: Something like this is probably generically useful, even as a one-liner as a place to attach a comment.
    // To promote it to a helper function would require some further design:
    // Where should it go, what should it be called, is it better to return the end, or -1, UINT32_MAX, nullopt?
    // Should it return uint32_t or std::ptrdiff, etc.
    // For now, it does just what it needs to, local to where it's needed.
    template<typename T>
    uint32_t IndexOf( HamJet::RTE::Collections::Span<const T*> items, const T& item )
    {
        // Note: find returns the pointer, to get the index we can subtract from the beginning.
        // If not found, find returns items.end(), so the returned index will be exactly one past the end.
        // It's up to the caller to check for an in-range index.
        return std::find( items.begin(), items.end(), item ) - items.begin();
    }
}

void ElectricAndHybridButtonMonitor::HandleSystemModelUpdated()
{
    uint32_t electricalSystemCount = 0;
    for ( const auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        // Don't actually care *which* scope we have here, we only need the index
        (void)scope;
        auto& buttons = _electricalSystemButtons[electricalSystemCount++];

        ConfigureButtonIsFitted( buttons[ElectricalSystemFunction::ClearElectricalSystemFaults],
                                 SDUDisplayParameters::ElectricalSystemFaultClearingIsFitted() );

        ConfigureButtonIsFitted( buttons[ElectricalSystemFunction::ElectricalSystemSwitchboardStart],
                                 SDUDisplayParameters::ElectricalSystemSwitchboardStartIsFitted() );

        ConfigureButtonIsFitted( buttons[ElectricalSystemFunction::ElectricalSystemGensetStart],
                                 SDUDisplayParameters::ElectricalSystemGensetStartIsFitted() );

        ConfigureButtonIsFitted( buttons[ElectricalSystemFunction::ElectricalSystemStop],
                                 SDUDisplayParameters::ElectricalSystemStopIsFitted() );

        ConfigureButtonIsFitted( buttons[ElectricalSystemFunction::BeginGensetWarmUp],
                                 SDUDisplayParameters::GensetWarmUpIsFitted() );

        ConfigureButtonIsFitted( buttons[ElectricalSystemFunction::CancelGensetWarmUp],
                                 SDUDisplayParameters::GensetWarmUpIsFitted() );
    }

    // Unfit any that were not fitted by the code above:
    for ( uint32_t i = electricalSystemCount; i < _ElectricalSystemCount; i++ )
    {
        for ( auto& button : _electricalSystemButtons[i] )
        {
            button.UnfitButton();
        }
    }

    RefreshAnyButtonIsFitted();
}

void ElectricAndHybridButtonMonitor::ConfigureVesselPowerModeButtons( Span<const SettingsModel::VesselPowerModeSetting*> fittedPowerModes )
{
    // Reset all Vessel Power Mode buttons:
    for ( const auto& powerMode : SettingsModel::AllVesselPowerModes )
    {
        if ( const auto function = ToFunction( powerMode );
             _vesselButtons.Contains( function ) )
        {
            _vesselButtons[function].UnfitButton();
        }
    }

    // Now fit the ones that we're told are fitted:
    for ( const auto& powerMode : fittedPowerModes )
    {
        if ( const auto function = ToFunction( powerMode );
             _vesselButtons.Contains( function ) )
        {
            _vesselButtons[function].ReleaseButton();
        }
    }

    RefreshAnyButtonIsFitted();
}

void ElectricAndHybridButtonMonitor::ConfigureShoreChargingButtons( bool shoreChargingIsFitted )
{
    ConfigureButtonIsFitted( _vesselButtons[VesselFunction::ShoreChargingStart], shoreChargingIsFitted );
    ConfigureButtonIsFitted( _vesselButtons[VesselFunction::ShoreChargingStop], shoreChargingIsFitted );
    RefreshAnyButtonIsFitted();
}

void ElectricAndHybridButtonMonitor::PressClearElectricalSystemFaultsButton( ElectricalSystemScope scope )
{
    uint32_t index = IndexOf( ElectricalSystemLookup::ElectricalSystemScopes(), scope );
    if ( index >= _ElectricalSystemCount )
    {
        // Not found
        _DEBUG_ASSERT_( false );
        return;
    }
    _electricalSystemButtons[index][ElectricalSystemFunction::ClearElectricalSystemFaults].PressButton();
}

void ElectricAndHybridButtonMonitor::HandleShoreChargingStartPressed()
{
    _vesselButtons[VesselFunction::ShoreChargingStart].PressButton();
}

void ElectricAndHybridButtonMonitor::HandleShoreChargingStopPressed()
{
    _vesselButtons[VesselFunction::ShoreChargingStop].PressButton();
}

void ElectricAndHybridButtonMonitor::PressVesselPowerModeButton( SettingsModel::VesselPowerModeSetting powerMode )
{
    if ( const auto function = ToFunction( powerMode );
         _vesselButtons.Contains( function ) )
    {
        _vesselButtons[function].PressButton();
    }
}

void ElectricAndHybridButtonMonitor::PressElectricalSystemButton( SettingsModel::ElectricalSystemOperationSelection selection, ElectricalSystemScope scope )
{
    uint32_t index = IndexOf( ElectricalSystemLookup::ElectricalSystemScopes(), scope );
    if ( index >= _ElectricalSystemCount )
    {
        // Not found
        _DEBUG_ASSERT_( false );
        return;
    }

    if ( const auto function = ToFunction( selection );
         _electricalSystemButtons[index].Contains(function) )
    {
        _electricalSystemButtons[index][function].PressButton();
    }
}

void ElectricAndHybridButtonMonitor::Tick()
{
    // We can safely loop over all of our Electrical System Buttons to populate the PG as long as the sizes match
    static_assert( _ElectricalSystemCount == ElectricAndHybridButtonInput::ClearElectricalSystemFaultsCapacity );
    static_assert( _ElectricalSystemCount == ElectricAndHybridButtonInput::ElectricalSystemSwitchboardStartCapacity );
    static_assert( _ElectricalSystemCount == ElectricAndHybridButtonInput::ElectricalSystemGensetStartCapacity );
    static_assert( _ElectricalSystemCount == ElectricAndHybridButtonInput::ElectricalSystemStopCapacity );
    static_assert( _ElectricalSystemCount == ElectricAndHybridButtonInput::BeginGensetWarmUpCapacity );
    static_assert( _ElectricalSystemCount == ElectricAndHybridButtonInput::CancelGensetWarmUpCapacity );

    if ( _anyButtonIsFitted )
    {
        bool changed = false;
        ElectricAndHybridButtonInput _buttonInputMessage;

        for ( uint32_t i = 0; i < _ElectricalSystemCount; i++ )
        {
            _electricalSystemButtons[i][ElectricalSystemFunction::ClearElectricalSystemFaults]
                .Read( _buttonInputMessage.ClearElectricalSystemFaults[i], changed );

            _electricalSystemButtons[i][ElectricalSystemFunction::ElectricalSystemSwitchboardStart]
                .Read( _buttonInputMessage.ElectricalSystemSwitchboardStart[i], changed );

            _electricalSystemButtons[i][ElectricalSystemFunction::ElectricalSystemGensetStart]
                .Read( _buttonInputMessage.ElectricalSystemGensetStart[i], changed );

            _electricalSystemButtons[i][ElectricalSystemFunction::ElectricalSystemStop]
                .Read( _buttonInputMessage.ElectricalSystemStop[i], changed );

            _electricalSystemButtons[i][ElectricalSystemFunction::BeginGensetWarmUp]
                .Read( _buttonInputMessage.BeginGensetWarmUp[i], changed );

            _electricalSystemButtons[i][ElectricalSystemFunction::CancelGensetWarmUp]
                .Read( _buttonInputMessage.CancelGensetWarmUp[i], changed );
        }

        _vesselButtons[VesselFunction::VesselPowerModeAutomatic].Read( _buttonInputMessage.HybridAutomatic, changed );
        _vesselButtons[VesselFunction::VesselPowerModeElectric].Read( _buttonInputMessage.HybridElectric, changed );
        _vesselButtons[VesselFunction::VesselPowerModeDiesel].Read( _buttonInputMessage.HybridDiesel, changed );
        _vesselButtons[VesselFunction::VesselPowerModeGeneration].Read( _buttonInputMessage.HybridGeneration, changed );
        _vesselButtons[VesselFunction::VesselPowerModeBoost].Read( _buttonInputMessage.HybridBoost, changed );
        _vesselButtons[VesselFunction::VesselPowerModeGensetNominal].Read( _buttonInputMessage.HybridGensetNominal, changed );
        _vesselButtons[VesselFunction::VesselPowerModeGensetMaximum].Read( _buttonInputMessage.HybridGensetMaximum, changed );

        _vesselButtons[VesselFunction::ShoreChargingStart].Read( _buttonInputMessage.ShoreChargingStart, changed );
        _vesselButtons[VesselFunction::ShoreChargingStop].Read( _buttonInputMessage.ShoreChargingStop, changed );

        if ( _sender.Send( &_buttonInputMessage, changed ) )
        {
            for( auto & button : _vesselButtons )
            {
                button.RegisterSend();
            }
            for ( auto& electricalSystem : _electricalSystemButtons )
            {
                for ( auto& button : electricalSystem )
                {
                    button.RegisterSend();
                }
            }
        }
        else
        {
            // PENDING: Count failure
        }
    }
}

void ElectricAndHybridButtonMonitor::RefreshAnyButtonIsFitted()
{
    _anyButtonIsFitted = AnyAreFitted( _vesselButtons ) ||
                         std::any_of( std::begin( _electricalSystemButtons ),
                                      std::end( _electricalSystemButtons ),
                                      AnyAreFitted<ElectricalSystemButtons> );
}
