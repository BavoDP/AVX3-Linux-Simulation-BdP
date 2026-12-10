/// Propulsion Line specific error controlling.
///

// Includes
#include "AVX3SystemTracking/FaultCache.h"
#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HJTypes/Utilities.h"

#include "PCUPropulsionLine.h"
#include "ErrorController.h"
#include "PropulsionControlParameters.h"
#include "PropulsionControlAdjustments.h"
#include "PropulsionLineErrorControllerData.h"
#include "GearboxManager.h"
#include "FeedbackManager.h"
#include "PropulsionLineSourceTracker.h"
#include "PropulsionOutputController.h"
#include "PowertrainOutput.h"
#include "ShaftBrakeManager.h"
#include "EmergencyDisengageMonitor.h"
#include "EngineStateManager.h"
#include "DPInterface.h"
#include "Utilities.h"
#include "Context.h"
#include "Cyclers.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Timing;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;


// Not sure why CrossWorks requires template<> here, but it keeps it happy...
template<>
const PropulsionLineErrorControllerData::ErrorMap PropulsionLineErrorControllerData::_Data[]
{
    {
        PropulsionLineErrorID::SourceRedundancy,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 101, 10 );
            // JCUControlNodes are Single network nodes - don't have source redundancy faults.
            constexpr Flags pcufault( PCUPropulsionLineFaultFlagID::SourceRedundancy );
            constexpr Flags lcufault( LCULocalControlFaultFlagID::SourceRedundancy );
            return { errorTracker.Update( propulsionLineFaults.IsPresent( pcufault ) ||
                                          propulsionLineFaults.IsPresent( lcufault ) ) };
        }
    },
    {
        PropulsionLineErrorID::ExternalPower,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                PCUPropulsionLineFaultFlagID::PowerInputA24V,
                PCUPropulsionLineFaultFlagID::PowerInputB24V
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::RemoteSupplyPower,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                 PCUPropulsionLineFaultFlagID::PowerOutputSystemRingBus24V,
                 PCUPropulsionLineFaultFlagID::PowerOutputSystemRingBus48V
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::InternalPower,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags jcufaults(
            {
                JCUControlFaultFlagID::PowerInput48V,
                JCUControlFaultFlagID::PowerOutputPosition5V,
                JCUControlFaultFlagID::PowerOutputSensor5V,
                JCUControlFaultFlagID::PowerOutputJHPU5V,
                JCUControlFaultFlagID::PowerOutputFlex12V,
                JCUControlFaultFlagID::PowerOutputRPM12V,
                JCUControlFaultFlagID::PowerInternal5V,
                JCUControlFaultFlagID::PowerInternal13V6,
                JCUControlFaultFlagID::PowerInternal12V,
                JCUControlFaultFlagID::PowerInternal3V3
            } );
            constexpr Flags pcufaults(
            {
                PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA24V,
                PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB24V,
                PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusA48V,
                PCUPropulsionLineFaultFlagID::PowerOutputPropulsionLineBusB48V,
                PCUPropulsionLineFaultFlagID::PowerOutputGearboxExternal24V,
                PCUPropulsionLineFaultFlagID::PowerOutputGearboxInternal24V,
                PCUPropulsionLineFaultFlagID::PowerInternal5V,
                PCUPropulsionLineFaultFlagID::PowerInternal5VS,
                PCUPropulsionLineFaultFlagID::PowerInternal5VIA,
                PCUPropulsionLineFaultFlagID::PowerInternal5VIB,
                PCUPropulsionLineFaultFlagID::PowerInternal5VM,
                PCUPropulsionLineFaultFlagID::PowerInternal3V3M,
                PCUPropulsionLineFaultFlagID::PowerInternal3V3
            } );
            constexpr Flags lcufaults(
            {
                LCULocalControlFaultFlagID::PowerInternal3V3,
                LCULocalControlFaultFlagID::PowerInternal5V,
                LCULocalControlFaultFlagID::PowerInput24V,
                LCULocalControlFaultFlagID::PowerBacklight20V
            } );
            constexpr Flags pcxufaults(
            {
                PCXUInputOutputFaultFlagID::PowerInternal3V3M,
                PCXUInputOutputFaultFlagID::PowerInternal3V3,
                PCXUInputOutputFaultFlagID::PowerInternal5V,
                PCXUInputOutputFaultFlagID::PowerInput48V
            } );

            return
            {
                propulsionLineFaults.IsPresent( jcufaults ) ||
                propulsionLineFaults.IsPresent( pcufaults ) ||
                propulsionLineFaults.IsPresent( lcufaults ) ||
                propulsionLineFaults.IsPresent( pcxufaults )
            };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilLevelLow,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpLevel );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilTemperatureHigh,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpTemperature );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilLevelSensor,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpLevelSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilTemperatureSensor,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::JetSteeringPosition,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // We use a Leaky Bucket to condition the check for the actual Fault - if the bucket is Faulty - don't check!
            // Leaky Bucket faults (no control) on a single OOR Output; Heals after 3 in-range Outputs (to give the Jet Controller time to sort its life out)
            static LeakyBucket controlInRange( 255, 1, 255, 100 );
            constexpr Flags fault( JCUControlFaultFlagID::SteeringPositionController );
            // Don't complain about No Jet Steering Control if we have no valid Demands to control it with!!!
            return { !controlInRange.Update( !IsInRange( PropulsionOutputController::SteeringOutput() ) ) &&
                     propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::JetReverseDuctPosition,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // We use a Leaky Bucket to condition the check for the actual Fault - if the bucket is Faulty - don't check!
            // Leaky Bucket faults (no control) on a single OOR Output; Heals after 3 in-range Outputs (to give the Jet Controller time to sort its life out)
            static LeakyBucket controlInRange( 255, 1, 255, 100 );
            constexpr Flags fault( JCUControlFaultFlagID::ReversePositionController );
            // Don't complain about No Jet Reverse Control if we have no valid Demands to control it with!!!
            return { !controlInRange.Update( !IsInRange( PropulsionOutputController::ReverseOutput() ) ) &&
                     propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::JetSteeringFeedback,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 81, 10 );
            return { errorTracker.Update( PropulsionLineSourceTracker::IsJetSteeringFeedbackDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::JetReverseDuctFeedback,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 81, 10 );
            return { errorTracker.Update( PropulsionLineSourceTracker::IsJetReverseFeedbackDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::BackflushThrottleExceeded,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::InBackflushAndThrottleExceeded() };
        }
    },
    {
        PropulsionLineErrorID::BackflushTimeExceeded,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::InBackflushAndTimeExceeded() };
        }
    },
    {
        PropulsionLineErrorID::LostJetFunctionality,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::CurrentController );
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
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { PropulsionLineSourceTracker::IsRemoteGearboxDemandDysfunctional() };
        }
    },
    {
        PropulsionLineErrorID::RemoteThrottleDemand,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ( PropulsionLineSourceTracker::IsRemoteThrottleDemandDysfunctional() ||
                       PropulsionLineSourceTracker::IsRemoteVectorDemandDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::LostBackupControlFunctionality,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { !propulsionLineFaults.BackupControllerIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::LostRemoteControl,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 51, 10 );
            return { errorTracker.Update( !propulsionLineFaults.RemoteControllerIsPresent() ) };
        }
    },
    {
        PropulsionLineErrorID::LostShaftRPM,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::ShaftSpeedSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::ForeignNodes,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::UnexpectedUnitSeen );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::NodeRecord,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags jcuFaults(
            {
                JCUControlFaultFlagID::NodeRecordContent,
                JCUControlFaultFlagID::NodeRecordVersion
            } );
            // PENDING: What about the other Nodes?
            return { propulsionLineFaults.IsPresent( jcuFaults ) };
        }
    },
    {
        PropulsionLineErrorID::LeaderRedundancy,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            static InstantlyHealingLeakyBucket errorTracker( 101, 10 );
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::PropulsionControllerPeer );
            return { errorTracker.Update( propulsionLineFaults.IsPresent( fault ) ) };
        }
    },
    {
        PropulsionLineErrorID::MissingNodes,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // The Missing Nodes Error is only present if the fault was present at startup and hasn't healed since.
            // "startup" is defined here as the first 20 seconds.
            static const uint32_t startupTime = 20000;
            static ExpiryTimer startupTimer( startupTime );
            static bool wasPresentAtStartup = false;
            static bool hasHealedSinceStartup = false;

            bool isActive = false;
            if ( hasHealedSinceStartup )
            {
                // Don't bother checking, we'll never set this error again
            }
            else
            {
                constexpr Flags fault( PCUPropulsionLineFaultFlagID::ExpectedNodeMissing );
                isActive = propulsionLineFaults.IsPresent( fault );
            }

            if ( startupTimer.IsExpired() )
            {
                startupTimer.Stop();
                wasPresentAtStartup = isActive;
            }

            if ( wasPresentAtStartup && !isActive )
            {
                hasHealedSinceStartup = true;
            }
            return { ( wasPresentAtStartup && !hasHealedSinceStartup ) };
        }
    },
    {
        PropulsionLineErrorID::ShaftNotRotating,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::ShaftNotRotating );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::ThrottleControl,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Note that the faulty condition has a leaky bucket applied.
            // Set time is 300 ms, heal immediately.
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::ThrottleControl );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::PowerRedundancy,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                PCUPropulsionLineFaultFlagID::PowerInternal5VIA,
                PCUPropulsionLineFaultFlagID::PowerInternal5VIB
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::ThrustVectorControl,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::ThrustVectorControl );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::RemoteSteeringDemand,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ( PropulsionLineSourceTracker::IsRemoteSteeringDemandDysfunctional() ||
                       PropulsionLineSourceTracker::IsRemoteVectorDemandDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::RemoteReverseDemand,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { ( PropulsionLineSourceTracker::IsRemoteReverseDemandDysfunctional() ||
                       PropulsionLineSourceTracker::IsRemoteVectorDemandDysfunctional() ) };
        }
    },
    {
        PropulsionLineErrorID::ThrottleActuatorRedundancy,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // We only have a Redundancy Error if we have lost one (or both) Throttle Actuators,
            // but we still have throttle control. Otherwise we'll raise the ThrottleControl Error

            constexpr Flags redundancyFaults(
            {
                 PCUPropulsionLineFaultFlagID::PrimaryThrottleActuator,
                 PCUPropulsionLineFaultFlagID::SecondaryThrottleActuator
            } );
            constexpr Flags controlFaults( PCUPropulsionLineFaultFlagID::ThrottleControl );
            return { ( propulsionLineFaults.IsPresent( redundancyFaults ) &&
                       !propulsionLineFaults.IsPresent( controlFaults ) ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilPressureLow,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpPressureLow );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilPressureHigh,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpPressureHigh );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::HydraulicOilPressureSensor,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::HydraulicOilPumpPressureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilLevelLow,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::BearingOilLevel );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilTemperatureHigh,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::BearingOilTemperature );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilPressureCritical,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::BearingOilPressureCritical );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilLevelSensor,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::BearingOilLevelSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilTemperatureSensor,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::BearingOilTemperatureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::BearingOilPressureSensor,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( JCUControlFaultFlagID::BearingOilPressureSensor );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::GearboxControl,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::GearboxActuator );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::SolenoidControlRedundancy,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { !propulsionLineFaults.SolenoidControlRedundancyIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::LocalOnOffInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( LCULocalControlFaultFlagID::OnOffButton );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::LocalThrottleInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                LCULocalControlFaultFlagID::RPMPlusButton,
                LCULocalControlFaultFlagID::RPMMinusButton
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::LocalGearboxInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( LCULocalControlFaultFlagID::GearboxButton );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::LocalSteeringInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                LCULocalControlFaultFlagID::SteeringPlusButton,
                LCULocalControlFaultFlagID::SteeringMinusButton
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::LocalReverseInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                LCULocalControlFaultFlagID::ReversePlusButton,
                LCULocalControlFaultFlagID::ReverseMinusButton
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::LocalNavigationInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                LCULocalControlFaultFlagID::UpButton,
                LCULocalControlFaultFlagID::DownButton,
                LCULocalControlFaultFlagID::EnterButton,
                LCULocalControlFaultFlagID::EscButton
            } );
            return { propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::LocalAlarmSilenceInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( LCULocalControlFaultFlagID::AlarmSilenceButton );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::LocalDisplayControl,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( LCULocalControlFaultFlagID::DisplayControl );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::LocalInputLost,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { PCUPropulsionLine::NodeRecordExists() &&
                     PCUPropulsionLine::Binding().LocalControllerIsFitted &&
                     !propulsionLineFaults.LocalControllerIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::BackupPrecludedByLocal,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { PropulsionOutputController::BackupIsPrecludedByLocal() };
        }
    },
    {
        PropulsionLineErrorID::SystemConstraintsExceeded,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags jcufaults( JCUControlFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags lcufaults( LCULocalControlFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags pcufaults( PCUPropulsionLineFaultFlagID::SystemConstraintsExceeded );
            constexpr Flags pcxufault( PCXUInputOutputFaultFlagID::SystemConstraintsExceeded );

            return
            {
                propulsionLineFaults.IsPresent( jcufaults ) ||
                propulsionLineFaults.IsPresent( lcufaults ) ||
                propulsionLineFaults.IsPresent( pcufaults ) ||
                propulsionLineFaults.IsPresent( pcxufault )
            };
        }
    },
    {
        PropulsionLineErrorID::ElectricMachineFeedback,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return
            {
                Utilities::ElectricMachineOutputIsFitted( PropulsionControlParameters::PropulsionType() ) &&
                PropulsionLineSourceTracker::IsElectricMachineFeedbackDysfunctional()
            };
        }
    },
    {
        PropulsionLineErrorID::NetworkIntegrity,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Look for Faults from the JCU - it is pretty good at detecting these Faults as it only tracks PCUs...
            constexpr Flags jcufaults( JCUControlFaultFlagID::NetworkIntegrity );
            return { propulsionLineFaults.IsPresent( jcufaults ) };
        }
    },
    {
        PropulsionLineErrorID::InternalCombustionAndElectricMachineRPMControlConflict,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { PowertrainOutput::Controller().InternalCombustionAndElectricMachineRPMControlConflictIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToEngageGearbox,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { OutputController::GearboxHasFailedToEngage() };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToDisengageGearbox,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { OutputController::GearboxHasFailedToDisengage() };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToEngageAuxiliaryClutch,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { OutputController::AuxiliaryClutchHasFailedToEngage() };
        }
    },
    {
        PropulsionLineErrorID::HybridTransitionFailedToDisengageAuxiliaryClutch,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { OutputController::AuxiliaryClutchHasFailedToDisengage() };
        }
    },
    {
        PropulsionLineErrorID::UncommandedGearChange,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // Fault after 3.2s, heal after 3.2s
            // The decrement value was chosen so that we will signal a fault if the
            // underlying condition is present more than 1 in 2 times on average
            static SimpleLeakyBucket errorTracker( 8, 8 );
            return { errorTracker.Update( GearboxManager::UncommandedGearChangeFaultIsPresent() ) };
        }
    },
    {
        PropulsionLineErrorID::UncommandedAuxiliaryClutchChange,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // Fault after 3.2s, heal after 3.2s
            // The decrement value was chosen so that we will signal a fault if the
            // underlying condition is present more than 1 in 2 times on average
            static SimpleLeakyBucket errorTracker( 8, 8 );
            return { errorTracker.Update( GearboxManager::UncommandedAuxiliaryClutchChangeFaultIsPresent() ) };
        }
    },
    {
        PropulsionLineErrorID::UncommandedHighRatioChange,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // NOTE that this is different from the "High Ratio Control Fault" - in the case of an uncommanded change we'll
            // actually end up with both...
            static_assert( ErrorController::ErrorControllerPollIntervalInMs == 100, "Leaky bucket here assumes 100 ms poll time." );
            // Fault after 5.1s, heal after 3.2s
            static SimpleLeakyBucket errorTracker( 5, 8 );
            return { errorTracker.Update( GearboxManager::UncommandedHighRatioChangeFaultIsPresent() ) };
        }
    },
    {
        PropulsionLineErrorID::HighRatioControlFailure,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            return { GearboxManager::HighRatioControlIsFaulty() ||
                     GearboxManager::HighRatioFeedbackHasFault() };
        }
    },
    {
        PropulsionLineErrorID::JETFighterExternalThrottleDemandTooHigh,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Leaky bucket is applied in FFSController
            return { FFSController::PumpStationThrottleDemandTooHigh() };
        }
    },
    {
        PropulsionLineErrorID::JETFighterExternalThrottleDemandTooLow,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Leaky bucket is applied in FFSController
            return { FFSController::PumpStationThrottleDemandTooLow() };
        }
    },
    {
        PropulsionLineErrorID::JETFighterPumpClutchActive,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Fault after 5.1s, heal after 5.1s
            static SimpleLeakyBucket errorTracker( 5, 5 );
            return { errorTracker.Update( FFSController::PumpClutchInputFaultIsActive() ) };
        }
    },
    {
        PropulsionLineErrorID::JETFighterExternalFaultInput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            // Fault after 3.2s, heal after 5.1s
            static SimpleLeakyBucket errorTracker( 8, 5 );
            return { errorTracker.Update( FFSController::ExternalFaultInputIsActive() ) };
        }
    },
    {
        PropulsionLineErrorID::ExtendedIO,
        [] ( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags faults(
            {
                PCXUInputOutputFaultFlagID::DigitalOutputDevice,
                PCXUInputOutputFaultFlagID::DigitalInputDevice,
                PCXUInputOutputFaultFlagID::AnalogIOControlA,
                PCXUInputOutputFaultFlagID::AnalogDeviceA,
                PCXUInputOutputFaultFlagID::AnalogIOControlB,
                PCXUInputOutputFaultFlagID::AnalogDeviceB,
            });

            return { PropulsionLineSourceTracker::IsExtendedInputDysfunctional() ||
                     propulsionLineFaults.IsPresent( faults ) };
        }
    },
    {
        PropulsionLineErrorID::JetShaftFreewheeling,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
           return
           {
               FeedbackManager::IsJetFreewheeling() &&
               !ShaftBrakeManager::IsShaftBrakeActive() &&
               !ShaftBrakeManager::ShaftBrakeFailureFaultIsPresent()
           };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeActivated,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            //PENDING:
           return { false };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeInhibited,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            //PENDING:
           return { false };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeEngaged,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
           return { ShaftBrakeManager::ShaftBrakeEngagedFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeFollowup,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
           return { ShaftBrakeManager::ShaftBrakeFollowupFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeFailure,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
           return { ShaftBrakeManager::ShaftBrakeFailureFaultIsPresent() };
        }
    },
    {
        PropulsionLineErrorID::ShaftBrakeOutput,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::ShaftBrakeOutput );
            return { propulsionLineFaults.IsPresent( fault ) };
        }
    },
    {
        PropulsionLineErrorID::ElectricMachineInterface,
        []( const PropulsionLineFaultCache& faults )->ErrorData
        {
            // It's not an Error to not have an Electric Machine Interface, if none is fitted.
            return
            {
                Utilities::ElectricMachineOutputIsFitted( PropulsionControlParameters::PropulsionType() ) &&
                !faults.ElectricMachineInterfaceIsPresent()
            };
        }
    },
    {
        PropulsionLineErrorID::ElectricMachineControlComms,
        []( const PropulsionLineFaultCache& faults )->ErrorData
        {
            // Note: Should be kept consistent with the criteria for the ElectricalSystemDirector's
            // ExternalCommunicationsLost function, in the ESIUControlInterface NodeApp.
            constexpr Flags esiuControlInterfaceFaults(
            {
                ESIUControlInterfaceFaultFlagID::ECSDataConnection,
                ESIUControlInterfaceFaultFlagID::ECSModbusConnection,
                ESIUControlInterfaceFaultFlagID::ECSEthernetCommunication,
                ESIUControlInterfaceFaultFlagID::ECSModbusCommunication,
                ESIUControlInterfaceFaultFlagID::ECSTimeout,
            } );
            return { faults.IsPresent( esiuControlInterfaceFaults ) };
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByLocal,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( PropulsionOutputController::Mode() == PropulsionLineMode::Local ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByBackup,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( PropulsionOutputController::Mode() == PropulsionLineMode::Backup ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByRemoteOverride,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           // Only complain when we're not in the enabled mode
                                           // i.e. We've been booted out of direct, or booted into another DP mode
                                            ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ||
                                              ( ( mode == PropulsionLineMode::Direct ) && ( PropulsionOutputController::DPPriority() != cycler.DPPriority() ) ) ) &&
                                            ( ( PropulsionControlAdjustments::DPOverride() == Discrete::On ) ||
                                              !DPInterface::AllowedDPs().Contains( cycler.DPPriority() ) ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByDirect1,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            // Only DP2 and 3 can be denied by DP1...
            return cycler.CreateErrorData( ( cycler.DPPriority() != DirectPropulsionControlPriority::One ) &&
                                           ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( PropulsionOutputController::ActiveDPInterface() != nullptr ) &&
                                           ( PropulsionOutputController::ActiveDPInterface()->ControlPriority == DirectPropulsionControlPriority::One ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedByDirect2,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            // Only DP3 can be denied by DP2...
            return cycler.CreateErrorData( ( cycler.DPPriority() == DirectPropulsionControlPriority::Three ) &&
                                           ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( PropulsionOutputController::ActiveDPInterface() != nullptr ) &&
                                           ( PropulsionOutputController::ActiveDPInterface()->ControlPriority == DirectPropulsionControlPriority::Two ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedEmergencyDisengage,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ) &&
                                           // Disengage system is Active
                                           EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedEngineLocal,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ) &&
                                           // Engine is in Local
                                           EngineStateManager::EngineInLocal() );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedGearboxNotInDrive,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ) &&
                                           // Gearbox demand or feedback is NOT Drive...
                                           ( !HJTypes::Utilities::GearIsDrive( GearboxManager::Gear() ) ||
                                             !HJTypes::Utilities::GearIsDrive( PowertrainOutput::Controller().PhysicalGearboxOutput() ) ) &&
                                           // ... but not 'cos of Emergency Disengage - that has its own Error
                                           !EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedNoGearboxControl,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ) &&
                                           // Gearbox control fault (after redundancies) - NOTE that we don't care about Backflush...
                                           ( GearboxManager::DriveOutputHasFault() ||
                                             GearboxManager::NeutralOutputHasFault() ||
                                             GearboxManager::GearboxFeedbackHasFault() ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedNoEngineControl,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ) &&
                                           // Engine control fault (after redundancies and leaky bucket)
                                           ( ThrottleManager::ThrottleControlFaultIsPresent() &&
                                             // NOTE that Electric-Only vessels don't require throttle control...
                                             !AVX3::Utilities::VesselIsElectricOnly( PropulsionControlParameters::PropulsionType() ) ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedNoJetControl,
        []( const PropulsionLineFaultCache& propulsionLineFaults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ) &&
                                           // Don't complain about "No Jet Control" if we have no valid Demands to control it with!!!
                                           !PropulsionLineSourceTracker::IsDPDemandDysfunctional( cycler.DPPriority() ) &&
                                           ( !PropulsionOutputController::HaveJetControl() ||
                                             !JetModelManager::ThrustVectorControlMethodIsAvailable() ) );
        }
    },
    {
        PropulsionLineErrorID::DPxDeniedInvalidDemand,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            const auto* pdp = PropulsionOutputController::DPxInterface( cycler.DPPriority() );
            const auto mode = PropulsionOutputController::Mode();
            // NOTE that the DPIU has to be PRESENT for Enable to be Discrete::On - if we lose the DPIU altogether
            // we raise a different Error (NoDPxControl)
            return cycler.CreateErrorData( ( pdp != nullptr ) && pdp->Enable().Equals( Discrete::On ) &&
                                           // Only complain when we're not in the enabled mode
                                           // i.e. We've been booted out of direct, or booted into another DP mode
                                            ( ( mode == PropulsionLineMode::Remote ) || ( mode == PropulsionLineMode::ThrottleShutdown ) ||
                                              ( ( mode == PropulsionLineMode::Direct ) && ( PropulsionOutputController::DPPriority() != cycler.DPPriority() ) ) ) &&
                                           // Direct propulsion interface fault (after redundancies)
                                           // - NOTE that ALL we care about for this condition is that we have VALID INPUT DEMANDS from the DPI - NOTHING ELSE!
                                           PropulsionLineSourceTracker::IsDPDemandDysfunctional( cycler.DPPriority() ) );
        }
    },
    {
        PropulsionLineErrorID::NoDPxControl,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            // We have to go the long way thru the System Model as the PropulsionOutputController doesn't initialise DP Interfaces until
            // it hears from them - and we want to check for ABSENCE! Including from startup!
            if ( const auto* ppline = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
                 ppline != nullptr )
            {
                // PENDING: Systems wants to move these DeviceFaults to their own Alarm - rather than reusing the NoDPxControl
                // see tickets http://hamctl/trac/ticket/10132 and http://hamctl/trac/ticket/10133
                constexpr Flags deviceFaults(
                {
                    DPIUExternalInterfaceFaultFlagID::DigitalOutputDevice,
                    DPIUExternalInterfaceFaultFlagID::DigitalInputDevice,
                    DPIUExternalInterfaceFaultFlagID::AnalogIOControlA,
                    DPIUExternalInterfaceFaultFlagID::AnalogIOControlB,
                } );

                const auto* pdp = ppline->DirectPropulsionController( cycler.DPPriority() );
                const auto* pdpiu = (pdp != nullptr) ? pdp->BoundUnit()
                                                     : nullptr;
                const auto* pmuxOwningNode = (pdpiu != nullptr) ? pdpiu->MuxOwningNode()
                                                                : nullptr;
                bool lostControl = (pmuxOwningNode != nullptr) && pmuxOwningNode->FaultIsPresent( deviceFaults );

                // We use the 'Enable' signal as our indicator for general availability of the DPx interface
                // If it is missing (either lost or never seen) or in error, we will flag the Error
                return cycler.CreateErrorData( ( pdp != nullptr ) && ( pdp->Enable().IsDysfunctional() || lostControl ) );
            }
            return { false, 0u, false };
        }
    },
    {
        PropulsionLineErrorID::DPRedundancy,
        []( const PropulsionLineFaultCache& faults ) -> ErrorData
        {
            static DPICycler cycler( Context::PropulsionLineLocation() );
            if ( const auto* ppline = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
                 ppline != nullptr )
            {
                constexpr Flags deviceFaults(
                {
                    DPIUExternalInterfaceFaultFlagID::DigitalOutputDevice,
                    DPIUExternalInterfaceFaultFlagID::DigitalInputDevice,
                    DPIUExternalInterfaceFaultFlagID::AnalogIOControlA,
                    DPIUExternalInterfaceFaultFlagID::AnalogIOControlB,
                } );

                const auto* pdp = ppline->DirectPropulsionController( cycler.DPPriority() );
                const auto* pdpiu = (pdp != nullptr) ? Caster::Cast<DirectPropulsionInterfaceUnit>( pdp->BoundUnit() )
                                                     : nullptr;
                const auto* pmuxNonOwner = (pdpiu != nullptr) ? pdpiu->MuxNonOwningNode()
                                                              : nullptr;
                // We've lost redundancy when the mux non-owning node has the fault (mux owners failts are covered by NoDPxControl, above)
                bool lostRedundancy = (pmuxNonOwner != nullptr) && pmuxNonOwner->FaultIsPresent( deviceFaults );

                return cycler.CreateErrorData( lostRedundancy );
            }
            return { false, 0u, false };
        }
    }
    // TooManyErrors is not included in this structure, that is handled by the Error Controller itself.

};
