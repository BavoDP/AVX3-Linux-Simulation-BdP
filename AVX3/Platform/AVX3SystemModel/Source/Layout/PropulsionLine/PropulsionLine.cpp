/// A single Propulsion Line in the System Model - Bound to a Propulsion Control Unit or Combined Control Unit.
///

//Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLineUnitMonitor.h"
#include "AVX3SystemModel/Layout/PropulsionLine/BackupUnitMonitor.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJTypes/Utilities.h"

using namespace HamJet::Models::System;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    IndicationFeedbackSources::IndicationFeedbackSources( AVX3PotentialSourceData& groupedSourceData ) :
        IndicationOpenLoopSteeringFeedback( AVX3Types::DiagnosticCode::IndicationOpenLoopSteeringFeedback, groupedSourceData ),
        IndicationOpenLoopReverseFeedback( AVX3Types::DiagnosticCode::IndicationOpenLoopReverseFeedback, groupedSourceData ),
        IndicationSteeringFeedback( AVX3Types::DiagnosticCode::IndicationSteeringFeedback, groupedSourceData ),
        IndicationReverseFeedback( AVX3Types::DiagnosticCode::IndicationReverseFeedback, groupedSourceData ),
        IndicationJetShaftSpeedFeedback( AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback, groupedSourceData ),
        IndicationElectricThrottleContributionFeedback( AVX3Types::DiagnosticCode::IndicationElectricThrottleContributionFeedback, groupedSourceData )
    { }

    CommonControlFeedbackSources::CommonControlFeedbackSources( AVX3PotentialSourceData& groupedSourceData ) :
        ControlThrottleFeedback( AVX3Types::DiagnosticCode::ControlThrottleFeedback, groupedSourceData ),
        ControlShaftEngagementFeedback( AVX3Types::DiagnosticCode::ControlShaftEngagementFeedback, groupedSourceData ),
        ControlForcedNeutral( AVX3Types::DiagnosticCode::ControlForcedNeutral, groupedSourceData ),
        ControlGearShiftInhibited( AVX3Types::DiagnosticCode::ControlGearShiftInhibited, groupedSourceData ),
        GearboxHighRatioIsEngaged( AVX3Types::DiagnosticCode::GearboxHighRatioIsEngaged, groupedSourceData )
    { }

    ControlFeedbackSources::ControlFeedbackSources( AVX3PotentialSourceData& directSurfaceGroupData, AVX3PotentialSourceData& vectorGroupData ) :
        ControlSteeringFeedback( AVX3Types::DiagnosticCode::ControlSteeringFeedback, directSurfaceGroupData ),
        ControlReverseFeedback( AVX3Types::DiagnosticCode::ControlReverseFeedback, directSurfaceGroupData ),
        ControlXFeedback( AVX3Types::DiagnosticCode::ControlXFeedback, vectorGroupData ),
        ControlYFeedback( AVX3Types::DiagnosticCode::ControlYFeedback, vectorGroupData )
    { }

    EmergencyDisengageSources::EmergencyDisengageSources( AVX3PotentialSourceData& groupedSourceData ) :
        IndicateEmergencyDisengageActive( AVX3Types::DiagnosticCode::EmergencyDisengageActive, groupedSourceData ),
        EmergencyDisengageIsInProgress( AVX3Types::DiagnosticCode::EmergencyDisengageIsInProgress, groupedSourceData )
    { }

    ShaftEngagementControlStatusSources::ShaftEngagementControlStatusSources( AVX3PotentialSourceData& groupedSourceData ) :
        RemoteGearboxControlStatus( AVX3Types::DiagnosticCode::RemoteGearboxControlStatus, groupedSourceData ),
        BackupGearboxControlAvailable( AVX3Types::DiagnosticCode::BackupGearboxControlAvailable, groupedSourceData ),
        LocalGearboxControlAvailable( AVX3Types::DiagnosticCode::LocalGearboxControlAvailable, groupedSourceData )
    { }

    SupplyABSources::SupplyABSources( AVX3PotentialSourceData& groupedSourceData ) :
        SupplyAVoltage( AVX3Types::DiagnosticCode::SupplyAVoltage, groupedSourceData ),
        SupplyBVoltage( AVX3Types::DiagnosticCode::SupplyBVoltage, groupedSourceData ),
        SupplyAStatus( AVX3Types::DiagnosticCode::SupplyAStatus, groupedSourceData ),
        SupplyBStatus( AVX3Types::DiagnosticCode::SupplyBStatus, groupedSourceData )
    { }

    HybridOutputSources::HybridOutputSources( AVX3PotentialSourceData& groupedSourceData ):
        PowerMode( AVX3Types::DiagnosticCode::PropulsionLinePowerMode, groupedSourceData ),
        HybridDieselIsAvailable( AVX3Types::DiagnosticCode::HybridDieselOutputIsAvailable, groupedSourceData ),
        HybridElectricIsAvailable( AVX3Types::DiagnosticCode::HybridElectricOutputIsAvailable, groupedSourceData ),
        HybridGenerationIsAvailable( AVX3Types::DiagnosticCode::HybridGenerationOutputIsAvailable, groupedSourceData ),
        HybridBoostIsAvailable( AVX3Types::DiagnosticCode::HybridBoostOutputIsAvailable, groupedSourceData ),
        PowerModeIsLocked( AVX3Types::DiagnosticCode::PropulsionLinePowerModeIsLocked, groupedSourceData ),
        ZeroThrustElectricStopIsActive( AVX3Types::DiagnosticCode::ZeroThrustElectricStopIsActive, groupedSourceData ),
        UpcomingEvent( AVX3Types::DiagnosticCode::UpcomingPropulsionLineEvent, groupedSourceData ),
        UpcomingEventCountdown( AVX3Types::DiagnosticCode::UpcomingPropulsionLineEventCountdown, groupedSourceData )
    {}

    ElectricMachineStatusSources::ElectricMachineStatusSources( AVX3PotentialSourceData& groupedSourceData ) :
        ForcedNeutral( AVX3Types::DiagnosticCode::ElectricMachineForcedNeutral, groupedSourceData ),
        InLocal( AVX3Types::DiagnosticCode::ElectricMachineInLocal, groupedSourceData )
    {}

    NextModeSources::NextModeSources( AVX3PotentialSourceData& groupedSourceData ) :
        NextMode( AVX3Types::DiagnosticCode::NextMode, groupedSourceData ),
        NextDirectPropulsionPriority( AVX3Types::DiagnosticCode::NextDirectPropulsionPriority, groupedSourceData )
    {}

    DPInterfaceSources::DPInterfaceSources( AVX3PotentialSourceData& groupedSourceData ) :
        DPIsAvailable( AVX3Types::DiagnosticCode::DPIsAvailable, groupedSourceData ),
        DPIsOverridden( AVX3Types::DiagnosticCode::DPIsOverridden, groupedSourceData ),
        DPxIsAllowedFlags( AVX3Types::DiagnosticCode::DPxIsAllowedFlags, groupedSourceData ),
        AzimuthFeedback( AVX3Types::DiagnosticCode::DPControlAzimuthFeedback, groupedSourceData ),
        MagnitudeFeedback( AVX3Types::DiagnosticCode::DPControlMagnitudeFeedback, groupedSourceData )
    {}


    ShaftStatusSources::ShaftStatusSources( AVX3PotentialSourceData& groupedSourceData ) :
        ShaftBrakeStatus( AVX3Types::DiagnosticCode::ShaftBrakeStatus, groupedSourceData ),
        PowerLimitIsActive ( AVX3Types::DiagnosticCode::PropulsionPowerLimitIsActive, groupedSourceData )
    {}

    PropulsionLine::PropulsionLine() :
        _boundLocation( PropulsionLineLocation::Unknown ),
        _role( JetRole::Normal ),
        _shaftEngagementControlIsFitted( false ),
        _gearboxBackflushIsFitted( false ),
        _propulsionLineStatusGroupData(),
        _mode( AVX3Types::DiagnosticCode::PropulsionLineMode, _propulsionLineStatusGroupData ),
        _propulsionLineIndicationIsEnabled( AVX3Types::DiagnosticCode::PropulsionLineIndicationIsEnabled, _propulsionLineStatusGroupData ),
        _pemergencyDisengageSources( nullptr ),
        _pinterlocksOverridden( nullptr ),
        _pjetSetupInProgress( nullptr ),
        _pdpInControlPriority( nullptr ),
        _phybridOutputSources( nullptr ),
        _pshaftEngagementControlSources( nullptr ),
        _pelectricMachineStatusSources( nullptr ),
        _pshaftStatusSources( nullptr ),
        _dpInterfaceGroupData(),
        _pdpInterfaceSources( nullptr ),
        _indicationFeedbackGroupData(),
        _pindicationFeedbackSources( nullptr ),
        // PENDING - ControlFeedback is fast-rate, so shouldn't this use the Fast-Rate Expiry Time?
        _directSurfaceControlFeedbackGroupData(),
        // PENDING - VectorControlFeedback is fast-rate, so shouldn't this use the Fast-Rate Expiry Time?
        _vectorControlFeedbackGroupData(),
        _pcontrolFeedbackSources( nullptr ),
        _commonControlFeedbackGroupData(),
        _pcommonControlFeedbackSources( nullptr ),
        _supplyStatusGroupData(),
        _psupplyABSources( nullptr ),
        _pnextModeSources( nullptr ),
        _pjetOperatingTimeSource( nullptr ),
        _pparentSystem( nullptr ),
        _ppropulsionOutputController( nullptr ),
        _ppropulsionErrorController( nullptr ),
        _ppropulsionLineUnitMonitors{ nullptr, nullptr },
        _pbackupDemandController( nullptr ),
        _pbackupUnitMonitor( nullptr ),
        _plocalDemandController( nullptr ),
        _pjetSteering( nullptr ),
        _pjetReverse( nullptr ),
        _pengine( nullptr ),
        _pgearbox( nullptr ),
        _pffsController( nullptr ),
        _pioExpander( nullptr ),
        _pdpControllers{ nullptr, nullptr, nullptr },
        _pexternalHybridControlInterface( nullptr ),
        _pelectricalSystemController( nullptr )
    { }

    const Source<bool>& PropulsionLine::IndicateEmergencyDisengageActive() const
    {
        _TRACE_ASSERT_( _pemergencyDisengageSources != nullptr );
        return _pemergencyDisengageSources->IndicateEmergencyDisengageActive;
    }

    const Source<bool>& PropulsionLine::EmergencyDisengageIsInProgress() const
    {
        _TRACE_ASSERT_( _pemergencyDisengageSources != nullptr );
        return _pemergencyDisengageSources->EmergencyDisengageIsInProgress;
    }

    const Source<bool>& PropulsionLine::InterlocksOverridden() const
    {
        _TRACE_ASSERT_( _pinterlocksOverridden != nullptr );
        return *_pinterlocksOverridden;
    }

    const Source<bool>& PropulsionLine::JetSetupInProgress() const
    {
        _TRACE_ASSERT_( _pjetSetupInProgress != nullptr );
        return *_pjetSetupInProgress;
    }

    const Source<DirectPropulsionControlPriority>& PropulsionLine::DirectPropulsionInControlPriority() const
    {
        _TRACE_ASSERT_( _pdpInControlPriority != nullptr );
        return *_pdpInControlPriority;
    }

    const Source<AVX3Types::PropulsionLinePowerMode>& PropulsionLine::PowerMode() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->PowerMode;
    }

    const Source<bool>& PropulsionLine::HybridDieselIsAvailable() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->HybridDieselIsAvailable;
    }

    const Source<bool>& PropulsionLine::HybridElectricIsAvailable() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->HybridElectricIsAvailable;
    }

    const Source<bool>& PropulsionLine::HybridGenerationIsAvailable() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->HybridGenerationIsAvailable;
    }

    const Source<bool>& PropulsionLine::HybridBoostIsAvailable() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->HybridBoostIsAvailable;
    }

    const Source<bool>& PropulsionLine::PowerModeIsLocked() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->PowerModeIsLocked;
    }

    const Source<bool>& PropulsionLine::ZeroThrustElectricStopIsActive() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->ZeroThrustElectricStopIsActive;
    }

    const Source<HamJet::Types::AVX3Types::PropulsionLineEvent>& PropulsionLine::UpcomingEvent() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->UpcomingEvent;
    }

    const Source<HamJet::Types::HJTypes::TimeIntervalShorter>& PropulsionLine::UpcomingEventCountdown() const
    {
        _TRACE_ASSERT_( _phybridOutputSources != nullptr );
        return _phybridOutputSources->UpcomingEventCountdown;
    }

    bool PropulsionLine::PowerModeIsAvailable( PropulsionLinePowerMode powerMode ) const
    {
        if ( _phybridOutputSources == nullptr )
        {
            return false;
        }

        switch ( powerMode )
        {
            case PropulsionLinePowerMode::Diesel:
            case PropulsionLinePowerMode::EngagingDiesel:
                return HybridDieselIsAvailable().Value( false );
            case PropulsionLinePowerMode::Electric:
            case PropulsionLinePowerMode::EngagingElectric:
                return HybridElectricIsAvailable().Value( false );
            case PropulsionLinePowerMode::Generation:
            case PropulsionLinePowerMode::EngagingGeneration:
                return HybridGenerationIsAvailable().Value( false );
            case PropulsionLinePowerMode::Boost:
            case PropulsionLinePowerMode::EngagingBoost:
                return HybridBoostIsAvailable().Value( false );
            case PropulsionLinePowerMode::EngagingFailsafe:
            case PropulsionLinePowerMode::Failsafe:
                return true;
            case PropulsionLinePowerMode::Invalid:
            default:
                return false;
                break;
        }
    }

    const Source<bool>& PropulsionLine::ElectricMachineForcedNeutral() const
    {
        _TRACE_ASSERT_( _pelectricMachineStatusSources != nullptr );
        return _pelectricMachineStatusSources->ForcedNeutral;
    }

    const Source<bool>& PropulsionLine::ElectricMachineInLocal() const
    {
        _TRACE_ASSERT_( _pelectricMachineStatusSources != nullptr );
        return _pelectricMachineStatusSources->InLocal;
    }

    const Source<HamJet::Types::HJTypes::ShaftBrakeStatus>& PropulsionLine::ShaftBrakeStatus() const
    {
        _TRACE_ASSERT_( _pshaftStatusSources != nullptr );
        return _pshaftStatusSources->ShaftBrakeStatus;
    }

    const Source<bool>& PropulsionLine::DPIsAvailable() const
    {
        _TRACE_ASSERT_( _pdpInterfaceSources != nullptr );
        return _pdpInterfaceSources->DPIsAvailable;
    }

    const Source<bool>& PropulsionLine::DPIsOverridden() const
    {
        _TRACE_ASSERT_( _pdpInterfaceSources != nullptr );
        return _pdpInterfaceSources->DPIsOverridden;
    }

    const Source<uint8_t>& PropulsionLine::DPxIsAllowedFlags() const
    {
        _TRACE_ASSERT_( _pdpInterfaceSources != nullptr );
        return _pdpInterfaceSources->DPxIsAllowedFlags;
    }

    const Source<AngleDegreesBipolar>& PropulsionLine::AzimuthFeedback() const
    {
        _TRACE_ASSERT_( _pdpInterfaceSources != nullptr );
        return _pdpInterfaceSources->AzimuthFeedback;
    }

    const Source<Signal>& PropulsionLine::MagnitudeFeedback() const
    {
        _TRACE_ASSERT_( _pdpInterfaceSources != nullptr );
        return _pdpInterfaceSources->MagnitudeFeedback;
    }

    const Source<bool>& PropulsionLine::PowerLimitIsActive() const
    {
        _TRACE_ASSERT_( _pshaftStatusSources != nullptr );
        return _pshaftStatusSources->PowerLimitIsActive;
    }

    const Source<IncDec>& PropulsionLine::IndicationOpenLoopSteeringFeedback() const
    {
        _TRACE_ASSERT_( _pindicationFeedbackSources != nullptr );
        return _pindicationFeedbackSources->IndicationOpenLoopSteeringFeedback;
    }

    const Source<IncDec>& PropulsionLine::IndicationOpenLoopReverseFeedback() const
    {
        _TRACE_ASSERT_( _pindicationFeedbackSources != nullptr );
        return _pindicationFeedbackSources->IndicationOpenLoopReverseFeedback;
    }

    const Source<PercentageBipolarShortish>& PropulsionLine::IndicationSteeringFeedback() const
    {
        _TRACE_ASSERT_( _pindicationFeedbackSources != nullptr );
        return _pindicationFeedbackSources->IndicationSteeringFeedback;
    }

    const Source<PercentageBipolarShortish>& PropulsionLine::IndicationReverseFeedback() const
    {
        _TRACE_ASSERT_( _pindicationFeedbackSources != nullptr );
        return _pindicationFeedbackSources->IndicationReverseFeedback;
    }

    PercentageBipolarShortish PropulsionLine::BoostJetDerivedReverseFeedback() const
    {
        if ( !Utilities::IsBoostRole( Role() ) ||
             ( nullptr == _pcommonControlFeedbackSources ) )
        {
            // Not a Boost Jet - not the droid you're looking for (or you don't have the right equipment)...
            return PercentageBipolarShortish::Error;
        }
        // For Boost Jets - Reverse Feedback is determined by Shaft Engagement
        // Neutral = 0% (Zero-Speed) / Drive = 100% (Full Ahead)
        const auto shaftEngagementState = _pcommonControlFeedbackSources->ControlShaftEngagementFeedback.Value( GearboxState::Unknown );
        if ( ( shaftEngagementState == GearboxState::Drive ) ||
             ( shaftEngagementState == GearboxState::AutoDrive ) )
        {
            return PercentageBipolarShortish::Maximum;
        }
        return PercentageBipolarShortish( 0 );
    }

    const Source<RPM>& PropulsionLine::IndicationJetShaftSpeedFeedback() const
    {
        _TRACE_ASSERT_( _pindicationFeedbackSources != nullptr );
        return _pindicationFeedbackSources->IndicationJetShaftSpeedFeedback;
    }

    const Source<PercentageShort>& PropulsionLine::IndicationElectricThrottleContributionFeedback() const
    {
        _TRACE_ASSERT_( _pindicationFeedbackSources != nullptr );
        return _pindicationFeedbackSources->IndicationElectricThrottleContributionFeedback;
    }

    const Source<PercentageBipolar>& PropulsionLine::ControlSteeringFeedback() const
    {
        _TRACE_ASSERT_( _pcontrolFeedbackSources != nullptr );
        return _pcontrolFeedbackSources->ControlSteeringFeedback;
    }

    const Source<PercentageBipolar>& PropulsionLine::ControlReverseFeedback() const
    {
        _TRACE_ASSERT_( _pcontrolFeedbackSources != nullptr );
        return _pcontrolFeedbackSources->ControlReverseFeedback;
    }


    const Source<Signal>& PropulsionLine::ControlThrottleFeedback() const
    {
        _TRACE_ASSERT_( _pcommonControlFeedbackSources != nullptr );
        return _pcommonControlFeedbackSources->ControlThrottleFeedback;
    }

    Source<GearboxState>& PropulsionLine::ControlShaftEngagementFeedback()
    {
        _TRACE_ASSERT_( _pcommonControlFeedbackSources != nullptr );
        return _pcommonControlFeedbackSources->ControlShaftEngagementFeedback;
    }

    const Source<GearboxState>& PropulsionLine::ControlShaftEngagementFeedback() const
    {
        _TRACE_ASSERT_( _pcommonControlFeedbackSources != nullptr );
        return _pcommonControlFeedbackSources->ControlShaftEngagementFeedback;
    }

    const Source<bool>& PropulsionLine::ControlForcedNeutral() const
    {
        _TRACE_ASSERT_( _pcommonControlFeedbackSources != nullptr );
        return _pcommonControlFeedbackSources->ControlForcedNeutral;
    }

    const Source<bool>& PropulsionLine::ControlGearShiftInhibited() const
    {
        _TRACE_ASSERT_( _pcommonControlFeedbackSources != nullptr );
        return _pcommonControlFeedbackSources->ControlGearShiftInhibited;
    }

    const Source<bool>& PropulsionLine::GearboxHighRatioIsEngaged() const
    {
        _TRACE_ASSERT_( _pcommonControlFeedbackSources != nullptr );
        return _pcommonControlFeedbackSources->GearboxHighRatioIsEngaged;
    }


    Source<SignalBipolar>& PropulsionLine::ControlXFeedback()
    {
        _TRACE_ASSERT_( _pcontrolFeedbackSources != nullptr );
        return _pcontrolFeedbackSources->ControlXFeedback;
    }

    const Source<SignalBipolar>& PropulsionLine::ControlXFeedback() const
    {
        _TRACE_ASSERT_( _pcontrolFeedbackSources != nullptr );
        return _pcontrolFeedbackSources->ControlXFeedback;
    }

    Source<SignalBipolar>& PropulsionLine::ControlYFeedback()
    {
        _TRACE_ASSERT_( _pcontrolFeedbackSources != nullptr );
        return _pcontrolFeedbackSources->ControlYFeedback;
    }

    const Source<SignalBipolar>& PropulsionLine::ControlYFeedback() const
    {
        _TRACE_ASSERT_( _pcontrolFeedbackSources != nullptr );
        return _pcontrolFeedbackSources->ControlYFeedback;
    }

    const Source<HamJet::Types::AVX3Types::GearboxControlStatus>& PropulsionLine::RemoteGearboxControlStatus() const
    {
        _TRACE_ASSERT_( _pshaftEngagementControlSources != nullptr );
        return _pshaftEngagementControlSources->RemoteGearboxControlStatus;
    }

    const Source<bool>& PropulsionLine::BackupGearboxControlAvailable() const
    {
        _TRACE_ASSERT_( _pshaftEngagementControlSources != nullptr );
        return _pshaftEngagementControlSources->BackupGearboxControlAvailable;
    }

    const Source<bool>& PropulsionLine::LocalGearboxControlAvailable() const
    {
        _TRACE_ASSERT_( _pshaftEngagementControlSources != nullptr );
        return _pshaftEngagementControlSources->LocalGearboxControlAvailable;
    }

    const Source<Voltage>& PropulsionLine::SupplyAVoltage() const
    {
        _TRACE_ASSERT_( _psupplyABSources != nullptr );
        return _psupplyABSources->SupplyAVoltage;
    }

    const Source<Voltage>& PropulsionLine::SupplyBVoltage() const
    {
        _TRACE_ASSERT_( _psupplyABSources != nullptr );
        return _psupplyABSources->SupplyBVoltage;
    }

    const Source<Discrete>& PropulsionLine::SupplyAStatus() const
    {
        _TRACE_ASSERT_( _psupplyABSources != nullptr );
        return _psupplyABSources->SupplyAStatus;
    }

    const Source<Discrete>& PropulsionLine::SupplyBStatus() const
    {
        _TRACE_ASSERT_( _psupplyABSources != nullptr );
        return _psupplyABSources->SupplyBStatus;
    }

    const Source<PropulsionLineMode>& PropulsionLine::NextMode() const
    {
        _TRACE_ASSERT_( _pnextModeSources != nullptr );
        return _pnextModeSources->NextMode;
    }

    const Source<DirectPropulsionControlPriority>& PropulsionLine::NextDirectPropulsionPriority() const
    {
        _TRACE_ASSERT_( _pnextModeSources != nullptr );
        return _pnextModeSources->NextDirectPropulsionPriority;
    }


    void PropulsionLine::AddEmergencyDisengageSources( Heap& sourceHeap )
    {
        _pemergencyDisengageSources = new( sourceHeap ) EmergencyDisengageSources( _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddInterlocksOverriddenSource( Heap& sourceHeap )
    {
        _pinterlocksOverridden = new( sourceHeap ) GroupedAutoSource<bool>( AVX3Types::DiagnosticCode::InterlocksOverridden,
                                                                            _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddJetSetupInProgressSource( Heap& sourceHeap )
    {
        _pjetSetupInProgress = new( sourceHeap ) GroupedAutoSource<bool>( AVX3Types::DiagnosticCode::JetSetupInProgress,
                                                                          _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddDirectPropulsionInControlPrioritySource( Heap& sourceHeap )
    {
        _pdpInControlPriority = new( sourceHeap ) GroupedAutoSource<DirectPropulsionControlPriority>( AVX3Types::DiagnosticCode::DPInControlPriority,
                                                                                                      _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddHybridOutputSources( Heap& sourceHeap )
    {
        _phybridOutputSources = new( sourceHeap ) HybridOutputSources( _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddElectricMachineStatusSources( Heap& sourceHeap )
    {
        _pelectricMachineStatusSources = new(sourceHeap) ElectricMachineStatusSources( _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddShaftStatusSources( Heap& sourceHeap )
    {
        _pshaftStatusSources =  new( sourceHeap ) ShaftStatusSources( _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddDPInterfaceSources( Heap& sourceHeap )
    {
        _pdpInterfaceSources = new( sourceHeap ) DPInterfaceSources( _dpInterfaceGroupData );
    }

    void PropulsionLine::AddIndicationFeedbackSources( Heap& sourceHeap )
    {
        _pindicationFeedbackSources = new( sourceHeap ) IndicationFeedbackSources( _indicationFeedbackGroupData );
    }

    void PropulsionLine::AddControlFeedbackSources( Heap& sourceHeap )
    {
        _pcontrolFeedbackSources = new( sourceHeap ) ControlFeedbackSources( _directSurfaceControlFeedbackGroupData,
                                                                             _vectorControlFeedbackGroupData );
        AddCommonControlFeedbackSources( sourceHeap );
    }

    void PropulsionLine::AddCommonControlFeedbackSources( Heap& sourceHeap )
    {
        _pcommonControlFeedbackSources = new( sourceHeap ) CommonControlFeedbackSources( _commonControlFeedbackGroupData );
    }

    void PropulsionLine::AddShaftEngagementControlStatusSources( Heap& sourceHeap )
    {
        _pshaftEngagementControlSources = new( sourceHeap ) ShaftEngagementControlStatusSources( _propulsionLineStatusGroupData );
    }

    void PropulsionLine::AddSupplyABSources( Heap& sourceHeap )
    {
        _psupplyABSources = new( sourceHeap ) SupplyABSources( _supplyStatusGroupData );
    }

    void PropulsionLine::AddNextModeSources( Heap& sourceHeap )
    {
        _pnextModeSources = new(sourceHeap) NextModeSources( _propulsionLineStatusGroupData );
    }

    const Source<HamJet::Types::HJTypes::TimeIntervalTremendouslyHighLong>& PropulsionLine::JetOperatingTime() const
    {
        _TRACE_ASSERT_( _pjetOperatingTimeSource != nullptr );
        return *_pjetOperatingTimeSource;
    }

    void PropulsionLine::AddJetOperatingTimeSource( Heap& sourceHeap )
    {
        _pjetOperatingTimeSource = new( sourceHeap ) AutoSource<HamJet::Types::HJTypes::TimeIntervalTremendouslyHighLong>( AVX3Types::DiagnosticCode::JetOperatingTime );
    }


    void PropulsionLine::AddAllOptionalSources( Heap& sourceHeap )
    {
        // NOTE: Excludes:
        // InterlocksOverridden Source
        // JetSetupInProgress Source
        // DirectControlPriority Source
        // DPInterface Sources
        AddEmergencyDisengageSources( sourceHeap );
        AddIndicationFeedbackSources( sourceHeap );
        AddControlFeedbackSources( sourceHeap );
        AddShaftEngagementControlStatusSources( sourceHeap );
        AddSupplyABSources( sourceHeap );
        AddHybridOutputSources( sourceHeap );
        AddElectricMachineStatusSources( sourceHeap );
        AddShaftStatusSources( sourceHeap );
        AddJetOperatingTimeSource( sourceHeap );
    }

    void PropulsionLine::Tick()
    {
        // Tick PropulsionLine sources
        {
            SourceEvents eventFlags;

            _mode.Tick( eventFlags );
            if ( eventFlags.LatchedSourceExpired )
            {
                UpdatePropulsionLineModeDependentSourceTimeouts();
            }

            if ( _pemergencyDisengageSources != nullptr )
            {
                _pemergencyDisengageSources->IndicateEmergencyDisengageActive.Tick( eventFlags );
                _pemergencyDisengageSources->EmergencyDisengageIsInProgress.Tick( eventFlags );
            }
            if ( _pinterlocksOverridden != nullptr )
            {
                _pinterlocksOverridden->Tick( eventFlags );
            }
            if ( _pjetSetupInProgress != nullptr )
            {
                _pjetSetupInProgress->Tick( eventFlags );
            }
            if ( _pdpInControlPriority != nullptr )
            {
                _pdpInControlPriority->Tick( eventFlags );
            }
            if ( _phybridOutputSources != nullptr )
            {
                _phybridOutputSources->PowerMode.Tick( eventFlags );
                _phybridOutputSources->HybridDieselIsAvailable.Tick( eventFlags );
                _phybridOutputSources->HybridElectricIsAvailable.Tick( eventFlags );
                _phybridOutputSources->HybridGenerationIsAvailable.Tick( eventFlags );
                _phybridOutputSources->HybridBoostIsAvailable.Tick( eventFlags );
                _phybridOutputSources->PowerModeIsLocked.Tick( eventFlags );
                _phybridOutputSources->ZeroThrustElectricStopIsActive.Tick( eventFlags );
                _phybridOutputSources->UpcomingEvent.Tick( eventFlags );
                _phybridOutputSources->UpcomingEventCountdown.Tick( eventFlags );
            }
            if ( _pelectricMachineStatusSources != nullptr )
            {
                _pelectricMachineStatusSources->ForcedNeutral.Tick( eventFlags );
                _pelectricMachineStatusSources->InLocal.Tick( eventFlags );
            }
            if ( _pshaftStatusSources != nullptr )
            {
                _pshaftStatusSources->ShaftBrakeStatus.Tick( eventFlags );
                _pshaftStatusSources->PowerLimitIsActive.Tick( eventFlags );
            }
            if ( _pdpInterfaceSources != nullptr )
            {
                _pdpInterfaceSources->DPIsAvailable.Tick( eventFlags );
                _pdpInterfaceSources->DPIsOverridden.Tick( eventFlags );
                _pdpInterfaceSources->DPxIsAllowedFlags.Tick( eventFlags );
                _pdpInterfaceSources->AzimuthFeedback.Tick( eventFlags );
                _pdpInterfaceSources->MagnitudeFeedback.Tick( eventFlags );
            }
            if ( _pshaftEngagementControlSources != nullptr )
            {
                _pshaftEngagementControlSources->RemoteGearboxControlStatus.Tick( eventFlags );
                _pshaftEngagementControlSources->BackupGearboxControlAvailable.Tick( eventFlags );
                _pshaftEngagementControlSources->LocalGearboxControlAvailable.Tick( eventFlags );
            }
            if ( _pnextModeSources != nullptr )
            {
                _pnextModeSources->NextMode.Tick( eventFlags );
                _pnextModeSources->NextDirectPropulsionPriority.Tick( eventFlags );
            }
            // Always Tick the PotentialSourceData LAST!
            _propulsionLineStatusGroupData.Tick();

            PullUpdatedTriggerIfRelevant<PropulsionLine>( PropulsionLineModeUpdated, *this, eventFlags );
        }
        if ( _pindicationFeedbackSources != nullptr )
        {
            SourceEvents eventFlags;
            _pindicationFeedbackSources->IndicationOpenLoopSteeringFeedback.Tick( eventFlags );
            _pindicationFeedbackSources->IndicationOpenLoopReverseFeedback.Tick( eventFlags );
            _pindicationFeedbackSources->IndicationSteeringFeedback.Tick( eventFlags );
            _pindicationFeedbackSources->IndicationReverseFeedback.Tick( eventFlags );
            _pindicationFeedbackSources->IndicationJetShaftSpeedFeedback.Tick( eventFlags );
            _pindicationFeedbackSources->IndicationElectricThrottleContributionFeedback.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _indicationFeedbackGroupData.Tick();

            PullUpdatedTriggerIfRelevant<PropulsionLine>( IndicationFeedbackUpdated, *this, eventFlags );
        }
        if ( _pcommonControlFeedbackSources != nullptr )
        {
            SourceEvents throttleEvents;
            _pcommonControlFeedbackSources->ControlThrottleFeedback.Tick( throttleEvents );
            PullUpdatedTriggerIfRelevant<PropulsionLine>( ControlThrottleFeedbackUpdated, *this, throttleEvents );

            SourceEvents shaftEngagementEvents;
            _pcommonControlFeedbackSources->ControlShaftEngagementFeedback.Tick( shaftEngagementEvents );
            _pcommonControlFeedbackSources->ControlForcedNeutral.Tick( shaftEngagementEvents );
            _pcommonControlFeedbackSources->ControlGearShiftInhibited.Tick( shaftEngagementEvents );
            _pcommonControlFeedbackSources->GearboxHighRatioIsEngaged.Tick( shaftEngagementEvents );
            PullUpdatedTriggerIfRelevant<PropulsionLine>( ControlShaftEngagementFeedbackUpdated, *this, shaftEngagementEvents );

            // Always Tick the PotentialSourceData LAST!
            _commonControlFeedbackGroupData.Tick();

            if ( _pcontrolFeedbackSources != nullptr )
            {
                {
                    SourceEvents eventFlags = throttleEvents | shaftEngagementEvents;
                    _pcontrolFeedbackSources->ControlSteeringFeedback.Tick( eventFlags );
                    _pcontrolFeedbackSources->ControlReverseFeedback.Tick( eventFlags );
                    // Always Tick the PotentialSourceData LAST!
                    _directSurfaceControlFeedbackGroupData.Tick();

                    PullUpdatedTriggerIfRelevant<PropulsionLine>( DirectSurfaceControlFeedbackUpdated, *this, eventFlags );
                }
                {
                    SourceEvents eventFlags = throttleEvents | shaftEngagementEvents;
                    _pcontrolFeedbackSources->ControlXFeedback.Tick( eventFlags );
                    _pcontrolFeedbackSources->ControlYFeedback.Tick( eventFlags );
                    // Always Tick the PotentialSourceData LAST!
                    _vectorControlFeedbackGroupData.Tick();

                    PullUpdatedTriggerIfRelevant<PropulsionLine>( VectorControlFeedbackUpdated, *this, eventFlags );
                }
            }
        }
        if ( _psupplyABSources != nullptr )
        {
            SourceEvents eventFlags;
            _psupplyABSources->SupplyAVoltage.Tick( eventFlags );
            _psupplyABSources->SupplyAStatus.Tick( eventFlags );
            _psupplyABSources->SupplyBVoltage.Tick( eventFlags );
            _psupplyABSources->SupplyBStatus.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _supplyStatusGroupData.Tick();

            PullUpdatedTriggerIfRelevant<PropulsionLine>( SupplyABStatusUpdated, *this, eventFlags );
        }
        if ( _pjetOperatingTimeSource != nullptr )
        {
            SourceEvents eventFlags;
            _pjetOperatingTimeSource->Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<PropulsionLine>( JetOperatingTimeUpdated, *this, eventFlags );
        }

        // Tick all Linked Source Owners
        if ( _ppropulsionOutputController != nullptr )
        {
            _ppropulsionOutputController->Tick();
        }
        if ( _ppropulsionErrorController != nullptr )
        {
            _ppropulsionErrorController->Tick();
        }
        for ( auto ppropulsionLineUnitMonitor : _ppropulsionLineUnitMonitors )
        {
            if ( ppropulsionLineUnitMonitor != nullptr )
            {
                ppropulsionLineUnitMonitor->Tick();
            }
        }
        if ( _pbackupDemandController != nullptr )
        {
            _pbackupDemandController->Tick();
        }
        if ( _pbackupUnitMonitor != nullptr )
        {
            _pbackupUnitMonitor->Tick();
        }
        if ( _plocalDemandController != nullptr )
        {
            _plocalDemandController->Tick();
        }
        if ( _pjetSteering != nullptr )
        {
            _pjetSteering->Tick();
        }
        if ( _pjetReverse != nullptr )
        {
            _pjetReverse->Tick();
        }
        if ( _pengine != nullptr )
        {
            _pengine->Tick();
        }
        if ( _pgearbox != nullptr )
        {
            _pgearbox->Tick();
        }
        if ( _pffsController != nullptr )
        {
            _pffsController->Tick();
        }
        if ( _pioExpander != nullptr )
        {
            _pioExpander->Tick();
        }
        for ( auto* pdp : _pdpControllers )
        {
            if ( pdp != nullptr )
            {
                pdp->Tick();
            }
            else
            {
                break;
            }
        }
        if ( _pexternalHybridControlInterface != nullptr )
        {
            _pexternalHybridControlInterface->Tick();
        }
        if ( _pelectricalSystemController != nullptr )
        {
            _pelectricalSystemController->Tick();
        }
        for ( auto& electricMachineInterface : _electricMachineInterfaces )
        {
            electricMachineInterface.Item().Tick();
        }
    }

    bool PropulsionLine::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit PropulsionLine sources
        // PENDING:(WLF:) Once this design gets rolled out globally, change the ISystemFunction
        // to allow IVisitor<ISource*>&, and pass in pointers directly. The Visit() function
        // can check for nullptr IN ONE PLACE - instead of lots of places like the code below...
        bool keepHosting =
            ( visitor.Visit( _mode ) ) &&
            ( _pemergencyDisengageSources == nullptr ||
                ( visitor.Visit( _pemergencyDisengageSources->IndicateEmergencyDisengageActive ) &&
                  visitor.Visit( _pemergencyDisengageSources->EmergencyDisengageIsInProgress ) )
            ) &&
            ( _pinterlocksOverridden == nullptr || visitor.Visit( *_pinterlocksOverridden ) ) &&
            ( _pjetSetupInProgress == nullptr || visitor.Visit( *_pjetSetupInProgress ) ) &&
            ( _pdpInControlPriority == nullptr || visitor.Visit( *_pdpInControlPriority ) ) &&
            ( _phybridOutputSources == nullptr ||
              ( visitor.Visit( _phybridOutputSources->PowerMode ) &&
                visitor.Visit( _phybridOutputSources->HybridDieselIsAvailable ) &&
                visitor.Visit( _phybridOutputSources->HybridElectricIsAvailable ) &&
                visitor.Visit( _phybridOutputSources->HybridGenerationIsAvailable ) &&
                visitor.Visit( _phybridOutputSources->HybridBoostIsAvailable ) &&
                visitor.Visit( _phybridOutputSources->PowerModeIsLocked ) &&
                visitor.Visit( _phybridOutputSources->UpcomingEvent ) &&
                visitor.Visit( _phybridOutputSources->UpcomingEventCountdown ) )
              ) &&
            ( _pdpInterfaceSources == nullptr ||
                ( visitor.Visit( _pdpInterfaceSources->DPIsAvailable ) &&
                  visitor.Visit( _pdpInterfaceSources->DPIsOverridden ) &&
                  visitor.Visit( _pdpInterfaceSources->DPxIsAllowedFlags ) &&
                  visitor.Visit( _pdpInterfaceSources->AzimuthFeedback ) &&
                  visitor.Visit( _pdpInterfaceSources->MagnitudeFeedback ) ) ) &&
            ( _pshaftStatusSources == nullptr ||
              ( visitor.Visit( _pshaftStatusSources->PowerLimitIsActive ) &&
                visitor.Visit( _pshaftStatusSources->ShaftBrakeStatus ) ) ) &&
            ( _pindicationFeedbackSources == nullptr ||
              ( visitor.Visit( _pindicationFeedbackSources->IndicationOpenLoopSteeringFeedback ) &&
                visitor.Visit( _pindicationFeedbackSources->IndicationOpenLoopReverseFeedback ) &&
                visitor.Visit( _pindicationFeedbackSources->IndicationSteeringFeedback ) &&
                visitor.Visit( _pindicationFeedbackSources->IndicationReverseFeedback ) &&
                visitor.Visit( _pindicationFeedbackSources->IndicationJetShaftSpeedFeedback ) &&
                visitor.Visit( _pindicationFeedbackSources->IndicationElectricThrottleContributionFeedback ) )
              ) &&
            ( _pcommonControlFeedbackSources == nullptr ||
              ( visitor.Visit( _pcommonControlFeedbackSources->ControlThrottleFeedback ) &&
                visitor.Visit( _pcommonControlFeedbackSources->ControlShaftEngagementFeedback ) &&
                visitor.Visit( _pcommonControlFeedbackSources->ControlForcedNeutral ) &&
                  visitor.Visit( _pcommonControlFeedbackSources->ControlGearShiftInhibited ) &&
                  visitor.Visit( _pcommonControlFeedbackSources->GearboxHighRatioIsEngaged ) )
              ) &&
            ( _pcontrolFeedbackSources == nullptr ||
              ( visitor.Visit( _pcontrolFeedbackSources->ControlSteeringFeedback ) &&
                visitor.Visit( _pcontrolFeedbackSources->ControlReverseFeedback ) &&
                visitor.Visit( _pcontrolFeedbackSources->ControlXFeedback ) &&
                visitor.Visit( _pcontrolFeedbackSources->ControlYFeedback ) )
              ) &&
            ( _pshaftEngagementControlSources == nullptr ||
              ( visitor.Visit( _pshaftEngagementControlSources->RemoteGearboxControlStatus ) &&
                visitor.Visit( _pshaftEngagementControlSources->BackupGearboxControlAvailable ) &&
                visitor.Visit( _pshaftEngagementControlSources->LocalGearboxControlAvailable ) )
              ) &&
            ( _psupplyABSources == nullptr ||
              ( visitor.Visit( _psupplyABSources->SupplyAVoltage ) &&
                visitor.Visit( _psupplyABSources->SupplyAStatus ) &&
                visitor.Visit( _psupplyABSources->SupplyBVoltage ) &&
                visitor.Visit( _psupplyABSources->SupplyBStatus ) )
            ) &&
            ( _pnextModeSources == nullptr ||
                ( visitor.Visit( _pnextModeSources->NextMode ) &&
                  visitor.Visit( _pnextModeSources->NextDirectPropulsionPriority ) )
            ) &&
            ( _pjetOperatingTimeSource == nullptr || visitor.Visit( *_pjetOperatingTimeSource ) );

        // Visit all Linked Source Owners too
        if ( keepHosting && _ppropulsionOutputController != nullptr )
        {
            keepHosting = _ppropulsionOutputController->Host( visitor );
        }
        if ( keepHosting && _ppropulsionErrorController != nullptr )
        {
            keepHosting = _ppropulsionErrorController->Host( visitor );
        }
        for ( auto ppropulsionLineUnitMonitor : _ppropulsionLineUnitMonitors )
        {
            if ( keepHosting && ppropulsionLineUnitMonitor != nullptr )
            {
                keepHosting = ppropulsionLineUnitMonitor->Host( visitor );
            }
        }
        if ( keepHosting && _pbackupDemandController != nullptr )
        {
            keepHosting = _pbackupDemandController->Host( visitor );
        }
        if ( keepHosting && _pbackupUnitMonitor != nullptr )
        {
            keepHosting = _pbackupUnitMonitor->Host( visitor );
        }
        if ( keepHosting && _plocalDemandController != nullptr )
        {
            keepHosting = _plocalDemandController->Host( visitor );
        }
        if ( keepHosting && _pjetSteering != nullptr )
        {
            keepHosting = _pjetSteering->Host( visitor );
        }
        if ( keepHosting && _pjetReverse != nullptr )
        {
            keepHosting = _pjetReverse->Host( visitor );
        }
        if ( keepHosting && _pengine != nullptr )
        {
            keepHosting = _pengine->Host( visitor );
        }
        if ( keepHosting && _pgearbox != nullptr )
        {
            keepHosting = _pgearbox->Host( visitor );
        }
        if ( keepHosting && _pioExpander != nullptr )
        {
            keepHosting = _pioExpander->Host( visitor );
        }
        for ( auto* pdp : _pdpControllers )
        {
            if ( keepHosting && ( pdp != nullptr ) )
            {
                keepHosting = pdp->Host( visitor );
            }
            else
            {
                break;
            }
        }
        if ( keepHosting && _pexternalHybridControlInterface != nullptr )
        {
            keepHosting = _pexternalHybridControlInterface->Host( visitor );
        }
        if ( keepHosting && _pelectricalSystemController != nullptr )
        {
            keepHosting = _pelectricalSystemController->Host( visitor );
        }
        for ( auto& electricMachineInterface : _electricMachineInterfaces )
        {
            if ( keepHosting )
            {
                keepHosting = electricMachineInterface.Item().Host( visitor );
            }
        }

        return keepHosting;
    }


    void PropulsionLine::EnableDisableControlMethodDependentSources( HJTypes::ControlMethod method )
    {
        bool enableDirectSurface = HJTypes::ControlMethod::DirectSurface == method;
        bool enableThrustVector = HJTypes::ControlMethod::ThrustVector == method;
        // NOTE: Indication Feedback is always Enabled no matter the Control Method

        if ( _pcontrolFeedbackSources != nullptr )
        {
            _pcontrolFeedbackSources->ControlSteeringFeedback.SetEnabled( enableDirectSurface );
            _pcontrolFeedbackSources->ControlReverseFeedback.SetEnabled( enableDirectSurface );

            _pcontrolFeedbackSources->ControlXFeedback.SetEnabled( enableThrustVector );
            _pcontrolFeedbackSources->ControlYFeedback.SetEnabled( enableThrustVector );
        }
    }

    bool PropulsionLine::BackflushControlIsAvailableNow( HJTypes::VesselPropulsionType propulsionType ) const
    {
        bool backflushIsAvailable = false;
        if ( ( propulsionType == HJTypes::VesselPropulsionType::ParallelHybrid ) ||
             ( propulsionType == HJTypes::VesselPropulsionType::ExternalHybrid ) )
        {
            // If the Hybrid Output Sources aren't fitted, or are non functional, we
            // just assume we're not in Electric mode.
            bool inElectric = ( _phybridOutputSources != nullptr ) &&
                ( PowerMode().Equals( AVX3Types::PropulsionLinePowerMode::Electric )  ||
                  ( PowerMode().Equals( AVX3Types::PropulsionLinePowerMode::EngagingElectric ) ) );

            // Currently, when in Electric mode, Parallel and External Hybrids only support Electric Backflush
            backflushIsAvailable = inElectric ? _electricBackflushIsFitted : _gearboxBackflushIsFitted;

            // On External Hybrid vessels, Backflush is only available in Backup or Local Control mode.
            if ( propulsionType == HJTypes::VesselPropulsionType::ExternalHybrid )
            {
                backflushIsAvailable = backflushIsAvailable && ( Mode().Equals( PropulsionLineMode::Backup ) ||
                                                                 Mode().Equals( PropulsionLineMode::Local ) );
            }
        }
        else if ( ( propulsionType == HJTypes::VesselPropulsionType::Electric ) ||
                  ( propulsionType == HJTypes::VesselPropulsionType::SeriesHybrid ) )
        {
            // Electric or Series Hybrid
            // Backflush may be available via Gearbox Backflush or Electric Backflush
            backflushIsAvailable = _electricBackflushIsFitted || _gearboxBackflushIsFitted;
        }
        else
        {
            // Must be a diesel only
            backflushIsAvailable = _gearboxBackflushIsFitted;
        }
        return backflushIsAvailable;
    }

    bool PropulsionLine::BackflushAvailabilityDependsOnPowerMode( HamJet::Types::HJTypes::VesselPropulsionType propulsionType ) const
    {
        return ( _gearboxBackflushIsFitted != _electricBackflushIsFitted ) &&
            ( propulsionType == HJTypes::VesselPropulsionType::ParallelHybrid ||
              propulsionType == HJTypes::VesselPropulsionType::ExternalHybrid );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::PropulsionOutputController& propulsionOutputController )
    {
        _ppropulsionOutputController = &( propulsionOutputController );
        propulsionOutputController.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::PropulsionErrorController& propulsionErrorController )
    {
        _ppropulsionErrorController = &( propulsionErrorController );
        propulsionErrorController.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::PropulsionLineUnitMonitor& propulsionUnitMonitorA,
                                          AVX3::PropulsionLineUnitMonitor& propulsionUnitMonitorB )
    {
        _ppropulsionLineUnitMonitors[0] = &( propulsionUnitMonitorA );
        propulsionUnitMonitorA.SetParent( *this );

        _ppropulsionLineUnitMonitors[1] = &( propulsionUnitMonitorB );
        propulsionUnitMonitorB.SetParent( *this );
    }

    AVX3::PropulsionLineUnitMonitor* PropulsionLine::PropulsionLineUnitMonitor( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        _DEBUG_ASSERT_( nodeNumber < PropulsionLineUnitMonitorCount );
        return ( nodeNumber < PropulsionLineUnitMonitorCount ) ? _ppropulsionLineUnitMonitors[nodeNumber] : nullptr;
    }

    void PropulsionLine::LinkSourceOwner( AVX3::BackupDemandController& backupDemandController )
    {
        _pbackupDemandController = &( backupDemandController );
        backupDemandController.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::BackupUnitMonitor& backupUnitMonitor )
    {
        _pbackupUnitMonitor = &( backupUnitMonitor );
        backupUnitMonitor.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::LocalDemandController& localDemandController )
    {
        _plocalDemandController = &( localDemandController );
        localDemandController.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::JetSteering& systemFunction )
    {
        _pjetSteering = &( systemFunction );
        systemFunction.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::JetReverse& systemFunction )
    {
        _pjetReverse = &( systemFunction );
        systemFunction.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::Engine& engine )
    {
        _pengine = &( engine );
        engine.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::Gearbox& gearbox )
    {
        _pgearbox = &( gearbox );
        gearbox.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::FFSController& ffsController )
    {
        _pffsController = &( ffsController );
        ffsController.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::IOExpander& systemFunction )
    {
        _pioExpander = &( systemFunction );
        systemFunction.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::DirectPropulsionController& systemFunction )
    {
        for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumDPUnitsPerPropulsionLineBus; i++ )
        {
            if ( _pdpControllers[i] == nullptr )
            {
                // It's empty! Use this one!
                _pdpControllers[i] = &( systemFunction );
                systemFunction.SetParent( *this );
                break;
            }
        }
    }

    AVX3::DirectPropulsionController* PropulsionLine::DirectPropulsionController( uint_fast8_t index ) const
    {
        if ( index < SystemConstraints::MaximumDPUnitsPerPropulsionLineBus )
        {
            return _pdpControllers[index];
        }
        return nullptr;
    }

    AVX3::DirectPropulsionController* PropulsionLine::DirectPropulsionController( DirectPropulsionControlPriority targetPriority ) const
    {
        for ( auto* pdpi : _pdpControllers )
        {
            if ( pdpi != nullptr )
            {
                if ( pdpi->ControlPriority == targetPriority )
                {
                    return pdpi;
                }
            }
            else
            {
                break;
            }
        }
        return nullptr;
    }

    AVX3::DirectPropulsionController* PropulsionLine::DirectPropulsionController( DesignReference targetReference ) const
    {
        for ( auto* pdp : _pdpControllers )
        {
            if ( pdp != nullptr )
            {
                if ( pdp->ProviderReference() == targetReference )
                {
                    return pdp;
                }
            }
            else
            {
                break;
            }
        }
        return nullptr;
    }

    void PropulsionLine::LinkSourceOwner( AVX3::ExternalHybridControlInterface& systemFunction )
    {
        _pexternalHybridControlInterface = &( systemFunction );
        systemFunction.SetParent( *this );
    }

    void PropulsionLine::LinkSourceOwner( AVX3::ElectricalSystemController& electricalSystemController )
    {
        _pelectricalSystemController = &( electricalSystemController );
        electricalSystemController.SetParent( *this );
    }

    void PropulsionLine::AddElectricMachineInterface( AVX3::ElectricMachineInterface& emInterface )
    {
        _DEBUG_ASSERT_( _electricMachineInterfaces.Count() < _electricMachineInterfaces.Capacity() );
        if ( _electricMachineInterfaces.Add( emInterface ) )
        {
            emInterface.SetParent( *this );
        }
    }

    void PropulsionLine::SetParentSystem( SystemModel& parentSystem )
    {
        _pparentSystem = &( parentSystem );
        parentSystem.PropulsionLines().Add( *this );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void PropulsionLine::UpdatePropulsionLineMode( const PropulsionLineStatus& message,
                                                   AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
            : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_mode.Update( message.Mode, sourceNetwork, eventFlags );
            // `UpdatePropulsionLineModeDependentSourceTimeouts()` requires an up-to-date DP Priority also too as well...
            if ( psourceOwner->_pdpInControlPriority != nullptr )
            {
                psourceOwner->_pdpInControlPriority->Update( message.DirectPropulsionInControlPriority, sourceNetwork, eventFlags );
            }
            if ( eventFlags.LatchedSourceUpdated )
            {
                psourceOwner->UpdatePropulsionLineModeDependentSourceTimeouts();
            }

            psourceOwner->_propulsionLineIndicationIsEnabled.Update( message.PropulsionLineIndicationIsEnabled, sourceNetwork, eventFlags );

            if ( psourceOwner->_pemergencyDisengageSources != nullptr )
            {
                psourceOwner->_pemergencyDisengageSources->IndicateEmergencyDisengageActive.Update( message.EmergencyDisengageActive, sourceNetwork, eventFlags );
                psourceOwner->_pemergencyDisengageSources->EmergencyDisengageIsInProgress.Update( message.EmergencyDisengageIsInProgress, sourceNetwork, eventFlags );
            }
            if ( psourceOwner->_pinterlocksOverridden != nullptr )
            {
                psourceOwner->_pinterlocksOverridden->Update( message.InterlocksOverridden, sourceNetwork, eventFlags );
            }
            if ( psourceOwner->_pjetSetupInProgress != nullptr )
            {
                psourceOwner->_pjetSetupInProgress->Update( message.JetSetupInProgress, sourceNetwork, eventFlags );
            }
            if ( psourceOwner->_pshaftEngagementControlSources != nullptr )
            {
                auto& toUpdate = *( psourceOwner->_pshaftEngagementControlSources );
                toUpdate.RemoteGearboxControlStatus.Update( message.RemoteGearboxControlStatus, sourceNetwork, eventFlags );
                toUpdate.BackupGearboxControlAvailable.Update( message.BackupGearboxControlAvailable, sourceNetwork, eventFlags );
                toUpdate.LocalGearboxControlAvailable.Update( message.LocalGearboxControlAvailable, sourceNetwork, eventFlags );
            }
            if ( psourceOwner->_phybridOutputSources != nullptr )
            {
                auto& toUpdate = *( psourceOwner->_phybridOutputSources );
                toUpdate.PowerMode.Update( message.PowerMode, sourceNetwork, eventFlags );
                toUpdate.HybridDieselIsAvailable.Update( message.DieselPropulsionAvailable, sourceNetwork, eventFlags );
                toUpdate.HybridElectricIsAvailable.Update( message.ElectricPropulsionAvailable, sourceNetwork, eventFlags );
                toUpdate.HybridGenerationIsAvailable.Update( message.HybridGenerationAvailable, sourceNetwork, eventFlags );
                toUpdate.HybridBoostIsAvailable.Update( message.HybridBoostAvailable, sourceNetwork, eventFlags );
                toUpdate.PowerModeIsLocked.Update( message.PowerModeIsLocked, sourceNetwork, eventFlags );
                toUpdate.ZeroThrustElectricStopIsActive.Update( message.ZeroThrustElectricStopIsActive, sourceNetwork, eventFlags );
                toUpdate.UpcomingEvent.Update( message.UpcomingEvent, sourceNetwork, eventFlags );
                toUpdate.UpcomingEventCountdown.Update( message.UpcomingEventCountdown, sourceNetwork, eventFlags );
            }
            if ( psourceOwner->_pelectricMachineStatusSources != nullptr )
            {
                psourceOwner->_pelectricMachineStatusSources->ForcedNeutral.Update( message.ElectricMachineForcedNeutral, sourceNetwork, eventFlags );
                psourceOwner->_pelectricMachineStatusSources->InLocal.Update( message.ElectricMachineInLocal, sourceNetwork, eventFlags );
            }
            if ( psourceOwner->_pshaftStatusSources != nullptr )
            {
                psourceOwner->_pshaftStatusSources->ShaftBrakeStatus.Update( message.ShaftBrakeStatus, sourceNetwork, eventFlags );
                psourceOwner->_pshaftStatusSources->PowerLimitIsActive.Update( message.PowerLimitIsActive, sourceNetwork, eventFlags );
            }
            // Notify users of potential changes, ONLY if this Node is the Leader
            PullUpdatedTriggerIfRelevant<PropulsionLine>( PropulsionLineModeUpdated, *psourceOwner, eventFlags, pullTrigger );

            if ( auto* pgearbox = psourceOwner->Gearbox();
                 pgearbox != nullptr )
            {
                pgearbox->UpdateGearboxControlAvailability( message, sourceNetwork, pullTrigger );
            }

            if ( auto* pengine = psourceOwner->Engine();
                 pengine != nullptr )
            {
                pengine->UpdateEngineStatus( message, sourceNetwork, pullTrigger );
            }

            if ( psourceOwner->_pnextModeSources != nullptr )
            {
                psourceOwner->_pnextModeSources->NextMode.Update( message.NextMode, sourceNetwork, eventFlags );
                psourceOwner->_pnextModeSources->NextDirectPropulsionPriority.Update( message.NextDirectPropulsionPriority, sourceNetwork, eventFlags );
        }
    }
    }

    void PropulsionLine::UpdateIndicationFeedback( const PropulsionIndicationFeedback& message,
                                                   AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            if ( psourceOwner->_pindicationFeedbackSources != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                psourceOwner->_pindicationFeedbackSources->IndicationOpenLoopSteeringFeedback.Update( message.OpenLoopSteering, sourceNetwork, eventFlags );
                psourceOwner->_pindicationFeedbackSources->IndicationOpenLoopReverseFeedback.Update( message.OpenLoopReverse, sourceNetwork, eventFlags );
                psourceOwner->_pindicationFeedbackSources->IndicationSteeringFeedback.Update( message.Steering, sourceNetwork, eventFlags );
                psourceOwner->_pindicationFeedbackSources->IndicationReverseFeedback.Update( message.Reverse, sourceNetwork, eventFlags );
                psourceOwner->_pindicationFeedbackSources->IndicationJetShaftSpeedFeedback.Update( message.JetShaftSpeed, sourceNetwork, eventFlags );
                psourceOwner->_pindicationFeedbackSources->IndicationElectricThrottleContributionFeedback.Update( message.ElectricThrottleContribution, sourceNetwork, eventFlags );

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionLine>( IndicationFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
            }

            if ( auto* pengine = psourceOwner->Engine();
                 pengine != nullptr )
            {
                pengine->UpdateEngineSpeed( message, sourceNetwork, pullTrigger );
            }
        }
    }

    void PropulsionLine::UpdateDirectSurfaceControlFeedback( const PropulsionControlFeedback& message,
                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE: We only get this message when the Propulsion-Line's Leader Vessel Control Unit is in ControlMethod::DirectSurface.
        // We don't check for this here - if it needs to be checked for, the caller can do it.

        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
            : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            if ( psourceOwner->_pcommonControlFeedbackSources != nullptr )
            {
                // NOTE: These 'Common' feedbacks are also updated by UpdateVectorControlFeedback which SHOULD not be a problem
                //       as we SHOULD be handling these two PGNs exclusively
                {
                    SourceEvents eventFlags;
                    psourceOwner->_pcommonControlFeedbackSources->ControlThrottleFeedback.Update( message.Throttle, sourceNetwork, eventFlags );
                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<PropulsionLine>( ControlThrottleFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
                {
                    SourceEvents eventFlags;
                    psourceOwner->_pcommonControlFeedbackSources->ControlShaftEngagementFeedback.Update( message.ShaftEngagement, sourceNetwork,
                                                                                                         eventFlags );
                    psourceOwner->_pcommonControlFeedbackSources->ControlForcedNeutral.Update( message.ForcedNeutral, sourceNetwork, eventFlags );
                    psourceOwner->_pcommonControlFeedbackSources->ControlGearShiftInhibited.Update( message.GearShiftInhibited, sourceNetwork, eventFlags );
                    psourceOwner->_pcommonControlFeedbackSources->GearboxHighRatioIsEngaged.Update( message.GearboxHighRatioIsEngaged, sourceNetwork, eventFlags );
                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<PropulsionLine>( ControlShaftEngagementFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
            if ( psourceOwner->_pcontrolFeedbackSources != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_pcontrolFeedbackSources->ControlSteeringFeedback.Update( message.Steering, sourceNetwork, eventFlags );
                psourceOwner->_pcontrolFeedbackSources->ControlReverseFeedback.Update( message.Reverse, sourceNetwork, eventFlags );

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionLine>( DirectSurfaceControlFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
            }

            if ( auto* pgearbox = psourceOwner->Gearbox();
                 pgearbox != nullptr )
            {
                pgearbox->UpdateControlGearboxFeedback( message, sourceNetwork, pullTrigger );
            }
        }
    }

    void PropulsionLine::UpdateVectorControlFeedback( const PropulsionVectorControlFeedback& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            if ( psourceOwner->_pcommonControlFeedbackSources != nullptr )
            {
                // NOTE: These 'Common' feedbacks are also updated by UpdateDirectSurfaceControlFeedback which SHOULD not be a problem
                //       as we SHOULD be handling these two PGNs exclusively
                {
                    SourceEvents eventFlags;
                    psourceOwner->_pcommonControlFeedbackSources->ControlThrottleFeedback.Update( message.Throttle, sourceNetwork, eventFlags );
                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<PropulsionLine>( ControlThrottleFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
                {
                    SourceEvents eventFlags;
                    psourceOwner->_pcommonControlFeedbackSources->ControlShaftEngagementFeedback.Update( message.ShaftEngagement, sourceNetwork,
                                                                                                         eventFlags );
                    psourceOwner->_pcommonControlFeedbackSources->ControlForcedNeutral.Update( message.ForcedNeutral, sourceNetwork, eventFlags );
                    psourceOwner->_pcommonControlFeedbackSources->ControlGearShiftInhibited.Update( message.GearShiftInhibited, sourceNetwork, eventFlags );
                    psourceOwner->_pcommonControlFeedbackSources->GearboxHighRatioIsEngaged.Update( message.GearboxHighRatioIsEngaged, sourceNetwork, eventFlags );
                    // Notify users of potential changes, ONLY if this Node is the Leader
                    PullUpdatedTriggerIfRelevant<PropulsionLine>( ControlShaftEngagementFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
            if ( psourceOwner->_pcontrolFeedbackSources != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->_pcontrolFeedbackSources->ControlXFeedback.Update( message.X, sourceNetwork, eventFlags );
                psourceOwner->_pcontrolFeedbackSources->ControlYFeedback.Update( message.Y, sourceNetwork, eventFlags );

                // Notify users of potential changes, ONLY if this Node is the Leader
                PullUpdatedTriggerIfRelevant<PropulsionLine>( VectorControlFeedbackUpdated, *psourceOwner, eventFlags, pullTrigger );
            }

            if ( auto* pgearbox = psourceOwner->Gearbox();
                 pgearbox != nullptr )
            {
                pgearbox->UpdateControlGearboxFeedback( message, sourceNetwork, pullTrigger );
            }
        }
    }

    void PropulsionLine::UpdateSupplyABStatus( const SupplyStatus& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->_psupplyABSources != nullptr ) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_psupplyABSources->SupplyAVoltage.Update( message.SupplyAVoltage, sourceNetwork, eventFlags );
            psourceOwner->_psupplyABSources->SupplyBVoltage.Update( message.SupplyBVoltage, sourceNetwork, eventFlags );
            psourceOwner->_psupplyABSources->SupplyAStatus.Update( message.SupplyAStatus, sourceNetwork, eventFlags );
            psourceOwner->_psupplyABSources->SupplyBStatus.Update( message.SupplyBStatus, sourceNetwork, eventFlags );

            // Notify users of potential changes, ONLY if this Node is the Leader
            PullUpdatedTriggerIfRelevant<PropulsionLine>( SupplyABStatusUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }

    void PropulsionLine::Update( const DirectPropulsionControlFeedback& message,
                                 AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->_pdpInterfaceSources != nullptr ) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_pdpInterfaceSources->DPIsAvailable.Update( message.DPIsAvailable, sourceNetwork, eventFlags );
            psourceOwner->_pdpInterfaceSources->DPIsOverridden.Update( message.DPIsOverridden, sourceNetwork, eventFlags );
            psourceOwner->_pdpInterfaceSources->DPxIsAllowedFlags.Update( message.DPxIsAllowedFlags, sourceNetwork, eventFlags );
            psourceOwner->_pdpInterfaceSources->AzimuthFeedback.Update( message.Azimuth, sourceNetwork, eventFlags );
            psourceOwner->_pdpInterfaceSources->MagnitudeFeedback.Update( message.Magnitude, sourceNetwork, eventFlags );

            // Notify users of potential changes, ONLY if this Node is the Leader
            PullUpdatedTriggerIfRelevant<PropulsionLine>( DPInterfaceUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }

    void PropulsionLine::UpdatePropulsionLineCounters( const PropulsionLineCounters& message,
                                                 AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().PropulsionLine()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->_pjetOperatingTimeSource != nullptr ) )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;
            psourceOwner->_pjetOperatingTimeSource->Update( message.JetOperatingTime, sourceNetwork, eventFlags );
            // Notify users of potential changes, ONLY if this Node is the Leader
            PullUpdatedTriggerIfRelevant<PropulsionLine>( JetOperatingTimeUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }

    bool PropulsionLine::IsAvailable() const
    {
        const auto gearboxState = ControlShaftEngagementFeedback().Value( GearboxState::Unknown );

        return ( ( gearboxState == GearboxState::Drive ) || ( gearboxState == GearboxState::NotFitted ) );
    }

    void PropulsionLine::UpdatePropulsionLineModeDependentSourceTimeouts()
    {
        const PropulsionLineMode mode = _mode.Value( PropulsionLineMode::Unknown );

        if ( _pbackupDemandController != nullptr )
        {
            _pbackupDemandController->SetIsInControl( mode == PropulsionLineMode::Backup );
        }
        if ( _plocalDemandController != nullptr )
        {
            _plocalDemandController->SetIsInControl( mode == PropulsionLineMode::Local );
        }
        if ( ( _pdpInControlPriority != nullptr ) && ( _pdpControllers[0] != nullptr ) )
        {
            const auto dpPriority = _pdpInControlPriority->Value( DirectPropulsionControlPriority::None );
            for ( auto* pdp : _pdpControllers )
            {
                if ( pdp == nullptr )
                {
                    break;
    }
                pdp->UpdateTimeouts( ( mode == PropulsionLineMode::Direct ) && ( pdp->ControlPriority == dpPriority ) );
            }
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
