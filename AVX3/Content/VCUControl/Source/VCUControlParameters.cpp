/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "VCUControlParameters.h"
#include "VCUControl.h"

#include "HJDataUtilities/Convert.h"
#include "GearboxDemandSTM.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;

namespace
{
    // Global Configuration
    DataItem<bool> thrustVectorControlMethodIsEnabled( false );
    DataItem<bool> isLockable( false );
    DataItem<HJTypes::VesselPropulsionType> propulsionType( HJTypes::VesselPropulsionType::InternalCombustion );
    DataItem<bool> isExemptFromRegistration( false );
    DataItem<bool> sduBackupIsFitted( false );
    DataItem<bool> ffsIsFitted( false );
    DataItem<bool> dpIsFitted( false );

    // Hybrid/Electric configuration
    DataItem<bool> hybridBoostModeIsAvailable( false );
    DataItem<bool> hybridBoostModeRequiresButtonHold( false );
    DataItem<bool> hybridGenerationModeIsAvailable( false );
    DataItem<bool> hybridAutomaticModeIsFitted( false );
    DataItem<bool> hybridPowerModeDependsOnBatterySOC( false );

    // Parameters default values are documented in:
    // \\hamctl\Information Libraries\Resources Library\Knowledge\Technology\SoftwareKnowledgeBase.xlsx
    DataItem<HJTypes::PercentageShort> apEngageLimit( HJTypes::PercentageShort::NotFitted );
    DataItem<bool> autopilotPreventsDP( false );

    DataItem<HJTypes::ValidatedUInt8> helmWheelCurveId( 0 );
    DataItem<HJTypes::ValidatedUInt8> helmJoystickCurveId( 0 );
    DataItem<HJTypes::ValidatedUInt8> helmTillerCurveId( 0 );
    DataItem<HJTypes::ValidatedUInt8> steeringJoystickCurveId( 0 );
    DataItem<bool> bucketAssistedSteeringOn( false );
    DataItem<HJTypes::PercentageShort> leverWidth( Convert::IntegerTo<HJTypes::PercentageShort>( 20 ) );
    // Default values are brought from MECS
    DataItem<bool> centreDemandAllocationIsCalculated( true );
    DataItem<HJTypes::PercentageShort> centreDemandAllocationBias( Convert::IntegerTo<HJTypes::PercentageShort>( 25 ) );
    DataItem<HJTypes::PercentageUnipolar> combinedLeverMaximumAsternThrottle( HJTypes::PercentageUnipolar::NotFitted );
    DataItemVector<HJTypes::InputDemandPair, DEPRECATEDVesselControlParameters::MaximumThrottleLeverCurveCount> throttleLeverCurve;

    DataItem<bool> illuminationOffIsAllowed( false );
    DataItem<bool> nightVisionModeIsAllowed( false );

    // Default values are brought from bA1.
    DataItem<HJTypes::PercentageShort> initialMaximumSwayThrottle( Convert::IntegerTo<HJTypes::PercentageShort>( 30 ) );
    DataItem<HJTypes::PercentageShort> initialMaximumAheadThrottle( Convert::IntegerTo<HJTypes::PercentageShort>( 15 ) );
    DataItem<HJTypes::PercentageShort> initialMaximumAsternThrottle( Convert::IntegerTo<HJTypes::PercentageShort>( 15 ) );
    DataItem<HJTypes::PercentageShort> initialMaximumYawThrottle( Convert::IntegerTo<HJTypes::PercentageShort>( 30 ) );
    DataItem<HJTypes::AngleDegrees> initialSwayHeadingCompensation( Convert::IntegerTo<HJTypes::AngleDegrees>( 50 ) );
    DataItem<HJTypes::PercentageShort> initialSwaySurgeCompensation( Convert::IntegerTo<HJTypes::PercentageShort>( 35 ) );
    DataItem<HJTypes::PercentageShort> fullAheadDemand( Convert::IntegerTo<HJTypes::PercentageShort>( 95 ) );
    DataItem<HJTypes::SignalBipolar> zeroInputDeadband( HJTypes::SignalBipolar::NotFitted );
    // Default values are specified in Systems Team SYSML "3Axis Controls.vsd/MISC Gain Maths"
    DataItem<HJTypes::PercentageShort> initialThreeAxisMaximumThrottle( Convert::IntegerTo<HJTypes::PercentageShort>( 40 ) );
    DataItem<HJTypes::PercentageShort> threeAxisIdleThrottleMaximum( Convert::IntegerTo<HJTypes::PercentageShort>( 25 ) );
    DataItem<HJTypes::PercentageShort> threeAxisFullThrottleMinimum( Convert::IntegerTo<HJTypes::PercentageShort>( 50 ) );

    DataItems<HJTypes::JetOffset, DEPRECATEDVesselControlParameters::JetOffsetsCapacity> jetOffsets( { HJTypes::LengthHigh::NotFitted,
                                                                                             HJTypes::Length::NotFitted } );
    DataItems<HJTypes::PropulsionLineLocation, DEPRECATEDVesselControlParameters::JetOffsetsCapacity>
                                                                               jetOffsetLocations( HJTypes::PropulsionLineLocation::Unknown );

    DataItem<HJTypes::TimeInterval> settleTimeout( HJTypes::TimeInterval::NotFitted );
    DataItem<HJTypes::Velocity> surgeStationaryLimit( HJTypes::Velocity::NotFitted );
    DataItem<HJTypes::Velocity> swayStationaryLimit( HJTypes::Velocity::NotFitted );
    DataItem<HJTypes::AngularVelocity> yawStationaryLimit( HJTypes::AngularVelocity::NotFitted );

    DataItem<bool> onlyUseOuterPropulsionLines( false );
    DataItem<bool> allowAdvancedControlsInElectricMode( false );

    /// 2 seconds is a good default for RNLI and simulated feedback
    /// NOTE that Parameter Definitions restrict this to a sensible range (> 0) and do NOT allow "NotFitted" (unless not required).
    /// In any case we don't need any validity or range protection on this value as an out-of-range value is not dangerous.
    /// A '0' value will simply result in a disabled Gearbox (no changes will have time to occur). This will be obvious at the first Gearbox usage.
    /// An invalid or 'NotFitted' value will just be a REALLY long wait time - which in all cases can be escaped with a Button Press
    /// in the case that the Gearbox does not follow up.
    DataItem<HJTypes::TimeInterval> gearChangeWaitTime( Convert::ConstantTo<HJTypes::TimeInterval>( 2 ) );
    /// 30 seconds is a conservatively long amount of time, much longer than it takes the EM to spin up,
    /// but short enough to time out before the operator goes and does something else and forgets about it
    DataItem<HJTypes::TimeInterval> electricShaftEngagementWaitTime( Convert::ConstantTo<HJTypes::TimeInterval>( 30 ) );

    // Default to NotFitted for vessels without automatically-engage-able gearboxes
    DataItem<HJTypes::PercentageBipolarShortish> autoDriveReverseDuctThreshold( HJTypes::PercentageBipolarShortish::NotFitted );
    DataItem<HJTypes::PercentageShortFine> autoDriveThrottleThreshold( HJTypes::PercentageShortFine::NotFitted );
    DataItem<HJTypes::TimeInterval> automaticShaftEngagementTimeout( HJTypes::TimeInterval::NotFitted );
    // Default to no-delay for vessels without automatically-engage-able gearboxes
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    DataItem<HJTypes::TimeInterval> automaticShaftDisengagementDelay( HJTypes::TimeInterval::Minimum );

    PropulsionLineSpecificDataItem<HJTypes::ElectricMachineCoupling> electricMachineCoupling{ HJTypes::ElectricMachineCoupling::NotFitted };

    PropulsionLineSpecificDataItem<HJTypes::ShaftBrakeConfiguration> shaftBrakeConfiguration{ HJTypes::ShaftBrakeConfiguration::NotFitted };
    // Default Effective Range of Vessel Idle Throttle Adjustment is the original 0-25 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx
    DataItem<HJTypes::PercentageShort> maximumIdleThrottleAdjustment( Convert::IntegerTo<HJTypes::PercentageShort>( 25 ) );
    DataItem<HJTypes::PercentageShort> advancedControlIdleThrottleLimit( HJTypes::PercentageShort::NotFitted );
    DataItem<HJTypes::PercentageShort> advancedControlIdleThrottleJack( HJTypes::PercentageShort::NotFitted );

    /// Shore Charging
    DataItem<HamJet::Types::HJTypes::TimeIntervalVeryHigh> shoreChargingChargePermissionExpiryTime( HJTypes::TimeIntervalVeryHigh::NotFitted );

    PropulsionLineSpecificDataItem<HJTypes::PercentageUnipolar> ffsThrottleMaximum( HJTypes::PercentageUnipolar::NotFitted );
    PropulsionLineSpecificDataItem<HJTypes::RatioHighShort> ffsThrottleSensitivityFactor( HJTypes::RatioHighShort::NotFitted );
    DataItem<bool> fifiIsAllowedInThreeAxisControl( false );
}
// Anonymous namespace


void VCUControlParameters::Init()
{
    if ( VCUControl::NodeRecordExists() )
    {
        thrustVectorControlMethodIsEnabled.Set( VCUControl::Configuration().Local.ThrustVectorControlMethodIsEnabled );
        isLockable.Set( VCUControl::Configuration().Local.IsLockable );
        propulsionType.Set( VCUControl::Configuration().Vessel.PropulsionType );

        hybridBoostModeIsAvailable.Set( VCUControl::Configuration().Vessel.HybridBoostModeIsFitted );
        hybridBoostModeRequiresButtonHold.Set( VCUControl::Configuration().Vessel.HybridBoostModeRequiresButtonHold );
        hybridGenerationModeIsAvailable.Set( VCUControl::Configuration().Vessel.HybridGenerationModeIsFitted );
        hybridAutomaticModeIsFitted.Set( VCUControl::Configuration().Vessel.HybridAutomaticModeIsFitted );
        hybridPowerModeDependsOnBatterySOC.Set( VCUControl::Configuration().Vessel.HybridPowerModeDependsOnBatterySOC );

        isExemptFromRegistration.Set( VCUControl::Configuration().Local.IsExemptFromRegistration );
        sduBackupIsFitted.Set( VCUControl::Configuration().Local.SDUBackupIsFitted );
        ffsIsFitted.Set( VCUControl::Configuration().Vessel.FFSIsFitted );
        dpIsFitted.Set( VCUControl::Configuration().Vessel.DPIsFitted );

        apEngageLimit.Set( VCUControl::Parameters().Autopilot.EngageLimit );
        autopilotPreventsDP.Set( VCUControl::Parameters().Autopilot.AutopilotPreventsDP );

        helmWheelCurveId.Set( VCUControl::Parameters().StandardControl.HelmWheelCurveId );
        helmJoystickCurveId.Set( VCUControl::Parameters().StandardControl.HelmJoystickCurveId );
        helmTillerCurveId.Set( VCUControl::Parameters().StandardControl.HelmTillerCurveId );
        steeringJoystickCurveId.Set( VCUControl::Parameters().StandardControl.SteeringJoystickCurveId );
        bucketAssistedSteeringOn.Set( VCUControl::Parameters().StandardControl.BucketAssistedSteeringOn );
        leverWidth.Set( VCUControl::Parameters().StandardControl.LeverWidth );
        centreDemandAllocationIsCalculated.Set( VCUControl::Parameters().StandardControl.CentreDemandAllocationIsCalculated );
        centreDemandAllocationBias.Set( VCUControl::Parameters().StandardControl.CentreDemandAllocationBias );
        combinedLeverMaximumAsternThrottle.Set( VCUControl::Parameters().StandardControl.CombinedLeverMaximumAsternThrottle );

        static_assert( DEPRECATEDVesselControlParameters::MaximumThrottleLeverCurveCount >=
                       VCUControlNodeRecord::ParametersSection::MaximumThrottleLeverCurveCount,
                       "Insufficient storage allocated for Parameter Vector" );
        throttleLeverCurve.Reset();
        for ( uint32_t i = 0; i < VCUControl::Parameters().ThrottleLeverCurveCount; i++ )
        {
            auto& point = VCUControl::Parameters().ThrottleLeverCurve[i];
            throttleLeverCurve.Add( { point.Input, point.Demand } );
        }

        initialMaximumSwayThrottle.Set( VCUControl::Parameters().ThreeAxisControl.InitialMaximumSwayThrottle );
        initialMaximumAheadThrottle.Set( VCUControl::Parameters().ThreeAxisControl.InitialMaximumAheadThrottle );
        initialMaximumAsternThrottle.Set( VCUControl::Parameters().ThreeAxisControl.InitialMaximumAsternThrottle );
        initialMaximumYawThrottle.Set( VCUControl::Parameters().ThreeAxisControl.InitialMaximumYawThrottle );
        initialSwayHeadingCompensation.Set( VCUControl::Parameters().ThreeAxisControl.InitialSwayHeadingCompensation );
        initialSwaySurgeCompensation.Set( VCUControl::Parameters().ThreeAxisControl.InitialSwaySurgeCompensation );
        fullAheadDemand.Set( VCUControl::Parameters().ThreeAxisControl.FullAheadDemand );
        zeroInputDeadband.Set( VCUControl::Parameters().ThreeAxisControl.ZeroInputDeadband );
        initialThreeAxisMaximumThrottle.Set( VCUControl::Parameters().ThreeAxisControl.InitialMaximumThrottle );
        threeAxisIdleThrottleMaximum.Set( VCUControl::Parameters().ThreeAxisControl.IdleThrottleMaximum );
        threeAxisFullThrottleMinimum.Set( VCUControl::Parameters().ThreeAxisControl.FullThrottleMinimum );

        illuminationOffIsAllowed.Set( VCUControl::Parameters().HMI.IlluminationOffIsAllowed );
        nightVisionModeIsAllowed.Set( VCUControl::Parameters().HMI.NightVisionModeIsAllowed );

        for ( uint_fast8_t i = 0; i < DEPRECATEDVesselControlParameters::JetOffsetsCapacity; ++i )
        {
            if ( i < VCUControl::Parameters().JetOffsetsCount )
            {
                // NOTE: This relies HEAVILY on the order being the same between the Jet Offset Parameters and
                // the Propulsion-Line Binding Locations - THEY MUST MATCH!!! And we can't enforce it in code (without changing the Node Record)...
                // PENDING: Do we really need the locations? We could change the jet offsets to be PropulsionLineSpecificDataItem.
                jetOffsets.Set( i, { VCUControl::Parameters().JetOffsets[i].InX,
                                     VCUControl::Parameters().JetOffsets[i].InY } );
                jetOffsetLocations.Set( i, VCUControl::Binding().PropulsionLine[i].PropulsionController.Location );
            }
            else
            {
                jetOffsets.ResetToDefault( i );
                jetOffsetLocations.ResetToDefault( i );
            }
        }

        settleTimeout.Set( VCUControl::Parameters().AdvancedControls.SettleTimeout );
        surgeStationaryLimit.Set( VCUControl::Parameters().AdvancedControls.SurgeStationaryLimit );
        swayStationaryLimit.Set( VCUControl::Parameters().AdvancedControls.SwayStationaryLimit );
        yawStationaryLimit.Set( VCUControl::Parameters().AdvancedControls.YawStationaryLimit );

        onlyUseOuterPropulsionLines.Set( VCUControl::Parameters().AdvancedControls.OnlyUseOuterPropulsionLines );
        allowAdvancedControlsInElectricMode.Set( VCUControl::Parameters().AdvancedControls.AllowAdvancedControlsInElectricMode );

        gearChangeWaitTime.Set( VCUControl::Parameters().GearboxControl.GearChangeWaitTime );
        electricShaftEngagementWaitTime.Set( VCUControl::Parameters().GearboxControl.ElectricShaftEngagementWaitTime );
        autoDriveReverseDuctThreshold.Set( VCUControl::Parameters().GearboxControl.AutomaticShaftEngagementReverseDuctThreshold );
        autoDriveThrottleThreshold.Set( VCUControl::Parameters().GearboxControl.AutomaticShaftEngagementThrottleThreshold );
        automaticShaftEngagementTimeout.Set( VCUControl::Parameters().GearboxControl.AutomaticShaftEngagementDelay );
        // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
        automaticShaftDisengagementDelay.SetOrDefault( IsInRange( VCUControl::Parameters().GearboxControl.AutomaticShaftDisengagementDelay ),
                                                       VCUControl::Parameters().GearboxControl.AutomaticShaftDisengagementDelay );

        // Populate Propulsion Line Specific Data Items
        const auto& ffsThrottleParameters = VCUControl::Parameters().FireFighting.FiFiThrottle;
        for ( uint_fast8_t i = 0; i < VCUControl::Binding().PropulsionLineCount; i++ )
        {
            const auto& propulsionLineData = VCUControl::Binding().PropulsionLine[i].PropulsionController;
            if (const auto& location = propulsionLineData.Location;
                IsValid (location))
            {
                electricMachineCoupling[location].Set( propulsionLineData.ElectricMachineCoupling );
                shaftBrakeConfiguration[location].Set( propulsionLineData.ShaftBrakeConfiguration );
                ffsThrottleMaximum[location].Set( Convert::TypeToWithSpecialValues<HJTypes::PercentageUnipolar>( ffsThrottleParameters[i].Maximum ) );
                ffsThrottleSensitivityFactor[location].Set( Convert::TypeToWithSpecialValues<HJTypes::RatioHighShort>( ffsThrottleParameters[i].Sensitivity ) );
            }
        }

        maximumIdleThrottleAdjustment.Set( VCUControl::Parameters().EngineControl.MaximumIdleThrottleAdjustment );
        advancedControlIdleThrottleLimit.Set( VCUControl::Parameters().EngineControl.AdvancedControlIdleThrottleLimit );
        advancedControlIdleThrottleJack.Set( VCUControl::Parameters().EngineControl.AdvancedControlIdleThrottleJack );
        shoreChargingChargePermissionExpiryTime.Set( VCUControl::Parameters().ShoreCharging.ChargePermissionExpiryTime);

        fifiIsAllowedInThreeAxisControl.Set( VCUControl::Parameters().FireFighting.FFSControl.FiFiIsAllowedInThreeAxisControl );
    }
    else
    {
        thrustVectorControlMethodIsEnabled.ResetToDefault();
        isLockable.ResetToDefault();
        propulsionType.ResetToDefault();
        isExemptFromRegistration.ResetToDefault();
        sduBackupIsFitted.ResetToDefault();
        ffsIsFitted.ResetToDefault();
        dpIsFitted.ResetToDefault();

        hybridBoostModeIsAvailable.ResetToDefault();
        hybridBoostModeRequiresButtonHold.ResetToDefault();
        hybridGenerationModeIsAvailable.ResetToDefault();
        hybridAutomaticModeIsFitted.ResetToDefault();
        hybridPowerModeDependsOnBatterySOC.ResetToDefault();

        apEngageLimit.ResetToDefault();
        autopilotPreventsDP.ResetToDefault();

        helmWheelCurveId.ResetToDefault();
        helmJoystickCurveId.ResetToDefault();
        helmTillerCurveId.ResetToDefault();
        steeringJoystickCurveId.ResetToDefault();
        bucketAssistedSteeringOn.ResetToDefault();
        leverWidth.ResetToDefault();
        centreDemandAllocationIsCalculated.ResetToDefault();
        centreDemandAllocationBias.ResetToDefault();
        combinedLeverMaximumAsternThrottle.ResetToDefault();
        throttleLeverCurve.Reset();

        initialMaximumSwayThrottle.ResetToDefault();
        initialMaximumAheadThrottle.ResetToDefault();
        initialMaximumAsternThrottle.ResetToDefault();
        initialMaximumYawThrottle.ResetToDefault();
        initialSwayHeadingCompensation.ResetToDefault();
        initialSwaySurgeCompensation.ResetToDefault();
        fullAheadDemand.ResetToDefault();
        zeroInputDeadband.ResetToDefault();
        initialThreeAxisMaximumThrottle.ResetToDefault();
        threeAxisIdleThrottleMaximum.ResetToDefault();
        threeAxisFullThrottleMinimum.ResetToDefault();

        illuminationOffIsAllowed.ResetToDefault();
        nightVisionModeIsAllowed.ResetToDefault();

        jetOffsets.ResetToDefault();
        jetOffsetLocations.ResetToDefault();

        settleTimeout.ResetToDefault();
        surgeStationaryLimit.ResetToDefault();
        swayStationaryLimit.ResetToDefault();
        yawStationaryLimit.ResetToDefault();

        onlyUseOuterPropulsionLines.ResetToDefault();
        allowAdvancedControlsInElectricMode.ResetToDefault();

        gearChangeWaitTime.ResetToDefault();
        electricShaftEngagementWaitTime.ResetToDefault();
        autoDriveReverseDuctThreshold.ResetToDefault();
        autoDriveThrottleThreshold.ResetToDefault();
        automaticShaftEngagementTimeout.ResetToDefault();
        automaticShaftDisengagementDelay.ResetToDefault();
        electricMachineCoupling.ForAll( []( auto& data ) { data.ResetToDefault(); } );
        shaftBrakeConfiguration.ForAll( []( auto& shaftBrakeConfiguration ) { shaftBrakeConfiguration.ResetToDefault(); } );
        maximumIdleThrottleAdjustment.ResetToDefault();
        advancedControlIdleThrottleJack.ResetToDefault();
        advancedControlIdleThrottleLimit.ResetToDefault();
        shoreChargingChargePermissionExpiryTime.ResetToDefault();

        ffsThrottleMaximum.ForAll( [] ( auto& data ) { data.ResetToDefault(); } );
        ffsThrottleSensitivityFactor.ForAll( [] ( auto& data ) { data.ResetToDefault(); } );
        fifiIsAllowedInThreeAxisControl.ResetToDefault();
    }
    NewParametersLoaded();
}

bool DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled()
{
    return thrustVectorControlMethodIsEnabled.Value();
}

bool DEPRECATEDVesselControlParameters::IsLockable()
{
    return isLockable.Value();
}

HJTypes::VesselPropulsionType DEPRECATEDVesselControlParameters::PropulsionType()
{
    return propulsionType.Value();
}


bool DEPRECATEDVesselControlParameters::IsExemptFromRegistration()
{
    return isExemptFromRegistration.Value();
}

bool DEPRECATEDVesselControlParameters::SDUBackupIsFitted()
{
    return sduBackupIsFitted.Value();
}

bool DEPRECATEDVesselControlParameters::FFSIsFitted()
{
    return ffsIsFitted.Value();
}

bool DEPRECATEDVesselControlParameters::DPIsFitted()
{
    return dpIsFitted.Value();
}

bool DEPRECATEDVesselControlParameters::HybridBoostModeIsFitted()
{
    return hybridBoostModeIsAvailable.Value();
}

bool DEPRECATEDVesselControlParameters::HybridBoostModeRequiresButtonHold()
{
    return hybridBoostModeRequiresButtonHold.Value();
}

bool DEPRECATEDVesselControlParameters::HybridGenerationModeIsFitted()
{
    return hybridGenerationModeIsAvailable.Value();
}

bool DEPRECATEDVesselControlParameters::HybridAutomaticModeIsFitted()
{
    return hybridAutomaticModeIsFitted.Value();
}

bool DEPRECATEDVesselControlParameters::HybridPowerModeDependsOnBatterySOC()
{
    return hybridPowerModeDependsOnBatterySOC.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::APEngageLimit()
{
    return apEngageLimit.Value();
}

bool DEPRECATEDVesselControlParameters::AutopilotPreventsDP()
{
    return autopilotPreventsDP.Value();
}

HJTypes::ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmWheelCurveId()
{
    return helmWheelCurveId.Value();
}

HJTypes::ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmJoystickCurveId()
{
    return helmJoystickCurveId.Value();
}

HJTypes::ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmTillerCurveId()
{
    return helmTillerCurveId.Value();
}

HJTypes::ValidatedUInt8 DEPRECATEDVesselControlParameters::SteeringJoystickCurveId()
{
    return steeringJoystickCurveId.Value();
}

bool DEPRECATEDVesselControlParameters::BucketAssistedSteeringOn()
{
    return bucketAssistedSteeringOn.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::LeverWidth()
{
    return leverWidth.Value();
}

bool DEPRECATEDVesselControlParameters::CentreDemandAllocationIsCalculated()
{
    return centreDemandAllocationIsCalculated.Value();
}

bool DEPRECATEDVesselControlParameters::ForceEngineIdleOnEntryToRemoteBackup()
{
    // This parameter is not used in AVX. Only for AVX-Express.
    return false;
}

HamJet::Types::HJTypes::PercentageShort DEPRECATEDVesselControlParameters::CentreDemandAllocationBias()
{
    return centreDemandAllocationBias.Value();
}

HJTypes::PercentageUnipolar DEPRECATEDVesselControlParameters::CombinedLeverMaximumAsternThrottle()
{
    return combinedLeverMaximumAsternThrottle.Value();
}

Span<const HJTypes::InputDemandPair*> DEPRECATEDVesselControlParameters::ThrottleLeverCurve()
{
    return throttleLeverCurve.Values();
}

HJTypes::PercentageShort VCUControlParameters::InitialMaximumSwayThrottle()
{
    return initialMaximumSwayThrottle.Value();
}

HJTypes::PercentageShort VCUControlParameters::InitialMaximumAheadThrottle()
{
    return initialMaximumAheadThrottle.Value();
}

HJTypes::PercentageShort VCUControlParameters::InitialMaximumAsternThrottle()
{
    return initialMaximumAsternThrottle.Value();
}

HJTypes::PercentageShort VCUControlParameters::InitialMaximumYawThrottle()
{
    return initialMaximumYawThrottle.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::FullAheadDemand()
{
    return fullAheadDemand.Value();
}

HJTypes::SignalBipolar DEPRECATEDVesselControlParameters::ZeroInputDeadband()
{
    return zeroInputDeadband.Value();
}

HJTypes::AngleDegrees VCUControlParameters::InitialHelmCompensation()
{
    return initialSwayHeadingCompensation.Value();
}

HJTypes::PercentageShort VCUControlParameters::InitialSidewaysAheadDemand()
{
    return initialSwaySurgeCompensation.Value();
}

HJTypes::PercentageShort VCUControlParameters::InitialThreeAxisMaximumThrottle()
{
    return initialThreeAxisMaximumThrottle.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum()
{
    return threeAxisIdleThrottleMaximum.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum()
{
    return threeAxisFullThrottleMinimum.Value();
}

bool DEPRECATEDVesselControlParameters::IlluminationOffIsAllowed()
{
    return illuminationOffIsAllowed.Value();
}

bool DEPRECATEDVesselControlParameters::NightVisionModeIsAllowed()
{
    return nightVisionModeIsAllowed.Value();
}

const HJTypes::JetOffset* DEPRECATEDVesselControlParameters::JetOffsets()
{
    return jetOffsets.Values();
}

HJTypes::PropulsionLineLocation DEPRECATEDVesselControlParameters::JetOffsetLocation( uint_fast8_t instance )
{
    return jetOffsetLocations.Value( instance );
}

HJTypes::JetOffset DEPRECATEDVesselControlParameters::JetOffset( HJTypes::PropulsionLineLocation location )
{
    for ( uint_fast8_t i = 0; i < VCUControl::Parameters().JetOffsetsCount; i++ )
    {
        if ( jetOffsetLocations.Value( i ) == location )
        {
            return jetOffsets.Value( i );
        }
    }
    return jetOffsets.DefaultValue();
}

HJTypes::TimeInterval DEPRECATEDVesselControlParameters::SettleTimeout()
{
    return settleTimeout.Value();
}

HJTypes::Velocity DEPRECATEDVesselControlParameters::SurgeStationaryLimit()
{
    return surgeStationaryLimit.Value();
}

HJTypes::Velocity DEPRECATEDVesselControlParameters::SwayStationaryLimit()
{
    return swayStationaryLimit.Value();
}

HJTypes::AngularVelocity DEPRECATEDVesselControlParameters::YawStationaryLimit()
{
    return yawStationaryLimit.Value();
}

bool DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines()
{
    return onlyUseOuterPropulsionLines.Value();
}

bool DEPRECATEDVesselControlParameters::AllowAdvancedControlsInElectricMode()
{
    return allowAdvancedControlsInElectricMode.Value();
}

HJTypes::TimeInterval DEPRECATEDVesselControlParameters::GearChangeWaitTime()
{
    return gearChangeWaitTime.Value();
}

HJTypes::TimeInterval DEPRECATEDVesselControlParameters::ElectricShaftEngagementWaitTime()
{
    return electricShaftEngagementWaitTime.Value();
}

HJTypes::PercentageBipolarShortish DEPRECATEDVesselControlParameters::AutoDriveReverseDuctThreshold()
{
    return autoDriveReverseDuctThreshold.Value();
}

HJTypes::PercentageShortFine DEPRECATEDVesselControlParameters::AutoDriveThrottleThreshold()
{
    return autoDriveThrottleThreshold.Value();
}

HJTypes::TimeInterval DEPRECATEDVesselControlParameters::AutomaticShaftEngagementTimeout()
{
    return automaticShaftEngagementTimeout.Value();
}

HJTypes::TimeInterval DEPRECATEDVesselControlParameters::AutomaticShaftDisengagementDelay()
{
    // NOTE: ALWAYS returns an In-Range value - which will be '0' if not applicable...
    return automaticShaftDisengagementDelay.Value();
}

HJTypes::ElectricMachineCoupling DEPRECATEDVesselControlParameters::ElectricMachineCoupling( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::ElectricMachineCoupling::NotFitted;
    }
    return electricMachineCoupling[location].Value();
}

HJTypes::ShaftBrakeConfiguration DEPRECATEDVesselControlParameters::ShaftBrakeConfiguration( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::ShaftBrakeConfiguration::NotFitted;
    }
    return shaftBrakeConfiguration[location].Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::MaximumIdleThrottleAdjustment()
{
    return maximumIdleThrottleAdjustment.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleLimit()
{
    return advancedControlIdleThrottleLimit.Value();
}

HJTypes::PercentageShort DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleJack()
{
    return advancedControlIdleThrottleJack.Value();
}

HJTypes::TimeIntervalVeryHigh DEPRECATEDVesselControlParameters::ShoreChargingChargePermissionExpiryTime()
{
    return shoreChargingChargePermissionExpiryTime.Value();
}

HJTypes::PercentageUnipolar DEPRECATEDVesselControlParameters::FFSThrottleMaximum( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::PercentageUnipolar::NotFitted;
    }
    return ffsThrottleMaximum[location].Value();
}

HJTypes::RatioHighShort DEPRECATEDVesselControlParameters::FFSThrottleSensitivityFactor( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::RatioHighShort::NotFitted;
    }
    return ffsThrottleSensitivityFactor[location].Value();
}

bool DEPRECATEDVesselControlParameters::FiFiIsAllowedInThreeAxisControl()
{
    return fifiIsAllowedInThreeAxisControl.Value();
}
