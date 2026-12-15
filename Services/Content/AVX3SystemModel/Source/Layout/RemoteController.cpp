/// Remote Vessel Control.
/// Owns Sources for Remote Controller; and is bound to a Vessel Control Unit.
/// Also serves as a bound parent for all other Remote Controller Source Owners.
///

// Includes
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteUnitMonitor.h"
#include "AVX3SystemModel/Layout/CombinedUnitMonitor.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Macros.h"
#include "AVX3SystemModel/SystemConstraints.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    RemoteNotificationLevelSources::RemoteNotificationLevelSources( AVX3PotentialSourceData& groupedSourceData ) :
        AlarmPresent( AVX3Types::DiagnosticCode::AlarmPresent, groupedSourceData ),
        WarningPresent( AVX3Types::DiagnosticCode::WarningPresent, groupedSourceData ),
        CautionPresent( AVX3Types::DiagnosticCode::CautionPresent, groupedSourceData )
    { }

    ControlModeSources::ControlModeSources( AVX3PotentialSourceData& groupedSourceData ) :
        ControlMode( AVX3Types::DiagnosticCode::ControlMode, groupedSourceData ),
        ControlAction( AVX3Types::DiagnosticCode::ControlAction, groupedSourceData )
    { }

    VesselPowerModeSources::VesselPowerModeSources( AVX3PotentialSourceData& groupedSourceData ) :
        VesselPowerMode( AVX3Types::DiagnosticCode::PowerMode, groupedSourceData ),
        InHybridAutomatic( AVX3Types::DiagnosticCode::InHybridAutomatic, groupedSourceData ),
        PowerModeSequence( AVX3Types::DiagnosticCode::None, groupedSourceData )
    { }

    RemoteAvailabilitySources::RemoteAvailabilitySources( AVX3PotentialSourceData& groupedSourceData ) :
        StationKeepingIsAvailable( AVX3Types::DiagnosticCode::StationKeepingIsAvailable, groupedSourceData ),
        VirtualAnchorIsAvailable( AVX3Types::DiagnosticCode::VirtualAnchorIsAvailable, groupedSourceData ),
        HeadingAndVelocityIsAvailable( AVX3Types::DiagnosticCode::HeadingAndVelocityIsAvailable, groupedSourceData ),
        PropulsionLinesAreAvailable( AVX3Types::DiagnosticCode::PropulsionLinesAreAvailable, groupedSourceData ),
        NightVisionModeIsAvailable( AVX3Types::DiagnosticCode::NightVisionModeIsAvailable, groupedSourceData )
    { }

    RemoteHybridAvailabilitySources::RemoteHybridAvailabilitySources( AVX3PotentialSourceData& groupedSourceData ) :
        HybridAutomaticIsAvailable( AVX3Types::DiagnosticCode::HybridAutomaticIsAvailable, groupedSourceData ),
        HybridElectricIsAvailable( AVX3Types::DiagnosticCode::HybridElectricIsAvailable, groupedSourceData ),
        HybridBoostIsAvailable( AVX3Types::DiagnosticCode::HybridBoostIsAvailable, groupedSourceData ),
        HybridDieselIsAvailable( AVX3Types::DiagnosticCode::HybridDieselIsAvailable, groupedSourceData ),
        HybridGenerationIsAvailable( AVX3Types::DiagnosticCode::HybridGenerationIsAvailable, groupedSourceData )
    { }

    RemoteElectricalSystemControlAvailabilitySources::RemoteElectricalSystemControlAvailabilitySources( AVX3PotentialSourceData& groupedSourceData ) :
        ShoreChargingStartIsAvailable( AVX3Types::DiagnosticCode::ShoreChargingStartIsAvailable, groupedSourceData ),
        ShoreChargingStopIsAvailable( AVX3Types::DiagnosticCode::ShoreChargingStopIsAvailable, groupedSourceData ),
        ElectricalSystemStopIsAvailable{
            { AVX3Types::DiagnosticCode::ElectricalSystemStopIsAvailable1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ElectricalSystemStopIsAvailable2, groupedSourceData } },
        ElectricalSystemSwitchboardStartIsAvailable{
            { AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartIsAvailable1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartIsAvailable2, groupedSourceData } },
        ElectricalSystemGensetStartIsAvailable{
            { AVX3Types::DiagnosticCode::ElectricalSystemGensetStartIsAvailable1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ElectricalSystemGensetStartIsAvailable2, groupedSourceData } },
        BeginGensetWarmUpIsAvailable{
            { AVX3Types::DiagnosticCode::BeginGensetWarmUpIsAvailable1, groupedSourceData },
            { AVX3Types::DiagnosticCode::BeginGensetWarmUpIsAvailable2, groupedSourceData } },
        CancelGensetWarmUpIsAvailable{
            { AVX3Types::DiagnosticCode::CancelGensetWarmUpIsAvailable1, groupedSourceData },
            { AVX3Types::DiagnosticCode::CancelGensetWarmUpIsAvailable2, groupedSourceData } }
    { }

    VesselStatusSources::VesselStatusSources( AVX3PotentialSourceData& groupedSourceData ) :
        RegistrationStatus( AVX3Types::DiagnosticCode::RegistrationStatus, groupedSourceData )
    {}


    RemoteController::RemoteController() :
        _controlSyncGroupData( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime ),
        _psyncCount( nullptr ),
        _premoteNotificationLevelSources( nullptr ),
        _pcontrolModeSources( nullptr ),
        _pcontrolMethod( nullptr ),
        _ptakeControlAvailable( nullptr ),
        _pcontrolTransferLocked( nullptr ),
        _pinControlSetContext( nullptr ),
        _pdpxIsAllowedFlags( nullptr ),
        _pvesselPowerModeSources( nullptr ),
        _remoteAvailabilityGroupData(),
        _premoteAvailabilitySources( nullptr ),
        _premoteHybridAvailabilitySources( nullptr ),
        _premoteElectricalSystemControlAvailabilitySources( nullptr ),
        _vesselStatusGroupData(),
        _pvesselStatusSources( nullptr ),
        _pthrustScalingFactor( nullptr ),
        _pautomaticShaftEngagementEnabled( nullptr ),
        _illuminationGroupData(),
        _pareaIlluminationLevels
        {
            nullptr, nullptr,
            nullptr, nullptr,
            nullptr, nullptr,
        },
        _vesselIndicationIsEnabled( AVX3Types::DiagnosticCode::VesselIndicationIsEnabled, _illuminationGroupData ),

        _pparentSystem( nullptr ),
        _pcontrolSetInControl( nullptr ),
        _pcontrolStationInControl( nullptr ),
        _premoteDemandController( nullptr ),
        _pautopilotController( nullptr ),
        _premoteErrorController( nullptr ),
        _premoteNotificationController( nullptr ),
        _premoteUnitMonitor( nullptr ),
        _pcombinedUnitMonitor( nullptr ),
        _pelectricalSystemController( nullptr ),
        _paggregatedElectricalSystem( nullptr )
    { }

    Source<bool>& RemoteController::AlarmPresent()
    {
        _TRACE_ASSERT_( _premoteNotificationLevelSources != nullptr );
        return _premoteNotificationLevelSources->AlarmPresent;
    }

    Source<bool>& RemoteController::WarningPresent()
    {
        _TRACE_ASSERT_( _premoteNotificationLevelSources != nullptr );
        return _premoteNotificationLevelSources->WarningPresent;
    }

    Source<bool>& RemoteController::CautionPresent()
    {
        _TRACE_ASSERT_( _premoteNotificationLevelSources != nullptr );
        return _premoteNotificationLevelSources->CautionPresent;
    }

    Source<ControlMode>& RemoteController::ControlMode()
    {
        _TRACE_ASSERT_( _pcontrolModeSources != nullptr );
        return _pcontrolModeSources->ControlMode;
    }

    Source<ControlAction>& RemoteController::ControlAction()
    {
        _TRACE_ASSERT_( _pcontrolModeSources != nullptr );
        return _pcontrolModeSources->ControlAction;
    }

    Source<ControlMethod>& RemoteController::ControlMethod()
    {
        _TRACE_ASSERT_( _pcontrolMethod != nullptr );
        return *_pcontrolMethod;
    }

    Source<bool>& RemoteController::TakeControlAvailable()
    {
        _TRACE_ASSERT_( _ptakeControlAvailable != nullptr );
        return *_ptakeControlAvailable;
    }

    Source<uint8_t>& RemoteController::DPxIsAllowedFlags() const
    {
        _TRACE_ASSERT_( _pdpxIsAllowedFlags != nullptr );
        return *_pdpxIsAllowedFlags;
    }

    Source<bool>& RemoteController::StationKeepingIsAvailable()
    {
        _TRACE_ASSERT_( _premoteAvailabilitySources != nullptr );
        return _premoteAvailabilitySources->StationKeepingIsAvailable;
    }

    Source<bool>& RemoteController::VirtualAnchorIsAvailable()
    {
        _TRACE_ASSERT_( _premoteAvailabilitySources != nullptr );
        return _premoteAvailabilitySources->VirtualAnchorIsAvailable;
    }

    Source<bool>& RemoteController::HeadingAndVelocityIsAvailable()
    {
        _TRACE_ASSERT_( _premoteAvailabilitySources != nullptr );
        return _premoteAvailabilitySources->HeadingAndVelocityIsAvailable;
    }

    Source<bool>& RemoteController::PropulsionLinesAreAvailable()
    {
        _TRACE_ASSERT_( _premoteAvailabilitySources != nullptr );
        return _premoteAvailabilitySources->PropulsionLinesAreAvailable;
    }

    Source<bool>& RemoteController::NightVisionModeIsAvailable()
    {
        _TRACE_ASSERT_( _premoteAvailabilitySources != nullptr );
        return _premoteAvailabilitySources->NightVisionModeIsAvailable;
    }

    Source<bool>& RemoteController::HybridAutomaticIsAvailable()
    {
        _TRACE_ASSERT_( _premoteHybridAvailabilitySources != nullptr );
        return _premoteHybridAvailabilitySources->HybridAutomaticIsAvailable;
    }

    Source<bool>& RemoteController::HybridElectricIsAvailable()
    {
        _TRACE_ASSERT_( _premoteHybridAvailabilitySources != nullptr );
        return _premoteHybridAvailabilitySources->HybridElectricIsAvailable;
    }

    Source<bool>& RemoteController::HybridBoostIsAvailable()
    {
        _TRACE_ASSERT_( _premoteHybridAvailabilitySources != nullptr );
        return _premoteHybridAvailabilitySources->HybridBoostIsAvailable;
    }

    Source<bool>& RemoteController::HybridDieselIsAvailable()
    {
        _TRACE_ASSERT_( _premoteHybridAvailabilitySources != nullptr );
        return _premoteHybridAvailabilitySources->HybridDieselIsAvailable;
    }

    Source<bool>& RemoteController::HybridGenerationIsAvailable()
    {
        _TRACE_ASSERT_( _premoteHybridAvailabilitySources != nullptr );
        return _premoteHybridAvailabilitySources->HybridGenerationIsAvailable;
    }

    const Source<bool>& RemoteController::ShoreChargingStartIsAvailable() const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        return _premoteElectricalSystemControlAvailabilitySources->ShoreChargingStartIsAvailable;
    }

    const Source<bool>& RemoteController::ShoreChargingStopIsAvailable() const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        return _premoteElectricalSystemControlAvailabilitySources->ShoreChargingStopIsAvailable;
    }

    const Source<bool>& RemoteController::ElectricalSystemStopIsAvailable( uint32_t index ) const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        _TRACE_ASSERT_( index < RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount );
        return _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemStopIsAvailable[index];
    }

    const Source<bool>& RemoteController::ElectricalSystemSwitchboardStartIsAvailable( uint32_t index ) const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        _TRACE_ASSERT_( index < RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount );
        return _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemSwitchboardStartIsAvailable[index];
    }

    const Source<bool>& RemoteController::ElectricalSystemGensetStartIsAvailable( uint32_t index ) const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        _TRACE_ASSERT_( index < RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount );
        return _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemGensetStartIsAvailable[index];
    }

    const Source<bool>& RemoteController::BeginGensetWarmUpIsAvailable( uint32_t index ) const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        _TRACE_ASSERT_( index < RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount );
        return _premoteElectricalSystemControlAvailabilitySources->BeginGensetWarmUpIsAvailable[index];
    }

    const Source<bool>& RemoteController::CancelGensetWarmUpIsAvailable( uint32_t index ) const
    {
        _TRACE_ASSERT_( _premoteElectricalSystemControlAvailabilitySources != nullptr );
        _TRACE_ASSERT_( index < RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount );
        return _premoteElectricalSystemControlAvailabilitySources->CancelGensetWarmUpIsAvailable[index];
    }

    Source<AVX3Types::RegistrationStatus>& RemoteController::RegistrationStatus()
    {
        _TRACE_ASSERT_( _pvesselStatusSources != nullptr );
        return _pvesselStatusSources->RegistrationStatus;
    }

    Source<bool>& RemoteController::ControlTransferLocked()
    {
        _TRACE_ASSERT_( _pcontrolTransferLocked != nullptr );
        return *_pcontrolTransferLocked;
    }

    Source<SystemModels::AVX3::ControlSetContext>& RemoteController::InControlSetContext()
    {
        _TRACE_ASSERT_( _pinControlSetContext != nullptr );
        return *_pinControlSetContext;
    }

    Source<UnityScalar>& RemoteController::ThrustScalingFactor()
    {
        _TRACE_ASSERT_( _pthrustScalingFactor != nullptr );
        return *_pthrustScalingFactor;
    }

    Source<bool>& RemoteController::AutomaticShaftEngagementEnabled() const
    {
        _TRACE_ASSERT_( _pautomaticShaftEngagementEnabled != nullptr );
        return *_pautomaticShaftEngagementEnabled;
    }

    Source<VesselPowerMode>& RemoteController::VesselPowerMode()
    {
        _TRACE_ASSERT_( _pvesselPowerModeSources != nullptr );
        return _pvesselPowerModeSources->VesselPowerMode;
    }

    Source<bool>& RemoteController::InHybridAutomatic()
    {
        _TRACE_ASSERT_( _pvesselPowerModeSources != nullptr );
        return _pvesselPowerModeSources->InHybridAutomatic;
    }

    Source<uint8_t>& RemoteController::PowerModeSequence()
    {
        _TRACE_ASSERT_( _pvesselPowerModeSources != nullptr );
        return _pvesselPowerModeSources->PowerModeSequence;
    }

    Source<HamJet::Types::HJTypes::IlluminationLevel>* RemoteController::AreaIlluminationLevel( uint_fast8_t areaIndex )
    {
        if ( areaIndex >= SystemConstraints::MaximumAreas )
        {
            return nullptr;
        }
        else
        {
            return _pareaIlluminationLevels[areaIndex];
        }
    }

    void RemoteController::AddSyncCountSource( Heap& sourceHeap )
    {
        _psyncCount = new(sourceHeap) GroupedAutoSource<uint8_t>( AVX3Types::DiagnosticCode::SyncCount, _controlSyncGroupData );
    }

    void RemoteController::AddRemoteNotificationLevelSources( Heap& sourceHeap )
    {
        _premoteNotificationLevelSources = new(sourceHeap) RemoteNotificationLevelSources( _controlSyncGroupData );
    }

    void RemoteController::AddControlModeSources( Heap& sourceHeap )
    {
        _pcontrolModeSources = new(sourceHeap) ControlModeSources( _controlSyncGroupData );
    }

    void RemoteController::AddVesselPowerModeSources( Heap& sourceHeap )
    {
        _pvesselPowerModeSources = new(sourceHeap) VesselPowerModeSources( _controlSyncGroupData );
    }

    void RemoteController::AddControlMethodSource( Heap& sourceHeap )
    {
        _pcontrolMethod = new(sourceHeap)
                                    GroupedAutoSource<HJTypes::ControlMethod>( AVX3Types::DiagnosticCode::ControlMethod, _controlSyncGroupData );
    }

    void RemoteController::AddTakeControlAvailableSource( Heap& sourceHeap )
    {
        _ptakeControlAvailable = new( sourceHeap )
                                    GroupedAutoSource<bool>( AVX3Types::DiagnosticCode::TakeControlAvailable, _controlSyncGroupData );
    }

    void RemoteController::AddDPxIsAllowedFlagsSource( Heap& sourceHeap )
    {
        _pdpxIsAllowedFlags = new( sourceHeap )
                                    // NOTE: We re-use the Source ID also provided by the PCU
                                    GroupedAutoSource<uint8_t>( AVX3Types::DiagnosticCode::DPxIsAllowedFlags, _controlSyncGroupData );
    }

    void RemoteController::AddRemoteAvailabilitySources( Heap& sourceHeap )
    {
        _premoteAvailabilitySources = new( sourceHeap ) RemoteAvailabilitySources( _remoteAvailabilityGroupData );
    }

    void RemoteController::AddRemoteHybridAvailabilitySources( Heap& sourceHeap )
    {
        _premoteHybridAvailabilitySources = new( sourceHeap ) RemoteHybridAvailabilitySources( _remoteAvailabilityGroupData );
    }

    void RemoteController::AddRemoteElectricalSystemControlAvailabilitySources( Heap& sourceHeap )
    {
        _premoteElectricalSystemControlAvailabilitySources = new( sourceHeap ) RemoteElectricalSystemControlAvailabilitySources( _remoteAvailabilityGroupData );
    }

    void RemoteController::AddVesselStatusSources( Heap& sourceHeap )
    {
        _pvesselStatusSources = new( sourceHeap ) VesselStatusSources( _vesselStatusGroupData );
    }

    void RemoteController::AddControlTransferLockedSource( Heap& sourceHeap )
    {
        _pcontrolTransferLocked = new( sourceHeap ) GroupedAutoSource<bool>( AVX3Types::DiagnosticCode::ControlTransferLocked, _controlSyncGroupData );
    }

    void RemoteController::AddInControlSetContextSource( Heap& sourceHeap )
    {
        _pinControlSetContext = new( sourceHeap )
                                    GroupedAutoSource<SystemModels::AVX3::ControlSetContext>( AVX3Types::DiagnosticCode::InControlSetContext, _controlSyncGroupData );
    }

    void RemoteController::AddThrustScalingFactorSource( Heap& sourceHeap )
    {
        _pthrustScalingFactor = new(sourceHeap) AutoSource<UnityScalar>( AVX3Types::DiagnosticCode::ThrustScalingFactor );
    }

    void RemoteController::AddAutomaticShaftEngagementEnabledSource( Heap& sourceHeap )
    {
        _pautomaticShaftEngagementEnabled = new( sourceHeap ) GroupedAutoSource<bool>( AVX3Types::DiagnosticCode::AutomaticShaftEngagementEnabled, _controlSyncGroupData );
    }

    void RemoteController::AddAreaIlluminationLevelSource( Heap& sourceHeap, uint_fast8_t areaIndex )
    {
        _pareaIlluminationLevels[areaIndex] = new(sourceHeap)
                                                GroupedAutoSource<HJTypes::IlluminationLevel>( AVX3Types::DiagnosticCode::AreaIlluminationLevel, _illuminationGroupData );
    }

    void RemoteController::AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap )
    {
        AddSyncCountSource( sourceHeap );
        AddRemoteNotificationLevelSources( sourceHeap );
        AddControlModeSources( sourceHeap );
        AddControlMethodSource( sourceHeap );
        AddVesselPowerModeSources( sourceHeap );
        AddRemoteAvailabilitySources( sourceHeap );
        AddRemoteHybridAvailabilitySources( sourceHeap );
        AddVesselStatusSources( sourceHeap );
        AddTakeControlAvailableSource( sourceHeap );
        AddControlTransferLockedSource( sourceHeap );
        AddInControlSetContextSource( sourceHeap );
        AddThrustScalingFactorSource( sourceHeap );
        for ( uint32_t i = 0; i < NUM_ELEMS( _pareaIlluminationLevels ); i++ )
        {
            AddAreaIlluminationLevelSource( sourceHeap, i );
        }
        // NOTE: This is not quite *ALL* Optional Sources - we exclude some rarely-used specialist Sources...
    }


    void RemoteController::Tick()
    {
        // Tick RemoteController sources
        if ( _psyncCount != nullptr )
        {
            SourceEvents eventFlags;
            _psyncCount->Tick( eventFlags );
        }
        if ( _premoteNotificationLevelSources != nullptr )
        {
            SourceEvents eventFlags;
            _premoteNotificationLevelSources->AlarmPresent.Tick( eventFlags );
            _premoteNotificationLevelSources->WarningPresent.Tick( eventFlags );
            _premoteNotificationLevelSources->CautionPresent.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( RemoteNotificationLevelUpdated, *this, eventFlags );
        }
        if ( _pcontrolModeSources != nullptr )
        {
            SourceEvents eventFlags;
            _pcontrolModeSources->ControlMode.Tick( eventFlags );
            _pcontrolModeSources->ControlAction.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( ControlModeAndActionUpdated, *this, eventFlags );
        }
        if ( _pcontrolMethod != nullptr )
        {
            SourceEvents eventFlags;
            _pcontrolMethod->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( ControlMethodUpdated, *this, eventFlags );
        }
        if ( _pvesselPowerModeSources != nullptr )
        {
            SourceEvents eventFlags;
            _pvesselPowerModeSources->VesselPowerMode.Tick( eventFlags );
            _pvesselPowerModeSources->InHybridAutomatic.Tick( eventFlags );
            _pvesselPowerModeSources->PowerModeSequence.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( VesselPowerModeUpdated, *this, eventFlags );
        }
        if ( _pcontrolTransferLocked != nullptr )
        {
            SourceEvents eventFlags;
            _pcontrolTransferLocked->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( ControlTransferLockedUpdated, *this, eventFlags );
        }
        if ( _pautomaticShaftEngagementEnabled != nullptr )
        {
            SourceEvents eventFlags;
            _pautomaticShaftEngagementEnabled->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( AutomaticShaftEngagementEnabledUpdated, *this, eventFlags );
        }
        if ( _pinControlSetContext != nullptr )
        {
            SourceEvents eventFlags;
            _pinControlSetContext->Tick( eventFlags );
            if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
            {
                // Update our own InControl-Pointers with this expiry
                if ( _pcontrolStationInControl != nullptr )
                {
                    _pcontrolStationInControl->SetIsInControl( false );
                    _pcontrolStationInControl = nullptr;
                }
                if ( _pcontrolSetInControl != nullptr )
                {
                    _pcontrolSetInControl->SetIsInControl( false );
                    _pcontrolSetInControl->UpdateSourceExpiryTimes( false );
                    _pcontrolSetInControl = nullptr;
                }
            }
            PullUpdatedTriggerIfRelevant<RemoteController>( InControlSetUpdated, *this, eventFlags );
        }
        if ( _ptakeControlAvailable != nullptr )
        {
            SourceEvents eventFlags;
            _ptakeControlAvailable->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( TakeControlAvailableUpdated, *this, eventFlags );
        }
        if ( _pdpxIsAllowedFlags != nullptr )
        {
            SourceEvents eventFlags;
            _pdpxIsAllowedFlags->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( DPxIsAllowedFlagsUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _controlSyncGroupData.Tick();

        if ( _pthrustScalingFactor != nullptr )
        {
            SourceEvents eventFlags;
            _pthrustScalingFactor->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( ThrustScalingFactorUpdated, *this, eventFlags );
        }

        if ( _premoteAvailabilitySources != nullptr )
        {
            SourceEvents eventFlags;
            _premoteAvailabilitySources->StationKeepingIsAvailable.Tick( eventFlags );
            _premoteAvailabilitySources->VirtualAnchorIsAvailable.Tick( eventFlags );
            _premoteAvailabilitySources->HeadingAndVelocityIsAvailable.Tick( eventFlags );
            _premoteAvailabilitySources->PropulsionLinesAreAvailable.Tick( eventFlags );
            _premoteAvailabilitySources->NightVisionModeIsAvailable.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( RemoteAvailabilityUpdated, *this, eventFlags );
        }
        if ( _premoteHybridAvailabilitySources != nullptr )
        {
            SourceEvents eventFlags;
            _premoteHybridAvailabilitySources->HybridAutomaticIsAvailable.Tick( eventFlags );
            _premoteHybridAvailabilitySources->HybridElectricIsAvailable.Tick( eventFlags );
            _premoteHybridAvailabilitySources->HybridBoostIsAvailable.Tick( eventFlags );
            _premoteHybridAvailabilitySources->HybridDieselIsAvailable.Tick( eventFlags );
            _premoteHybridAvailabilitySources->HybridGenerationIsAvailable.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( RemoteHybridAvailabilityUpdated, *this, eventFlags );
        }
        if ( _premoteElectricalSystemControlAvailabilitySources != nullptr )
        {
            SourceEvents eventFlags;
            _premoteElectricalSystemControlAvailabilitySources->ShoreChargingStartIsAvailable.Tick( eventFlags );
            _premoteElectricalSystemControlAvailabilitySources->ShoreChargingStopIsAvailable.Tick( eventFlags );
            TickArray( _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemStopIsAvailable, eventFlags );
            TickArray( _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemSwitchboardStartIsAvailable, eventFlags );
            TickArray( _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemGensetStartIsAvailable, eventFlags );
            TickArray( _premoteElectricalSystemControlAvailabilitySources->BeginGensetWarmUpIsAvailable, eventFlags );
            TickArray( _premoteElectricalSystemControlAvailabilitySources->CancelGensetWarmUpIsAvailable, eventFlags );

            PullUpdatedTriggerIfRelevant<RemoteController>( RemoteElectricalSystemControlAvailabilityUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _remoteAvailabilityGroupData.Tick();

        if ( _pvesselStatusSources != nullptr )
        {
            SourceEvents eventFlags;
            _pvesselStatusSources->RegistrationStatus.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( VesselStatusUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _vesselStatusGroupData.Tick();

        {
            SourceEvents eventFlags;
            for ( uint8_t i = 0; i < SystemConstraints::MaximumAreas; i++ )
            {
                if ( _pareaIlluminationLevels[i] != nullptr )
                {
                    _pareaIlluminationLevels[i]->Tick( eventFlags );
                }
            }
            _vesselIndicationIsEnabled.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<RemoteController>( AreaIlluminationUpdated, *this, eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _illuminationGroupData.Tick();
        }


        // Tick all Linked Source Owners
        if ( _premoteDemandController != nullptr )
        {
            _premoteDemandController->Tick();
        }
        if ( _pautopilotController != nullptr )
        {
            _pautopilotController->Tick();
        }
        if ( _premoteErrorController != nullptr )
        {
            _premoteErrorController->Tick();
        }
        if ( _premoteNotificationController != nullptr )
        {
            _premoteNotificationController->Tick();
        }
        if ( _premoteUnitMonitor != nullptr )
        {
            _premoteUnitMonitor->Tick();
        }
        if ( _pcombinedUnitMonitor != nullptr )
        {
            _pcombinedUnitMonitor->Tick();
        }
        if ( _pelectricalSystemController != nullptr )
        {
            _pelectricalSystemController->Tick();
        }
        if ( _paggregatedElectricalSystem != nullptr )
        {
            _paggregatedElectricalSystem->Tick();
        }
    }

    bool RemoteController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit RemoteController sources
        // PENDING:(WLF:) Once this design gets rolled out globally, change the ISystemFunction
        // to allow IVisitor<ISource*>&, and pass in pointers directly. The Visit() function
        // can check for nullptr IN ONE PLACE - instead of lots of places like the code below...
        bool keepHosting =
            ( _psyncCount == nullptr || visitor.Visit( *_psyncCount ) ) &&
            ( _premoteNotificationLevelSources == nullptr ||
                ( visitor.Visit( _premoteNotificationLevelSources->AlarmPresent ) &&
                  visitor.Visit( _premoteNotificationLevelSources->WarningPresent ) &&
                  visitor.Visit( _premoteNotificationLevelSources->CautionPresent ) )
            ) &&
            ( _pcontrolModeSources == nullptr ||
                ( visitor.Visit( _pcontrolModeSources->ControlMode ) &&
                  visitor.Visit( _pcontrolModeSources->ControlAction ) )
            ) &&
            ( _pcontrolMethod == nullptr || visitor.Visit( *_pcontrolMethod ) ) &&
            ( _pinControlSetContext == nullptr || visitor.Visit( *_pinControlSetContext ) ) &&
            ( _ptakeControlAvailable == nullptr || visitor.Visit( *_ptakeControlAvailable ) ) &&
            ( _pdpxIsAllowedFlags == nullptr || visitor.Visit( *_pdpxIsAllowedFlags ) ) &&
            ( _pcontrolTransferLocked == nullptr || visitor.Visit( *_pcontrolTransferLocked ) ) &&
            ( _premoteAvailabilitySources == nullptr ||
                ( visitor.Visit( _premoteAvailabilitySources->StationKeepingIsAvailable) &&
                  visitor.Visit( _premoteAvailabilitySources->VirtualAnchorIsAvailable ) &&
                  visitor.Visit( _premoteAvailabilitySources->HeadingAndVelocityIsAvailable ) &&
                  visitor.Visit( _premoteAvailabilitySources->PropulsionLinesAreAvailable ) &&
                  visitor.Visit( _premoteAvailabilitySources->NightVisionModeIsAvailable ) )
            ) &&
            ( _premoteHybridAvailabilitySources == nullptr ||
                ( visitor.Visit( _premoteHybridAvailabilitySources->HybridAutomaticIsAvailable ) &&
                  visitor.Visit( _premoteHybridAvailabilitySources->HybridElectricIsAvailable ) &&
                  visitor.Visit( _premoteHybridAvailabilitySources->HybridBoostIsAvailable ) &&
                  visitor.Visit( _premoteHybridAvailabilitySources->HybridDieselIsAvailable ) &&
                  visitor.Visit( _premoteHybridAvailabilitySources->HybridGenerationIsAvailable ) )
            ) &&
            ( _premoteElectricalSystemControlAvailabilitySources == nullptr ||
                ( visitor.Visit( _premoteElectricalSystemControlAvailabilitySources->ShoreChargingStartIsAvailable ) &&
                  visitor.Visit( _premoteElectricalSystemControlAvailabilitySources->ShoreChargingStopIsAvailable ) &&
                  HostInArray( _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemStopIsAvailable, visitor ) &&
                  HostInArray( _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemSwitchboardStartIsAvailable, visitor ) &&
                  HostInArray( _premoteElectricalSystemControlAvailabilitySources->ElectricalSystemGensetStartIsAvailable, visitor ) &&
                  HostInArray( _premoteElectricalSystemControlAvailabilitySources->BeginGensetWarmUpIsAvailable, visitor ) &&
                  HostInArray( _premoteElectricalSystemControlAvailabilitySources->CancelGensetWarmUpIsAvailable, visitor ) )
            ) &&
            ( _pvesselStatusSources == nullptr ||
            ( visitor.Visit( _pvesselStatusSources->RegistrationStatus ) )
            ) &&
            ( _pthrustScalingFactor == nullptr || visitor.Visit( *_pthrustScalingFactor ) ) &&
            ( _pautomaticShaftEngagementEnabled == nullptr || visitor.Visit( *_pautomaticShaftEngagementEnabled ) ) &&
            ( _pvesselPowerModeSources == nullptr ||
                ( visitor.Visit( _pvesselPowerModeSources->VesselPowerMode ) &&
                  visitor.Visit( _pvesselPowerModeSources->InHybridAutomatic ) &&
                  visitor.Visit( _pvesselPowerModeSources->PowerModeSequence ) ) );

        for ( uint_fast8_t i = 0; (i < SystemConstraints::MaximumAreas) && keepHosting; i++ )
        {
            if ( _pareaIlluminationLevels[i] != nullptr )
            {
                keepHosting = visitor.Visit( *_pareaIlluminationLevels[i] );
            }
        }
        keepHosting = keepHosting && visitor.Visit( _vesselIndicationIsEnabled );

        // Visit all Linked Source Owners too
        if ( keepHosting && _premoteDemandController != nullptr )
        {
            keepHosting = _premoteDemandController->Host( visitor );
        }
        if ( keepHosting && _pautopilotController != nullptr )
        {
            keepHosting =_pautopilotController->Host( visitor );
        }
        if ( keepHosting && _premoteErrorController != nullptr )
        {
            keepHosting = _premoteErrorController->Host( visitor );
        }
        if ( keepHosting && _premoteNotificationController != nullptr )
        {
            keepHosting = _premoteNotificationController->Host( visitor );
        }
        if ( keepHosting && _premoteUnitMonitor != nullptr )
        {
            keepHosting = _premoteUnitMonitor->Host( visitor );
        }
        if ( keepHosting && _pcombinedUnitMonitor != nullptr )
        {
            keepHosting = _pcombinedUnitMonitor->Host( visitor );
        }
        if ( keepHosting && _pelectricalSystemController != nullptr )
        {
            keepHosting = _pelectricalSystemController->Host( visitor );
        }
        if ( keepHosting && _paggregatedElectricalSystem != nullptr )
        {
            keepHosting = _paggregatedElectricalSystem->Host( visitor );
        }

        return keepHosting;
    }


    void RemoteController::EnableDisableControlMethodDependentSources( HJTypes::ControlMethod method )
    {
        // Not required yet - uncomment if/when needed...
        //bool enableDirectSurface = HJTypes::ControlMethod::DirectSurface == method;
        bool enableThrustVector = HJTypes::ControlMethod::ThrustVector == method;

        if ( _pthrustScalingFactor != nullptr )
        {
            _pthrustScalingFactor->SetEnabled( enableThrustVector );
        }
        if ( _premoteDemandController != nullptr )
        {
            _premoteDemandController->EnableDisableControlMethodDependentSources( method );
        }
    }

    void RemoteController::SetParentSystem( SystemModel & parentSystem )
    {
        _pparentSystem = &( parentSystem );
        parentSystem.RemoteControllers().Add( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::RemoteDemandController& remoteDemandController )
    {
        _premoteDemandController = &(remoteDemandController);
        remoteDemandController.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::AutopilotController& autopilotController )
    {
        _pautopilotController = &(autopilotController);
        autopilotController.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::RemoteErrorController& remoteErrorController )
    {
        _premoteErrorController = &(remoteErrorController);
        remoteErrorController.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::RemoteNotificationController& remoteNotificationController )
    {
        _premoteNotificationController = &(remoteNotificationController);
        remoteNotificationController.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::RemoteUnitMonitor& remoteUnitMonitor )
    {
        _premoteUnitMonitor = &( remoteUnitMonitor );
        remoteUnitMonitor.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::CombinedUnitMonitor& combinedUnitMonitor )
    {
        _pcombinedUnitMonitor = &( combinedUnitMonitor );
        combinedUnitMonitor.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::ElectricalSystemController& electricalSystemController )
    {
        _pelectricalSystemController = &( electricalSystemController );
        electricalSystemController.SetParent( *this );
    }

    void RemoteController::LinkSourceOwner( AVX3::ElectricalSystem& electricalSystem )
    {
        _paggregatedElectricalSystem = &( electricalSystem );
        electricalSystem.SetParentRemoteController( *this );
    }

    void RemoteController::UpdateControlSetInControl( const AVX3::ControlSetContext& controlSetContext )
    {
        // Find what should be in-control according to the new data
        if ( _pparentSystem != nullptr )
        {
            // Control Station
            ControlStation* pcontrolStationInControl = _pparentSystem->FindControlStation( controlSetContext.AreaIndex(),
                                                                                           controlSetContext.ControlStationIndex() );
            if ( _pcontrolStationInControl != pcontrolStationInControl )
            {
                // Out with the old:
                if ( _pcontrolStationInControl != nullptr )
                {
                    _pcontrolStationInControl->SetIsInControl( false );
                }

                // In with the new:
                _pcontrolStationInControl = pcontrolStationInControl;
                if ( _pcontrolStationInControl != nullptr )
                {
                    _pcontrolStationInControl->SetIsInControl( true, controlSetContext.OperatingPositionIndex() );
                }
            }

            // Control Set
            RemoteControlSet* pinControlSet = nullptr;
            if ( controlSetContext.Type() == HJTypes::ControlSetType::Standard )
            {
                pinControlSet = _pparentSystem->FindStandardControlSet(
                    controlSetContext.AreaIndex(),
                    controlSetContext.ControlStationIndex(),
                    controlSetContext.OperatingPositionIndex(),
                    controlSetContext.ControlSetIndex() );
            }
            else if ( controlSetContext.Type() == HJTypes::ControlSetType::ThreeAxis )
            {
                pinControlSet = _pparentSystem->FindThreeAxisControlSet(
                    controlSetContext.AreaIndex(),
                    controlSetContext.ControlStationIndex(),
                    controlSetContext.OperatingPositionIndex(),
                    controlSetContext.ControlSetIndex() );
            }
            else if ( controlSetContext.Type() == HJTypes::ControlSetType::Targeted )
            {
                pinControlSet = _pparentSystem->FindTargetedControlSet(
                    controlSetContext.AreaIndex(),
                    controlSetContext.ControlStationIndex(),
                    controlSetContext.OperatingPositionIndex() );
            }
            else if ( controlSetContext.Type() == HJTypes::ControlSetType::Navigation )
            {
                pinControlSet = _pparentSystem->FindNavigationControlSet(
                    controlSetContext.AreaIndex(),
                    controlSetContext.ControlStationIndex(),
                    controlSetContext.OperatingPositionIndex() );
            }
            else if ( controlSetContext.Type() == HJTypes::ControlSetType::None )
            {
                // No Control Set in control - do nothing
            }
            else
            {
                // PENDING: Handle other Control Set Types
                HamJet::RTE::Diagnostics::Trace::WriteLine( "%s Unhandled: HJTypes::ControlSetType:: %u", __FUNCTION__, (uint8_t)controlSetContext.Type() );
                _DEBUG_ASSERT_( false );
            }

            if ( _pcontrolSetInControl != pinControlSet )
            {
                // Out with the old:
                if ( _pcontrolSetInControl != nullptr )
                {
                    _pcontrolSetInControl->SetIsInControl( false );
                    _pcontrolSetInControl->UpdateSourceExpiryTimes( false );
                }

                // In with the new:
                _pcontrolSetInControl = pinControlSet;
                if ( _pcontrolSetInControl != nullptr )
                {
                    _pcontrolSetInControl->SetIsInControl( true );
                    _pcontrolSetInControl->UpdateSourceExpiryTimes( true );
                }
            }
        }
    }

    // Source Updaters - Update Sources by processing incoming messages

    void RemoteController::UpdateControlSyncSources( const ControlSync& message,
                                                     AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')

            // IMPORTANT: Update all of these Sources FIRST! *BEFORE* pulling any of the Triggers!
            // This so that the `SyncCountUpdated` Handlers have up-to-date access to the Control Set In-Control, AND so
            // that the `InControlSetUpdated`, `ControlTransferLockedUpdated`, `ControlModeAndActionUpdated`, and `ControlMethodUpdated` Handlers
            // all have up-to-date and consistent access to the current Control Mode; Action; Method; Control Set In-Control; and Locked State.
            // This data MUST all be consistent with itself - to EVERYONE!
            // NOTE ALSO that we're reliant on `PullUpdatedTriggerIfRelevant<>()` to filter out any non-events for unsupported Sources (that
            // haven't been 'added'). It only pulls the Trigger for Latched Sources Updated or Expired...
            SourceEvents modeAndActionEventFlags;
            SourceEvents methodEventFlags;
            SourceEvents inControlSetEventFlags;
            SourceEvents lockedEventFlags;

            // Control Mode & Action
            if ( psourceOwner->_pcontrolModeSources != nullptr )
            {
                psourceOwner->_pcontrolModeSources->ControlMode.Update( message.ControlMode, sourceNetwork, modeAndActionEventFlags );
                psourceOwner->_pcontrolModeSources->ControlAction.Update( message.ControlAction, sourceNetwork, modeAndActionEventFlags );
            }
            // Control Method
            if ( psourceOwner->_pcontrolMethod != nullptr )
            {
                psourceOwner->_pcontrolMethod->Update( message.ControlMethod, sourceNetwork, methodEventFlags );
            }
            // In-Control Set Context
            if ( psourceOwner->_pinControlSetContext != nullptr )
            {
                AVX3::ControlSetContext inControlContext( message.InControlArea,
                                                          message.InControlStation,
                                                          message.InControlOperatingPosition,
                                                          message.InControlSet,
                                                          message.InControlSetType );
                psourceOwner->_pinControlSetContext->Update( inControlContext, sourceNetwork, inControlSetEventFlags );
                // Update the In-Control Status and pointers and stuff BEFORE the 'Updated' Trigger
                if ( pullTrigger && inControlSetEventFlags.LatchedSourceUpdated )
                {
                    psourceOwner->UpdateControlSetInControl( inControlContext );
                }
            }
            // Control Transfer Locked
            if ( psourceOwner->_pcontrolTransferLocked != nullptr )
            {
                psourceOwner->_pcontrolTransferLocked->Update( message.Locked, sourceNetwork, lockedEventFlags );
            }
            // Notify users of changes, ONLY if this Vessel Control Unit is the leader
            // NOTE ALSO that we're reliant on `PullUpdatedTriggerIfRelevant<>()` to filter out any non-events for unsupported Sources (that
            // haven't been 'added'). It only pulls the Trigger for Latched Sources Updated or Expired...
            PullUpdatedTriggerIfRelevant<RemoteController>( ControlModeAndActionUpdated, *psourceOwner, modeAndActionEventFlags, pullTrigger );
            PullUpdatedTriggerIfRelevant<RemoteController>( ControlMethodUpdated, *psourceOwner, methodEventFlags, pullTrigger );
            // Manually call this one so we're not explicitly reliant on the Triggers/Handlers infrastructure
            if ( pullTrigger && methodEventFlags.LatchedSourceUpdated )
            {
                SystemModel::HandleControlMethodUpdated( *psourceOwner, methodEventFlags );
            }
            PullUpdatedTriggerIfRelevant<RemoteController>( InControlSetUpdated, *psourceOwner, inControlSetEventFlags, pullTrigger );
            PullUpdatedTriggerIfRelevant<RemoteController>( ControlTransferLockedUpdated, *psourceOwner, lockedEventFlags, pullTrigger );
            // DPx Is Allowed Flags
            if ( psourceOwner->_pdpxIsAllowedFlags != nullptr )
            {
                SourceEvents eventFlags;
                psourceOwner->_pdpxIsAllowedFlags->Update( message.DPxIsAllowedFlags, sourceNetwork, eventFlags );
                PullUpdatedTriggerIfRelevant<RemoteController>( DPxIsAllowedFlagsUpdated, *psourceOwner, eventFlags, pullTrigger );
            }

            // Power Mode
            if ( psourceOwner->_pvesselPowerModeSources != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_pvesselPowerModeSources->VesselPowerMode.Update( message.PowerMode, sourceNetwork, eventFlags );
                psourceOwner->_pvesselPowerModeSources->InHybridAutomatic.Update( message.InHybridAutomatic, sourceNetwork, eventFlags );
                psourceOwner->_pvesselPowerModeSources->PowerModeSequence.Update( message.PowerModeSequence, sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this VCU is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( VesselPowerModeUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
            // Notification Level
            if ( psourceOwner->_premoteNotificationLevelSources != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_premoteNotificationLevelSources->AlarmPresent.Update( message.AlarmPresent, sourceNetwork, eventFlags );
                psourceOwner->_premoteNotificationLevelSources->WarningPresent.Update( message.WarningPresent, sourceNetwork, eventFlags );
                psourceOwner->_premoteNotificationLevelSources->CautionPresent.Update( message.CautionPresent, sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this Vessel Control Unit is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( RemoteNotificationLevelUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
            if ( psourceOwner->_pautomaticShaftEngagementEnabled != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_pautomaticShaftEngagementEnabled->Update( message.AutomaticShaftEngagementEnabled, sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this Vessel Control Unit is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( AutomaticShaftEngagementEnabledUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
            // Take Control Button Availability: If we see Sync Count then it's available
            if ( psourceOwner->_ptakeControlAvailable != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_ptakeControlAvailable->Update( true, sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this Vessel Control Unit is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( TakeControlAvailableUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
            // Sync Count - DO THIS LAST!
            if ( psourceOwner->_psyncCount != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_psyncCount->Update( message.Count, sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this Vessel Control Unit is the leader
                if ( eventFlags.LatchedSourceUpdated && pullTrigger )
                {
                    if ( message.Count & 0x01 )
                    {
                        // Odd Sync count => trigger Input/Feedback message sends
                        FeedbackSync( *psourceOwner );
                    }
                    else
                    {
                        // Even Sync count => trigger Demand/Output message sends
                        DemandSync( *psourceOwner );
                    }
                }
            }
        }
    }

    void RemoteController::UpdateThrustScalingFactor( const VesselVectorControlCapability& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_pthrustScalingFactor != nullptr) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_pthrustScalingFactor->Update( message.ThrustScalingFactor, sourceNetwork, eventFlags );

            // Notify users of changes, ONLY if this came from the Leader
            PullUpdatedTriggerIfRelevant<RemoteController>( ThrustScalingFactorUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }

    void RemoteController::UpdateAreaIllumination( const AreaIllumination& message,
                                                   AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            for ( uint8_t areaIndex = 0; areaIndex < NUM_ELEMS( message.Levels ); areaIndex++ )
            {
                // Note this Source function MAY return 'nullptr' if 'areaIndex' is invalid
                // OR has not been added as a Source...
                if ( psourceOwner->_pareaIlluminationLevels[areaIndex] != nullptr )
                {
                    psourceOwner->_pareaIlluminationLevels[areaIndex]->Update( message.Levels[areaIndex], sourceNetwork, eventFlags );
                }
            }
            psourceOwner->_vesselIndicationIsEnabled.Update( message.VesselIndicationIsEnabled, sourceNetwork, eventFlags );

            // Notify users of changes, ONLY if this came from the Leader
            PullUpdatedTriggerIfRelevant<RemoteController>( AreaIlluminationUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }

    void RemoteController::EnableDisableLeadershipDependentSources( const LeadershipStatus& message,
                                                                    AVX3::Node* psourceNode )
    {
        // If psourceNode is nullptr, Caster::Cast() will simply return nullptr - so no need to check for it here
        auto* pvcuNode = Caster::Cast<VesselControlUnit::VCUControlNode>( psourceNode );
        auto* pccuNode = Caster::Cast<CombinedControlUnit::CCUControlNode>( psourceNode );
        if ( ((pvcuNode != nullptr) || (pccuNode != nullptr)) && (message.LeaderGroup == AVX3Types::Group::Vessel) )
        {
            // If Leader isn't Active or Stand-down, it means it is not sending any source messages
            // and we need to disable its sources so they don't count as non-functional.
            // Enabling already enabled sources, or disabling already disabled sources has no effect.
            if ( pvcuNode != nullptr )
            {
                pvcuNode->Unit().SetSourcesEnabled( (message.LeadershipState == AVX3Types::LeadershipState::Active) ||
                                                    (message.LeadershipState == AVX3Types::LeadershipState::StandDown) );
            }
            // Only ONE of these can be != nullptr...
            if ( pccuNode != nullptr )
            {
                // CCU has TWO Nodes - ONE of them might well be the Vessel Leader!!!
                auto& otherNode = pccuNode->NodeNumber() == 0 ? pccuNode->Unit().ControlNodeB() : pccuNode->Unit().ControlNodeA();
                bool otherNodeIsVesselLeader = (otherNode.LeadershipState() == AVX3Types::LeadershipState::Active) ||
                                               ( otherNode.LeadershipState() == AVX3Types::LeadershipState::StandDown );
                pccuNode->Unit().SetSourcesEnabled( (message.LeadershipState == AVX3Types::LeadershipState::Active) ||
                                                    (message.LeadershipState == AVX3Types::LeadershipState::StandDown) ||
                                                    otherNodeIsVesselLeader );
            }
        }
    }

    void RemoteController::UpdateRemoteAvailabilitySources( const RemoteAvailabilityIndication& message,
                                                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            if ( psourceOwner->_premoteAvailabilitySources != nullptr )
            {
                SourceEvents eventFlags;
                psourceOwner->_premoteAvailabilitySources->StationKeepingIsAvailable.Update( message.StationKeepingIsAvailable,
                                                                                             sourceNetwork, eventFlags );
                psourceOwner->_premoteAvailabilitySources->VirtualAnchorIsAvailable.Update( message.VirtualAnchorIsAvailable,
                                                                                            sourceNetwork, eventFlags );
                psourceOwner->_premoteAvailabilitySources->HeadingAndVelocityIsAvailable.Update( message.HeadingAndVelocityIsAvailable,
                                                                                                 sourceNetwork, eventFlags );
                psourceOwner->_premoteAvailabilitySources->PropulsionLinesAreAvailable.Update( message.PropulsionLinesAreAvailable,
                                                                                               sourceNetwork, eventFlags );
                psourceOwner->_premoteAvailabilitySources->NightVisionModeIsAvailable.Update( message.NightVisionModeIsAvailable,
                                                                                              sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this Vessel Control Unit is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( RemoteAvailabilityUpdated, *psourceOwner, eventFlags, pullTrigger );
            }

            if ( psourceOwner->_premoteHybridAvailabilitySources != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_premoteHybridAvailabilitySources->HybridAutomaticIsAvailable.Update( message.HybridAutomaticIsAvailable,
                                                                                                    sourceNetwork, eventFlags );
                psourceOwner->_premoteHybridAvailabilitySources->HybridElectricIsAvailable.Update( message.HybridElectricIsAvailable,
                                                                                                   sourceNetwork, eventFlags );
                psourceOwner->_premoteHybridAvailabilitySources->HybridBoostIsAvailable.Update( message.HybridBoostIsAvailable,
                                                                                                sourceNetwork, eventFlags );
                psourceOwner->_premoteHybridAvailabilitySources->HybridDieselIsAvailable.Update( message.HybridDieselIsAvailable,
                                                                                                 sourceNetwork, eventFlags );
                psourceOwner->_premoteHybridAvailabilitySources->HybridGenerationIsAvailable.Update( message.HybridGenerationIsAvailable,
                                                                                                     sourceNetwork, eventFlags );
                // Notify users of changes, ONLY if this VCU is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( RemoteHybridAvailabilityUpdated, *psourceOwner, eventFlags, pullTrigger );
            }

            if ( psourceOwner->_premoteElectricalSystemControlAvailabilitySources != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_premoteElectricalSystemControlAvailabilitySources->ShoreChargingStartIsAvailable.Update( message.ShoreChargingStartIsAvailable,
                                                                                                                        sourceNetwork, eventFlags );
                psourceOwner->_premoteElectricalSystemControlAvailabilitySources->ShoreChargingStopIsAvailable.Update( message.ShoreChargingStopIsAvailable,
                                                                                                                       sourceNetwork, eventFlags );
                UpdateArray( psourceOwner->_premoteElectricalSystemControlAvailabilitySources->ElectricalSystemStopIsAvailable,
                             message.ElectricalSystemStopIsAvailable, sourceNetwork, eventFlags );
                UpdateArray( psourceOwner->_premoteElectricalSystemControlAvailabilitySources->ElectricalSystemSwitchboardStartIsAvailable,
                             message.ElectricalSystemSwitchboardStartIsAvailable, sourceNetwork, eventFlags );
                UpdateArray( psourceOwner->_premoteElectricalSystemControlAvailabilitySources->ElectricalSystemGensetStartIsAvailable,
                             message.ElectricalSystemGensetStartIsAvailable, sourceNetwork, eventFlags );
                UpdateArray( psourceOwner->_premoteElectricalSystemControlAvailabilitySources->BeginGensetWarmUpIsAvailable,
                             message.BeginGensetWarmUpIsAvailable, sourceNetwork, eventFlags );
                UpdateArray( psourceOwner->_premoteElectricalSystemControlAvailabilitySources->CancelGensetWarmUpIsAvailable,
                             message.CancelGensetWarmUpIsAvailable, sourceNetwork, eventFlags );

                // Notify users of changes, ONLY if this VCU is the leader
                PullUpdatedTriggerIfRelevant<RemoteController>( RemoteElectricalSystemControlAvailabilityUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }
    }

    void RemoteController::UpdateVesselStatusSources( const VesselStatus& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_pvesselStatusSources != nullptr) )
        {
            SourceEvents eventFlags;

            psourceOwner->_pvesselStatusSources->RegistrationStatus.Update( message.RegistrationStatus, sourceNetwork, eventFlags );
            // Notify users of changes, ONLY if this came from the Leader
            PullUpdatedTriggerIfRelevant<RemoteController>( VesselStatusUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }


}
// namespace HamJet::Models::SystemModels::AVX3
