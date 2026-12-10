/// Combined Propulsion Line specific error controlling.
///

// Includes
#include "CombinedPropulsionLineErrorControllerData.h"

#include "GearboxManager.h"
#include "ErrorController.h"
#include "FeedbackManager.h"
#include "ShaftBrakeManager.h"
#include "PropulsionLineSourceTracker.h"
#include "PropulsionOutputController.h"

#include "AVX3SystemTracking/FaultCache.h"
#include "HamRTime/Utilities/LeakyBucket.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Timing;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Not sure why CrossWorks requires template<> here, but it keeps it happy...
template<>
const CombinedPropulsionLineErrorControllerData::ErrorMap CombinedPropulsionLineErrorControllerData::_Data[]
{
    {
        PropulsionLineErrorID::SourceRedundancy,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 101, 10 );
            constexpr Flags fault( CCUControlFaultFlagID::SourceRedundancy );
            return { errorTracker.Update( propulsionLineFaults.IsPresent( fault ) ) };
        }
    },
    {
        PropulsionLineErrorID::ExternalPower,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                CCUControlFaultFlagID::PowerInputAV,
                CCUControlFaultFlagID::PowerInputBV
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::RemoteSupplyPower,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                 CCUControlFaultFlagID::PowerStationA48V,
                 CCUControlFaultFlagID::PowerStationB48V
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::InternalPower,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                CCUControlFaultFlagID::PowerInternal24V,
                CCUControlFaultFlagID::PowerInternal5V,
                CCUControlFaultFlagID::PowerInternal5VJ,
                CCUControlFaultFlagID::PowerInternal3V3,
                CCUControlFaultFlagID::PowerInternal3V3EG,
                CCUControlFaultFlagID::PowerInternal3V3J,
                CCUControlFaultFlagID::PowerInternal13V2,
                CCUControlFaultFlagID::PowerGearboxInputDrive3V8,
                CCUControlFaultFlagID::PowerGearboxInputNeutral3V8,
                CCUControlFaultFlagID::PowerGearboxInputBackflush3V8,
                CCUControlFaultFlagID::PowerOutputPosition,
                CCUControlFaultFlagID::PowerOutputSteering9V,
                CCUControlFaultFlagID::PowerOutputReverse9V,
                CCUControlFaultFlagID::PowerOutputSensorA,
                CCUControlFaultFlagID::PowerOutputSensorB,
                CCUControlFaultFlagID::PowerOutputSensorC,
                CCUControlFaultFlagID::PowerOutputSensorD
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilLevelLow,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpLevel );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilTemperatureHigh,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpTemperature );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilLevelSensor,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpLevelSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilTemperatureSensor,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::JetSteeringPosition,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // We use a Leaky Bucket to condition the check for the actual Fault - if the bucket is Faulty - don't check!
            // Leaky Bucket faults (no control) on a single OOR Output; Heals after 3 in-range Outputs (to give the Jet Controller time to sort its life out)
            static LeakyBucket controlInRange( 255, 1, 255, 100 );
            constexpr Flags fault( CCUControlFaultFlagID::SteeringPositionController );
            // Don't complain about No Jet Steering Control if we have no valid Demands to control it with!!!
            return { !controlInRange.Update( !IsInRange( PropulsionOutputController::SteeringOutput() ) ) &&
                     propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::JetReverseDuctPosition,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // We use a Leaky Bucket to condition the check for the actual Fault - if the bucket is Faulty - don't check!
            // Leaky Bucket faults (no control) on a single OOR Output; Heals after 3 in-range Outputs (to give the Jet Controller time to sort its life out)
            static LeakyBucket controlInRange( 255, 1, 255, 100 );
            constexpr Flags fault( CCUControlFaultFlagID::ReversePositionController );
            // Don't complain about No Jet Reverse Control if we have no valid Demands to control it with!!!
            return { !controlInRange.Update( !IsInRange( PropulsionOutputController::ReverseOutput() ) ) &&
                     propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::JetSteeringFeedback,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 81, 10 );
            return { errorTracker.Update( PropulsionLineSourceTracker::IsJetSteeringFeedbackDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::JetReverseDuctFeedback,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 81, 10 );
            return { errorTracker.Update( PropulsionLineSourceTracker::IsJetReverseFeedbackDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::BackflushThrottleExceeded,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::InBackflushAndThrottleExceeded() };
        }
    },
    {
        PropulsionLineErrorID::BackflushTimeExceeded,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::InBackflushAndTimeExceeded() };
        }
    },
    {
        PropulsionLineErrorID::LostJetFunctionality,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::CurrentController );
            return
            {
                // We can't have lost functionality if we still have redundancy
                ( ( !propulsionLineFaults.SolenoidControlRedundancyIsPresent() &&
                     propulsionLineFaults.IsPresent( fault ) ) ||
                  ( !propulsionLineFaults.JetControllerIsPresent() ) )
            };
        }
    },
    {
        PropulsionLineErrorID::RemoteGearboxDemand,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { PropulsionLineSourceTracker::IsRemoteGearboxDemandDysfunctional() };
        }
    },
    {
        PropulsionLineErrorID::RemoteThrottleDemand,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ( PropulsionLineSourceTracker::IsRemoteThrottleDemandDysfunctional() ||
                       PropulsionLineSourceTracker::IsRemoteVectorDemandDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::LostBackupControlFunctionality,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LostRemoteControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 51, 10 );
            return { errorTracker.Update( !propulsionLineFaults.RemoteControllerIsPresent() ) };
        }
    },
    {
        PropulsionLineErrorID::LostShaftRPM,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::ShaftSpeedSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::ForeignNodes,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // CCUControl Nodes raise this in the Remote Error Controller (same as VCU Nodes )
            return { false };
        }
    },
    {
        PropulsionLineErrorID::NodeRecord,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                CCUControlFaultFlagID::NodeRecordContent,
                CCUControlFaultFlagID::NodeRecordVersion
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::LeaderRedundancy,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 101, 10 );
            constexpr Flags fault( CCUControlFaultFlagID::PropulsionControllerPeer );
            return { errorTracker.Update( propulsionLineFaults.IsPresent( fault ) ) };
        }
    },
    {
        PropulsionLineErrorID::MissingNodes,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // CCUControl Nodes raise this in the Remote Error Controller (same as VCU Nodes )
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ShaftNotRotating,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::ShaftNotRotating );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::ThrottleControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::ThrottleControl );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::PowerRedundancy,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            // PENDING: Verify
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ThrustVectorControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // CCUControl Nodes raise this in the Remote Error Controller (same as VCU Nodes )
            return { false };
        }
    },
    {
        PropulsionLineErrorID::RemoteSteeringDemand,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ( PropulsionLineSourceTracker::IsRemoteSteeringDemandDysfunctional() ||
                       PropulsionLineSourceTracker::IsRemoteVectorDemandDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::RemoteReverseDemand,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ( PropulsionLineSourceTracker::IsRemoteReverseDemandDysfunctional() ||
                       PropulsionLineSourceTracker::IsRemoteVectorDemandDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::ThrottleActuatorRedundancy,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // We only have a Redundancy Error if we have lost one (or both) Throttle Actuators,
            // but we still have throttle control. Otherwise we'll raise the ThrottleControl Error

            constexpr Flags redundancyFaults(
            {
                 CCUControlFaultFlagID::PrimaryThrottleActuator,
                 CCUControlFaultFlagID::SecondaryThrottleActuator
            } );
            constexpr Flags controlFaults( CCUControlFaultFlagID::ThrottleControl );
            return { ( propulsionLineFaults.IsPresent( redundancyFaults ) &&
                       !propulsionLineFaults.IsPresent( controlFaults ) ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilPressureLow,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpPressureLow );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilPressureHigh,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpPressureHigh );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilPressureSensor,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::HydraulicOilPumpPressureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilLevelLow,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::BearingOilLevel );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilTemperatureHigh,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::BearingOilTemperature );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilPressureCritical,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::BearingOilPressureCritical );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilLevelSensor,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::BearingOilLevelSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilTemperatureSensor,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::BearingOilTemperatureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilPressureSensor,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::BearingOilPressureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::GearboxControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( CCUControlFaultFlagID::GearboxActuator );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::SolenoidControlRedundancy,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { !propulsionLineFaults.SolenoidControlRedundancyIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::LocalOnOffInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalThrottleInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalGearboxInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalSteeringInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalReverseInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalNavigationInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalAlarmSilenceInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalDisplayControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::LocalInputLost,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // No such Error is possible in a Combined Propulsion Line
            return { false };
        }
    },
    {
        PropulsionLineErrorID::BackupPrecludedByLocal,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { PropulsionOutputController::BackupIsPrecludedByLocal() };
        }
    },
    {
        PropulsionLineErrorID::SystemConstraintsExceeded,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // CCUControl Nodes raise this in the Remote Error Controller (same as VCU Nodes )
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ElectricMachineFeedback,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING FPH: EHX not supported on CCU yet!
            return { false };
        }
    },
    {
        PropulsionLineErrorID::NetworkIntegrity,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Can't have a problem with the Propulsion-Line Network if there isn't one!!!
            return { false };
        }
    },
    {
        PropulsionLineErrorID::InternalCombustionAndElectricMachineRPMControlConflict,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: SEHX
            return { false };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToEngageGearbox,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: SEHX
            return { false };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToDisengageGearbox,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: SEHX
            return { false };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToEngageAuxiliaryClutch,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: SEHX
            return { false };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToDisengageAuxiliaryClutch,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: SEHX
            return { false };
        }
    },
    {
        PropulsionLineErrorID::UncommandedGearChange,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::UncommandedGearChangeFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::UncommandedAuxiliaryClutchChange,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::UncommandedAuxiliaryClutchChangeFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::UncommandedHighRatioChange,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // NOTE that this is different from the "High Ratio Control Fault" - in the case of an uncommanded change we'll
            // actually end up with both...
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // Fault after 3.2s, heal after 3.2s
            // The decrement value was chosen so that we will signal a fault if the
            // underlying condition is present more than 1 in 2 times on average
            static SimpleLeakyBucket errorTracker( 8, 8 );
            return { errorTracker.Update( GearboxManager::UncommandedHighRatioChangeFaultIsPresent() ) };
        }
    },
    {
        PropulsionLineErrorID::HighRatioControlFailure,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Fault after 1s, heal after 5.1s
            // Note: HighRatioControlIsFaulty has a 7.5s fault trigger time and 5s heal time
            //       HighRatioFeedbackHasFault has a leaky bucket applied with set time = 3.2s and heal time = 6.4s.
            // PENDING: Look for opportunity to remove this leaky bucket here. #10144
            static SimpleLeakyBucket errorTracker( 26, 5 );
            return { errorTracker.Update( GearboxManager::HighRatioControlIsFaulty() ||
                                          GearboxManager::HighRatioFeedbackHasFault() ) };
        }
    },
    {
        PropulsionLineErrorID::JETFighterExternalThrottleDemandTooHigh,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Leaky bucket is applied in FFSController
            return { FFSController::PumpStationThrottleDemandTooHigh() };
        }
    },
    {
        PropulsionLineErrorID::JETFighterExternalThrottleDemandTooLow,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Leaky bucket is applied in FFSController
            return { FFSController::PumpStationThrottleDemandTooLow() };
        }
    },
    {
        PropulsionLineErrorID::JETFighterPumpClutchActive,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Fault after 3.2s, heal after 5.1s
            static SimpleLeakyBucket errorTracker( 8, 5 );
            return { errorTracker.Update( FFSController::PumpClutchInputFaultIsActive() ) };
        }
    },
    {
        PropulsionLineErrorID::JETFighterExternalFaultInput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Fault after 3.2s, heal after 5.1s
            static SimpleLeakyBucket errorTracker( 8, 5 );
            return { errorTracker.Update( FFSController::ExternalFaultInputIsActive() ) };
        }
    },
    {
        PropulsionLineErrorID::ExtendedIO,
        [] ( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: FiFi: Propulsion line extended IO for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::JetShaftFreewheeling,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { FeedbackManager::IsJetFreewheeling() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeActivated,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING:
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeInhibited,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING:
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeEngaged,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ShaftBrakeManager::ShaftBrakeEngagedFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeFollowup,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ShaftBrakeManager::ShaftBrakeFollowupFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeFailure,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ShaftBrakeManager::ShaftBrakeFailureFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeOutput,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING:
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ElectricMachineInterface,
        []( const CombinedPropulsionLineFaultCache& faults )->ErrorData
        {
            // PENDING FPH: EHX not supported on CCU yet!
            return { false };
        }
    },
    {
        PropulsionLineErrorID::ElectricMachineControlComms,
        []( const CombinedPropulsionLineFaultCache& faults )->ErrorData
        {
            // PENDING FPH: EHX not supported on CCU yet!
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByLocal,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByBackup,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByRemoteOverride,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByDirect1,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByDirect2,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedEmergencyDisengage,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedEngineLocal,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedGearboxNotInDrive,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedNoGearboxControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedNoEngineControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedNoJetControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedInvalidDemand,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::NoDPxControl,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },
    {
        PropulsionLineErrorID::DPRedundancy,
        []( const CombinedPropulsionLineFaultCache& propulsionLineFaults )->ErrorData
        {
            // PENDING: DP: DP for AVXexpress
            return { false };
        }
    },

// TooManyErrors is not included in this structure, that is handled by the Error Controller itself.
};
