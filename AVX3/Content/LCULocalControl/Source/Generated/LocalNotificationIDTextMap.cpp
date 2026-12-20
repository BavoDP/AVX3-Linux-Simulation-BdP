/// A Mapping of Local Notification IDs to their respective display texts.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NotificationDatabaseGen/Source/NotificationDatabaseGen.py
/// XML Model:
///     BuildTools/CodeGen/NotificationDatabaseGen/Source/NotificationDatabaseModel.py
/// Generator Command Line:
///     -o Source/Generated/LocalNotificationIDTextMap.cpp -t Templates/LocalNotificationIDTextMap.cpp.tmpl -d ../../Platform/AVX3Types/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/NotificationDatabase.xml
///


#include "LocalNotificationIDTextMap.h"
#include "SummaryNotificationData.h"
//#include "GUI/ListScreen.h"
#include "HJDataUtilities/DataHelpers.h"


using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;
// Constant data
const LocalNotificationIDTextMap::NotificationIDTextMap LocalNotificationIDTextMap::_LocalNotificationIDtoTextMap[] =
{
    // Release 1.1 Notifications:
    { NotificationID::WarnGearShiftInhibited, "Gear Shift Inhibited" },
    { NotificationID::AlarmBackupOnOffInputFault, "Backup Activation Fault" },
    { NotificationID::AlarmBackupThrottleInputFault, "Backup Throttle Control Fault" },
    { NotificationID::AlarmBackupGearboxInputFault, "Backup Gearbox Control Fault" },
    { NotificationID::AlarmBackupSteeringInputFault, "Backup Steering Control Fault" },
    { NotificationID::AlarmBackupReverseInputFault, "Backup Reverse Control Fault" },
    { NotificationID::AlarmBackupInputSomeLost, "No Backup Control" },
    { NotificationID::AlarmBackupInputAllLost, "No Backup Control" },
    { NotificationID::AlarmJetSteeringControlFault, "Jet Steering Fault" },
    { NotificationID::AlarmJetReverseControlFault, "Jet Reverse Fault" },
    { NotificationID::AlarmJetSteeringFeedbackFault, "No Jet Steering Feedback" },
    { NotificationID::AlarmJetReverseFeedbackFault, "No Jet Reverse Feedback" },
    { NotificationID::AlarmThrottleControl, "No Throttle Control" },
    { NotificationID::AlarmGearboxControl, "No Gearbox Control" },
    { NotificationID::AlarmJetControlLost, "No Jet Control" },
    { NotificationID::DEPRECATEDAlarmPropulsionSystemPowerFault, "Internal Power Fault" },
    { NotificationID::AlarmControlSystemPowerFault, "Control System Power Fault" },
    { NotificationID::AlarmHydraulicOilLevelLow, "H.Oil Level Low" },
    { NotificationID::AlarmHydraulicOilTempHigh, "H.Oil Temperature High" },
    { NotificationID::AlarmHydraulicSensorLost, "H.Oil Sensor Lost" },
    { NotificationID::AlarmJetFreewheeling, "Waterjet Freewheeling" },
    { NotificationID::AlarmShaftRPMSensorLost, "Shaft Speed Sensor Fault" },
    { NotificationID::AlarmBackupActivated, "Backup Control Activated" },
    { NotificationID::AlarmSystemBindingError, "System not as Commissioned" },
    { NotificationID::AlarmPropulsionBindingError, "System not as Commissioned" },
    { NotificationID::AlarmSystemRedundancyLost, "Loss of System Redundancy" },
    { NotificationID::AlarmUnknownNotification, "Unknown Notification" },
    { NotificationID::TooManyNotifications, "Too Many Notifications" },
    // Release 1.2 Notifications:
    { NotificationID::AlarmJetShaftNotRotating, "Jet Shaft Not Rotating" },
    // Release 2 Notifications:
    // Release 2.1 Notifications:
    // Release 2.1 Jet Faults Notifications:
    { NotificationID::AlarmHydraulicOilPressureLow, "H.Oil Pressure Low" },
    { NotificationID::AlarmHydraulicOilPressureHigh, "H.Oil Pressure High" },
    { NotificationID::AlarmBearingOilLevelLow, "B.Oil Level Low" },
    { NotificationID::AlarmBearingOilTempHigh, "B.Oil Temperature High" },
    { NotificationID::AlarmBearingOilPressureCritical, "B.Oil Pressure Critical" },
    { NotificationID::AlarmBearingOilSensorLost, "B.Oil Sensor Lost" },
    // Other Release 2.1 Notifications:
    // Acheron Notifications:
    { NotificationID::AlarmLocalOnOffInputFault, "Local Activation Fault" },
    { NotificationID::AlarmLocalThrottleInputFault, "Local Throttle Control Fault" },
    { NotificationID::AlarmLocalGearboxInputFault, "Local Gearbox Control Fault" },
    { NotificationID::AlarmLocalSteeringInputFault, "Local Steering Control Fault" },
    { NotificationID::AlarmLocalReverseInputFault, "Local Reverse Control Fault" },
    { NotificationID::AlarmLocalNavigationInputFault, "Local Button Fault" },
    { NotificationID::AlarmLocalAlarmSilenceInputFault, "Local Alarm Button Fault" },
    { NotificationID::AlarmLocalDisplayControlFault, "Local Display Fault" },
    { NotificationID::AlarmInterlocksOverridden, "Interlocks Override" },
    // Buller Notifications:
    // Clutha Notifications:
    { NotificationID::AlarmSystemConstraintsExceeded, "System Constraint Fault" },
    // Dart Notifications:
    { NotificationID::AlarmEngineLocalControlActive, "Engine Local Control Active" },
    // Edison Notifications:
    { NotificationID::WarnPropulsionLineNetworkError, "Network Errors" },
    { NotificationID::AlarmJETlinkAddressClaimFailure, "JETlink Address Claim Failure" },
    { NotificationID::AlarmJETlinkDemandTimeout, "JETlink Demand Timeout" },
    { NotificationID::AlarmCannotControlHeadingAndVelocity, "Cannot Control Heading/Velocity" },
    // Electrical System Control Notifications:
    // Electrical System Interface Notifications:
    // Electrical System Notifications:
    // Waianakarua Notifications:
    // Waiapu Notifications:
    // Waiaruhe Notifications:
    { NotificationID::AlarmElectricMachineLocalControlActive, "E.M. Local Control Active" },
    // ShaftBrake Notifications:
    { NotificationID::WarnShaftBrakeActivated, "Shaft Brake Activated" },
    { NotificationID::WarnShaftBrakeInhibited, "Shaft Brake Inhibited" },
    { NotificationID::AlarmShaftBrakeEngagedFault, "Shaft Brake Engaged Fault" },
    { NotificationID::AlarmShaftBrakeFollowupFault, "Shaft Brake Followup Fault" },
    { NotificationID::AlarmShaftBrakeFailure, "Shaft Brake Failure" },
    { NotificationID::AlarmShaftBrakeOutputFault, "Shaft Brake Output Fault" },
    // Waiariki Notifications:
    { NotificationID::WarnAutomaticGearboxActivationDenied, "Boost Jet Activation Denied" },
    { NotificationID::WarnGearChangeDenied, "Gear Change Denied" },
    { NotificationID::WarnJETfighterExternalFaultInput, "JETfighter External Fault Input" },
    { NotificationID::AlarmJETfighterExternalThrottleDemandTooLow, "External Throttle Demand Low" },
    { NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh, "External Throttle Demand High" },
    { NotificationID::AlarmJETfighterPumpClutchActive, "JETfighter Pump Clutch Active" },
    { NotificationID::AlarmJETfighterGearboxRatioControlFault, "Gear Ratio Control Fault" },
    { NotificationID::AlarmPropulsionLineExtendedIOFault, "Extended IO Fault" },
    // MORE Waiaruhe Notifications:
    { NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable, "Electric Machine Interface" },
    { NotificationID::AlarmElectricMachineInterfaceFaultHybridUnavailable, "Electric Machine Interface" },
    { NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable, "E.M. Control Comms" },
    { NotificationID::AlarmElectricMachineControlCommsHybridUnavailable, "E.M. Control Comms" },
    // DP Control Notifications:
    { NotificationID::WarnDPxActivated, "DP[I] Control Activated" },
    { NotificationID::AlarmDPxDeniedEmergencyDisengage, "DP[I] Denied: Emergency Disengage" },
    { NotificationID::AlarmDPxDeniedEngineLocal, "DP[I] Denied: Engine Local" },
    { NotificationID::AlarmDPxDeniedGearboxNotInDrive, "DP[I] Denied: Not In Drive" },
    { NotificationID::AlarmDPxDeniedNoGearboxControl, "DP[I] Denied: No Gearbox Control" },
    { NotificationID::AlarmDPxDeniedNoEngineControl, "DP[I] Denied: No Engine Control" },
    { NotificationID::AlarmDPxDeniedNoJetControl, "DP[I] Denied: No Jet Control" },
    { NotificationID::AlarmDPxDeniedInvalidDemand, "DP[I] Denied: Input Out Of Range" },
    { NotificationID::AlarmNoDPxControl, "No DP[I] Control" },
    // EHXGlassBridge Notifications:
    { NotificationID::WarnBowThrusterAvailable, "Unknown Notification" },
    { NotificationID::WarnBowThrusterUnavailable, "Unknown Notification" },
};
const uint_fast8_t LocalNotificationIDTextMap::_LocalNotificationIDtoTextMapCount = NUM_ELEMS( _LocalNotificationIDtoTextMap );
// Data validation (strictly less than to account for the requirement for null terminator):
// This is the maximum length currently available for an Overlay Screen and is set by the length of an internal buffer.
// Alarm strings must also fit on a List Screen (which currently has a longer limit - rightly or wrongly...).
// Release 1.1 Notifications:
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnGearShiftInhibited summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupOnOffInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupThrottleInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupGearboxInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupSteeringInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupReverseInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupInputSomeLost summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupInputAllLost summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetSteeringControlFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetReverseControlFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetSteeringFeedbackFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetReverseFeedbackFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmThrottleControl summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmGearboxControl summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 14 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetControlLost summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "DEPRECATEDAlarmPropulsionSystemPowerFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmControlSystemPowerFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilLevelLow summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilTempHigh summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicSensorLost summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetFreewheeling summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftRPMSensorLost summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBackupActivated summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemBindingError summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionBindingError summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemRedundancyLost summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmUnknownNotification summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "TooManyNotifications summary is too long to fit on Alarm/Warning Overlay Screen" );
// Release 1.2 Notifications:
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJetShaftNotRotating summary is too long to fit on Alarm/Warning Overlay Screen" );
// Release 2 Notifications:
// Release 2.1 Notifications:
// Release 2.1 Jet Faults Notifications:
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilPressureLow summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmHydraulicOilPressureHigh summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilLevelLow summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilTempHigh summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilPressureCritical summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmBearingOilSensorLost summary is too long to fit on Alarm/Warning Overlay Screen" );
// Other Release 2.1 Notifications:
// Acheron Notifications:
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalOnOffInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalThrottleInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalGearboxInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalSteeringInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalReverseInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalNavigationInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalAlarmSilenceInputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmLocalDisplayControlFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmInterlocksOverridden summary is too long to fit on Alarm/Warning Overlay Screen" );
// Buller Notifications:
// Clutha Notifications:
static_assert( 23 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmSystemConstraintsExceeded summary is too long to fit on Alarm/Warning Overlay Screen" );
// Dart Notifications:
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmEngineLocalControlActive summary is too long to fit on Alarm/Warning Overlay Screen" );
// Edison Notifications:
static_assert( 14 < SummaryNotificationData::MaximumSummaryTextLength, "WarnPropulsionLineNetworkError summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETlinkAddressClaimFailure summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETlinkDemandTimeout summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmCannotControlHeadingAndVelocity summary is too long to fit on Alarm/Warning Overlay Screen" );
// Electrical System Control Notifications:
// Electrical System Interface Notifications:
// Electrical System Notifications:
// Waianakarua Notifications:
// Waiapu Notifications:
// Waiaruhe Notifications:
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Local Control Active summary is too long to fit on Alarm/Warning Overlay Screen" );
// ShaftBrake Notifications:
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "WarnShaftBrakeActivated summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 21 < SummaryNotificationData::MaximumSummaryTextLength, "WarnShaftBrakeInhibited summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeEngagedFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeFollowupFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 19 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeFailure summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmShaftBrakeOutputFault summary is too long to fit on Alarm/Warning Overlay Screen" );
// Waiariki Notifications:
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "WarnAutomaticGearboxActivationDenied summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "WarnGearChangeDenied summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "WarnJETfighterExternalFaultInput summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 28 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterExternalThrottleDemandTooLow summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterExternalThrottleDemandTooHigh summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 29 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterPumpClutchActive summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 24 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmJETfighterGearboxRatioControlFault summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 17 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmPropulsionLineExtendedIOFault summary is too long to fit on Alarm/Warning Overlay Screen" );
// MORE Waiaruhe Notifications:
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Interface Fault Propulsion Unavailable summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 26 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Interface Fault Hybrid Unavailable summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control Comms Propulsion Unavailable summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 18 < SummaryNotificationData::MaximumSummaryTextLength, "Alarm Electric Machine Control Comms Hybrid Unavailable summary is too long to fit on Alarm/Warning Overlay Screen" );
// DP Control Notifications:
static_assert( 22 < SummaryNotificationData::MaximumSummaryTextLength, "WarnDPxActivated summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 32 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedEmergencyDisengage summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedEngineLocal summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 25 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedGearboxNotInDrive summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoGearboxControl summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 30 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoEngineControl summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 27 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedNoJetControl summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 31 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmDPxDeniedInvalidDemand summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 15 < SummaryNotificationData::MaximumSummaryTextLength, "AlarmNoDPxControl summary is too long to fit on Alarm/Warning Overlay Screen" );
// EHXGlassBridge Notifications:
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterAvailable summary is too long to fit on Alarm/Warning Overlay Screen" );
static_assert( 20 < SummaryNotificationData::MaximumSummaryTextLength, "WarnBowThrusterUnavailable summary is too long to fit on Alarm/Warning Overlay Screen" );
