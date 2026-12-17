/// Remote specific notification controlling.
///

// Includes
#include "RemoteNotificationController.h"
#include "AutopilotController.h"
#include "RemoteActionMonitor.h"
#include "RemoteSourceTracker.h"
#include "ControlModeManager.h"
#include "Utilities.h"
#include "RemoteBackupController.h"
#include "VesselControlParameters.h"
#include "RemoteNotificationDelayTimers.h"

#include "ErrorController.h"
#include "MembershipManager.h"
#include "NotificationContract.h"
#include "NotificationDataUtilities.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Layout/Checks/PropulsionLineCheck.h"

//#include "DanfossECSModel/SystemConstraints.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Timing/Hibernator.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/Enum.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::RTE;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;

using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;

using namespace HamJet::Data::Utilities;



// Constant Data
// Forward declaring these functions so that they can remain static AND define the map first for better readability.
static bool AlarmBackupActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteBackupActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetFreewheelingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmAutopilotControllerErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmControlSystemPowerFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmSystemRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetSteeringControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetReverseControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetSteeringFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetReverseFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupInputSomeLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupInputAllLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftRPMSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmSystemBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmThrottleControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool WarnBackflushEngagedTooLongIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnBackflushThrottleTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmRemoteTakeControlInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionSystemLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteThrottleDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteGearboxDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteSteeringDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteReverseDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmDisplayNavigationInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnDisplayAcknowledgeInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool WarnNoRemoteControlSetInControlErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmJetShaftNotRotatingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool WarnJETanchorNoDifferentialGPSIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmJETanchorMaximumThrustIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnJETanchorMaximumThrustIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
// Notification behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
//  * Maximum Thrust Time: 5 minutes (delay in Fault and Error) < warning < 10 minutes (5 minutes since warning) <= alarm
static HamJet::RTE::Timing::ExpiryTimer _jetanchorMaximumThrustAlarmTimer;
static const uint32_t _JETanchorMaximumThrustAlarmTimeLimit = 5 * 60 * 1000;

static bool AlarmJETanchorCannotHoldPositionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnJETanchorCannotHoldPositionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
// Notification behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
//  * Position Error: 5m <= warning < 10m <= alarm
// PENDING: http://hamctl/trac/ticket/9233 should also decide what to do with these. These are parameterised in the BT devbranch, but are tied up with other BT Parameters.
// To allow us to attempt to slacken off the tune for SailGP on Aria, we increase these hardcoded Warning/Alarm thresholds:
//static const HJTypes::DistanceLowBipolar _JETanchorCannotHoldPositionAlarmLimit = Convert::IntegerTo<HJTypes::DistanceLowBipolar>( 20 );
//static const HJTypes::DistanceLowBipolar _JETanchorCannotHoldPositionWarningLimit = Convert::IntegerTo<HJTypes::DistanceLowBipolar>( 15 );
static const DistanceLowBipolar _JETanchorCannotHoldPositionAlarmLimit = Convert::IntegerTo<DistanceLowBipolar>( 10 );
static const DistanceLowBipolar _JETanchorCannotHoldPositionWarningLimit = Convert::IntegerTo<DistanceLowBipolar>( 5 );

static bool AlarmJETanchorCannotHoldHeadingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnJETanchorCannotHoldHeadingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
// Notification behaviour defined in AVX3_R1_MISC_051_AVX Faults.xlsx:
//  * Heading Error: 10 deg <= warning < 20 deg =< alarm
// PENDING: http://hamctl/trac/ticket/9233 should also decide what to do with these. These are parameterised in the BT devbranch, but are tied up with other BT Parameters.
// To allow us to attempt to slacken off the tune for SailGP on Aria, we increase these hardcoded Warning/Alarm thresholds:
//static const HJTypes::AngleDegreesBipolarShortish _JETanchorCannotHoldHeadingAlarmLimit = Convert::IntegerTo<HJTypes::AngleDegreesBipolarShortish>( 90 );
//static const HJTypes::AngleDegreesBipolarShortish _JETanchorCannotHoldHeadingWarningLimit = Convert::IntegerTo<HJTypes::AngleDegreesBipolarShortish>( 60 );
//static bool AlarmCannotControlHeadingAndVelocityIsPresent( bool& isActive, Notification::SubCodeType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static const AngleDegreesBipolarShortish _JETanchorCannotHoldHeadingAlarmLimit = Convert::IntegerTo<AngleDegreesBipolarShortish>( 20 );
static const AngleDegreesBipolarShortish _JETanchorCannotHoldHeadingWarningLimit = Convert::IntegerTo<AngleDegreesBipolarShortish>( 10 );
static bool AlarmCannotControlHeadingAndVelocityIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmRemoteVirtualAnchorInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteStationKeepingInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmRemoteMouseBoatButtonErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmHydraulicOilPressureLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilPressureHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilPressureCriticalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmRemoteCombinedInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnEngineStartInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDisallowedGPSAntennaSoftwareVersionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmDisplayLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmLocalOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalNavigationInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalAlarmSilenceInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalDisplayControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalInputLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmInterlocksOverriddenIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool WarnSystemTimeNotSetIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmVoyageDataRecorderInterfaceFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool ConfirmRegistrationRequiredIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool ConfirmAndInstructBackupPrecludedByLocal( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

// Time JETanchorPrecluded needs to be present before triggering fault: 60 seconds
// See: http://hamctl/trac/ticket/6205#comment:19
static HamJet::RTE::Timing::ExpiryTimer _jetAnchorPrecludedAlarmTimer;
static const uint32_t _jetanchorPrecludedAlarmTimeLimit = 60 * 1000;

static bool AlarmJETanchorPrecludedFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmHandHeldRemoteDisconnectedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmSystemConstraintsExceededIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmFailsafeDisconnectedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmEngineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool WarnNetworkErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnPropulsionLineNetworkErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmJETlinkAddressClaimFailureIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETlinkDemandTimeoutIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmElectricMachineFeedbackIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionInverterLocalControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnHybridTransitionFailedToEngageGearbox( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnHybridTransitionFailedToDisengageGearbox( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnHybridTransitionFailedToEngageAuxiliaryClutchIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnHybridTransitionFailedToDisengageAuxiliaryClutchIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmGearboxUncommandedChangeIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmAuxiliaryClutchUncommandedChangeIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmInternalCombustionAndElectricMachineRPMControlConflictIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool TransfluidSourceFunctionalityFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterThrottleIdleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterExternalThrottleDemandTooLowIsPresent(bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered);
static bool AlarmJETfighterExternalThrottleDemandTooHighIsPresent(bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered);
static bool AlarmJETfighterPumpClutchActiveIsPresent(bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered);
static bool AlarmJETfighterGearboxRatioControlFaultIsPresent(bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered);
static bool WarnJETfighterExternalFaultInputIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionLineExtendedIOIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeEngagedFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeFollowupFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeFailureIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeOutputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmExternalDisplayPowerRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineControlCommsPropulsionUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineControlCommsHybridUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineInterfaceFaultPropulsionUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineInterfaceFaultHybridUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
// NOTE: `WarnDPxActivatedIsPresent()` is here in `RemoteNotificationControllerData` (alongside `AlarmBackup/LocalActivatedIsPresent()`), but
// `ConfirmDPDeactivatedIsPresent()` is in `RemoteActionMonitor` (alongside `WarnJETfighterDeactivatedIsPresent()`).
// This does make sense as for deactivation we are catching an 'Action' (the *change* of state)' and it has a need for being superseded.
static bool WarnDPxActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool ConfirmDPxDeniedByLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool ConfirmDPxDeniedByBackupIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool ConfirmDPxDeniedByRemoteOverrideIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool ConfirmDPxDeniedByDirect1IsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool ConfirmDPxDeniedByDirect2IsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedEmergencyDisengageIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedEngineLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedGearboxNotInDriveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedNoGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedNoEngineControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedNoJetControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedInvalidDemandIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

// We delay the raising of the below Battery/Electrical System Alarms to avoid transients when redundancy/functionality is recovered.
// We delay Redundancy by a little bit longer than Functionality, so that if we regain/lose Redundancy "on the way" to a loss of Functionality, we skip the transient in favour of the whole picture.
static constexpr uint32_t ElectricalSystemRedundancyDelay = 5000;
static constexpr uint32_t ElectricalSystemFunctionalityDelay = 3000;

static bool AlarmBatteryControllerCommsIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricalControlSystemCommsIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLostElectricalSystemInterfaceIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLostElectricalSystemInterfaceRedundancyIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBatteryControllerRedundancyIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricalControlSystemRedundancyIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmExternalElectricAndHybridInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

const NotificationMapItem AVX3::RemoteNotificationController::_PrimaryNotificationMap[] =
{
    { NotificationID::DynamicAutopilotAlign,                   RemoteActionMonitor::DynamicAutopilotAlignIsPresent,                   NotificationLevel::Guidance,     true },
    { NotificationID::DynamicControlSetAlign,                  RemoteActionMonitor::DynamicControlSetAlignIsPresent,                  NotificationLevel::Guidance,     true },
    { NotificationID::DynamicZeroSpeedIdleAlign,               RemoteActionMonitor::DynamicZeroSpeedIdleAlignIsPresent,               NotificationLevel::Guidance,     true },
    { NotificationID::DynamicThrottleShutdown,                 RemoteActionMonitor::DynamicThrottleShutdownIsPresent,                 NotificationLevel::Guidance,     true },
    { NotificationID::AlarmJETanchorFault,                     RemoteActionMonitor::AlarmJETanchorFaultIsPresent,                     NotificationLevel::Alarm,        false },
    { NotificationID::AlarmJETanchorPoorGPSQuality,            RemoteActionMonitor::AlarmJETanchorPoorGPSQualityIsPresent,            NotificationLevel::Alarm,        false },
    { NotificationID::WarnJETanchorNoDifferentialGPS,          WarnJETanchorNoDifferentialGPSIsPresent,                               NotificationLevel::Warning,      false },
    { NotificationID::AlarmJETanchorMaximumThrust,             AlarmJETanchorMaximumThrustIsPresent,                                  NotificationLevel::Alarm,        false },
    { NotificationID::WarnJETanchorMaximumThrust,              WarnJETanchorMaximumThrustIsPresent,                                   NotificationLevel::Warning,      false },
    { NotificationID::AlarmJETanchorCannotHoldPosition,        AlarmJETanchorCannotHoldPositionIsPresent,                             NotificationLevel::Alarm,        false },
    { NotificationID::WarnJETanchorCannotHoldPosition,         WarnJETanchorCannotHoldPositionIsPresent,                              NotificationLevel::Warning,      false },
    { NotificationID::AlarmJETanchorCannotHoldHeading,         AlarmJETanchorCannotHoldHeadingIsPresent,                              NotificationLevel::Alarm,        false },
    { NotificationID::WarnJETanchorCannotHoldHeading,          WarnJETanchorCannotHoldHeadingIsPresent,                               NotificationLevel::Warning,      false },
    { NotificationID::WarnVirtualAnchorSwing,                  RemoteActionMonitor::WarnVirtualAnchorSwingIsPresent,                  NotificationLevel::Warning,      true },
    { NotificationID::WarnControlModeAndActionActivated,       RemoteActionMonitor::WarnControlModeAndActionActivatedIsPresent,       NotificationLevel::Warning,      true },
    { NotificationID::WarnControlModeAndActionDeactivated,     RemoteActionMonitor::WarnControlModeAndActionDeactivatedIsPresent,     NotificationLevel::Warning,      true },
    { NotificationID::WarnControlModeAndActionChangeDenied,    RemoteActionMonitor::WarnControlModeAndActionChangeDeniedIsPresent,    NotificationLevel::Warning,      true },
    { NotificationID::WarnJETanchorFunctionNotAvailable,       RemoteActionMonitor::WarnJETanchorFunctionNotAvailableIsPresent,       NotificationLevel::Warning,      true },
    { NotificationID::AlarmCannotControlHeadingAndVelocity,    AlarmCannotControlHeadingAndVelocityIsPresent,                         NotificationLevel::Alarm,        false },
    { NotificationID::ConfirmTransferSuccess,                  RemoteActionMonitor::ConfirmTransferSuccessIsPresent,                  NotificationLevel::Confirmation, true },
    { NotificationID::WarnTransferDenied,                      RemoteActionMonitor::WarnTransferDeniedIsPresent,                      NotificationLevel::Warning,      true },
    { NotificationID::WarnThrottleShutdown,                    RemoteActionMonitor::WarnThrottleShutdownIsPresent,                    NotificationLevel::Warning,      true },
    { NotificationID::AlarmBackupActivated,                    AlarmBackupActivatedIsPresent,                                         NotificationLevel::Alarm,        false },
    { NotificationID::ConfirmAndInstructToEngageAutopilot,     RemoteActionMonitor::ConfirmAndInstructToEngageAutopilotIsPresent,     NotificationLevel::Confirmation, true },
    { NotificationID::ConfirmAndInstructToDeactivateBackup,    RemoteActionMonitor::ConfirmAndInstructToDeactivateBackupIsPresent,    NotificationLevel::Confirmation, true },
    { NotificationID::ConfirmAutopilotEngaged,                 RemoteActionMonitor::ConfirmAutopilotEngagedIsPresent,                 NotificationLevel::Confirmation, true },
    { NotificationID::WarnAutopilotDisengaged,                 RemoteActionMonitor::WarnAutopilotDisengagedIsPresent,                 NotificationLevel::Warning,      true },
    { NotificationID::WarnAutopilotEngaged,                    RemoteActionMonitor::WarnAutopilotEngagedIsPresent,                    NotificationLevel::Warning,      true },
    { NotificationID::WarnAutopilotEngagementDenied,           RemoteActionMonitor::WarnAutopilotEngagementDeniedIsPresent,           NotificationLevel::Warning,      true },
    { NotificationID::WarnAutopilotEngagementDeniedAlignment,  RemoteActionMonitor::WarnAutopilotEngagementDeniedAlignmentIsPresent,  NotificationLevel::Warning,      true },
    { NotificationID::WarnGearShiftInhibited,                  RemoteActionMonitor::WarnGearShiftInhibitedIsPresent,                  NotificationLevel::Warning,      true },
    { NotificationID::ConfirmBackflushEngaged,                 RemoteActionMonitor::ConfirmBackflushEngagedIsPresent,                 NotificationLevel::Confirmation, true },
    { NotificationID::WarnBackflushThrottleTooHigh,            WarnBackflushThrottleTooHighIsPresent,                                 NotificationLevel::Warning,      false },
    { NotificationID::WarnBackflushEngagedTooLong,             WarnBackflushEngagedTooLongIsPresent,                                  NotificationLevel::Warning,      false },
    { NotificationID::WarnEmergencyAllJetsDisengaged,          RemoteActionMonitor::WarnEmergencyAllJetsDisengagedIsPresent,          NotificationLevel::Warning,      true },
    { NotificationID::AlarmHydraulicOilLevelLow,               AlarmHydraulicOilLevelLowIsPresent,                                    NotificationLevel::Alarm,        false },
    { NotificationID::AlarmHydraulicSensorLost,                AlarmHydraulicOilSensorLostIsPresent,                                  NotificationLevel::Alarm,        false },
    { NotificationID::AlarmJetFreewheeling,                    AlarmJetFreewheelingIsPresent,                                         NotificationLevel::Alarm,        false },
    { NotificationID::WarnNoRemoteControlSetInControl,         WarnNoRemoteControlSetInControlErrorIsPresent,                         NotificationLevel::Warning,      false },
    { NotificationID::AlarmJetShaftNotRotating,                AlarmJetShaftNotRotatingIsPresent,                                     NotificationLevel::Alarm,        false },
    { NotificationID::GuideToRecentreController,               RemoteActionMonitor::GuideToRecentreControllerIsPresent,               NotificationLevel::Guidance,     true },
    { NotificationID::WarnTransferDeniedNeedsUnlock,           RemoteActionMonitor::WarnTransferDeniedNeedsUnlockIsPresent,           NotificationLevel::Warning,      true },
    { NotificationID::WarnTransferDeniedNeedsNeutralIdle,      RemoteActionMonitor::WarnTransferDeniedNeedsNeutralIdleIsPresent,      NotificationLevel::Warning,      true  },
    { NotificationID::WarnTransferDeniedNeedsNeutralCentredController, RemoteActionMonitor::WarnTransferDeniedNeedsNeutralCentredIsPresent, NotificationLevel::Warning, true },

    // If the Bearing Oil Temperature is too high, or the level too low, it is possible to seize the bearing
    // which may result in shearing of the drive-shaft,
    // which then acts like a drill and puts a hole in the bottom of the boat.
    // This Alarm therefore belongs on the Primary Map while the Hydraulic Temp High Alarm does not.
    { NotificationID::AlarmBearingOilLevelLow,                 AlarmBearingOilLevelLowIsPresent,                                      NotificationLevel::Alarm,        false },
    { NotificationID::AlarmBearingOilTempHigh,                 AlarmBearingOilTempHighIsPresent,                                      NotificationLevel::Alarm,        false },
    { NotificationID::AlarmBearingOilSensorLost,               AlarmBearingOilSensorLostIsPresent,                                    NotificationLevel::Alarm,        false },
    { NotificationID::ConfirmCheckBackupControl,               RemoteActionMonitor::ConfirmCheckBackupControlIsPresent,               NotificationLevel::Confirmation, true },
    { NotificationID::AlarmDisallowedGPSSoftwareVersion,       AlarmDisallowedGPSAntennaSoftwareVersionIsPresent,                     NotificationLevel::Alarm,        false },
    { NotificationID::AlarmLocalActivated,                     AlarmLocalActivatedIsPresent,                                          NotificationLevel::Alarm,        false },
    { NotificationID::AlarmInterlocksOverridden,               AlarmInterlocksOverriddenIsPresent,                                    NotificationLevel::Alarm,        false },
    { NotificationID::ConfirmAndInstructToDeactivateLocal,     RemoteActionMonitor::ConfirmAndInstructToDeactivateLocalIsPresent,     NotificationLevel::Confirmation, true },
    { NotificationID::ConfirmAndInstructPropulsionLinesNotRemoteControllable, RemoteActionMonitor::ConfirmAndInstructPlinesNotRemoteControllableIsPresent, NotificationLevel::Confirmation, true },
    { NotificationID::ConfirmAndInstructBackupPrecludedByLocal, ConfirmAndInstructBackupPrecludedByLocal,                             NotificationLevel::Confirmation, false },
    { NotificationID::AlarmJETanchorPrecludedFault,            AlarmJETanchorPrecludedFaultIsPresent,                                 NotificationLevel::Alarm,        false },
    { NotificationID::AlarmJETlinkAddressClaimFailure,         AlarmJETlinkAddressClaimFailureIsPresent,                              NotificationLevel::Alarm,        false },
    { NotificationID::AlarmRemoteBackupActivated,              AlarmRemoteBackupActivatedIsPresent,                                   NotificationLevel::Alarm,        false },
    { NotificationID::AlarmGearboxUncommandedChange,           AlarmGearboxUncommandedChangeIsPresent,                                NotificationLevel::Alarm,        false },
    { NotificationID::AlarmAuxiliaryClutchUncommandedChange,   AlarmAuxiliaryClutchUncommandedChangeIsPresent,                        NotificationLevel::Alarm,        false },
    { NotificationID::AlarmInternalCombustionAndElectricMachineRPMControlConflict, AlarmInternalCombustionAndElectricMachineRPMControlConflictIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmExternalHybridFeedbackLost,         TransfluidSourceFunctionalityFaultIsPresent,                           NotificationLevel::Alarm,        false },
    { NotificationID::WarnDriveEngagementInhibited,            RemoteActionMonitor::WarnDriveEngagementInhibitedIsPresent,            NotificationLevel::Warning,      true },
    { NotificationID::WarnDriveDisengagementInhibited,         RemoteActionMonitor::WarnDriveDisengagementInhibitedIsPresent,         NotificationLevel::Warning,      true },
    { NotificationID::WarnShaftBrakeActivated,                 RemoteActionMonitor::WarnShaftBrakeActivatedIsPresent,                 NotificationLevel::Warning,      true },
    { NotificationID::WarnShaftBrakeInhibited,                 RemoteActionMonitor::WarnShaftBrakeInhibitedIsPresent,                 NotificationLevel::Warning,      true },
    { NotificationID::AlarmShaftBrakeEngagedFault,             AlarmShaftBrakeEngagedFaultIsPresent,                                  NotificationLevel::Alarm,        false },
    { NotificationID::AlarmShaftBrakeFollowupFault,            AlarmShaftBrakeFollowupFaultIsPresent,                                 NotificationLevel::Alarm,        false },
    { NotificationID::AlarmShaftBrakeFailure,                  AlarmShaftBrakeFailureIsPresent,                                       NotificationLevel::Alarm,        false },
    { NotificationID::AlarmShaftBrakeOutputFault,              AlarmShaftBrakeOutputFaultIsPresent,                                   NotificationLevel::Alarm,        false },
    // NOTE: "Confirm DP Deactivated" is in the Secondary list...
    { NotificationID::WarnDPxActivated,                        WarnDPxActivatedIsPresent,                                             NotificationLevel::Warning,      true },

    // TooManyNotifications is not included in this structure, that is handled by the Notification Controller itself.
};
const uint_fast8_t AVX3::RemoteNotificationController::_PrimaryNotificationMapCount = NUM_ELEMS( _PrimaryNotificationMap );

const NotificationMapItem AVX3::RemoteNotificationController::_SecondaryNotificationMap[] =
{
    { NotificationID::AlarmControlSystemPowerFault,         AlarmControlSystemPowerFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmSystemRedundancyLost,            AlarmSystemRedundancyLostIsPresent,                         NotificationLevel::Alarm,   false },
    { NotificationID::AlarmHydraulicOilTempHigh,            AlarmHydraulicOilTempHighIsPresent,                         NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJetSteeringControlFault,         AlarmJetSteeringControlFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJetReverseControlFault,          AlarmJetReverseControlFaultIsPresent,                       NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJetSteeringFeedbackFault,        AlarmJetSteeringFeedbackFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJetReverseFeedbackFault,         AlarmJetReverseFeedbackFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmAutopilotControlError,           AlarmAutopilotControllerErrorIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteTakeControlInputFault,     AlarmRemoteTakeControlInputFaultIsPresent,                  NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteVirtualAnchorInputFault,   AlarmRemoteVirtualAnchorInputFaultIsPresent,                NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteStationKeepingInputFault,  AlarmRemoteStationKeepingInputFaultIsPresent,               NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteMouseBoatButtonError,      AlarmRemoteMouseBoatButtonErrorIsPresent,                   NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteSteeringInputFault,        AlarmRemoteSteeringInputFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteReverseInputFault,         AlarmRemoteReverseInputFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteThrottleInputFault,        AlarmRemoteThrottleInputFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteGearboxInputFault,         AlarmRemoteGearboxInputFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmPropulsionSystemLost,            AlarmPropulsionSystemLostIsPresent,                         NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJetControlLost,                  AlarmJetControlLostIsPresent,                               NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBackupOnOffInputFault,           AlarmBackupOnOffInputFaultIsPresent,                        NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBackupThrottleInputFault,        AlarmBackupThrottleInputFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBackupGearboxInputFault,         AlarmBackupGearboxInputFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBackupSteeringInputFault,        AlarmBackupSteeringInputFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBackupReverseInputFault,         AlarmBackupReverseInputFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmDisplayNavigationInputFault,     AlarmDisplayNavigationInputFaultIsPresent,                  NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteGearboxDemandLost,         AlarmRemoteGearboxDemandLostIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteSteeringDemandLost,        AlarmRemoteSteeringDemandLostIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteReverseDemandLost,         AlarmRemoteReverseDemandLostIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteThrottleDemandLost,        AlarmRemoteThrottleDemandLostIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::WarnDisplayAcknowledgeInputFault,     WarnDisplayAcknowledgeInputFaultIsPresent,                  NotificationLevel::Warning, false },
    { NotificationID::AlarmBackupInputSomeLost,             AlarmBackupInputSomeLostIsPresent,                          NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBackupInputAllLost,              AlarmBackupInputAllLostIsPresent,                           NotificationLevel::Alarm,   false },
    { NotificationID::AlarmShaftRPMSensorLost,              AlarmShaftRPMSensorLostIsPresent,                           NotificationLevel::Alarm,   false },
    { NotificationID::AlarmSystemBindingError,              AlarmSystemBindingErrorIsPresent,                           NotificationLevel::Alarm,   false },
    { NotificationID::AlarmPropulsionBindingError,          AlarmPropulsionBindingErrorIsPresent,                       NotificationLevel::Alarm,   false },
    { NotificationID::AlarmThrottleControl,                 AlarmThrottleControlIsPresent,                              NotificationLevel::Alarm,   false },
    { NotificationID::WarnControlTransferLocked,            RemoteActionMonitor::WarnControlTransferLockedIsPresent,    NotificationLevel::Warning, true  },
    { NotificationID::WarnControlTransferUnlocked,          RemoteActionMonitor::WarnControlTransferUnlockedIsPresent,  NotificationLevel::Warning, true  },
    { NotificationID::AlarmHydraulicOilPressureLow,         AlarmHydraulicOilPressureLowIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmHydraulicOilPressureHigh,        AlarmHydraulicOilPressureHighIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmBearingOilPressureCritical,      AlarmBearingOilPressureCriticalIsPresent,                   NotificationLevel::Alarm,   false },
    { NotificationID::AlarmRemoteCombinedInputFault,        AlarmRemoteCombinedInputFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::WarnEngineStartInhibited,             WarnEngineStartInhibitedIsPresent,                          NotificationLevel::Warning, false },
    { NotificationID::AlarmGearboxControl,                  AlarmGearboxControlIsPresent,                               NotificationLevel::Alarm,   false },
    { NotificationID::AlarmDisplayLost,                     AlarmDisplayLostIsPresent,                                  NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalOnOffInputFault,            AlarmLocalOnOffInputFaultIsPresent,                         NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalThrottleInputFault,         AlarmLocalThrottleInputFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalGearboxInputFault,          AlarmLocalGearboxInputFaultIsPresent,                       NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalSteeringInputFault,         AlarmLocalSteeringInputFaultIsPresent,                      NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalReverseInputFault,          AlarmLocalReverseInputFaultIsPresent,                       NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalNavigationInputFault,       AlarmLocalNavigationInputFaultIsPresent,                    NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalAlarmSilenceInputFault,     AlarmLocalAlarmSilenceInputFaultIsPresent,                  NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalDisplayControlFault,        AlarmLocalDisplayControlFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmLocalInputLost,                  AlarmLocalInputLostIsPresent,                               NotificationLevel::Alarm,   false },
    { NotificationID::WarnSystemTimeNotSet,                 WarnSystemTimeNotSetIsPresent,                              NotificationLevel::Warning, false },
    { NotificationID::AlarmVoyageDataRecorderInterfaceFault, AlarmVoyageDataRecorderInterfaceFaultIsPresent,            NotificationLevel::Alarm,   false },
    { NotificationID::ConfirmRegistrationRequired,          ConfirmRegistrationRequiredIsPresent,                       NotificationLevel::Confirmation, false },
    { NotificationID::AlarmHandHeldRemoteDisconnected,      AlarmHandHeldRemoteDisconnectedIsPresent,                   NotificationLevel::Alarm,   false },
    { NotificationID::AlarmSystemConstraintsExceeded,       AlarmSystemConstraintsExceededIsPresent,                    NotificationLevel::Alarm,   false },
    { NotificationID::AlarmFailsafeDisconnected,            AlarmFailsafeDisconnectedIsPresent,                         NotificationLevel::Alarm,   false },
    { NotificationID::AlarmEngineLocalControlActive,        AlarmEngineLocalControlActiveIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::WarnNetworkError,                     WarnNetworkErrorIsPresent,                                  NotificationLevel::Warning, false },
    { NotificationID::WarnPropulsionLineNetworkError,       WarnPropulsionLineNetworkErrorIsPresent,                    NotificationLevel::Warning, false },
    // This Alarm is in the list of Secondary Notifications as the triggering Error is blocked for 30 seconds after start-up
    { NotificationID::AlarmJETlinkDemandTimeout,            AlarmJETlinkDemandTimeoutIsPresent,                         NotificationLevel::Alarm,   false },
    { NotificationID::AlarmElectricMachineFeedback,       AlarmElectricMachineFeedbackIsPresent,                          NotificationLevel::Alarm,   false },
    { NotificationID::WarnElectricMachineForcedNeutral,   RemoteActionMonitor::WarnElectricMachineForcedNeutralIsPresent, NotificationLevel::Warning, false },
    { NotificationID::AlarmPropulsionInverterLocalControl, AlarmPropulsionInverterLocalControlIsPresent,                  NotificationLevel::Alarm,   false },
    { NotificationID::WarnHybridTransitionFailedToEngageGearbox, WarnHybridTransitionFailedToEngageGearbox,               NotificationLevel::Warning, false },
    { NotificationID::WarnHybridTransitionFailedToDisengageGearbox, WarnHybridTransitionFailedToDisengageGearbox,         NotificationLevel::Warning, false },
    { NotificationID::WarnBackflushUnavailable,           RemoteActionMonitor::WarnBackflushUnavailableIsPresent,         NotificationLevel::Warning, false },
    { NotificationID::WarnGearboxControlUnavailableNotInRemote, RemoteActionMonitor::WarnGearboxControlUnavailableNotInRemoteIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnGearboxControlUnavailableEngineInLocal, RemoteActionMonitor::WarnGearboxControlUnavailableEngineInLocalIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnGearboxControlUnavailableNotInDiesel, RemoteActionMonitor::WarnGearboxControlUnavailableNotInDieselIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnHybridTransitionFailedToEngageAuxiliaryClutch, WarnHybridTransitionFailedToEngageAuxiliaryClutchIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnHybridTransitionFailedToDisengageAuxiliaryClutch, WarnHybridTransitionFailedToDisengageAuxiliaryClutchIsPresent, NotificationLevel::Warning, false },
    { NotificationID::AlarmElectricMachineLocalControlActive, AlarmElectricMachineLocalControlActiveIsPresent,            NotificationLevel::Alarm,   false },
    { NotificationID::WarnGearboxControlUnavailableElectricMachineInLocal, RemoteActionMonitor::WarnGearboxControlUnavailableElectricMachineInLocalIsPresent, NotificationLevel::Warning, false },
    { NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable,    AlarmElectricMachineControlCommsPropulsionUnavailableIsPresent, NotificationLevel::Alarm,   false },
    { NotificationID::AlarmElectricMachineControlCommsHybridUnavailable,        AlarmElectricMachineControlCommsHybridUnavailableIsPresent,     NotificationLevel::Alarm,   false },
    { NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable,  AlarmElectricMachineInterfaceFaultPropulsionUnavailableIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmElectricMachineInterfaceFaultHybridUnavailable,      AlarmElectricMachineInterfaceFaultHybridUnavailableIsPresent,   NotificationLevel::Alarm,   false },
    { NotificationID::AlarmExternalDisplayPowerRedundancyLost,     AlarmExternalDisplayPowerRedundancyLostIsPresent,                    NotificationLevel::Alarm, false },
    { NotificationID::AlarmBatteryControllerComms,                  AlarmBatteryControllerCommsIsPresent,                   NotificationLevel::Alarm, false },
    { NotificationID::AlarmElectricalControlSystemComms,            AlarmElectricalControlSystemCommsIsPresent,             NotificationLevel::Alarm, false },
    { NotificationID::AlarmLostElectricalSystemInterface,           AlarmLostElectricalSystemInterfaceIsPresent,            NotificationLevel::Alarm, false },
    { NotificationID::AlarmLostElectricalSystemInterfaceRedundancy, AlarmLostElectricalSystemInterfaceRedundancyIsPresent,  NotificationLevel::Alarm, false },
    { NotificationID::AlarmBatteryControllerRedundancy,             AlarmBatteryControllerRedundancyIsPresent,              NotificationLevel::Alarm, false },
    { NotificationID::AlarmElectricalControlSystemRedundancy,       AlarmElectricalControlSystemRedundancyIsPresent,        NotificationLevel::Alarm, false },
    { NotificationID::WarnGearboxControlUnavailableShaftBrakeEngaged, RemoteActionMonitor::WarnGearboxControlUnavailableShaftBrakeEngagedIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnGearboxControlUnavailableNoElectricMachineControl, RemoteActionMonitor::WarnGearboxControlUnavailableNoElectricMachineControlNotificationIsPresent, NotificationLevel::Warning, false },
    { NotificationID::AlarmExternalElectricAndHybridInputFault, AlarmExternalElectricAndHybridInputFaultIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::WarnAutomaticGearboxActivationDenied, RemoteActionMonitor::WarnAutomaticGearboxActivationDeniedIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnGearChangeDenied,                RemoteActionMonitor::WarnGearChangeDeniedIsPresent,            NotificationLevel::Warning, false },
    { NotificationID::AlarmJETfighterOnOffInputFault,      AlarmJETfighterOnOffInputFaultIsPresent,                       NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJETfighterThrottleIdleInputFault, AlarmJETfighterThrottleIdleInputFaultIsPresent,              NotificationLevel::Alarm,   false },
    { NotificationID::AlarmJETfighterThrottleInputFault,  AlarmJETfighterThrottleInputFaultIsPresent,                     NotificationLevel::Alarm,   false },
    { NotificationID::WarnJETfighterPriming,              RemoteActionMonitor::WarnJETfighterPrimingIsPresent,            NotificationLevel::Warning, true },
    { NotificationID::WarnJETfighterActive,               RemoteActionMonitor::WarnJETfighterActiveIsPresent,             NotificationLevel::Warning, true },
    { NotificationID::WarnJETfighterPumpStationActive,    RemoteActionMonitor::WarnJETfighterPumpStationActiveIsPresent,  NotificationLevel::Warning, true },
    { NotificationID::WarnJETfighterDeactivated,          RemoteActionMonitor::WarnJETfighterDeactivatedIsPresent,        NotificationLevel::Warning, true },
    { NotificationID::WarnJETfighterDeniedOperatingPosition, RemoteActionMonitor::WarnJETfighterDeniedOperatingPositionIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnJETfighterDeniedThrottleTooHigh,RemoteActionMonitor::WarnJETfighterDeniedThrottleTooHighIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnJETfighterDeniedGearboxEngaged, RemoteActionMonitor::WarnJETfighterDeniedGearboxEngagedIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnJETfighterDeniedCriteriaNotMet, RemoteActionMonitor::WarnJETfighterDeniedCriteriaNotMetIsPresent, NotificationLevel::Warning, false },
    { NotificationID::WarnJETfighterDeniedThreeAxisInControl, RemoteActionMonitor::WarnJETfighterDeniedThreeAxisInControlIsPresent, NotificationLevel::Warning, false },
    { NotificationID::AlarmJETfighterExternalThrottleDemandTooLow,  AlarmJETfighterExternalThrottleDemandTooLowIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh, AlarmJETfighterExternalThrottleDemandTooHighIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmJETfighterPumpClutchActive,    AlarmJETfighterPumpClutchActiveIsPresent,                       NotificationLevel::Alarm, false },
    { NotificationID::AlarmJETfighterGearboxRatioControlFault, AlarmJETfighterGearboxRatioControlFaultIsPresent,          NotificationLevel::Alarm, false },
    { NotificationID::WarnJETfighterExternalFaultInput,   WarnJETfighterExternalFaultInputIsPresent,                      NotificationLevel::Warning, false },
    { NotificationID::AlarmPropulsionLineExtendedIOFault, AlarmPropulsionLineExtendedIOIsPresent,                         NotificationLevel::Alarm, false },
    // NOTE: "Warn DPx Activated" is in the Primary list...
    { NotificationID::ConfirmDPDeactivated,               RemoteActionMonitor::ConfirmDPDeactivatedIsPresent,   NotificationLevel::Confirmation, true },
    { NotificationID::ConfirmDPxDeniedByLocal,            ConfirmDPxDeniedByLocalIsPresent,                     NotificationLevel::Confirmation, false },
    { NotificationID::ConfirmDPxDeniedByBackup,           ConfirmDPxDeniedByBackupIsPresent,                    NotificationLevel::Confirmation, false },
    { NotificationID::ConfirmDPxDeniedByRemoteOverride,   ConfirmDPxDeniedByRemoteOverrideIsPresent,            NotificationLevel::Confirmation, false },
    { NotificationID::ConfirmDPxDeniedByDirect1,          ConfirmDPxDeniedByDirect1IsPresent,                   NotificationLevel::Confirmation, false },
    { NotificationID::ConfirmDPxDeniedByDirect2,          ConfirmDPxDeniedByDirect2IsPresent,                   NotificationLevel::Confirmation, false },
    { NotificationID::AlarmDPxDeniedEmergencyDisengage,   AlarmDPxDeniedEmergencyDisengageIsPresent,            NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedEngineLocal,          AlarmDPxDeniedEngineLocalIsPresent,                   NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedGearboxNotInDrive,    AlarmDPxDeniedGearboxNotInDriveIsPresent,             NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedNoGearboxControl,     AlarmDPxDeniedNoGearboxControlIsPresent,              NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedNoEngineControl,      AlarmDPxDeniedNoEngineControlIsPresent,               NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedNoJetControl,         AlarmDPxDeniedNoJetControlIsPresent,                  NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedInvalidDemand,        AlarmDPxDeniedInvalidDemandIsPresent,                 NotificationLevel::Alarm, false },
    { NotificationID::AlarmNoDPxControl,                  AlarmDPxControlLostIsPresent,                         NotificationLevel::Alarm, false },

    // TooManyNotifications is not included in this structure, that is handled by the Notification Controller itself.
};
const uint_fast8_t AVX3::RemoteNotificationController::_SecondaryNotificationMapCount = NUM_ELEMS( _SecondaryNotificationMap );

// Helper Functions
namespace
{
    // PENDING: Replace with usage of Notification Data Utilities, the same as the Local and Backup Notification Controller Data:
    template<typename ErrorListItemT>
    bool ErrorIsPresentInList( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList, uint32_t errorID )
    {
        bool isPresent = false;

        for ( uint_fast8_t i = 0; i < errorList.Count() && !isPresent; i++ )
        {
            const ErrorListItemT* perror = errorList.Item( i );

            if ( perror != nullptr )
            {
                if ( perror->ID == errorID )
                {
                    isPresent = true;
                }
            }
        }
        return isPresent;
    }

    template<typename ErrorListItemT>
    bool ErrorIsPresentInList( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList,
                               const uint32_t* perrorIDList, const uint32_t errorIDListCount,
                               bool checkSubCode = false,
                               uint32_t subCode = static_cast<uint32_t>( ErrorSubCodeKey::Invalid ) )
    {
        bool isPresent = false;

        for ( uint_fast8_t i = 0; i < errorList.Count() && !isPresent; i++ )
        {
            const ErrorListItemT* perror = errorList.Item( i );

            if ( perror != nullptr )
            {
                for ( uint_fast8_t j = 0; j < errorIDListCount && !isPresent; j++ )
                {
                    const uint32_t errorID = perrorIDList[j];
                    if ( perror->ID == errorID )
                    {
                        if ( ( !checkSubCode ) ||
                             ( subCode == perror->SubCode ) )
                        {
                            isPresent = true;
                        }

                    }
                }
            }
        }
        return isPresent;
    }
}

// Checks the alarm condition for RemoteSteering/Reverse/ThrottleDemandLost
void CheckRemoteDemandLost( PropulsionLineErrorID errorID, PropulsionLine& propulsionLine, bool& isActive, bool& isAckRequired, bool& isSuperseded )
{
    if ( ( errorID != PropulsionLineErrorID::RemoteSteeringDemand ) &&
         ( errorID != PropulsionLineErrorID::RemoteReverseDemand ) &&
         ( errorID != PropulsionLineErrorID::RemoteThrottleDemand ) &&
         ( errorID != PropulsionLineErrorID::RemoteGearboxDemand ) )
    {
        // Not the ones we care about.
        return;
    }

    bool couldBeSuperseded = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();

    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

        couldBeSuperseded = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::NoRemoteControlSetInControl );
    }

    if ( propulsionLine.PropulsionErrorController() != nullptr )
    {
        const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
        for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count(); i++ )
        {
            const ErrorListItem* perror = propulsionLineErrorList.Item( i );

            if ( perror != nullptr )
            {
                if ( perror->ID == (uint8_t)errorID )
                {
                    isActive = true;
                    isAckRequired = true;
                }
                // Supersede if the LostRemoteControl error is present too
                else if ( perror->ID == (uint8_t)PropulsionLineErrorID::LostRemoteControl )
                {
                    couldBeSuperseded = true;
                }
                else
                {
                }
            }
        }
    }
    isSuperseded = ( isActive && couldBeSuperseded );
}


// Checks for Backup Errors on a Propulsion-Line that match the specified Station
PropulsionLineCheck BackupErrorIsPresentForStation( uint32_t& propulsionLineIndex, BackupErrorID error,
                                                    AreaIndex areaIndex, ControlStationIndex stationIndex )
{
    auto errorCheckLambda( [=]( PropulsionLine& checkee )
    {
        bool errorIsActive = false;

        if ( checkee.PropulsionErrorController() != nullptr )
        {
            const List<ErrorListItem>& backupErrorList = checkee.PropulsionErrorController()->BackupErrorList().Value();
            for ( uint_fast8_t i = 0; i < backupErrorList.Count() && !errorIsActive; i++ )
            {
                const ErrorListItem* perror = backupErrorList.Item( i );

                if ( ( perror != nullptr ) && ( perror->ID == (uint8_t)error ) )
                {
                    const ErrorSubCode subcode( perror->SubCode );
                    if ( subcode.AreaIndex() == areaIndex &&
                         subcode.ControlStationIndex() == stationIndex )
                    {
                        errorIsActive = true;
                    }
                }
            }
        }
        return errorIsActive;
    } );
    auto errorCheck = HamJet::RTE::Patterns::FunctorLambda<decltype( errorCheckLambda ), bool, PropulsionLine&>( &errorCheckLambda );

    return PropulsionLineCheck( SystemModelManager::Instance().SystemModel(), propulsionLineIndex, errorCheck );
}


// Enable checks for DP Errors on all DPI's of a Propulsion-Line
bool DPErrorIsPresentForPropulsionLine( uint8_t& propulsionLineCycle, DirectPropulsionControlPriority& dpPriorityCycle, const uint32_t errorID,
                                        bool& isActive, Notification::SubCodeKeyType& subCodeKey )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;

    if ( !AVX3::DEPRECATEDVesselControlParameters::DPIsFitted() )
    {
        propulsionLineCycle = 0;
        dpPriorityCycle = DirectPropulsionControlPriority::One;
        return false;
    }

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation(), dpPriorityCycle );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, &errorID, 1,
                                             true, (uint32_t)ErrorSubCode( propulsionLine.BoundLocation(), dpPriorityCycle ).Value );
        }
        // PENDING: DP: It would be nice to only cycle over the number of DPs on THIS P-Line - but the Vessel Controller doesn't know that... yet...
        if ( dpPriorityCycle = (DirectPropulsionControlPriority)( (uint_fast8_t)dpPriorityCycle + 1 );
             dpPriorityCycle == DirectPropulsionControlPriority::None )
        {
            dpPriorityCycle = DirectPropulsionControlPriority::One;
            propulsionLineCycle++;
        }
    }
    bool moreToDo = ( propulsionLineCycle < propulsionLines.Count() );
    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}


// Local IsPresent Functions

static bool WarnJETanchorNoDifferentialGPSIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        bool conditionIsPresent = false;

        RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();

        if ( premoteErrorListSource != nullptr )
        {
            const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

            conditionIsPresent = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::AdvancedControlsDifferentialGPS );
        }

        ControlMode currentMode = ControlModeManager::ControlMode();
        ControlAction currentAction = ControlModeManager::ControlAction();
        auto currentNotification = AVX3::RemoteNotificationController::ToJETanchorNotification( currentMode, currentAction );

        if ( ( cycleMode == currentMode ) ||
             ( wasJustActive[Enum::Value( cycle )] && ( currentNotification == AVX3::RemoteNotificationController::JETanchorNotification::Invalid ) ) )
        {
            // Allow the notification to exist in other modes as well to show the heal
            isActive = conditionIsPresent;
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool AlarmJETanchorMaximumThrustIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        bool conditionIsPresent = _jetanchorMaximumThrustAlarmTimer.IsExpired();

        ControlMode currentMode = ControlModeManager::ControlMode();

        if ( cycleMode == currentMode )
        {
            isActive = conditionIsPresent;
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool WarnJETanchorMaximumThrustIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        bool conditionIsPresent = false;

        RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();

        if ( premoteErrorListSource != nullptr )
        {
            const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
            conditionIsPresent = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::AdvancedControlsMaximumThrust );
        }

        ControlMode currentMode = ControlModeManager::ControlMode();
        ControlAction currentAction = ControlModeManager::ControlAction();
        AVX3::RemoteNotificationController::JETanchorNotification currentNotification = AVX3::RemoteNotificationController::ToJETanchorNotification( currentMode, currentAction );

        // Manage the timer between warning and alarm
        // NOTE: protect the notifications from a conditionIsPresent while not in a JETanchor mode
        if ( conditionIsPresent && ( currentNotification != AVX3::RemoteNotificationController::JETanchorNotification::Invalid ) )
        {
            _jetanchorMaximumThrustAlarmTimer.StartIfNotAlreadyRunning( _JETanchorMaximumThrustAlarmTimeLimit );
        }
        else
        {
            _jetanchorMaximumThrustAlarmTimer.Stop();
        }

        if ( cycleMode == currentMode )
        {
            isActive = _jetanchorMaximumThrustAlarmTimer.IsRunning();
            isSuperseded = _jetanchorMaximumThrustAlarmTimer.IsExpired();
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool AlarmJETanchorCannotHoldPositionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        bool conditionIsPresent = false;
        ControlMode currentMode = ControlModeManager::ControlMode();
        ControlAction currentAction = ControlModeManager::ControlAction();

        if ( currentAction == ControlAction::Holding )
        {
            if ( SystemModelManager::Exists() )
            {
                SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
                for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAdvancedControllers && !conditionIsPresent; i++ )
                {
                    AdvancedController* padvancedController = systemModel.FindAdvancedController( i );
                    if ( padvancedController != nullptr )
                    {
                        const auto setpointErrorSurge = padvancedController->SetpointErrorSurge().Value( DistanceLowBipolar::Error );
                        const auto setpointErrorSway = padvancedController->SetpointErrorSway().Value( DistanceLowBipolar::Error );
                        const auto setpointType = padvancedController->SetpointType().Value( SetpointType::None );

                        if ( ( ( setpointType == SetpointType::PositionAndHeading ) ||
                               ( setpointType == SetpointType::Mooring ) ) &&
                             IsInRange( setpointErrorSurge ) &&
                             IsInRange( setpointErrorSway ) )
                        {
                            DistanceLowBipolar positionError = Convert::FloatTo<DistanceLowBipolar>(
                                Magnitude( Convert::ToFloat( setpointErrorSurge ),
                                           Convert::ToFloat( setpointErrorSway ) ) );
                            conditionIsPresent = positionError >= _JETanchorCannotHoldPositionAlarmLimit;
                        }
                            }
                            }
                        }
                        }

        if ( cycleMode == currentMode )
        {
            isActive = conditionIsPresent;
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool WarnJETanchorCannotHoldPositionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        static bool conditionHasBeenSuperseded = false;
        bool conditionIsPresent = false;
        ControlMode currentMode = ControlModeManager::ControlMode();
        ControlAction currentAction = ControlModeManager::ControlAction();

        if ( currentAction == ControlAction::Holding )
        {
            if ( SystemModelManager::Exists() )
            {
                SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
                for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAdvancedControllers && !conditionIsPresent; i++ )
                {
                    AdvancedController* padvancedController = systemModel.FindAdvancedController( i );
                    if ( padvancedController != nullptr )
                    {
                        const auto setpointErrorSurge = padvancedController->SetpointErrorSurge().Value( DistanceLowBipolar::Error );
                        const auto setpointErrorSway = padvancedController->SetpointErrorSway().Value( DistanceLowBipolar::Error );
                        const auto setpointType = padvancedController->SetpointType().Value( SetpointType::None );

                        if ( ( ( setpointType == SetpointType::PositionAndHeading ) ||
                               ( setpointType == SetpointType::Mooring ) ) &&
                             IsInRange( setpointErrorSurge ) &&
                             IsInRange( setpointErrorSway ) )
                        {
                            DistanceLowBipolar positionError = Convert::FloatTo<DistanceLowBipolar>(
                                Magnitude( Convert::ToFloat( setpointErrorSurge ),
                                           Convert::ToFloat( setpointErrorSway ) ) );
                        conditionIsPresent = positionError >= _JETanchorCannotHoldPositionWarningLimit;
                        bool conditionIsSuperseded = positionError >= _JETanchorCannotHoldPositionAlarmLimit;

                        // Latch superseded until it is no longer present
                        // i.e. suppress the warning if it alarmed but later came back into the warning window.
                        if ( conditionIsSuperseded )
                        {
                            conditionHasBeenSuperseded = true;
                        }
                        if ( !conditionIsPresent )
                        {
                            conditionHasBeenSuperseded = false;
                        }
                    }
                }
            }
        }
        }
        else
        {
            conditionHasBeenSuperseded = false;
        }

        if ( cycleMode == currentMode )
        {
            isActive = conditionIsPresent;
            isSuperseded = conditionHasBeenSuperseded;
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool AlarmJETanchorCannotHoldHeadingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        bool conditionIsPresent = false;
        ControlMode currentMode = ControlModeManager::ControlMode();
        ControlAction currentAction = ControlModeManager::ControlAction();

        if ( currentAction == ControlAction::Holding )
        {
            if ( SystemModelManager::Exists() )
            {
                SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
                for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAdvancedControllers && !conditionIsPresent; i++ )
                {
                    AdvancedController* padvancedController = systemModel.FindAdvancedController( i );
                    if ( padvancedController != nullptr )
                    {
                        const auto setpointErrorYaw = padvancedController->SetpointErrorYaw().Value( AngleDegreesBipolarShortish::Error );
                        const auto setpointType = padvancedController->SetpointType().Value( SetpointType::None );

                        if ( ( ( setpointType == SetpointType::PositionAndHeading ) ||
                               ( setpointType == SetpointType::Mooring ) ) &&
                             IsInRange( setpointErrorYaw ) )
                        {
                            conditionIsPresent = Abs( setpointErrorYaw ) >= _JETanchorCannotHoldHeadingAlarmLimit;
                        }
                            }
                            }
                        }
                        }

        if ( cycleMode == currentMode )
        {
            isActive = conditionIsPresent;
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool WarnJETanchorCannotHoldHeadingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static auto cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;

    ControlMode cycleMode = ControlMode::Invalid;
    ControlAction cycleAction = ControlAction::Invalid;
    (void)AVX3::RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    if ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount )
    {
        static bool wasJustActive[Enum::Value( AVX3::RemoteNotificationController::JETanchorNotificationCount )] = { };
        static bool conditionHasBeenSuperseded = false;
        bool conditionIsPresent = false;
        ControlMode currentMode = ControlModeManager::ControlMode();
        ControlAction currentAction = ControlModeManager::ControlAction();

        if ( currentAction == ControlAction::Holding )
        {
            if ( SystemModelManager::Exists() )
            {
                SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
                for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAdvancedControllers && !conditionIsPresent; i++ )
                {
                    AdvancedController* padvancedController = systemModel.FindAdvancedController( i );
                    if ( padvancedController != nullptr )
                    {
                        const auto setpointErrorYaw = padvancedController->SetpointErrorYaw().Value( AngleDegreesBipolarShortish::Error );
                        const auto setpointType = padvancedController->SetpointType().Value( SetpointType::None );

                        if ( ( ( setpointType == SetpointType::PositionAndHeading ) ||
                               ( setpointType == SetpointType::Mooring ) ) &&
                             IsInRange( setpointErrorYaw ) )
                        {
                            conditionIsPresent = Abs( setpointErrorYaw ) >= _JETanchorCannotHoldHeadingWarningLimit;
                            bool conditionIsSuperseded = Abs( setpointErrorYaw ) >= _JETanchorCannotHoldHeadingAlarmLimit;

                        // Latch superseded until it is no longer present
                        // i.e. suppress the warning if it alarmed but later came back into the warning window.
                        if ( conditionIsSuperseded )
                        {
                            conditionHasBeenSuperseded = true;
                        }
                        if ( !conditionIsPresent )
                        {
                            conditionHasBeenSuperseded = false;
                        }
                    }
                }
            }
        }
        }
        else
        {
            conditionHasBeenSuperseded = false;
        }

        if ( cycleMode == currentMode )
        {
            isActive = conditionIsPresent;
            isSuperseded = conditionHasBeenSuperseded;
        }
        else if ( conditionIsPresent &&
                  wasJustActive[Enum::Value( cycle )] )
        {
            isActive = true;
            isSuperseded = true;
        }
        else
        {
            // Do nothing
        }

        // Save active state for next time
        wasJustActive[Enum::Value( cycle )] = isActive && !isSuperseded;

        Enum::Increment( cycle );
    }

    bool moreToDo = ( cycle < AVX3::RemoteNotificationController::JETanchorNotificationCount );
    if ( !moreToDo )
    {
        cycle = AVX3::RemoteNotificationController::JETanchorNotification::First;
    }
    return moreToDo;
}

static bool AlarmCannotControlHeadingAndVelocityIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = ( ControlModeManager::ControlMode() == ControlMode::HeadingAndVelocity ) &&
               ( ControlModeManager::ControlAction() == ControlAction::Holding );
    subCodeKey = NotificationSubCode::CreateKey( ControlMode::HeadingAndVelocity, ControlAction::Holding );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    return false;
}

static bool AlarmControlSystemPowerFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;
    // Alarm will only trigger if it has been active for 30 seconds or more (for rationale see http://hamctl/trac/ticket/5098).
    static Timing::ExpiryTimer delayTimers[SystemConstraints::MaximumPropulsionLines];
    static const uint32_t ControlSystemPowerFaultTimeout = 30000;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            bool conditionIsPresent = ErrorIsPresentInList( propulsionLineErrorList, (uint8_t)PropulsionLineErrorID::ExternalPower );

            if ( conditionIsPresent )
            {
                // Start the delay timer if the condition has just become present
                delayTimers[propulsionLineCycle].StartIfNotAlreadyRunning( ControlSystemPowerFaultTimeout );

                // The alarm is active once the condition has been present for at least as long as the delay
                isActive = delayTimers[propulsionLineCycle].IsExpired();
            }
            else
            {
                // The condition is no longer present, stop the timer
                delayTimers[propulsionLineCycle].Stop();
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the BackupActivated Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        isActive = ( propulsionLine.Mode().Equals( PropulsionLineMode::Backup ) );

        isAckRequired = isActive;

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnDPxActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    if ( AVX3::DEPRECATEDVesselControlParameters::DPIsFitted() )
    {
        static uint_fast8_t propulsionLineCycle = 0;
        static HJTypes::DirectPropulsionControlPriority dpCycle = HJTypes::DirectPropulsionControlPriority::One;

        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& propulsionLines = systemModel.PropulsionLines();

        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation(), dpCycle );
            // PENDING: DP: CCUControl currently doesn't 'Add' the DP Priority Sources - but since it can currently never go
            // into 'Direct' Mode it will never try to read them.
            // REMEMBER! If the CCU does ever get DP, ADD THE SOURCES!!!
            isActive = propulsionLine.Mode().Equals( PropulsionLineMode::Direct ) &&
                       propulsionLine.DirectPropulsionInControlPriority().Equals( dpCycle );

            dpCycle = (HJTypes::DirectPropulsionControlPriority)( (uint_fast8_t)dpCycle + 1 );
            if ( dpCycle == HJTypes::DirectPropulsionControlPriority::None )
            {
                dpCycle = HJTypes::DirectPropulsionControlPriority::One;
                propulsionLineCycle++;
            }
        }
        moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

        if ( !moreToDo )
        {
            propulsionLineCycle = 0;
        }
    }
    return moreToDo;
}

static bool AlarmRemoteBackupActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    hasRetriggered = false;

    // Trust local
    isActive = RemoteBackupController::IsActiveOnAnyPropulsionLine();
    isAckRequired = isActive;

    // Never more to do - there can only be one Alarm
    return false;
}

static bool AlarmSystemRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static HamJet::RTE::Timing::ExpiryTimer expiryTimer;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    bool conditionIsPresent = false;

    // Remote, Propulsion Line or Backup Source Redundancy Lost Errors contribute to the System Redundancy Lost Alarm
    // As well as Remote and Propulsion Line Leader Redundancy Lost Errors

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        constexpr uint32_t redundancyErrorIDs[] = { (uint32_t)RemoteErrorID::SourceRedundancy,
                                                    (uint8_t)RemoteErrorID::LeaderRedundancy
        };
        conditionIsPresent = ErrorIsPresentInList( remoteErrorList, redundancyErrorIDs, NUM_ELEMS( redundancyErrorIDs ) );
    }

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    for ( uint_fast8_t i = 0; ( i < propulsionLines.Count() ) && !conditionIsPresent; i++ )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( i );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            constexpr uint32_t plineRedundancyErrorIDs[] = { (uint32_t)PropulsionLineErrorID::SourceRedundancy,
                                                             (uint32_t)PropulsionLineErrorID::LeaderRedundancy,
                                                             (uint32_t)PropulsionLineErrorID::PowerRedundancy,
                                                             (uint32_t)PropulsionLineErrorID::ThrottleActuatorRedundancy,
                                                             (uint32_t)PropulsionLineErrorID::SolenoidControlRedundancy,
                                                             (uint32_t)PropulsionLineErrorID::DPRedundancy,
            };
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            const List<ErrorListItem>& backupErrorList = propulsionLine.PropulsionErrorController()->BackupErrorList().Value();
            conditionIsPresent = ( ErrorIsPresentInList( propulsionLineErrorList, plineRedundancyErrorIDs, NUM_ELEMS( plineRedundancyErrorIDs ) ) ||
                                   ErrorIsPresentInList( backupErrorList, (uint32_t)BackupErrorID::SourceRedundancy ) );
        }
    }

    if ( conditionIsPresent )
    {
        // Start the delay timer if the condition has just become present
        expiryTimer.StartIfNotAlreadyRunning( NotificationController::SystemRedundancyAlarmTimeout );

        // The alarm is active once the condition has been present for at least as long as the delay
        isActive = expiryTimer.IsExpired();
    }
    else
    {
        // The condition is no longer present, stop the timer
        expiryTimer.Stop();
    }

    // Never more to do - there can only be one Alarm
    return false;
}

static bool AlarmHydraulicOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HydraulicOilLevelLow );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmHydraulicOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HydraulicOilTemperatureHigh );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmHydraulicOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( ( perror->ID == (uint8_t)PropulsionLineErrorID::HydraulicOilLevelSensor ) )
                    {
                        isActive = true;
                    }
                    // Only flag these ones if we are past the initial grace period.
                    // If both are faulty - we still only get 1 Notification. That's the key bit...
                    else if ( ( AVX3::RemoteNotificationController::SecondaryNotificationsDelayExpired() ) &&
                              ( ( perror->ID == (uint8_t)PropulsionLineErrorID::HydraulicOilTemperatureSensor ) ||
                                ( perror->ID == (uint8_t)PropulsionLineErrorID::HydraulicOilPressureSensor ) ) )
                    {
                        isActive = true;
                    }
                    else
                    {
                    }
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJetFreewheelingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( perror->ID == (uint8_t)PropulsionLineErrorID::JetShaftFreewheeling )
                    {
                        isActive = true;
                    }
                    else
                    {
                    }
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnNoRemoteControlSetInControlErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        isActive = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::NoRemoteControlSetInControl );
    }

    // Never more to do - there can only be one Warning for this
    return false;
}

static bool AlarmJetShaftNotRotatingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::ShaftNotRotating );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJetSteeringControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JetSteeringPosition );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJetReverseControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JetReverseDuctPosition );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJetSteeringFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JetSteeringFeedback );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJetReverseFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JetReverseDuctFeedback );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmAutopilotControllerErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    isActive = ( AVX3::AutopilotController::AutopilotControllerErrorIsPresent() );

    // Never more to do - there can only be one Alarm
    return false;
}

static bool WarnBackflushThrottleTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::BackflushThrottleExceeded );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnBackflushEngagedTooLongIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::BackflushTimeExceeded );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteTakeControlInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;
    static ControlSetType controlSetType = ControlSetType::Standard;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteTakeControlInputIsDysfunctional( controlSetIndex,
                                                                                              controlSetType );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool AlarmRemoteSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteSteeringInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool AlarmRemoteReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteReverseInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool AlarmRemoteThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteThrottleInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool AlarmRemoteGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t operatorHMIIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    OperatorHMICheck check = RemoteSourceTracker::RemoteGearboxButtonsInputIsDysfunctional( operatorHMIIndex );

    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                     ControlSetType::None,
                                                     ControlSetIndex::None );
    }

    return check.MoreToCheck();
}

static bool AlarmPropulsionSystemLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

        if ( premoteErrorListSource != nullptr )
        {
            const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
            for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
            {
                const ErrorListItem* perror = remoteErrorList.Item( i );
                if ( ( perror != nullptr ) && ( perror->ID == (uint8_t)RemoteErrorID::LostPropulsionSystemFunctionality ) )
                {
                    ErrorSubCode subcode( perror->SubCode );
                    PropulsionLineLocation location = subcode.Location();
                    isActive = ( location == propulsionLine.BoundLocation() );
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t propulsionLineCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& stations = systemModel.ControlStations();

    if ( stationCycle < stations.Count() )
    {
        AreaIndex areaIndex = stations.Item( stationCycle ).ParentArea()->Index();
        ControlStationIndex stationIndex = stations.Item( stationCycle ).Index();

        PropulsionLineCheck check = BackupErrorIsPresentForStation( propulsionLineCycle, BackupErrorID::OnOffInput, areaIndex, stationIndex );

        if ( check.HasChecked() )
        {
            isActive = check.Result();
            subCodeKey = NotificationSubCode::CreateKey( areaIndex,
                                                      stationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                      check.Location );
        }

        if ( !check.MoreToCheck() )
        {
            // We have looped over all Propulsion-Lines so go to the next Station and set
            // propulsionLineCycle back to zero again
            propulsionLineCycle = 0;
            stationCycle++;
        }
    }
    moreToDo = ( stationCycle < stations.Count() );

    if ( !moreToDo )
    {
        stationCycle = 0;
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t propulsionLineCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& stations = systemModel.ControlStations();

    if ( stationCycle < stations.Count() )
    {
        AreaIndex areaIndex = stations.Item( stationCycle ).ParentArea()->Index();
        ControlStationIndex stationIndex = stations.Item( stationCycle ).Index();

        PropulsionLineCheck check = BackupErrorIsPresentForStation( propulsionLineCycle, BackupErrorID::ThrottleInput, areaIndex, stationIndex );

        if ( check.HasChecked() )
        {
            isActive = check.Result();
            // These Alarms are STATION-BASED
            subCodeKey = NotificationSubCode::CreateKey( areaIndex,
                                                      stationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                      check.Location );
        }

        if ( !check.MoreToCheck() )
        {
            // We have looped over all Propulsion-Lines so go to the next Station and set
            // propulsionLineCycle back to zero again
            propulsionLineCycle = 0;
            stationCycle++;
        }
    }
    moreToDo = ( stationCycle < stations.Count() );

    if ( !moreToDo )
    {
        stationCycle = 0;
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t propulsionLineCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& stations = systemModel.ControlStations();

    if ( stationCycle < stations.Count() )
    {
        AreaIndex areaIndex = stations.Item( stationCycle ).ParentArea()->Index();
        ControlStationIndex stationIndex = stations.Item( stationCycle ).Index();

        PropulsionLineCheck check = BackupErrorIsPresentForStation( propulsionLineCycle, BackupErrorID::GearboxInput, areaIndex, stationIndex );

        if ( check.HasChecked() )
        {
            isActive = check.Result();
            // These Alarms are STATION-BASED
            subCodeKey = NotificationSubCode::CreateKey( areaIndex,
                                                      stationIndex,
                                                      OperatingPositionIndex::None,
                                                      ControlSetType::None,
                                                      ControlSetIndex::None,
                                                      check.Location );
        }

        if ( !check.MoreToCheck() )
        {
            // We have looped over all Propulsion-Lines so go to the next Station and set
            // propulsionLineCycle back to zero again
            propulsionLineCycle = 0;
            stationCycle++;
        }
    }
    moreToDo = ( stationCycle < stations.Count() );

    if ( !moreToDo )
    {
        stationCycle = 0;
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t propulsionLineCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& stations = systemModel.ControlStations();

    if ( stationCycle < stations.Count() )
    {
        AreaIndex areaIndex = stations.Item( stationCycle ).ParentArea()->Index();
        ControlStationIndex stationIndex = stations.Item( stationCycle ).Index();

        PropulsionLineCheck check = BackupErrorIsPresentForStation( propulsionLineCycle, BackupErrorID::SteeringInput, areaIndex, stationIndex );

        if ( check.HasChecked() )
        {
            isActive = check.Result();
            // These Alarms are STATION-BASED
            subCodeKey = NotificationSubCode::CreateKey( areaIndex,
                                                      stationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                      check.Location );
        }

        if ( !check.MoreToCheck() )
        {
            // We have looped over all Propulsion-Lines so go to the next Station and set
            // propulsionLineCycle back to zero again
            propulsionLineCycle = 0;
            stationCycle++;
        }
    }
    moreToDo = ( stationCycle < stations.Count() );

    if ( !moreToDo )
    {
        stationCycle = 0;
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t propulsionLineCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& stations = systemModel.ControlStations();

    if ( stationCycle < stations.Count() )
    {
        AreaIndex areaIndex = stations.Item( stationCycle ).ParentArea()->Index();
        ControlStationIndex stationIndex = stations.Item( stationCycle ).Index();

        PropulsionLineCheck check = BackupErrorIsPresentForStation( propulsionLineCycle, BackupErrorID::ReverseInput, areaIndex, stationIndex );

        if ( check.HasChecked() )
        {
            isActive = check.Result();
            // These Alarms are STATION-BASED
            subCodeKey = NotificationSubCode::CreateKey( areaIndex,
                                                      stationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                      check.Location );
        }

        if ( !check.MoreToCheck() )
        {
            // We have looped over all Propulsion-Lines so go to the next Station and set
            // propulsionLineCycle back to zero again
            propulsionLineCycle = 0;
            stationCycle++;
        }
    }
    moreToDo = ( stationCycle < stations.Count() );

    if ( !moreToDo )
    {
        stationCycle = 0;
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmDisplayNavigationInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t areaCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( areaCycle, stationCycle,
                                                 OperatingPositionIndex::None,
                                                 ControlSetType::None,
                                                 ControlSetIndex::None );
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( areaCycle < systemModel.Areas().Count() )
    {
        Area& area = systemModel.Areas().Item( areaCycle );
        if ( stationCycle < area.ControlStations().Count() )
        {
            RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
            if ( premoteErrorListSource != nullptr )
            {
                const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                {
                    const ErrorListItem* perror = remoteErrorList.Item( i );

                    if ( perror != nullptr )
                    {
                        const ErrorSubCode subcode( perror->SubCode );
                        if ( ( perror->ID == (uint8_t)RemoteErrorID::DisplayNavigationInput ) &&
                             ( subcode.IsStationBased() ) )
                        {
                            if ( subcode.AreaIndex() == areaCycle &&
                                 subcode.ControlStationIndex() == stationCycle )
                            {
                                isActive = true;
                            }
                        }
                    }
                }
            }

            stationCycle++;
        }
        if ( stationCycle >= area.ControlStations().Count() )
        {
            // We have looped over all Control Stations so increase areaCycle and set
            // stationCycle back to zero again
            stationCycle = 0;
            areaCycle++;
        }
        // No more to do when we have covered ALL Areas
        moreToDo = ( areaCycle < systemModel.Areas().Count() );
    }

    if ( !moreToDo )
    {
        areaCycle = 0;
        stationCycle = 0;
    }
    return moreToDo;
}

static bool WarnDisplayAcknowledgeInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t areaCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( areaCycle, stationCycle,
                                                 OperatingPositionIndex::None,
                                                 ControlSetType::None,
                                                 ControlSetIndex::None );
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( areaCycle < systemModel.Areas().Count() )
    {
        Area& area = systemModel.Areas().Item( areaCycle );
        if ( stationCycle < area.ControlStations().Count() )
        {
            RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
            if ( premoteErrorListSource != nullptr )
            {
                const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                {
                    const ErrorListItem* perror = remoteErrorList.Item( i );

                    if ( perror != nullptr )
                    {
                        const ErrorSubCode subcode( perror->SubCode );
                        if ( ( perror->ID == (uint8_t)RemoteErrorID::AlarmAcknowledgeInput ) &&
                             ( subcode.IsStationBased() ) &&
                             ( subcode.AreaIndex() == areaCycle ) &&
                             ( subcode.ControlStationIndex() == stationCycle ) )
                        {
                            isActive = true;
                        }
                    }
                }
            }

            stationCycle++;
        }
        if ( stationCycle >= area.ControlStations().Count() )
        {
            // We have looped over all Control Stations so increase areaCycle and set
            // stationCycle back to zero again
            stationCycle = 0;
            areaCycle++;
        }
        // No more to do when we have covered ALL Areas
        moreToDo = ( areaCycle < systemModel.Areas().Count() );
    }
    if ( !moreToDo )
    {
        areaCycle = 0;
        stationCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJetControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            constexpr uint32_t errorIDs[] = { (uint32_t)PropulsionLineErrorID::LostJetFunctionality,
                                              (uint32_t)PropulsionLineErrorID::LostRemoteControl
            };
            isActive = ErrorIsPresentInList( propulsionLineErrorList, errorIDs, NUM_ELEMS( errorIDs ) );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteGearboxDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( SystemModelManager::Exists() )
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

        auto& propulsionLines = systemModel.PropulsionLines();

        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            CheckRemoteDemandLost( PropulsionLineErrorID::RemoteGearboxDemand, propulsionLine, isActive, isAckRequired, isSuperseded );
            propulsionLineCycle++;
        }
        moreToDo = ( propulsionLineCycle < propulsionLines.Count() );
    }
    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteSteeringDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( SystemModelManager::Exists() )
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

        auto& propulsionLines = systemModel.PropulsionLines();

        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            CheckRemoteDemandLost( PropulsionLineErrorID::RemoteSteeringDemand, propulsionLine, isActive, isAckRequired, isSuperseded );
            propulsionLineCycle++;
        }
        moreToDo = ( propulsionLineCycle < propulsionLines.Count() );
    }
    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteReverseDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( SystemModelManager::Exists() )
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

        auto& propulsionLines = systemModel.PropulsionLines();

        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            CheckRemoteDemandLost( PropulsionLineErrorID::RemoteReverseDemand, propulsionLine, isActive, isAckRequired, isSuperseded );
            propulsionLineCycle++;
        }
        moreToDo = ( propulsionLineCycle < propulsionLines.Count() );
    }
    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteThrottleDemandLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( SystemModelManager::Exists() )
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

        auto& propulsionLines = systemModel.PropulsionLines();

        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            CheckRemoteDemandLost( PropulsionLineErrorID::RemoteThrottleDemand, propulsionLine, isActive, isAckRequired, isSuperseded );
            propulsionLineCycle++;
        }
        moreToDo = ( propulsionLineCycle < propulsionLines.Count() );
    }
    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupInputSomeLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();
    auto& stations = systemModel.ControlStations();

    if ( stationCycle < stations.Count() )
    {
        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            AreaIndex areaIndex = stations.Item( stationCycle ).ParentArea()->Index();
            ControlStationIndex stationIndex = stations.Item( stationCycle ).Index();

            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
            if ( propulsionLine.PropulsionErrorController() != nullptr )
            {
                bool couldBeSuperseded = false;
                // These Alarms are STATION-BASED
                subCodeKey = NotificationSubCode::CreateKey( areaIndex,
                                                          stationIndex,
                                                             OperatingPositionIndex::None,
                                                             ControlSetType::None,
                                                             ControlSetIndex::None,
                                                          propulsionLine.BoundLocation() );

                const List<ErrorListItem>& backupErrorList = propulsionLine.PropulsionErrorController()->BackupErrorList().Value();
                for ( uint_fast8_t i = 0; i < backupErrorList.Count(); i++ )
                {
                    const ErrorListItem* perror = backupErrorList.Item( i );

                    if ( perror != nullptr )
                    {
                        const ErrorSubCode subcode( perror->SubCode );
                        if ( perror->ID == (uint8_t)BackupErrorID::MissingAllBackup )
                        {
                            couldBeSuperseded = true;
                        }
                        else if ( ( perror->ID == (uint8_t)BackupErrorID::MissingSomeBackup ) &&
                                  ( subcode.IsStationBased() ) &&
                                  ( subcode.AreaIndex() == areaIndex ) &&
                                  ( subcode.ControlStationIndex() == stationIndex ) )
                        {
                            isActive = true;
                        }
                        else
                        {
                        }
                    }
                }
                isSuperseded = ( isActive && couldBeSuperseded );
            }
            propulsionLineCycle++;
        }
        if ( propulsionLineCycle >= propulsionLines.Count() )
        {
            // We have looped over all Propulsion-Lines so go to the next Station and set
            // propulsionLineCycle back to zero again
            propulsionLineCycle = 0;
            stationCycle++;
        }
    }
    moreToDo = ( stationCycle < stations.Count() );

    if ( !moreToDo )
    {
        stationCycle = 0;
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBackupInputAllLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& backupErrorList = propulsionLine.PropulsionErrorController()->BackupErrorList().Value();
            const List<ErrorListItem>& plineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( backupErrorList, (uint32_t)BackupErrorID::MissingAllBackup ) ||
                ErrorIsPresentInList( plineErrorList, (uint32_t)PropulsionLineErrorID::LostBackupControlFunctionality );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmShaftRPMSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            bool couldBeSuperseded = false;
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( perror->ID == (uint8_t)PropulsionLineErrorID::LostShaftRPM )
                    {
                        isActive = true;
                        isAckRequired = true;
                    }
                    // Supersede if the LostJetFunctionality error is present too
                    else if ( perror->ID == (uint8_t)PropulsionLineErrorID::LostJetFunctionality )
                    {
                        couldBeSuperseded = true;
                    }
                    else
                    {
                    }
                }
            }
            isSuperseded = ( isActive && couldBeSuperseded );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmSystemBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        constexpr uint32_t errorIDs[] = { (uint32_t)RemoteErrorID::ForeignNodes,
                                          (uint32_t)RemoteErrorID::PropulsionLineLocation,
                                          (uint32_t)RemoteErrorID::MissingNodes
        };
        isActive = ErrorIsPresentInList( remoteErrorList, errorIDs, NUM_ELEMS( errorIDs ) );
    }

    // PENDING: Check for duplicate DPI priorities error
    // PENDING: Check for engine setting error

    // Never more to do - there can only be one Alarm
    return false;
}

static bool AlarmPropulsionBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    // Check for any PropulsionLineErrorID::ForeignNodes
    auto& propulsionLines = systemModel.PropulsionLines();
    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            const List<ErrorListItem>& backupErrorList = propulsionLine.PropulsionErrorController()->BackupErrorList().Value();

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            constexpr uint32_t errorIDs[] = { (uint32_t)PropulsionLineErrorID::ForeignNodes,
                                             (uint32_t)PropulsionLineErrorID::MissingNodes,
                                             (uint32_t)PropulsionLineErrorID::NodeRecord
            };
            isActive = ErrorIsPresentInList( propulsionLineErrorList, errorIDs, NUM_ELEMS( errorIDs ) ) ||
                ErrorIsPresentInList( backupErrorList, (uint32_t)BackupErrorID::ForeignNodes );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmThrottleControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::ThrottleControl );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteVirtualAnchorInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteVirtualAnchorInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool AlarmRemoteStationKeepingInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteStationKeepingInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool AlarmRemoteMouseBoatButtonErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::MouseboatHandleButtonsInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();

}

static bool AlarmHydraulicOilPressureLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HydraulicOilPressureLow );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmHydraulicOilPressureHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HydraulicOilPressureHigh );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBearingOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::BearingOilLevelLow );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBearingOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::BearingOilTemperatureHigh );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBearingOilPressureCriticalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::BearingOilPressureCritical );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmBearingOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            constexpr uint32_t errorIDs[] = { (uint32_t)PropulsionLineErrorID::BearingOilLevelSensor,
                                              (uint32_t)PropulsionLineErrorID::BearingOilTemperatureSensor,
                                              (uint32_t)PropulsionLineErrorID::BearingOilPressureSensor,
            };
            isActive = ErrorIsPresentInList( propulsionLineErrorList, errorIDs, NUM_ELEMS( errorIDs ) );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmRemoteCombinedInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t controlSetIndex = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteControlSetCheck check = RemoteSourceTracker::RemoteCombinedInputIsDysfunctional( controlSetIndex );
    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  check.ControlSetType,
                                                  check.ControlSetIndex );
    }

    return check.MoreToCheck();
}

static bool WarnEngineStartInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    // PENDING: Shouldn't this be done off an Error and sub-coded by Location?
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    // The fault is active if we find ANY Leader PCU or CCU Node with the EngineStartInhibit fault:
    isActive = NodeTracker::Find(
        []( const Node& node )
    {
        if ( const auto* ppcuNode = Caster::Cast<PropulsionControlUnit::PCUPropulsionLineNode>( &node );
             ppcuNode != nullptr )
        {
            constexpr Flags fault( PCUPropulsionLineFaultFlagID::EngineStartInhibit );
            return ( ppcuNode->Unit().NodeIsLatchedLeader( ppcuNode ) ) && ( ppcuNode->FaultIsPresent( fault ) );
        }
        if ( const auto* pccuNode = Caster::Cast<CombinedControlUnit::CCUControlNode>( &node );
             pccuNode != nullptr )
        {
            constexpr Flags fault( CCUControlFaultFlagID::EngineStartInhibit );
            return ( pccuNode->Unit().NodeIsLatchedPropulsionLineLeader( pccuNode ) ) && ( pccuNode->FaultIsPresent( fault ) );
        }
        return false;
    } ) != nullptr;
    return false;
}

static bool AlarmDisallowedGPSAntennaSoftwareVersionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        isActive = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::DisallowedGPSSoftwareVersion );
    }

    // There's never more to do on this Alarm
    return false;

}

static bool AlarmGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::GearboxControl );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the LocalActivated Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        isActive = ( propulsionLine.Mode().Equals( PropulsionLineMode::Local ) );

        isAckRequired = isActive;

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmDisplayLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static const uint32_t startupTimeDelay = 15000;
    static HamJet::RTE::Timing::ExpiryTimer startupTimer;
    static bool startupIsComplete = false;

    static uint_fast8_t areaCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;

    subCodeKey = NotificationSubCode::CreateKey( areaCycle, stationCycle,
                                                 OperatingPositionIndex::None,
                                                 ControlSetType::None,
                                                 ControlSetIndex::None );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    if ( !startupIsComplete )
    {
        // Delay the raising of the DisplayLost alarm for 15 seconds after
        // the 20 second secondary list delay, to account for slow starting
        // SDUDisplay nodes.
        startupTimer.StartIfNotAlreadyRunning( startupTimeDelay );

        // The startup delay timer is running. Check if it has expired.
        // If it has expired then the delay is complete and the timer can be stopped.
        if ( startupTimer.IsExpired() )
        {
            startupIsComplete = true;
            startupTimer.Stop();
        }
        else
        {
            // Startup delay is still in progress
        }
    }
    else
    {
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        if ( areaCycle < systemModel.Areas().Count() )
        {
            Area& area = systemModel.Areas().Item( areaCycle );
            if ( stationCycle < area.ControlStations().Count() )
            {
                RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
                if ( premoteErrorListSource != nullptr )
                {
                    const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                    for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                    {
                        const ErrorListItem* perror = remoteErrorList.Item( i );

                        if ( perror != nullptr )
                        {
                            const ErrorSubCode subcode( perror->SubCode );
                            if ( ( perror->ID == (uint8_t)RemoteErrorID::DisplayLost ) &&
                                 ( subcode.IsStationBased() ) &&
                                 ( subcode.AreaIndex() == areaCycle ) &&
                                 ( subcode.ControlStationIndex() == stationCycle ) )
                            {
                                isActive = true;
                            }
                        }
                    }
                }

                stationCycle++;
            }
            if ( stationCycle >= area.ControlStations().Count() )
            {
                // We have looped over all Control Stations so increase areaCycle and set
                stationCycle = 0;
                areaCycle++;
            }
            // No more to do when we have covered ALL Areas
            moreToDo = ( areaCycle < systemModel.Areas().Count() );
        }

        if ( !moreToDo )
        {
            areaCycle = 0;
            stationCycle = 0;
        }
    }

    return moreToDo;
}

static bool AlarmLocalOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalOnOffInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalThrottleInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalGearboxInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalSteeringInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalReverseInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalNavigationInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalNavigationInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalAlarmSilenceInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalAlarmSilenceInput );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalDisplayControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalDisplayControl );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmLocalInputLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LocalInputLost );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmInterlocksOverriddenIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

        isActive = propulsionLine.InterlocksOverridden().Value( false );

        isAckRequired = isActive;

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}


static bool WarnSystemTimeNotSetIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t areaCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;

    subCodeKey = NotificationSubCode::CreateKey( areaCycle, stationCycle,
                                                 OperatingPositionIndex::None,
                                                 ControlSetType::None,
                                                 ControlSetIndex::None );
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( areaCycle < systemModel.Areas().Count() )
    {
        Area& area = systemModel.Areas().Item( areaCycle );
        if ( stationCycle < area.ControlStations().Count() )
        {
            RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
            if ( premoteErrorListSource != nullptr )
            {
                const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                {
                    const ErrorListItem* perror = remoteErrorList.Item( i );

                    if ( perror != nullptr )
                    {
                        const ErrorSubCode subcode( perror->SubCode );
                        if ( ( perror->ID == (uint8_t)RemoteErrorID::TimeNotSet ) &&
                             ( subcode.IsStationBased() ) &&
                             ( subcode.AreaIndex() == areaCycle ) &&
                             ( subcode.ControlStationIndex() == stationCycle ) )
                        {
                            isActive = true;
                        }
                    }
                }
            }

            stationCycle++;
        }
        if ( stationCycle >= area.ControlStations().Count() )
        {
            // We have looped over all Control Stations so increase areaCycle and set
            // stationCycle back to zero again
            stationCycle = 0;
            areaCycle++;
        }
        // No more to do when we have covered ALL Areas
        moreToDo = ( areaCycle < systemModel.Areas().Count() );
    }

    if ( !moreToDo )
    {
        areaCycle = 0;
        stationCycle = 0;
    }
    return moreToDo;
}

static bool AlarmVoyageDataRecorderInterfaceFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

        for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
        {
            const ErrorListItem* perror = remoteErrorList.Item( i );

            if ( perror != nullptr )
            {
                isActive = ( ( perror->ID == (uint8_t)RemoteErrorID::VoyageDataRecorderInterfacePower ) ||
                             ( perror->ID == (uint8_t)RemoteErrorID::VoyageDataRecorderInterfaceMissing ) );
            }
        }
    }

    // Never more to do - there can only be one Alarm
    return false;
}


static bool ConfirmRegistrationRequiredIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        isActive = ErrorIsPresentInList( premoteErrorListSource->Value(), (uint32_t)RemoteErrorID::RegistrationRequired );
    }

    // Special logic for special requirements:
    // Keep it active all the time (so the SDUDisplay can keep track of the status effectively without reaching
    // outside of its realm too much, but supersede it for 5 hours before re-triggering.
    // Changes are immediately notified.
    // PENDING: For testing, 1 minute:
    constexpr uint32_t hibernateTime = 5 * 60 * 60 * 1000;
    static Timing::Hibernator hibernator( NotificationContract::MinimumConfirmationSendTime, hibernateTime );
    isSuperseded = ( isActive && !hibernator.Tick( isActive ) );

    // Never more to do - there can only be one Alarm
    return false;
}

static bool ConfirmAndInstructBackupPrecludedByLocal( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                      bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::BackupPrecludedByLocal );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}


static bool AlarmJETanchorPrecludedFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static bool advancedControlsPrecludedWasJustActive = false;

    bool advancedControlsPrecludedPresent = false;
    {
        RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
        if ( premoteErrorListSource != nullptr )
        {
            advancedControlsPrecludedPresent = ErrorIsPresentInList( premoteErrorListSource->Value(),
                                                                     (uint32_t)RemoteErrorID::AdvancedControlsPrecluded );
        }
    }

    // If the timer's been allowed to expire, this Alarm was just active - stopped timers are always not-Expired,
    // and Expired timers are still "Running"
    advancedControlsPrecludedWasJustActive = _jetAnchorPrecludedAlarmTimer.IsExpired();

    // If the fault is present, wasn't just active, start the timer if it's not already running as this is a new occurrence of the fault.
    if ( advancedControlsPrecludedPresent && !advancedControlsPrecludedWasJustActive )
    {
        _jetAnchorPrecludedAlarmTimer.StartIfNotAlreadyRunning( _jetanchorPrecludedAlarmTimeLimit );
    }
    // If the fault isn't present we have to stop the timer before it expires
    else if ( !advancedControlsPrecludedPresent )
    {
        _jetAnchorPrecludedAlarmTimer.Stop();
    }
    else
    {
        // Do nothing?
    }

    // If the timer has expired the Alarm should now active
    isActive = _jetAnchorPrecludedAlarmTimer.IsExpired();

    // Never more to do - there can only be one Alarm
    return false;
}

static bool AlarmHandHeldRemoteDisconnectedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t areaCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( areaCycle, stationCycle,
                                                 OperatingPositionIndex::None,
                                                 ControlSetType::None,
                                                 ControlSetIndex::None );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static bool couldBeSuperseded;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();


    if ( ( areaCycle == 0 ) && ( stationCycle == 0 ) )
    {
        couldBeSuperseded = false;
        auto& propulsionLines = systemModel.PropulsionLines();

        for ( uint_fast8_t i = 0; ( i < propulsionLines.Count() ) && !couldBeSuperseded; i++ )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( i );
            if ( propulsionLine.PropulsionErrorController() != nullptr )
            {
                const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
                couldBeSuperseded = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::LostRemoteControl );
            }
        }
    }

    if ( areaCycle < systemModel.Areas().Count() )
    {
        Area& area = systemModel.Areas().Item( areaCycle );
        if ( stationCycle < area.ControlStations().Count() )
        {
            RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
            if ( premoteErrorListSource != nullptr )
            {
                const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                {
                    const ErrorListItem* perror = remoteErrorList.Item( i );

                    if ( perror != nullptr )
                    {
                        const ErrorSubCode subcode( perror->SubCode );
                        if ( ( perror->ID == (uint8_t)RemoteErrorID::HandHeldRemoteDisconnected ) &&
                             ( subcode.IsStationBased() ) &&
                             ( subcode.AreaIndex() == areaCycle ) &&
                             ( subcode.ControlStationIndex() == stationCycle ) )
                        {
                            isActive = true;
                        }
                    }
                }
            }
            isSuperseded = ( isActive && couldBeSuperseded );
            stationCycle++;
        }
        if ( stationCycle >= area.ControlStations().Count() )
        {
            // We have looped over all Control Stations so increase areaCycle and set
            // stationCycle back to zero again
            stationCycle = 0;
            areaCycle++;
        }
        // No more to do when we have covered ALL Areas
        moreToDo = ( areaCycle < systemModel.Areas().Count() );
    }
    if ( !moreToDo )
    {
        areaCycle = 0;
        stationCycle = 0;
    }
    return moreToDo;
}

static bool AlarmSystemConstraintsExceededIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // Note that everywhere isActive could be set it is guaranteed to be false, so just using plain assignment is fine.
    // Remote System:
    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        isActive = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::SystemConstraintsExceeded );
    }

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    for ( uint_fast8_t i = 0; ( i < propulsionLines.Count() ) && !isActive; i++ )
    {
        if ( propulsionLines.Item( i ).PropulsionErrorController() != nullptr )
        {
            // PropulsionLine System:
            {
                auto& propulsionLineErrorListSource = propulsionLines.Item( i ).PropulsionErrorController()->PropulsionLineErrorList();
                isActive = ErrorIsPresentInList( propulsionLineErrorListSource.Value(), (uint32_t)PropulsionLineErrorID::SystemConstraintsExceeded );
            }
            // Backup System:
            if ( !isActive )
            {
                auto& backupErrorListSource = propulsionLines.Item( i ).PropulsionErrorController()->BackupErrorList();
                isActive = ErrorIsPresentInList( backupErrorListSource.Value(), (uint32_t)BackupErrorID::SystemConstraintsExceeded );
            }
        }
    }

    // Never more to do - there can only be one Alarm
    return false;
}

static bool AlarmFailsafeDisconnectedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t areaCycle = 0;
    static uint_fast8_t stationCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = NotificationSubCode::CreateKey( areaCycle, stationCycle,
                                                 OperatingPositionIndex::None,
                                                 ControlSetType::None,
                                                 ControlSetIndex::None );
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

    if ( areaCycle < systemModel.Areas().Count() )
    {
        Area& area = systemModel.Areas().Item( areaCycle );
        if ( stationCycle < area.ControlStations().Count() )
        {
            RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
            if ( premoteErrorListSource != nullptr )
            {
                const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                {
                    const ErrorListItem* perror = remoteErrorList.Item( i );

                    if ( perror != nullptr )
                    {
                        const ErrorSubCode subcode( perror->SubCode );
                        if ( ( perror->ID == (uint8_t)RemoteErrorID::FailsafeDisconnected ) &&
                             ( subcode.IsStationBased() ) &&
                             ( subcode.AreaIndex() == areaCycle ) &&
                             ( subcode.ControlStationIndex() == stationCycle ) )
                        {
                            isActive = true;
                        }
                    }
                }
            }
            stationCycle++;
        }
        if ( stationCycle >= area.ControlStations().Count() )
        {
            // We have looped over all Control Stations so increase areaCycle and set
            // stationCycle back to zero again
            stationCycle = 0;
            areaCycle++;
        }
        // No more to do when we have covered ALL Areas
        moreToDo = ( areaCycle < systemModel.Areas().Count() );
    }
    if ( !moreToDo )
    {
        areaCycle = 0;
        stationCycle = 0;
    }
    return moreToDo;
}

static bool AlarmEngineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the EngineLocalControlActive Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        if ( propulsionLine.Engine() != nullptr )
        {
            isActive = propulsionLine.Engine()->InLocal().Value( false );
        }

        isAckRequired = isActive;

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnNetworkErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        isActive = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::NetworkIntegrity );
    }

    // Never more to do - there can only be one Warning for this
    return false;
}

static bool WarnPropulsionLineNetworkErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
        isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::NetworkIntegrity );

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}


static bool AlarmJETlinkAddressClaimFailureIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        isActive = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::JETlinkAddressClaimFailure );
    }
    // Never more to do - there can only be one Alarm
    return false;
}

static bool AlarmJETlinkDemandTimeoutIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = AVX3::RemoteNotificationController::LocalNodeErrorList();
    if ( premoteErrorListSource != nullptr )
    {
        const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();
        isActive = ErrorIsPresentInList( remoteErrorList, (uint32_t)RemoteErrorID::JETlinkDemandTimeout );
    }
    // Never more to do - there can only be one Alarm (until we have more than one XCIU - then we should do it by Area / Station)
    return false;
}

static bool AlarmElectricMachineFeedbackIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static ElectricPropulsionLineCycler cycler;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // Despite being an Electric Propulsion-Line Cycler based Notification, the Notification Data
    // expects a Propulsion-Line Location based SubCode ([J]), not an Electrical System based SubCode ([E]).
    subCodeKey = cycler.PropulsionLineLocationBasedNotificationSubCode();

    if ( const auto* ppline = cycler.PropulsionLine(); ppline != nullptr )
    {
        PropulsionLineErrorID errors[]{ PropulsionLineErrorID::ElectricMachineFeedback };
        // If A Propulsion-Line doesn't have comms to the Electric Machine, or the Interface, it won't have Feedback either.
        // No point showing this Alarm too.
        PropulsionLineErrorID errorsThatSupersede[] =
        {
            PropulsionLineErrorID::ElectricMachineControlComms,
            PropulsionLineErrorID::ElectricMachineInterface,
        };

        // To avoid a race (or rather, to force this Alarm to lose the race), add a delay.
        // This gives the superseding Errors a better chance to suppress all display of this Alarm.
        // http://hamctl/trac/ticket/10056
        static PropulsionLineSpecific<Timing::ExpiryTimer> delayTimers;
        // 2 second delay arbitrarily chosen to give a solid head-start to the superseding Errors.
        static const uint32_t DelayTime = 2000;

        if ( NotificationDataUtilities::CheckForPropulsionLineErrors( *ppline, errors ) )
        {
            // Start the delay timer if the condition has just become present
            delayTimers[ppline->BoundLocation()].StartIfNotAlreadyRunning(DelayTime);

            // The alarm is active once the condition has been present for at least as long as the delay
            isActive = delayTimers[ppline->BoundLocation()].IsExpired();
        }
        else
        {
            // The condition is no longer present, stop the timer
            delayTimers[ppline->BoundLocation()].Stop();
        }

        isSuperseded = isActive && NotificationDataUtilities::CheckForPropulsionLineErrors( *ppline, errorsThatSupersede );
    }

    return cycler.Next();
}

static bool AlarmPropulsionInverterLocalControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static PropulsionInverterCycler cycler;

    // Some (but not necessarily all) Electric Machine Interfaces will report `Electric Machine In Local` based partially on the same
    // conditions as `Propulsion Inverter In Local Control`. When this is the case, we want to supersede this Alarm in favour of the
    // `Electric Machine In Local` Alarm. There is a possibility of a race condition, the worst case if this race is lost
    // is that the Alarm will appear before being visibly superseded. Implementing a delay here could work, but it would need
    // to be tracked per-PropulsionLine and per-Inverter to work, which is quite a large set of timers to invest in.
    // In limited testing in Simulation, it appears that the Electric Machine In Local Source does get updated fast enough to
    // not see this behaviour, and therefore not need anything extra here.
    const bool electricMachineIsInLocal = []()
    {
        if ( const auto* ppropulsionLine = cycler.PropulsionLine();
             ppropulsionLine != nullptr )
        {
            return ppropulsionLine->ElectricMachineInLocal().Value( false );
        }
        return false;
    }( );

    constexpr ElectricalSystemErrorID errors[] =
    {
        ElectricalSystemErrorID::PropulsionInverterInLocalControl,
    };

    const bool moreToDo = NotificationDataUtilities::ElectricalSystemNotificationIsPresent( errors, cycler, isActive, subCodeKey );

    isSuperseded = isActive && electricMachineIsInLocal;
    return moreToDo;
}

static bool WarnHybridTransitionFailedToEngageGearbox( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HybridTransitionFailedToEngageGearbox );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnHybridTransitionFailedToDisengageGearbox( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HybridTransitionFailedToDisengageGearbox );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnHybridTransitionFailedToEngageAuxiliaryClutchIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HybridTransitionFailedToEngageAuxiliaryClutch );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool WarnHybridTransitionFailedToDisengageAuxiliaryClutchIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::HybridTransitionFailedToDisengageAuxiliaryClutch );
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmGearboxUncommandedChangeIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
        isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::UncommandedGearChange );

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmAuxiliaryClutchUncommandedChangeIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
        isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::UncommandedAuxiliaryClutchChange );

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmInternalCombustionAndElectricMachineRPMControlConflictIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
        isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::InternalCombustionAndElectricMachineRPMControlConflict );

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool TransfluidSourceFunctionalityFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const auto* pxciuNode = NodeTracker::Find(
        []( const Node& node )
    {
        return ( Caster::Cast<ExternalControlInterfaceUnit::XCIUControlInterfaceNode>( &node ) != nullptr );
    } );

    isActive = ( pxciuNode != nullptr ) &&
        ( pxciuNode->FaultIsPresent( XCIUControlInterfaceFaultFlagID::TransfluidSourceFunctionality ) );

    return false;
}

static bool AlarmElectricMachineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    {
        static uint_fast8_t propulsionLineCycle = 0;
        bool moreToDo = false;

        isActive = false;
        subCodeKey = Notification::SubCodeKeyType::Invalid;
        isSuperseded = false;
        // Normally all Alarms will have isAckRequired default to true, however the ElectricMachineLocalControlActive Alarm must auto-Acknowledge
        isAckRequired = false;
        hasRetriggered = false;

        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& propulsionLines = systemModel.PropulsionLines();

        if ( propulsionLineCycle < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            isActive = propulsionLine.ElectricMachineInLocal().Value( false );

            isAckRequired = isActive;

            propulsionLineCycle++;
        }
        moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

        if ( !moreToDo )
        {
            propulsionLineCycle = 0;
        }
        return moreToDo;
    }

}

static bool WarnBowThrusterActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    // PENDING: BT: To be implemented ...
    subCode = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;
    isActive = false;

    return false;
}

static bool AlarmShaftBrakeEngagedFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( perror->ID == (uint8_t)PropulsionLineErrorID::ShaftBrakeEngaged )
                    {
                        isActive = true;
                    }
                    else
                    {
                    }
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmShaftBrakeFollowupFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( perror->ID == (uint8_t)PropulsionLineErrorID::ShaftBrakeFollowup )
                    {
                        isActive = true;
                    }
                    else
                    {
                    }
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}


static bool AlarmShaftBrakeFailureIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( perror->ID == (uint8_t)PropulsionLineErrorID::ShaftBrakeFailure )
                    {
                        isActive = true;
                    }
                    else
                    {
                    }
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

//PENDING:
static bool AlarmShaftBrakeOutputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        if ( propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            for ( uint_fast8_t i = 0; i < propulsionLineErrorList.Count() && !isActive; i++ )
            {
                const ErrorListItem* perror = propulsionLineErrorList.Item( i );

                if ( perror != nullptr )
                {
                    if ( perror->ID == (uint8_t)PropulsionLineErrorID::ShaftBrakeOutput )
                    {
                        isActive = true;
                    }
                    else
                    {
                    }
                }
            }
        }
        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmElectricMachineControlCommsPropulsionUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                            bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // We raise the "Hybrid Unavailable" version of this Alarm instead for non-Electric/Series
    if ( !AVX3::Utilities::PropulsionIsElectricOnly( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        return false;
    }

    const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    const auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLineErrorID errors[]{ PropulsionLineErrorID::ElectricMachineControlComms };
        const PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        isActive = NotificationDataUtilities::CheckForPropulsionLineErrors( propulsionLine, errors );

        propulsionLineCycle++;
    }
    const bool moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmElectricMachineControlCommsHybridUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                        bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // We raise the "Propulsion Unavailable" version of this Alarm instead for Electric or Series
    if ( AVX3::Utilities::PropulsionIsElectricOnly( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        return false;
    }

    const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    const auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLineErrorID errors[]{ PropulsionLineErrorID::ElectricMachineControlComms };
        const PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

        isActive = NotificationDataUtilities::CheckForPropulsionLineErrors( propulsionLine, errors );

        propulsionLineCycle++;
    }
    const bool moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmElectricMachineInterfaceFaultPropulsionUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // We raise the "Hybrid Unavailable" version of this Alarm instead for non-Electric/Series
    if ( !AVX3::Utilities::PropulsionIsElectricOnly( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        return false;
    }

    const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    const auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLineErrorID errors[]{ PropulsionLineErrorID::ElectricMachineInterface };
        const PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        isActive = NotificationDataUtilities::CheckForPropulsionLineErrors( propulsionLine, errors );

        propulsionLineCycle++;
    }
    const bool moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmElectricMachineInterfaceFaultHybridUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // We raise the "Propulsion Unavailable" version of this Alarm instead for Electric or Series
    if ( AVX3::Utilities::PropulsionIsElectricOnly( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        return false;
    }

    const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    const auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        PropulsionLineErrorID errors[]{ PropulsionLineErrorID::ElectricMachineInterface };
        const PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
        subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
        isActive = NotificationDataUtilities::CheckForPropulsionLineErrors( propulsionLine, errors );

        propulsionLineCycle++;
    }
    const bool moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }
    return moreToDo;
}

static bool AlarmJETfighterOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t stationCycle = 0;
    static uint32_t fificontrolSetIndex = 0;

    bool moreToDo = false;
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( stationCycle < systemModel.ControlStations().Count() )
    {
        FireFightingControlSetCheck check = RemoteSourceTracker::RemoteJETfighterOnOffInputIsDysfunctional( stationCycle, fificontrolSetIndex );
        if ( check.HasChecked() )
        {
            isActive = check.Result();
            subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                         check.ControlStationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                         check.TargetLocation );
        }

        moreToDo = check.MoreToCheck();

        if ( !moreToDo )
        {
            stationCycle++;
        }
    }

    if ( stationCycle >= systemModel.ControlStations().Count() )
    {
        stationCycle = 0;
    }

    return moreToDo;
}

static bool AlarmJETfighterThrottleIdleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t stationCycle = 0;
    static uint32_t fificontrolSetIndex = 0;

    bool moreToDo = false;
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( stationCycle < systemModel.ControlStations().Count() )
    {
        FireFightingControlSetCheck check = RemoteSourceTracker::RemoteJETfighterThrottleIdleInputIsDysfunctional( stationCycle, fificontrolSetIndex );
        if ( check.HasChecked() )
        {
            isActive = check.Result();
            subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                         check.ControlStationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                         check.TargetLocation );
        }

        moreToDo = check.MoreToCheck();

        if ( !moreToDo )
        {
            stationCycle++;
        }
    }

    if ( stationCycle >= systemModel.ControlStations().Count() )
    {
        stationCycle = 0;
    }

    return moreToDo;
}

static bool AlarmJETfighterThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t stationCycle = 0;
    static uint32_t fificontrolSetIndex = 0;

    bool moreToDo = false;
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    if ( stationCycle < systemModel.ControlStations().Count() )
    {
        FireFightingControlSetCheck check = RemoteSourceTracker::RemoteJETfighterThrottleInputIsDysfunctional( stationCycle, fificontrolSetIndex );
        if ( check.HasChecked() )
        {
            isActive = check.Result();
            subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                         check.ControlStationIndex,
                                                         OperatingPositionIndex::None,
                                                         ControlSetType::None,
                                                         ControlSetIndex::None,
                                                         check.TargetLocation );
        }

        moreToDo = check.MoreToCheck();

        if ( !moreToDo )
        {
            stationCycle++;
        }
    }

    if ( stationCycle >= systemModel.ControlStations().Count() )
    {
        stationCycle = 0;
    }

    return moreToDo;
}

static bool AlarmJETfighterExternalThrottleDemandTooLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JETFighterExternalThrottleDemandTooLow );
        }

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }

    return moreToDo;
}

static bool AlarmJETfighterExternalThrottleDemandTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JETFighterExternalThrottleDemandTooHigh );
        }

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }

    return moreToDo;
}

static bool AlarmJETfighterPumpClutchActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JETFighterPumpClutchActive );
        }

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }

    return moreToDo;
}

static bool AlarmJETfighterGearboxRatioControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();

            constexpr uint32_t errorIDs[] = { (uint32_t)PropulsionLineErrorID::HighRatioControlFailure,
                                              (uint32_t)PropulsionLineErrorID::UncommandedHighRatioChange };
            isActive = ErrorIsPresentInList( propulsionLineErrorList, errorIDs, NUM_ELEMS( errorIDs ) );
        }

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }

    return moreToDo;
}

static bool WarnJETfighterExternalFaultInputIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( PropulsionLine& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t)PropulsionLineErrorID::JETFighterExternalFaultInput );
        }

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }

    return moreToDo;
}

static bool AlarmPropulsionLineExtendedIOIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint_fast8_t propulsionLineCycle = 0;
    bool moreToDo = false;

    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    auto& propulsionLines = SystemModelManager::Instance().SystemModel().PropulsionLines();
    if ( propulsionLineCycle < propulsionLines.Count() )
    {
        if ( const auto& propulsionLine = propulsionLines.Item( propulsionLineCycle );
             propulsionLine.PropulsionErrorController() != nullptr )
        {
            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );
            const List<ErrorListItem>& propulsionLineErrorList = propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().Value();
            isActive = ErrorIsPresentInList( propulsionLineErrorList, (uint32_t) PropulsionLineErrorID::ExtendedIO );
        }

        propulsionLineCycle++;
    }
    moreToDo = ( propulsionLineCycle < propulsionLines.Count() );

    if ( !moreToDo )
    {
        propulsionLineCycle = 0;
    }

    return moreToDo;
}


static bool ConfirmDPxDeniedByLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedByLocal;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool ConfirmDPxDeniedByBackupIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedByBackup;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool ConfirmDPxDeniedByRemoteOverrideIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedByRemoteOverride;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool ConfirmDPxDeniedByDirect1IsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedByDirect1;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool ConfirmDPxDeniedByDirect2IsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedByDirect2;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedEmergencyDisengageIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedEmergencyDisengage;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedEngineLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedEngineLocal;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedGearboxNotInDriveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedGearboxNotInDrive;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedNoGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedNoGearboxControl;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedNoEngineControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedNoEngineControl;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedNoJetControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedNoJetControl;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxDeniedInvalidDemandIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::DPxDeniedInvalidDemand;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}

static bool AlarmDPxControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint8_t propulsionLineCycle = 0;
    static DirectPropulsionControlPriority dpPriorityCycle = DirectPropulsionControlPriority::One;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    const uint32_t errorID = (uint32_t)PropulsionLineErrorID::NoDPxControl;
    return DPErrorIsPresentForPropulsionLine( propulsionLineCycle, dpPriorityCycle, errorID, isActive, subCodeKey );
}
static bool AlarmExternalDisplayPowerRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    subCode = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    // PENDING: When we need to handle multiple inputs, and/or multiple functions, and/or multiple Expanders
    // we will need a VesselControlCommon::VesselIOExpander class and we will instead write here something like:
    //      VesselIOExpander::Read( VesselDigitalInputFunction::ExternalPowerRedundancyOK, isActive );
    // For now, we only have one input, and one hard-coded function assigned to that input.
    // We can get away with just implementing something here instead of a mostly empty class with a yet-to-be decided interface.
    // The input is active when power redundancy is present, so the alarm is present when the input is inactive (i.e. Off)
    static_assert( SystemConstraints::MaximumVesselIOExpanders == 1 );
    const auto* pexpander = SystemModelManager::Instance().SystemModel().VesselIOExpanders().ItemIfExists( 0 );
    isActive = ( pexpander != nullptr ) && pexpander->DigitalInputIsActive().Equals( HJTypes::Discrete::Off );

    return false;
}

static bool AlarmBatteryControllerCommsIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static ElectricalSystemCycler cycler;

    constexpr RemoteErrorID errors[] =
    {
        RemoteErrorID::LostBatterySystemController,
    };

    bool isPresent = false;
    const bool moreToDo = NotificationDataUtilities::RemoteNotificationIsPresent( AVX3::RemoteNotificationController::LocalNodeErrorList(),
                                                                                  errors, cycler, isPresent, subCode );

    if ( auto* ptimer = RemoteNotificationDelayTimers::AlarmBatteryControllerCommsDelay( cycler.Scope() );
         ptimer != nullptr )
    {
        if ( isPresent )
        {
            ptimer->StartIfNotAlreadyRunning( ElectricalSystemFunctionalityDelay );
        }
        else
        {
            ptimer->Stop();
        }
        isActive = ptimer->IsExpired();
    }

    return moreToDo;
}

static bool AlarmElectricalControlSystemCommsIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static ElectricalSystemCycler cycler;

    constexpr RemoteErrorID errors[] =
    {
        RemoteErrorID::LostElectricControlSystem,
    };

    bool isPresent = false;
    const bool moreToDo = NotificationDataUtilities::RemoteNotificationIsPresent( AVX3::RemoteNotificationController::LocalNodeErrorList(),
                                                                                  errors, cycler, isPresent, subCode );

    if ( auto* ptimer = RemoteNotificationDelayTimers::AlarmElectricalControlSystemCommsDelay( cycler.Scope() );
         ptimer != nullptr )
    {
        if ( isPresent )
        {
            ptimer->StartIfNotAlreadyRunning( ElectricalSystemFunctionalityDelay );
        }
        else
        {
            ptimer->Stop();
        }
        isActive = ptimer->IsExpired();
    }

    return moreToDo;
}

static bool AlarmLostElectricalSystemInterfaceIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static ElectricalSystemCycler cycler;

    constexpr RemoteErrorID errors[] =
    {
        RemoteErrorID::LostElectricalSystemInterfaceFunctionality,
    };

    bool isPresent = false;
    const bool moreToDo = NotificationDataUtilities::RemoteNotificationIsPresent( AVX3::RemoteNotificationController::LocalNodeErrorList(),
                                                                                  errors, cycler, isPresent, subCode );

    if ( auto* ptimer = RemoteNotificationDelayTimers::AlarmLostElectricalSystemInterfaceDelay( cycler.Scope() );
         ptimer != nullptr )
    {
        if ( isPresent )
        {
            ptimer->StartIfNotAlreadyRunning( ElectricalSystemFunctionalityDelay );
        }
        else
        {
            ptimer->Stop();
        }
        isActive = ptimer->IsExpired();
    }

    return moreToDo;
}

static bool AlarmLostElectricalSystemInterfaceRedundancyIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static ElectricalSystemCycler cycler;

    constexpr RemoteErrorID errors[] =
    {
        RemoteErrorID::LostElectricalSystemInterfaceRedundancy,
    };

    bool isPresent = false;
    const bool moreToDo = NotificationDataUtilities::RemoteNotificationIsPresent( AVX3::RemoteNotificationController::LocalNodeErrorList(),
                                                                                  errors, cycler, isPresent, subCode );

    if ( auto* ptimer = RemoteNotificationDelayTimers::AlarmLostElectricalSystemInterfaceRedundancyDelay( cycler.Scope() );
         ptimer != nullptr )
    {
        if ( isPresent )
        {
            ptimer->StartIfNotAlreadyRunning( ElectricalSystemRedundancyDelay );
        }
        else
        {
            ptimer->Stop();
        }
        isActive = ptimer->IsExpired();
    }

    return moreToDo;
}

static bool AlarmBatteryControllerRedundancyIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static ElectricalSystemCycler cycler;

    constexpr RemoteErrorID errors[] =
    {
        RemoteErrorID::LostBatterySystemControllerRedundancy,
    };

    bool isPresent = false;

    const bool moreToDo = NotificationDataUtilities::RemoteNotificationIsPresent( AVX3::RemoteNotificationController::LocalNodeErrorList(),
                                                                                  errors, cycler, isPresent, subCode );

    if ( auto* ptimer = RemoteNotificationDelayTimers::AlarmBatteryControllerRedundancyDelay( cycler.Scope() );
         ptimer != nullptr )
    {
        if ( isPresent )
        {
            ptimer->StartIfNotAlreadyRunning( ElectricalSystemRedundancyDelay );
        }
        else
        {
            ptimer->Stop();
        }
        isActive = ptimer->IsExpired();
    }

    return moreToDo;
}

static bool AlarmElectricalControlSystemRedundancyIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    static ElectricalSystemCycler cycler;

    constexpr RemoteErrorID errors[] =
    {
        RemoteErrorID::LostElectricControlSystemRedundancy,
    };

    bool isPresent = false;
    const bool moreToDo = NotificationDataUtilities::RemoteNotificationIsPresent( AVX3::RemoteNotificationController::LocalNodeErrorList(),
                                                                                  errors, cycler, isPresent, subCode );

    if ( auto* ptimer = RemoteNotificationDelayTimers::AlarmElectricalControlSystemRedundancyDelay( cycler.Scope() );
         ptimer != nullptr )
    {
        if ( isPresent )
        {
            ptimer->StartIfNotAlreadyRunning( ElectricalSystemRedundancyDelay );
        }
        else
        {
            ptimer->Stop();
        }
        isActive = ptimer->IsExpired();
    }

    return moreToDo;
}

static bool AlarmExternalElectricAndHybridInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCode, bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static uint32_t operatorHMIIndex = 0;

    isActive = false;
    subCode = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    OperatorHMICheck check = RemoteSourceTracker::ExternalElectricAndHybridInputIsDysfunctional( operatorHMIIndex );

    if ( check.HasChecked() )
    {
        isActive = check.Result();
        subCode = NotificationSubCode::CreateKey( check.AreaIndex,
                                                  check.ControlStationIndex,
                                                  check.OperatingPositionIndex,
                                                  HJTypes::ControlSetType::None,
                                                  HJTypes::ControlSetIndex::None );
    }

    return check.MoreToCheck();
}
