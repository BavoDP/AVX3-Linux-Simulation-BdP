/// The User HMI attached to an Operating Position in the System Model - Bound to a SDU.
/// Owns Sources for Gearbox, Alarm, and Illumination Control.
///
/// Separated from the Operating Position so that only those that care about the HMI need to
/// support the Sources for it. Anything that just wants the Operating Position as a holder for
/// Control Sets doesn't need to include these Sources.
///

// Includes
#include "AVX3SystemModel/Layout/Area/OperatorHMI.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Macros.h"
#include "HJTypes/Convert.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Models::System;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    // Optional Source Groups

    ParallelHybridConsoleInputSources::ParallelHybridConsoleInputSources( AVX3PotentialSourceData& groupedSourceData ) :
        AutomaticInput( AVX3Types::DiagnosticCode::HybridAutomaticInput, groupedSourceData ),
        ElectricInput( AVX3Types::DiagnosticCode::HybridElectricInput, groupedSourceData ),
        BoostInput( AVX3Types::DiagnosticCode::HybridBoostInput, groupedSourceData ),
        DieselInput( AVX3Types::DiagnosticCode::HybridDieselInput, groupedSourceData ),
        GenerationInput( AVX3Types::DiagnosticCode::HybridGenerationInput, groupedSourceData )
    {}

    ParallelHybridInputSources::ParallelHybridInputSources( AVX3PotentialSourceData& groupedSourceData ) :
        // Note: the same Diagnostic Codes. If an OperatorHMI Source is non-functional,
        // you can't tell whether it's a physical "Console" input or a virtual button from the Diagnostic.
        AutomaticInput( AVX3Types::DiagnosticCode::HybridAutomaticInput, groupedSourceData ),
        ElectricInput( AVX3Types::DiagnosticCode::HybridElectricInput, groupedSourceData ),
        BoostInput( AVX3Types::DiagnosticCode::HybridBoostInput, groupedSourceData ),
        DieselInput( AVX3Types::DiagnosticCode::HybridDieselInput, groupedSourceData ),
        GenerationInput( AVX3Types::DiagnosticCode::HybridGenerationInput, groupedSourceData )
    {
    }

    SeriesHybridInputSources::SeriesHybridInputSources( AVX3PotentialSourceData& groupedSourceData ) :
        ElectricInput( AVX3Types::DiagnosticCode::HybridElectricInput, groupedSourceData ),
        GensetNominalInput( AVX3Types::DiagnosticCode::SeriesHybridGensetNominalInput, groupedSourceData ),
        GensetMaximumInput( AVX3Types::DiagnosticCode::SeriesHybridGensetMaximumInput, groupedSourceData ),
        DieselInput( AVX3Types::DiagnosticCode::HybridDieselInput, groupedSourceData )
    {
    }

    ElectricalSystemControlInputSources::ElectricalSystemControlInputSources( AVX3PotentialSourceData& groupedSourceData ) :
        ClearElectricalSystemFaultsInput{
            { AVX3Types::DiagnosticCode::ClearElectricalSystemFaultsInput1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ClearElectricalSystemFaultsInput2, groupedSourceData } },
        ShoreChargingStartInput{ AVX3Types::DiagnosticCode::ShoreChargingStartInput, groupedSourceData },
        ShoreChargingStopInput{ AVX3Types::DiagnosticCode::ShoreChargingStopInput, groupedSourceData },
        ElectricalSystemStopInput{
            { AVX3Types::DiagnosticCode::ElectricalSystemStopInput1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ElectricalSystemStopInput2, groupedSourceData } },
        ElectricalSystemSwitchboardStartInput{
            { AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartInput1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ElectricalSystemSwitchboardStartInput2, groupedSourceData } },
        ElectricalSystemGensetStartInput{
            { AVX3Types::DiagnosticCode::ElectricalSystemGensetStartInput1, groupedSourceData },
            { AVX3Types::DiagnosticCode::ElectricalSystemGensetStartInput2, groupedSourceData } },
        BeginGensetWarmUpInput{
            { AVX3Types::DiagnosticCode::BeginGensetWarmUpInput1, groupedSourceData },
            { AVX3Types::DiagnosticCode::BeginGensetWarmUpInput2, groupedSourceData } },
        CancelGensetWarmUpInput{
            { AVX3Types::DiagnosticCode::CancelGensetWarmUpInput1, groupedSourceData },
            { AVX3Types::DiagnosticCode::CancelGensetWarmUpInput2, groupedSourceData } }
    {
    }

    AlarmResetSources::AlarmResetSources( AVX3PotentialSourceData& groupedSourceData ) :
        ID{ AVX3Types::DiagnosticCode::None, groupedSourceData },
        SubCode{ AVX3Types::DiagnosticCode::None, groupedSourceData }
    {
    }

    StationOverrideSources::StationOverrideSources( AVX3PotentialSourceData& groupedSourceData ) :
        IdleAdjustmentOverride( AVX3Types::DiagnosticCode::IdleAdjustmentOverride, groupedSourceData ),
        AutopilotIsAllowedOverride( AVX3Types::DiagnosticCode::AutopilotIsAllowedOverride, groupedSourceData )
    { }

    RemoteBackupInputSources::RemoteBackupInputSources( AVX3PotentialSourceData& groupedSourceData ) :
        OnOffPort( AVX3Types::DiagnosticCode::RemoteBackupOnOffPort, groupedSourceData ),
        OnOffStarboard( AVX3Types::DiagnosticCode::RemoteBackupOnOffStarboard, groupedSourceData ),
        OnOffAll( AVX3Types::DiagnosticCode::RemoteBackupOnOffAll, groupedSourceData ),
        ZeroSpeed( AVX3Types::DiagnosticCode::RemoteBackupZeroSpeed, groupedSourceData ),
        Idle( AVX3Types::DiagnosticCode::RemoteBackupIdle, groupedSourceData ),
        RPMIncrement( AVX3Types::DiagnosticCode::RemoteBackupRPMIncrement, groupedSourceData ),
        RPMDecrement( AVX3Types::DiagnosticCode::RemoteBackupRPMDecrement, groupedSourceData ),
        SteeringIncrement( AVX3Types::DiagnosticCode::RemoteBackupSteeringIncrement, groupedSourceData ),
        SteeringDecrement( AVX3Types::DiagnosticCode::RemoteBackupSteeringDecrement, groupedSourceData ),
        ReverseIncrement( AVX3Types::DiagnosticCode::RemoteBackupReverseIncrement, groupedSourceData ),
        ReverseDecrement( AVX3Types::DiagnosticCode::RemoteBackupReverseDecrement, groupedSourceData )
    { }


    // Class Implementation

    OperatorHMI::OperatorHMI( HamJet::Types::AVX3Types::OperatorHMIRole role ) :
        Role( role ),
        _pgearboxInputs
        {
            nullptr, nullptr,
            nullptr, nullptr, nullptr, nullptr
        },
        _hybridInputSourcesGroupData(),
        _pparallelHybridConsoleInputSources( nullptr ),
        _pparallelHybridInputSources( nullptr ),
        _pseriesHybridInputSources( nullptr ),
        _electricalSystemControlInputSourcesGroupData(),
        _pelectricalSystemControlInputSources( nullptr ),
        _alarmResetSourcesGroupData(),
        _palarmResetSources( nullptr ),
        _stationOverrideGroupData(),
        _pstationOverrideSources( nullptr ),
        _remoteBackupInputGroupData(),
        _premoteBackupInputSources( nullptr ),
        _alarmAcknowledgement( AVX3Types::DiagnosticCode::AlarmAcknowledgement ),
        _pparentOperatingPosition( nullptr )
    { }


    // Model
    void OperatorHMI::AddToModel( SystemModel& model )
    {
        // Make sure we're only adding it ONCE...
        if ( UserHMI::AddToModel( model ) )
        {
            model.OperatorHMIs().Add( *this );
        }
    }

    ControlStation* OperatorHMI::ParentControlStation() const
    {
        return ( _pparentOperatingPosition != nullptr ) ? _pparentOperatingPosition->ParentControlStation() : nullptr;
    }

    Area* OperatorHMI::ParentArea()
    {
        auto* pparentControlStation = ParentControlStation();
        if ( pparentControlStation != nullptr )
        {
            return pparentControlStation->ParentArea();
        }
        return nullptr;
    }

    LocationTargetedButtonSource* OperatorHMI::GearboxInput( uint32_t instance )
    {
        if ( instance >= MaximumGearboxInputs )
        {
            return nullptr;
        }
        if ( (_pgearboxInputs[instance] == nullptr) ||
             (_pgearboxInputs[instance]->Target() == HJTypes::PropulsionLineLocation::Unknown) )
        {
            return nullptr;
        }
        return _pgearboxInputs[instance];
    }

    LocationTargetedButtonSource* OperatorHMI::GearboxInput( PropulsionLineLocation target )
    {
        if ( !IsValid( target ) )
        {
            return nullptr;
        }

        LocationTargetedButtonSource* psource = nullptr;
        for ( uint_fast8_t i = 0; (i < MaximumGearboxInputs) && (psource == nullptr); i++ )
        {
            if ( ( _pgearboxInputs[i] != nullptr ) &&
                 ( _pgearboxInputs[i]->Target() == target ) )
            {
                psource = _pgearboxInputs[i];
            }
        }
        return psource;
    }

    const Source<PercentageShort>& OperatorHMI::IdleAdjustmentOverride() const
    {
        _TRACE_ASSERT_( _pstationOverrideSources != nullptr );
        return _pstationOverrideSources->IdleAdjustmentOverride;
    }

    const Source<Discrete>& OperatorHMI::AutopilotIsAllowedOverride() const
    {
        _TRACE_ASSERT_( _pstationOverrideSources != nullptr );
        return _pstationOverrideSources->AutopilotIsAllowedOverride;
    }


    void OperatorHMI::AddGearboxInputSource( Heap& sourceHeap, PropulsionLineLocation target )
    {
        uint_fast8_t nextInstance = 0;
        while ( nextInstance < MaximumGearboxInputs && _pgearboxInputs[nextInstance] != nullptr )
        {
            nextInstance++;
        }
        if ( nextInstance < MaximumGearboxInputs )
        {
            _pgearboxInputs[nextInstance] = new(sourceHeap)
                                                LocationTargetedButtonAutoSource( AVX3Types::DiagnosticCode::OperatingPositionGearboxInput );
            if ( _pgearboxInputs[nextInstance] != nullptr )
            {
                _pgearboxInputs[nextInstance]->SetTarget( target );
            }
        }
    }

    void OperatorHMI::AddStationOverrideSources( Heap& sourceHeap )
    {
        _pstationOverrideSources = new( sourceHeap ) StationOverrideSources( _stationOverrideGroupData );
    }

    Source<ButtonState>& OperatorHMI::OnOffPort()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->OnOffPort;
    }

    Source<ButtonState>& OperatorHMI::OnOffStarboard()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->OnOffStarboard;
    }

    Source<ButtonState>& OperatorHMI::OnOffAll()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->OnOffAll;
    }

    Source<ButtonState>& OperatorHMI::ZeroSpeed()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->ZeroSpeed;
    }

    Source<ButtonState>& OperatorHMI::Idle()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->Idle;
    }

    Source<ButtonState>& OperatorHMI::RPMIncrement()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->RPMIncrement;
    }

    Source<ButtonState>& OperatorHMI::RPMDecrement()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->RPMDecrement;
    }

    Source<ButtonState>& OperatorHMI::SteeringIncrement()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->SteeringIncrement;
    }

    Source<ButtonState>& OperatorHMI::SteeringDecrement()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->SteeringDecrement;
    }

    Source<ButtonState>& OperatorHMI::ReverseIncrement()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->ReverseIncrement;
    }

    Source<ButtonState>& OperatorHMI::ReverseDecrement()
    {
        _TRACE_ASSERT_( _premoteBackupInputSources != nullptr );
        return _premoteBackupInputSources->ReverseDecrement;
    }

    void OperatorHMI::AddRemoteBackupInputSources( Heap& sourceHeap )
    {
        _premoteBackupInputSources = new( sourceHeap ) RemoteBackupInputSources( _remoteBackupInputGroupData );
    }

    const Source<ButtonState>& OperatorHMI::ParallelHybridElectricConsoleInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridConsoleInputSources != nullptr );
        return _pparallelHybridConsoleInputSources->ElectricInput;
    }

    const Source<ButtonState>& OperatorHMI::ParallelHybridAutomaticConsoleInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridConsoleInputSources != nullptr );
        return _pparallelHybridConsoleInputSources->AutomaticInput;
    }

    const Source<ButtonState>& OperatorHMI::ParallelHybridBoostConsoleInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridConsoleInputSources != nullptr );
        return _pparallelHybridConsoleInputSources->BoostInput;
    }

    const Source<ButtonState>& OperatorHMI::ParallelHybridDieselConsoleInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridConsoleInputSources != nullptr );
        return _pparallelHybridConsoleInputSources->DieselInput;
    }

    const Source<ButtonState>& OperatorHMI::ParallelHybridGenerationConsoleInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridConsoleInputSources != nullptr );
        return _pparallelHybridConsoleInputSources->GenerationInput;
    }

    const Source<Discrete>& OperatorHMI::ParallelHybridAutomaticInput() const    {
        _TRACE_ASSERT_( _pparallelHybridInputSources != nullptr );
        return _pparallelHybridInputSources->AutomaticInput;
    }

    const Source<Discrete>& OperatorHMI::ParallelHybridElectricInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridInputSources != nullptr );
        return _pparallelHybridInputSources->ElectricInput;
    }

    const Source<Discrete>& OperatorHMI::ParallelHybridBoostInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridInputSources != nullptr );
        return _pparallelHybridInputSources->BoostInput;
    }

    const Source<Discrete>& OperatorHMI::ParallelHybridDieselInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridInputSources != nullptr );
        return _pparallelHybridInputSources->DieselInput;
    }

    const Source<Discrete>& OperatorHMI::ParallelHybridGenerationInput() const
    {
        _TRACE_ASSERT_( _pparallelHybridInputSources != nullptr );
        return _pparallelHybridInputSources->GenerationInput;
    }

    const Source<Discrete>& OperatorHMI::SeriesHybridElectricInput() const
    {
        _TRACE_ASSERT_( _pseriesHybridInputSources != nullptr );
        return _pseriesHybridInputSources->ElectricInput;
    }

    const Source<Discrete>& OperatorHMI::SeriesHybridGensetNominalInput() const
    {
        _TRACE_ASSERT_( _pseriesHybridInputSources != nullptr );
        return _pseriesHybridInputSources->GensetNominalInput;
    }

    const Source<Discrete>& OperatorHMI::SeriesHybridGensetMaximumInput() const
    {
        _TRACE_ASSERT_( _pseriesHybridInputSources != nullptr );
        return _pseriesHybridInputSources->GensetMaximumInput;
    }

    const Source<Discrete>& OperatorHMI::SeriesHybridDieselInput() const
    {
        _TRACE_ASSERT_( _pseriesHybridInputSources != nullptr );
        return _pseriesHybridInputSources->DieselInput;
    }

    void OperatorHMI::AddParallelHybridInputSources( Heap& sourceHeap )
    {
        // It is expected to only have one or the other. Having both will work, but the Heap is likely not sized for it.
        _DEBUG_ASSERT_( _pseriesHybridInputSources == nullptr );
        _pparallelHybridInputSources = new(sourceHeap) ParallelHybridInputSources( _hybridInputSourcesGroupData );
    }

    void OperatorHMI::AddParallelHybridConsoleInputSources( Heap& sourceHeap )
    {
        // It is expected to only have one or the other. Having both will work, but the Heap is likely not sized for it.
        _DEBUG_ASSERT_( _pseriesHybridInputSources == nullptr );
        _pparallelHybridConsoleInputSources = new(sourceHeap) ParallelHybridConsoleInputSources( _hybridInputSourcesGroupData );
    }

    void OperatorHMI::AddSeriesHybridInputSources( Heap& sourceHeap )
    {
        // It is expected to only have one or the other. Having both will work, but the Heap is likely not sized for it.
        _DEBUG_ASSERT_( _pparallelHybridInputSources == nullptr );
        _pseriesHybridInputSources = new( sourceHeap ) SeriesHybridInputSources( _hybridInputSourcesGroupData );
    }

    const Source<Discrete>& OperatorHMI::ClearElectricalSystemFaultsInput( uint32_t index ) const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        _TRACE_ASSERT_( index < ElectricalSystemControlInputSources::ElectricalSystemCount );
        return _pelectricalSystemControlInputSources->ClearElectricalSystemFaultsInput[index];
    }

    const Source<Discrete>& OperatorHMI::ShoreChargingStartInput() const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        return _pelectricalSystemControlInputSources->ShoreChargingStartInput;
    }

    const Source<Discrete>& OperatorHMI::ShoreChargingStopInput() const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        return _pelectricalSystemControlInputSources->ShoreChargingStopInput;
    }

    const Source<Discrete>& OperatorHMI::ElectricalSystemStopInput( uint32_t index ) const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        _TRACE_ASSERT_( index < ElectricalSystemControlInputSources::ElectricalSystemCount );
        return _pelectricalSystemControlInputSources->ElectricalSystemStopInput[index];
    }

    const Source<Discrete>& OperatorHMI::ElectricalSystemSwitchboardStartInput( uint32_t index ) const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        _TRACE_ASSERT_( index < ElectricalSystemControlInputSources::ElectricalSystemCount );
        return _pelectricalSystemControlInputSources->ElectricalSystemSwitchboardStartInput[index];
    }

    const Source<Discrete>& OperatorHMI::ElectricalSystemGensetStartInput( uint32_t index ) const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        _TRACE_ASSERT_( index < ElectricalSystemControlInputSources::ElectricalSystemCount );
        return _pelectricalSystemControlInputSources->ElectricalSystemGensetStartInput[index];
    }

    const Source<HamJet::Types::HJTypes::Discrete>& OperatorHMI::BeginGensetWarmUpInput( uint32_t index ) const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        _TRACE_ASSERT_( index < ElectricalSystemControlInputSources::ElectricalSystemCount );
        return _pelectricalSystemControlInputSources->BeginGensetWarmUpInput[index];
    }

    const Source<HamJet::Types::HJTypes::Discrete>& OperatorHMI::CancelGensetWarmUpInput( uint32_t index ) const
    {
        _TRACE_ASSERT_( _pelectricalSystemControlInputSources != nullptr );
        _TRACE_ASSERT_( index < ElectricalSystemControlInputSources::ElectricalSystemCount );
        return _pelectricalSystemControlInputSources->CancelGensetWarmUpInput[index];
    }

    void OperatorHMI::AddElectricalSystemControlInputSources( Heap& sourceHeap )
    {
        _pelectricalSystemControlInputSources = new(sourceHeap) ElectricalSystemControlInputSources( _electricalSystemControlInputSourcesGroupData );
    }

    bool OperatorHMI::AnyElectricAndHybridInputSourcesAreDysfunctional() const
    {
        if ( _pelectricalSystemControlInputSources != nullptr )
        {
            // Electrical System Control buttons (Vessel wide):
            if ( _pelectricalSystemControlInputSources->ShoreChargingStartInput.IsDysfunctional() ||
                 _pelectricalSystemControlInputSources->ShoreChargingStopInput.IsDysfunctional() )
            {
                return true;
            }
            // Electrical System Control buttons (per Electrical System):
            for ( uint32_t i = 0; i < ElectricalSystemControlInputSources::ElectricalSystemCount; i++ )
            {
                if ( _pelectricalSystemControlInputSources->ClearElectricalSystemFaultsInput[i].IsDysfunctional() ||
                     _pelectricalSystemControlInputSources->ElectricalSystemStopInput[i].IsDysfunctional() ||
                     _pelectricalSystemControlInputSources->ElectricalSystemSwitchboardStartInput[i].IsDysfunctional() ||
                     _pelectricalSystemControlInputSources->ElectricalSystemGensetStartInput[i].IsDysfunctional() ||
                     _pelectricalSystemControlInputSources->BeginGensetWarmUpInput[i].IsDysfunctional() ||
                     _pelectricalSystemControlInputSources->CancelGensetWarmUpInput[i].IsDysfunctional() )
                {
                    return true;
                }
            }
        }

        if ( ( _pparallelHybridConsoleInputSources != nullptr ) &&
             ( _pparallelHybridConsoleInputSources->AutomaticInput.IsDysfunctional() ||
               _pparallelHybridConsoleInputSources->ElectricInput.IsDysfunctional() ||
               _pparallelHybridConsoleInputSources->BoostInput.IsDysfunctional() ||
               _pparallelHybridConsoleInputSources->DieselInput.IsDysfunctional() ||
               _pparallelHybridConsoleInputSources->GenerationInput.IsDysfunctional() ) )
        {
            return true;
        }

        if ( ( _pparallelHybridInputSources != nullptr ) &&
             ( _pparallelHybridInputSources->AutomaticInput.IsDysfunctional() ||
               _pparallelHybridInputSources->ElectricInput.IsDysfunctional() ||
               _pparallelHybridInputSources->BoostInput.IsDysfunctional() ||
               _pparallelHybridInputSources->DieselInput.IsDysfunctional() ||
               _pparallelHybridInputSources->GenerationInput.IsDysfunctional() ) )
        {
            return true;
        }

        if ( ( _pseriesHybridInputSources != nullptr ) &&
             ( _pseriesHybridInputSources->ElectricInput.IsDysfunctional() ||
               _pseriesHybridInputSources->GensetNominalInput.IsDysfunctional() ||
               _pseriesHybridInputSources->GensetMaximumInput.IsDysfunctional() ) )
        {
            return true;
        }

        // No Hybrid Buttons, or all are non-Dysfunctional
        return false;
    }

    const Source<NotificationID>& OperatorHMI::AlarmResetID() const
    {
        _TRACE_ASSERT_( _palarmResetSources != nullptr );
        return _palarmResetSources->ID;
    }

    const Source<NotificationSubCodeKey>& OperatorHMI::AlarmResetSubCode() const
    {
        _TRACE_ASSERT_( _palarmResetSources != nullptr );
        return _palarmResetSources->SubCode;
    }

    void OperatorHMI::AddAlarmResetSources( Heap& sourceHeap )
    {
        _palarmResetSources = new(sourceHeap) AlarmResetSources( _alarmResetSourcesGroupData );
    }

    void OperatorHMI::Tick()
    {
        // Tick OperatorHMI sources
        {
            SourceEvents eventFlags;
            for ( uint_fast8_t i = 0; i < MaximumGearboxInputs && _pgearboxInputs[i] != nullptr; i++ )
            {
                _pgearboxInputs[i]->Tick( eventFlags );
            }
            PullUpdatedTriggerIfRelevant<OperatorHMI>( RemoteGearboxInputUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _alarmAcknowledgement.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( AlarmAcknowledgementUpdated, *this, eventFlags );
        }
        if ( _pstationOverrideSources != nullptr )
        {
            SourceEvents eventFlags;
            _pstationOverrideSources->IdleAdjustmentOverride.Tick( eventFlags );
            _pstationOverrideSources->AutopilotIsAllowedOverride.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _stationOverrideGroupData.Tick();

            // NOTE that there is no Trigger for updates to these - They are expected to only be read on-demand as-required.
        }
        if ( _premoteBackupInputSources != nullptr )
        {
            SourceEvents eventFlags;
            _premoteBackupInputSources->OnOffPort.Tick( eventFlags );
            _premoteBackupInputSources->OnOffStarboard.Tick( eventFlags );
            _premoteBackupInputSources->OnOffAll.Tick( eventFlags );

            _premoteBackupInputSources->ZeroSpeed.Tick( eventFlags );
            _premoteBackupInputSources->Idle.Tick( eventFlags );
            _premoteBackupInputSources->ReverseIncrement.Tick( eventFlags );
            _premoteBackupInputSources->ReverseDecrement.Tick( eventFlags );
            _premoteBackupInputSources->SteeringIncrement.Tick( eventFlags );
            _premoteBackupInputSources->SteeringDecrement.Tick( eventFlags );
            _premoteBackupInputSources->RPMIncrement.Tick( eventFlags );
            _premoteBackupInputSources->RPMDecrement.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( RemoteBackupInputsUpdated, *this, eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _remoteBackupInputGroupData.Tick();

        }
        if ( _pparallelHybridConsoleInputSources != nullptr )
        {
            SourceEvents eventFlags;
            _pparallelHybridConsoleInputSources->AutomaticInput.Tick( eventFlags );
            _pparallelHybridConsoleInputSources->ElectricInput.Tick( eventFlags );
            _pparallelHybridConsoleInputSources->BoostInput.Tick( eventFlags );
            _pparallelHybridConsoleInputSources->DieselInput.Tick( eventFlags );
            _pparallelHybridConsoleInputSources->GenerationInput.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( HybridConsoleInputUpdated, *this, eventFlags );
        }
        if ( _pparallelHybridInputSources != nullptr )
        {
            SourceEvents eventFlags;
            _pparallelHybridInputSources->AutomaticInput.Tick( eventFlags );
            _pparallelHybridInputSources->ElectricInput.Tick( eventFlags );
            _pparallelHybridInputSources->BoostInput.Tick( eventFlags );
            _pparallelHybridInputSources->DieselInput.Tick( eventFlags );
            _pparallelHybridInputSources->GenerationInput.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( HybridInputUpdated, *this, eventFlags );
        }
        if ( _pseriesHybridInputSources != nullptr )
        {
            SourceEvents eventFlags;
            _pseriesHybridInputSources->ElectricInput.Tick( eventFlags );
            _pseriesHybridInputSources->GensetNominalInput.Tick( eventFlags );
            _pseriesHybridInputSources->GensetMaximumInput.Tick( eventFlags );
            _pseriesHybridInputSources->DieselInput.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( HybridInputUpdated, *this, eventFlags );
        }

        if ( ( _pparallelHybridConsoleInputSources != nullptr ) ||
             ( _pparallelHybridInputSources != nullptr ) ||
             ( _pseriesHybridInputSources != nullptr ) )
        {
            // Always Tick the (shared) PotentialSourceData LAST!
            _hybridInputSourcesGroupData.Tick();
        }

        if ( _pelectricalSystemControlInputSources != nullptr )
        {
            SourceEvents eventFlags;
            TickArray( _pelectricalSystemControlInputSources->ClearElectricalSystemFaultsInput, eventFlags );
            _pelectricalSystemControlInputSources->ShoreChargingStartInput.Tick( eventFlags );
            _pelectricalSystemControlInputSources->ShoreChargingStopInput.Tick( eventFlags );
            TickArray( _pelectricalSystemControlInputSources->ElectricalSystemStopInput, eventFlags );
            TickArray( _pelectricalSystemControlInputSources->ElectricalSystemSwitchboardStartInput, eventFlags );
            TickArray( _pelectricalSystemControlInputSources->ElectricalSystemGensetStartInput, eventFlags );
            TickArray( _pelectricalSystemControlInputSources->BeginGensetWarmUpInput, eventFlags );
            TickArray( _pelectricalSystemControlInputSources->CancelGensetWarmUpInput, eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( ElectricalSystemControlInputUpdated, *this, eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _electricalSystemControlInputSourcesGroupData.Tick();
        }
        if ( _palarmResetSources != nullptr )
        {
            SourceEvents eventFlags;
            _palarmResetSources->ID.Tick( eventFlags );
            _palarmResetSources->SubCode.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<OperatorHMI>( ElectricalSystemControlInputUpdated, *this, eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _alarmResetSourcesGroupData.Tick();
        }
        // And the base UserHMI:
        UserHMI::Tick();
    }


    bool OperatorHMI::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit OperatorHMI sources
        // PENDING:(WLF:) Once this design gets rolled out globally, change the ISystemFunction
        // to allow IVisitor<ISource*>&, and pass in pointers directly. The Visit() function
        // can check for nullptr IN ONE PLACE - instead of lots of places like the code below...
        bool keepHosting =
            ( visitor.Visit( _alarmAcknowledgement ) ) &&
            ( _pstationOverrideSources == nullptr ||
                ( visitor.Visit( _pstationOverrideSources->IdleAdjustmentOverride ) &&
                  visitor.Visit( _pstationOverrideSources->AutopilotIsAllowedOverride ) )
            ) &&
            ( _premoteBackupInputSources == nullptr ||
                ( visitor.Visit( _premoteBackupInputSources->OnOffPort ) &&
                  visitor.Visit( _premoteBackupInputSources->OnOffStarboard ) &&
                  visitor.Visit( _premoteBackupInputSources->OnOffAll ) &&
                  visitor.Visit( _premoteBackupInputSources->ZeroSpeed ) &&
                  visitor.Visit( _premoteBackupInputSources->Idle ) &&
                  visitor.Visit( _premoteBackupInputSources->ReverseIncrement ) &&
                  visitor.Visit( _premoteBackupInputSources->ReverseDecrement ) &&
                  visitor.Visit( _premoteBackupInputSources->SteeringIncrement ) &&
                  visitor.Visit( _premoteBackupInputSources->SteeringDecrement ) &&
                  visitor.Visit( _premoteBackupInputSources->RPMIncrement ) &&
                  visitor.Visit( _premoteBackupInputSources->RPMDecrement ) )
            );

        for ( uint_fast8_t i = 0; (i < MaximumGearboxInputs) && keepHosting && _pgearboxInputs[i] != nullptr; i++ )
        {
            keepHosting = visitor.Visit( *_pgearboxInputs[i] );
        }
        if ( _pparallelHybridConsoleInputSources != nullptr )
        {
            keepHosting &=
                ( visitor.Visit( _pparallelHybridConsoleInputSources->AutomaticInput ) ) &&
                ( visitor.Visit( _pparallelHybridConsoleInputSources->ElectricInput ) ) &&
                ( visitor.Visit( _pparallelHybridConsoleInputSources->BoostInput ) ) &&
                ( visitor.Visit( _pparallelHybridConsoleInputSources->DieselInput ) ) &&
                ( visitor.Visit( _pparallelHybridConsoleInputSources->GenerationInput ) );
        }
        if ( _pparallelHybridInputSources != nullptr )
        {
            keepHosting &=
                ( visitor.Visit( _pparallelHybridInputSources->AutomaticInput ) ) &&
                ( visitor.Visit( _pparallelHybridInputSources->ElectricInput ) ) &&
                ( visitor.Visit( _pparallelHybridInputSources->BoostInput ) ) &&
                ( visitor.Visit( _pparallelHybridInputSources->DieselInput ) ) &&
                ( visitor.Visit( _pparallelHybridInputSources->GenerationInput ) );
        }
        if ( _pseriesHybridInputSources != nullptr )
        {
            keepHosting &=
                ( visitor.Visit( _pseriesHybridInputSources->ElectricInput ) ) &&
                ( visitor.Visit( _pseriesHybridInputSources->GensetNominalInput ) ) &&
                ( visitor.Visit( _pseriesHybridInputSources->GensetMaximumInput ) ) &&
                ( visitor.Visit( _pseriesHybridInputSources->DieselInput ) );
        }
        if ( _pelectricalSystemControlInputSources != nullptr )
        {
            keepHosting &=
                ( HostInArray( _pelectricalSystemControlInputSources->ClearElectricalSystemFaultsInput, visitor ) ) &&
                ( visitor.Visit( _pelectricalSystemControlInputSources->ShoreChargingStartInput ) ) &&
                ( visitor.Visit( _pelectricalSystemControlInputSources->ShoreChargingStopInput ) &&
                ( HostInArray( _pelectricalSystemControlInputSources->ElectricalSystemStopInput, visitor ) ) &&
                ( HostInArray( _pelectricalSystemControlInputSources->ElectricalSystemSwitchboardStartInput, visitor ) ) &&
                ( HostInArray( _pelectricalSystemControlInputSources->ElectricalSystemGensetStartInput, visitor ) ) &&
                ( HostInArray( _pelectricalSystemControlInputSources->BeginGensetWarmUpInput, visitor ) ) &&
                ( HostInArray( _pelectricalSystemControlInputSources->CancelGensetWarmUpInput, visitor ) ) );
        }
        if ( _palarmResetSources != nullptr )
        {
            keepHosting &=
                ( visitor.Visit( _palarmResetSources->ID ) ) &&
                ( visitor.Visit( _palarmResetSources->SubCode ) );
        }

        // And the base UserHMI:
        keepHosting &= UserHMI::Host( visitor );

        return keepHosting;
    }


    // Source Updaters - Update Sources by processing incoming messages

    void OperatorHMI::UpdateRemoteButtonInput( const RemoteButtonInput& message,
                                                AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().OperatorHMI()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            // Now do the fixed buttons IF applicable - i.e. ONLY for XCIUs...
            if ( psourceNode->Type() == AVX3Types::AppType::XCIUControlInterfaceNode )
            {
                static constexpr HJTypes::PropulsionLineLocation Locations[] = { HJTypes::PropulsionLineLocation::PortOuter,
                                                                                 HJTypes::PropulsionLineLocation::PortInner,
                                                                                 HJTypes::PropulsionLineLocation::StarboardInner,
                                                                                 HJTypes::PropulsionLineLocation::StarboardOuter };
                static constexpr uint_fast8_t ButtonIndexes[] = { (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::PortOuterGearboxControl,
                                                                  (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::PortInnerGearboxControl,
                                                                  (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::StbdInnerGearboxControl,
                                                                  (uint_fast8_t)AVX3Types::XCIUControlInterfaceButtonIndex::StbdOuterGearboxControl
                                                                };
                // Can't use a 'for each' as this is all Index-based...
                for ( uint_fast8_t i = 0; i < NUM_ELEMS( Locations ); i++ )
                {
                    // Update the gearbox source IF one exists for that Location
                    auto* pgearboxInput = (LocationTargetedButtonAutoSource*)psourceOwner->GearboxInput( Locations[i] );
                    if ( pgearboxInput != nullptr )
                    {
                        pgearboxInput->Update( message.FixedButton[ButtonIndexes[i]], sourceNetwork, eventFlags );
                    }
                }
            }
            // Notify users of changes
            PullUpdatedTriggerIfRelevant<OperatorHMI>( RemoteGearboxInputUpdated, *psourceOwner, eventFlags );
        }
    }

    void OperatorHMI::UpdateAlarmAcknowledgement( const AlarmAcknowledge& message,
                                                  AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().OperatorHMI()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            NotificationListItem item;
            item.ID = message.ID;
            item.SubCode.UnpackKey( (NotificationSubCode::Key)message.SubCodeKey.BaseValue() );

            uint64_t notificationKey = item.CreateKey();

            psourceOwner->_alarmAcknowledgement.Update( notificationKey, sourceNetwork, eventFlags );

            // Notify users of changes
            PullUpdatedTriggerIfRelevant<OperatorHMI>( AlarmAcknowledgementUpdated, *psourceOwner, eventFlags );
        }
    }
    void OperatorHMI::UpdateStationOverrides( const StationOverrides& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().OperatorHMI()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->_pstationOverrideSources != nullptr ) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_pstationOverrideSources->IdleAdjustmentOverride.Update( message.IdleAdjustmentOverride, sourceNetwork, eventFlags );
            psourceOwner->_pstationOverrideSources->AutopilotIsAllowedOverride.Update( message.AutopilotEnable, sourceNetwork, eventFlags );

            // NOTE that there is no Trigger for updates to these - They are expected to only be read on-demand as-required.
        }
    }

    void OperatorHMI::UpdateRemoteBackupInputSources( const RemoteBackupButtonInput& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().OperatorHMI()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->_premoteBackupInputSources != nullptr ) )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;
            psourceOwner->_premoteBackupInputSources->OnOffPort.Update( message.OnOffPort, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->OnOffStarboard.Update( message.OnOffStarboard, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->OnOffAll.Update( message.OnOffAll, sourceNetwork, eventFlags );

            psourceOwner->_premoteBackupInputSources->ZeroSpeed.Update( message.ZeroSpeed, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->Idle.Update( message.Idle, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->ReverseIncrement.Update( message.ReverseIncrement, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->ReverseDecrement.Update( message.ReverseDecrement, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->SteeringIncrement.Update( message.SteeringIncrement, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->SteeringDecrement.Update( message.SteeringDecrement, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->RPMIncrement.Update( message.RPMIncrement, sourceNetwork, eventFlags );
            psourceOwner->_premoteBackupInputSources->RPMDecrement.Update( message.RPMDecrement, sourceNetwork, eventFlags );
            // Notify users of changes
            PullUpdatedTriggerIfRelevant<OperatorHMI>( RemoteBackupInputsUpdated, *psourceOwner, eventFlags );
        }
    }

    void OperatorHMI::UpdateOperatorHMIButtonInput( const OperatorHMIButtonInput& message,
                                                    AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().OperatorHMI() : nullptr;
        if ( ( psourceOwner != nullptr ) )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            for ( uint_fast8_t i = 0; i < MaximumGearboxInputs; i++ )
            {
                HJTypes::PropulsionLineLocation location = static_cast<HJTypes::PropulsionLineLocation>( i );
                LocationTargetedButtonAutoSource* pgearboxInput = (LocationTargetedButtonAutoSource*)psourceOwner->GearboxInput( location );
                if ( pgearboxInput != nullptr )
                {
                    switch ( location )
                    {
                    case PropulsionLineLocation::PortOuter:
                        pgearboxInput->Update( message.PortOuterGearboxControl, sourceNetwork, eventFlags );
                        break;
                    case PropulsionLineLocation::StarboardOuter:
                        pgearboxInput->Update( message.StarboardOuterGearboxControl, sourceNetwork, eventFlags );
                        break;
                    case PropulsionLineLocation::PortInner:
                        pgearboxInput->Update( message.PortInnerGearboxControl, sourceNetwork, eventFlags );
                        break;
                    case PropulsionLineLocation::StarboardInner:
                        pgearboxInput->Update( message.StarboardInnerGearboxControl, sourceNetwork, eventFlags );
                        break;
                    case PropulsionLineLocation::Centre:
                        pgearboxInput->Update( message.CentreGearboxControl, sourceNetwork, eventFlags );
                        break;
                    case PropulsionLineLocation::CentrePort:
                        pgearboxInput->Update( message.CentrePortGearboxControl, sourceNetwork, eventFlags );
                        break;
                    case PropulsionLineLocation::CentreStarboard:
                        pgearboxInput->Update( message.CentreStarboardGearboxControl, sourceNetwork, eventFlags );
                        break;
                    default:
                        break;
                    }
                }
            }

            // Notify users of changes
            PullUpdatedTriggerIfRelevant<OperatorHMI>( RemoteGearboxInputUpdated, *psourceOwner, eventFlags );
        }
    }

    void OperatorHMI::UpdateHybridButtonInput( const HybridButtonInput& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        if ( psourceNode == nullptr )
        {
            return;
        }

        auto* psourceOwner = psourceNode->BaseUnit().OperatorHMI();

        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')

            if ( psourceOwner->_pparallelHybridConsoleInputSources != nullptr )
            {
                SourceEvents hybridInputStatus;

                psourceOwner->_pparallelHybridConsoleInputSources->AutomaticInput.Update( message.HybridAutomatic, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridConsoleInputSources->ElectricInput.Update( message.HybridElectric, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridConsoleInputSources->DieselInput.Update( message.HybridDiesel, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridConsoleInputSources->GenerationInput.Update( message.HybridGeneration, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridConsoleInputSources->BoostInput.Update( message.HybridBoost, sourceNetwork, hybridInputStatus );

                PullUpdatedTriggerIfRelevant<OperatorHMI>( HybridConsoleInputUpdated, *psourceOwner, hybridInputStatus );
            }
            // PENDING: No Hybrid Button Input for Series (yet, there's no design reason we can't add this, we just don't need it in the first cut)
        }
        else
        {
        }
    }

    void OperatorHMI::UpdateElectricAndHybridButtonInput( const ElectricAndHybridButtonInput& message,
                                                          AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        if ( psourceNode == nullptr )
        {
            return;
        }

        auto* psourceOwner = psourceNode->BaseUnit().OperatorHMI();

        if ( psourceOwner == nullptr )
        {
            // May be from an Associated Input
            psourceOwner = psourceNode->BaseUnit().AssociatedHMI( message.Area, message.ControlStation, message.OperatingPosition );
        }

        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')

            if ( psourceOwner->_pparallelHybridInputSources != nullptr )
            {
                SourceEvents hybridInputStatus;

                psourceOwner->_pparallelHybridInputSources->AutomaticInput.Update( message.HybridAutomatic, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridInputSources->ElectricInput.Update( message.HybridElectric, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridInputSources->DieselInput.Update( message.HybridDiesel, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridInputSources->GenerationInput.Update( message.HybridGeneration, sourceNetwork, hybridInputStatus );
                psourceOwner->_pparallelHybridInputSources->BoostInput.Update( message.HybridBoost, sourceNetwork, hybridInputStatus );

                PullUpdatedTriggerIfRelevant<OperatorHMI>( HybridInputUpdated, *psourceOwner, hybridInputStatus );
            }

            if ( psourceOwner->_pseriesHybridInputSources != nullptr )
            {
                SourceEvents hybridInputStatus;

                psourceOwner->_pseriesHybridInputSources->ElectricInput.Update( message.HybridElectric, sourceNetwork, hybridInputStatus );
                psourceOwner->_pseriesHybridInputSources->GensetNominalInput.Update( message.HybridGensetNominal, sourceNetwork, hybridInputStatus );
                psourceOwner->_pseriesHybridInputSources->GensetMaximumInput.Update( message.HybridGensetMaximum, sourceNetwork, hybridInputStatus );
                psourceOwner->_pseriesHybridInputSources->DieselInput.Update( message.HybridDiesel, sourceNetwork, hybridInputStatus );

                PullUpdatedTriggerIfRelevant<OperatorHMI>( HybridInputUpdated, *psourceOwner, hybridInputStatus );
            }

            if ( psourceOwner->_pelectricalSystemControlInputSources != nullptr )
            {
                SourceEvents electricalSystemControlInputStatus;

                UpdateArray( psourceOwner->_pelectricalSystemControlInputSources->ClearElectricalSystemFaultsInput, message.ClearElectricalSystemFaults, sourceNetwork, electricalSystemControlInputStatus );

                psourceOwner->_pelectricalSystemControlInputSources->ShoreChargingStartInput.Update( message.ShoreChargingStart, sourceNetwork, electricalSystemControlInputStatus );
                psourceOwner->_pelectricalSystemControlInputSources->ShoreChargingStopInput.Update( message.ShoreChargingStop, sourceNetwork, electricalSystemControlInputStatus );

                UpdateArray( psourceOwner->_pelectricalSystemControlInputSources->ElectricalSystemStopInput, message.ElectricalSystemStop, sourceNetwork, electricalSystemControlInputStatus );
                UpdateArray( psourceOwner->_pelectricalSystemControlInputSources->ElectricalSystemSwitchboardStartInput, message.ElectricalSystemSwitchboardStart, sourceNetwork, electricalSystemControlInputStatus );
                UpdateArray( psourceOwner->_pelectricalSystemControlInputSources->ElectricalSystemGensetStartInput, message.ElectricalSystemGensetStart, sourceNetwork, electricalSystemControlInputStatus );
                UpdateArray( psourceOwner->_pelectricalSystemControlInputSources->BeginGensetWarmUpInput, message.BeginGensetWarmUp, sourceNetwork, electricalSystemControlInputStatus );
                UpdateArray( psourceOwner->_pelectricalSystemControlInputSources->CancelGensetWarmUpInput, message.CancelGensetWarmUp, sourceNetwork, electricalSystemControlInputStatus );

                PullUpdatedTriggerIfRelevant<OperatorHMI>( ElectricalSystemControlInputUpdated, *psourceOwner, electricalSystemControlInputStatus );
            }

        }
        else
        {
        }
    }

    void OperatorHMI::UpdateAlarmReset( const AlarmReset& message,
                                        AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        if ( psourceNode == nullptr )
        {
            return;
        }

        auto* psourceOwner = psourceNode->BaseUnit().OperatorHMI();

        if ( psourceOwner == nullptr )
        {
            // May be from an Associated Input
            psourceOwner = psourceNode->BaseUnit().AssociatedHMI( message.Area, message.ControlStation, message.OperatingPosition );
        }

        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')

            if ( psourceOwner->_palarmResetSources != nullptr )
            {
                SourceEvents alarmResetStatus;

                psourceOwner->_palarmResetSources->ID.Update( message.ID, sourceNetwork, alarmResetStatus );
                psourceOwner->_palarmResetSources->SubCode.Update( message.SubCode, sourceNetwork, alarmResetStatus );

                PullUpdatedTriggerIfRelevant<OperatorHMI>( AlarmResetUpdated, *psourceOwner, alarmResetStatus );
            }

        }
        else
        {
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
