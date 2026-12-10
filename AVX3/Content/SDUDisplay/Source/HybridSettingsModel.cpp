
#include "HybridSettingsModel.h"
#include "ElectricAndHybridButtonMonitor.h"
#include "OperatingConditionManager.h"
#include "SDUDisplay.h"
#include "SDUDisplayParameters.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "SystemModelBase/SourceHelpers.h"

using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;

namespace
{
    const char* VesselPowerModeLabel( AVX3::SettingsModel::VesselPowerModeSetting setting )
    {
        switch ( setting )
        {
            // The user-facing names for Parallel Hybrid Modes are identical to the enum names:
            case AVX3::SettingsModel::VesselPowerModeSetting::Automatic:
                return "Automatic";
            case AVX3::SettingsModel::VesselPowerModeSetting::Electric:
                return "Electric";
            case AVX3::SettingsModel::VesselPowerModeSetting::Diesel:
                return "Diesel";
            case AVX3::SettingsModel::VesselPowerModeSetting::Generation:
                return "Generation";
            case AVX3::SettingsModel::VesselPowerModeSetting::Boost:
                return "Boost";
                // For Series Hybrid, the user-facing names are a little different from the internal names:
            case AVX3::SettingsModel::VesselPowerModeSetting::GensetNominal:
                // Here is where we translate Genset settings into the user-facing Mode names:
                return "Hybrid";
            case AVX3::SettingsModel::VesselPowerModeSetting::GensetMaximum:
                return "Extended";
            case AVX3::SettingsModel::VesselPowerModeSetting::Invalid:
            case AVX3::SettingsModel::VesselPowerModeSetting::Count:
            default:
                _DEBUG_ASSERT_( false );
                return "";
        }
    }

    const char* ElectricalSystemOperationSettingLabel( HJTypes::ElectricalSystemScope scope )
    {
        static_assert( SystemConstraints::MaximumElectricalSystems == 2,
                       "The below only includes Vessel and Port/Starboard configurations" );
        switch ( scope )
        {
            case HJTypes::ElectricalSystemScope::Vessel:
                return "EV Powertrain";
            case HJTypes::ElectricalSystemScope::Port:
                return "Port EV Powertrain";
            case HJTypes::ElectricalSystemScope::Starboard:
                // PENDING: Temporary to add room until we can add icons.
                // Was previously the full "Starboard".
                return "Stbd EV Powertrain";
            case HJTypes::ElectricalSystemScope::Unknown:
                return "EV Powertrain";
            // Any others are not currently expected, so just give a default:
            default:
                _DEBUG_ASSERT_( false );
                return "EV Powertrain";
        }
    }

    const char* ElectricalSystemOperationSelectionLabel( AVX3::SettingsModel::ElectricalSystemOperationSelection selection )
    {
        switch ( selection )
        {
            case AVX3::SettingsModel::ElectricalSystemOperationSelection::SwitchboardStart:
                return "Normal Start";
            case AVX3::SettingsModel::ElectricalSystemOperationSelection::GensetStart:
                return "Genset Start";
            case AVX3::SettingsModel::ElectricalSystemOperationSelection::Stop:
                return "Shutdown";
            case AVX3::SettingsModel::ElectricalSystemOperationSelection::BeginGensetWarmUp:
                return "Engine Warmup";
            case AVX3::SettingsModel::ElectricalSystemOperationSelection::CancelGensetWarmUp:
                return "Engine OFF";
            default:
                _DEBUG_ASSERT_( false );
                return "";
        }
    }

    const char* ElectricalSystemOperationStatusLabel( HJTypes::Discrete dcLinkStatus, HJTypes::Discrete gensetWarmUpStatus )
    {
        switch ( dcLinkStatus )
        {
            case HJTypes::Discrete::Off:
                return "Shutdown";
            case HJTypes::Discrete::On:
                return ( gensetWarmUpStatus == HJTypes::Discrete::On ) ? "Engine Warm." : "Running";
            case HJTypes::Discrete::Error:
            case HJTypes::Discrete::NotFitted:
            default:
                return nullptr;
        }
    }

    const char* ElectricalSystemOperationStatusLabel( AVX3Types::ElectricalSystemStartStopStatus startStopStatus, HJTypes::Discrete dcLinkStatus, HJTypes::Discrete gensetWarmUpStatus )
    {
        switch ( startStopStatus )
        {
            case AVX3Types::ElectricalSystemStartStopStatus::None:
                return ElectricalSystemOperationStatusLabel( dcLinkStatus, gensetWarmUpStatus );
            case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartInitiated:
            case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline:
            case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting:
            case AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline:
                return "Starting";
            case AVX3Types::ElectricalSystemStartStopStatus::GensetStartInitiated:
            case AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp:
            case AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad:
            case AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetOnline:
            case AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelStarting:
            case AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelOnline:
                // PENDING: Finalise SDU HMI: For now, retain the MVP HMI
                return "Genset Start";
            case AVX3Types::ElectricalSystemStartStopStatus::StopInProgress:
                return "Stopping";
            case AVX3Types::ElectricalSystemStartStopStatus::Error:
            case AVX3Types::ElectricalSystemStartStopStatus::NotFitted:
            default:
                return nullptr;
        }
    }

    const auto& StartStopStatusSource( const ElectricalSystemLookup::ElectricalSystemMap::value_type& item )
    {
        return item.Item2->StartStopStatus();
    }
    const auto& DCLinkStatusSource( const ElectricalSystemLookup::ElectricalSystemMap::value_type& item )
    {
        return item.Item2->DCLinkStatus();
    }
    const auto& GensetWarmUpStatusSource( const ElectricalSystemLookup::ElectricalSystemMap::value_type& item )
    {
        return item.Item2->GensetWarmUpStatus();
    }
}

namespace AVX3::SettingsModel
{
    VesselPowerModeSetting ToPowerModeSetting( AVX3Types::VesselPowerMode powerMode, bool inHybridAutomatic )
    {
        if ( inHybridAutomatic )
        {
            // Automatic state is indicated by RemoteController::InHybridAutomatic. The current VesselPowerMode can
            // still be one of the definitive states, though we want to display Automatic in the UI.
            return VesselPowerModeSetting::Automatic;
        }
        else
        {
            switch ( powerMode )
            {
                case AVX3Types::VesselPowerMode::Diesel:
                    return VesselPowerModeSetting::Diesel;
                case AVX3Types::VesselPowerMode::Electric:
                    return VesselPowerModeSetting::Electric;
                case AVX3Types::VesselPowerMode::Generation:
                    return VesselPowerModeSetting::Generation;
                case AVX3Types::VesselPowerMode::Boost:
                    return VesselPowerModeSetting::Boost;
                case AVX3Types::VesselPowerMode::GensetNominal:
                    return VesselPowerModeSetting::GensetNominal;
                case AVX3Types::VesselPowerMode::GensetMaximum:
                    return VesselPowerModeSetting::GensetMaximum;
                case AVX3Types::VesselPowerMode::Failsafe:
                    return VesselPowerModeSetting::Invalid;
                default:
                    // Shouldn't happen
                    _DEBUG_ASSERT_( false );
                    return VesselPowerModeSetting::Invalid;
            }
        }
    }

    VesselPowerModeSetting PowerModeFromRemoteController( RemoteController& controller )
    {
        auto vesselPowerMode = controller.VesselPowerMode().Value( AVX3Types::VesselPowerMode::Invalid );
        bool inHybridAutomatic = controller.InHybridAutomatic().Value( false );
        return ToPowerModeSetting( vesselPowerMode, inHybridAutomatic );
    }

    RemoteController* PowerModeSelectionList::_pleaderRemoteController = nullptr;

    PowerModeSelectionList::PowerModeSelectionList() :
        SelectionList( "Vessel Power Mode", false ),
        _selectedMode( VesselPowerModeSetting::Invalid ),
        _selectionTimer()
    { }

    const char* PowerModeSelectionList::Item( int32_t index ) const
    {
        const auto* pitem = _powerModes.ItemIfExists( index );
        _DEBUG_ASSERT_( pitem != nullptr );
        return ( pitem != nullptr ) ? VesselPowerModeLabel( *pitem ) : "";
    }

    void PowerModeSelectionList::Refresh()
    {
        if ( ( _pleaderRemoteController != nullptr ) &&
             ( _selectedMode == PowerModeFromRemoteController( *_pleaderRemoteController ) ) )
        {
            // Demand matches selected value, stop flashing.
            _selectionTimer.Stop();
        }
    }

    void PowerModeSelectionList::SelectItem( int32_t index )
    {
        if ( const auto* pitem = _powerModes.ItemIfExists( index );
             ( pitem != nullptr ) && ItemIsEnabled( index ) )
        {
            ElectricAndHybridButtonMonitor::PressVesselPowerModeButton( *pitem );

            _selectedMode = *pitem;
            _selectionTimer.Start( _SelectionTimeoutMilliseconds );
        }
    }

    const char* PowerModeSelectionList::Status() const
    {
        if ( _pleaderRemoteController != nullptr )
        {
            return VesselPowerModeLabel( PowerModeFromRemoteController( *_pleaderRemoteController ) );
        }
        return nullptr;
    }

    int32_t PowerModeSelectionList::CursorPositionOnEntry() const
    {
        if ( _pleaderRemoteController != nullptr )
        {
            return FindPowerModeIndex( PowerModeFromRemoteController( *_pleaderRemoteController ) );

        }
        // Preserve the existing PowerMode setting.
        return -1;
    }

    bool PowerModeSelectionList::PulseStatus() const
    {
        return _selectionTimer.IsActive();
    }

    bool PowerModeSelectionList::ItemIsEnabled( int32_t index ) const
    {
        if ( const auto* pitem = _powerModes.ItemIfExists( index );
             ( pitem != nullptr ) && ( _pleaderRemoteController != nullptr ) )
        {
            switch ( *pitem )
            {
                case VesselPowerModeSetting::Automatic:
                    return _pleaderRemoteController->HybridAutomaticIsAvailable().Value( false );
                case VesselPowerModeSetting::Electric:
                    return _pleaderRemoteController->HybridElectricIsAvailable().Value( false );
                case VesselPowerModeSetting::Diesel:
                    return _pleaderRemoteController->HybridDieselIsAvailable().Value( false );
                case VesselPowerModeSetting::Generation:
                    return _pleaderRemoteController->HybridGenerationIsAvailable().Value( false );
                case VesselPowerModeSetting::Boost:
                    return _pleaderRemoteController->HybridBoostIsAvailable().Value( false );
                case VesselPowerModeSetting::GensetNominal:
                case VesselPowerModeSetting::GensetMaximum:
                    // These are always enabled as long as we are operational, there is no Source needed to tell us this
                    return OperatingConditionManager::IsOperational();
                default:
                    return false;
            }
        }
        return false;
    }

    void PowerModeSelectionList::OnSystemModelUpdated()
    {
        // Only fit power modes if we have them
        _powerModes.Clear();

        if ( SDUDisplay::NodeRecordExists() &&
             SDUDisplay::Context().LocalOperatingPositionIsFitted &&
             ( SDUDisplay::Context().LocalOperatingPosition.Role == AVX3Types::OperatorHMIRole::Primary) &&
               Utilities::VesselPowerModeControlIsFitted( SDUDisplayParameters::PropulsionType() ) )
        {
            // Vessel power mode is only supported on Primary SDUs on vessels with Power Mode Control. This is because the Primary
            // SDU uses the soft buttons for gearbox control. Thus, they're not available for hybrid mode control. So we have
            // a power mode setting as an alternative method of controlling power mode.

            const auto propulsionType = SDUDisplayParameters::PropulsionType();
            if ( Utilities::PropulsionPowerModeControlIsFitted( propulsionType ) )
            {
                // It is not expected to see this with an External Hybrid, but if there *is* an External Hybrid,
                // with a non-Primary Hybrid SDU, then we might as well put this menu in (it does no harm, and it
                // keeps the logic simple).
                if ( SDUDisplayParameters::HybridAutomaticModeIsFitted() )
                {
                    _powerModes.Add( VesselPowerModeSetting::Automatic );
                }

                _powerModes.Add( VesselPowerModeSetting::Electric );
                _powerModes.Add( VesselPowerModeSetting::Diesel );

                if ( SDUDisplayParameters::HybridGenerationModeIsFitted() )
                {
                    _powerModes.Add( VesselPowerModeSetting::Generation );
                }
                if ( SDUDisplayParameters::HybridBoostModeIsFitted() )
                {
                    _powerModes.Add( VesselPowerModeSetting::Boost );
                }
            }
            else if ( propulsionType == HJTypes::VesselPropulsionType::SeriesHybrid )
            {
                // Here is where we translate Genset settings into the user-facing Mode names:
                _powerModes.Add( VesselPowerModeSetting::Electric );
                _powerModes.Add( VesselPowerModeSetting::GensetNominal );
                _powerModes.Add( VesselPowerModeSetting::GensetMaximum );
            }
            else
            {
                // No power modes to add
            }
        }

        IsFitted = ( _powerModes.Count() > 0 );

        ElectricAndHybridButtonMonitor::ConfigureVesselPowerModeButtons( _powerModes );
    }

    int32_t PowerModeSelectionList::FindPowerModeIndex( VesselPowerModeSetting powerMode ) const
    {
        int32_t i = 0;
        for ( const auto& mode : _powerModes )
        {
            if ( mode == powerMode )
            {
                return i;
            }
            i++;
        }
        return -1;
    }

    void PowerModeSelectionList::HandleVesselPowerModeUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
    {
        // We only get updated from the active leader
        if ( eventFlags.LatchedSourceUpdated )
        {
            // We assume that the Source Manager will only call this handler when Operational
            _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );
            _pleaderRemoteController = &remoteController;
        }
    }

    ElectricalSystemOperationSelectionList::ElectricalSystemOperationSelectionList() :
        SelectionList( ElectricalSystemOperationSettingLabel( HJTypes::ElectricalSystemScope::Unknown ), false ),
        _scope( HJTypes::ElectricalSystemScope::Unknown ),
        _startStopStatus( AVX3Types::ElectricalSystemStartStopStatus::NotFitted ),
        _dcLinkStatus( HJTypes::Discrete::NotFitted ),
        _gensetWarmUpStatus( HJTypes::Discrete::NotFitted )
    {
    }

    void ElectricalSystemOperationSelectionList::Configure( HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                                            const SelectionToBoolMap& isFitted )
    {
        _scope = scope;
        Name = ElectricalSystemOperationSettingLabel( _scope );

        _items.Clear();

        static constexpr ElectricalSystemOperationSelection allSelectionsInOrder[]
        {
            ElectricalSystemOperationSelection::SwitchboardStart,
            ElectricalSystemOperationSelection::GensetStart,
            ElectricalSystemOperationSelection::Stop,
            ElectricalSystemOperationSelection::BeginGensetWarmUp,
            ElectricalSystemOperationSelection::CancelGensetWarmUp
        };
        for ( const auto selection : allSelectionsInOrder )
        {
            if ( isFitted[selection] )
            {
                _items.Add( selection );
            }
        }

        IsFitted = ( _items.Count() > 0 );
    }

    void ElectricalSystemOperationSelectionList::UpdateAvailability( const SelectionToBoolMap& isAvailable )
    {
        _isAvailable = isAvailable;
    }

    void ElectricalSystemOperationSelectionList::Refresh()
    {
        const auto& electricalSystems = ElectricalSystemLookup::ElectricalSystems( _scope );
        _startStopStatus = FirstFunctionalValue( electricalSystems, StartStopStatusSource, AVX3Types::ElectricalSystemStartStopStatus::Error );
        _dcLinkStatus = FirstFunctionalValue( electricalSystems, DCLinkStatusSource, HJTypes::Discrete::Error );
        _gensetWarmUpStatus = FirstFunctionalValue( electricalSystems, GensetWarmUpStatusSource, HJTypes::Discrete::Error );
    }

    const char* ElectricalSystemOperationSelectionList::Item( int32_t index ) const
    {
        const auto* pitem = _items.ItemIfExists( index );
        _DEBUG_ASSERT_( pitem != nullptr );
        return ( pitem != nullptr ) ? ElectricalSystemOperationSelectionLabel( *pitem ) : "";
    }

    bool ElectricalSystemOperationSelectionList::ShowStatus() const
    {
        // Never show an empty box.
        return Status() != nullptr;
    }

    void ElectricalSystemOperationSelectionList::SelectItem( int32_t index )
    {
        if ( const auto* pitem = _items.ItemIfExists( index );
             ( pitem != nullptr ) && ItemIsEnabled( index ) )
        {
            ElectricAndHybridButtonMonitor::PressElectricalSystemButton( *pitem, _scope );
        }
    }

    const char* ElectricalSystemOperationSelectionList::Status() const
    {
        return ElectricalSystemOperationStatusLabel( _startStopStatus, _dcLinkStatus, _gensetWarmUpStatus );
    }

    bool ElectricalSystemOperationSelectionList::PulseStatus() const
    {
        return ( ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartInitiated ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::GensetStartInitiated ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetOnline ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelOnline ) ||
                 ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::StopInProgress ) ||
                 ( ( _startStopStatus == AVX3Types::ElectricalSystemStartStopStatus::None ) &&
                   ( _dcLinkStatus == HJTypes::Discrete::On ) &&
                   ( _gensetWarmUpStatus == HJTypes::Discrete::On ) ) );
    }

    bool ElectricalSystemOperationSelectionList::ItemIsEnabled( int32_t index ) const
    {
        const auto* pitem = _items.ItemIfExists( index );
        if ( pitem == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }
        return _isAvailable[*pitem];
    }
}
