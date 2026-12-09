/// Local Control specific notification controlling.
///

// Includes
#include "LocalNotificationController.h"
#include "LCULocalControlParameters.h"
#include "LCULocalControlModelManager.h"
#include "LCULocalControl.h"
#include "NotificationDataUtilities.h"
#include "ErrorSubCode.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using namespace AVX3::NotificationDataUtilities;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;

using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

// Constant Data
// Forward declaring these functions so that they can remain static AND define the map first for better readability.
static bool AlarmPropulsionSystemPowerFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                      bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmControlSystemPowerFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
// NOTE that for this one, "System" effectively means the Propulsion-Line System
static bool AlarmSystemRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetSteeringControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetReverseControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                 bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupInputSomeLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupInputAllLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBackupActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftRPMSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetFreewheelingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetShaftNotRotatingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmThrottleControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilPressureLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmHydraulicOilPressureHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilPressureCriticalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                      bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmBearingOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmJetControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetSteeringFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJetReverseFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmLocalOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalNavigationInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalAlarmSilenceInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalDisplayControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmInterlocksOverriddenIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnGearShiftInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmSystemConstraintsExceededIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmEngineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnPropulsionLineNetworkErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnShaftBrakeActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnShaftBrakeInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeEngagedFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeFollowupFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeFailureIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmShaftBrakeOutputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                 bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineFeedbackIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineControlCommsIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineInterfaceFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                         bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterExternalThrottleDemandTooLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterExternalThrottleDemandTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterPumpClutchActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                      bool& isAckRequired, bool& hasRetriggered );
static bool AlarmJETfighterGearboxRatioControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnJETfighterExternalFaultInputIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionLineExtendedIOIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool WarnDPxActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

static bool AlarmDPxDeniedEmergencyDisengageIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                      bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedEngineLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedGearboxNotInDriveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedNoGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedNoEngineControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedNoJetControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmDPxDeniedInvalidDemandIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmNoDPxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                        bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

const NotificationMapItem LocalNotificationController::_PrimaryNotificationMap[] =
{
    { NotificationID::AlarmHydraulicOilLevelLow,        AlarmHydraulicOilLevelLowIsPresent,         NotificationLevel::Alarm, false },
    { NotificationID::AlarmHydraulicSensorLost,         AlarmHydraulicOilSensorLostIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetFreewheeling,             AlarmJetFreewheelingIsPresent,              NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetShaftNotRotating,         AlarmJetShaftNotRotatingIsPresent,          NotificationLevel::Alarm, false },
    // If the Bearing Oil Temperature is too high, or the level too low, it is possible to seize the bearing
    // which may result in shearing of the drive-shaft,
    // which then acts like a drill and puts a hole in the bottom of the boat.
    // This Alarm therefore belongs on the Primary Map while the Hydraulic Temp High Alarm does not.
    { NotificationID::AlarmBearingOilLevelLow,          AlarmBearingOilLevelLowIsPresent,           NotificationLevel::Alarm, false },
    { NotificationID::AlarmBearingOilTempHigh,          AlarmBearingOilTempHighIsPresent,           NotificationLevel::Alarm, false },
    { NotificationID::AlarmBearingOilSensorLost,        AlarmBearingOilSensorLostIsPresent,         NotificationLevel::Alarm, false },
    { NotificationID::AlarmInterlocksOverridden,        AlarmInterlocksOverriddenIsPresent,         NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupActivated,             AlarmBackupActivatedIsPresent,              NotificationLevel::Alarm, false },
    { NotificationID::WarnGearShiftInhibited,           WarnGearShiftInhibitedIsPresent,            NotificationLevel::Warning, true },
    { NotificationID::WarnShaftBrakeActivated,          WarnShaftBrakeActivatedIsPresent,           NotificationLevel::Warning, false },
    { NotificationID::WarnShaftBrakeInhibited,          WarnShaftBrakeInhibitedIsPresent,           NotificationLevel::Warning, false },
    { NotificationID::AlarmShaftBrakeEngagedFault,      AlarmShaftBrakeEngagedFaultIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmShaftBrakeFollowupFault,     AlarmShaftBrakeFollowupFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmShaftBrakeFailure,           AlarmShaftBrakeFailureIsPresent,            NotificationLevel::Alarm, false },
    { NotificationID::AlarmShaftBrakeOutputFault,       AlarmShaftBrakeOutputFaultIsPresent,        NotificationLevel::Alarm, false },
    { NotificationID::WarnDPxActivated,                 WarnDPxActivatedIsPresent,                  NotificationLevel::Warning, false },
    // TooManyNotifications is not included in this structure, that is handled by the Notification Controller itself.
};
const uint_fast8_t LocalNotificationController::_PrimaryNotificationMapCount = NUM_ELEMS( _PrimaryNotificationMap );

const NotificationMapItem LocalNotificationController::_SecondaryNotificationMap[] =
{
    { NotificationID::AlarmControlSystemPowerFault,     AlarmControlSystemPowerFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmHydraulicOilTempHigh,        AlarmHydraulicOilTempHighIsPresent,         NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetSteeringControlFault,     AlarmJetSteeringControlFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetReverseControlFault,      AlarmJetReverseControlFaultIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupOnOffInputFault,       AlarmBackupOnOffInputFaultIsPresent,        NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupThrottleInputFault,    AlarmBackupThrottleInputFaultIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupGearboxInputFault,     AlarmBackupGearboxInputFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupSteeringInputFault,    AlarmBackupSteeringInputFaultIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupReverseInputFault,     AlarmBackupReverseInputFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupInputSomeLost,         AlarmBackupInputSomeLostIsPresent,          NotificationLevel::Alarm, false },
    { NotificationID::AlarmBackupInputAllLost,          AlarmBackupInputAllLostIsPresent,           NotificationLevel::Alarm, false },
    { NotificationID::AlarmShaftRPMSensorLost,          AlarmShaftRPMSensorLostIsPresent,           NotificationLevel::Alarm, false },
    { NotificationID::AlarmThrottleControl,             AlarmThrottleControlIsPresent,              NotificationLevel::Alarm, false },
    { NotificationID::AlarmHydraulicOilPressureLow,     AlarmHydraulicOilPressureLowIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmHydraulicOilPressureHigh,    AlarmHydraulicOilPressureHighIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::AlarmBearingOilPressureCritical,  AlarmBearingOilPressureCriticalIsPresent,   NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetControlLost,              AlarmJetControlLostIsPresent,               NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetSteeringFeedbackFault,    AlarmJetSteeringFeedbackFaultIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::AlarmJetReverseFeedbackFault,     AlarmJetReverseFeedbackFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmPropulsionBindingError,      AlarmPropulsionBindingErrorIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmGearboxControl,              AlarmGearboxControlIsPresent,               NotificationLevel::Alarm, false },
    // NOTE that for this one, "System" effectively means the Propulsion-Line System
    { NotificationID::AlarmSystemRedundancyLost,        AlarmSystemRedundancyLostIsPresent,         NotificationLevel::Alarm, false },

    { NotificationID::AlarmLocalOnOffInputFault,        AlarmLocalOnOffInputFaultIsPresent,         NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalThrottleInputFault,     AlarmLocalThrottleInputFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalGearboxInputFault,      AlarmLocalGearboxInputFaultIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalSteeringInputFault,     AlarmLocalSteeringInputFaultIsPresent,      NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalReverseInputFault,      AlarmLocalReverseInputFaultIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalNavigationInputFault,   AlarmLocalNavigationInputFaultIsPresent,    NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalAlarmSilenceInputFault, AlarmLocalAlarmSilenceInputFaultIsPresent,  NotificationLevel::Alarm, false },
    { NotificationID::AlarmLocalDisplayControlFault,    AlarmLocalDisplayControlFaultIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::AlarmSystemConstraintsExceeded,   AlarmSystemConstraintsExceededIsPresent,    NotificationLevel::Alarm, false },
    { NotificationID::AlarmEngineLocalControlActive,    AlarmEngineLocalControlActiveIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::WarnPropulsionLineNetworkError,   WarnPropulsionLineNetworkErrorIsPresent,    NotificationLevel::Warning, false },
    { NotificationID::AlarmElectricMachineLocalControlActive, AlarmElectricMachineLocalControlActiveIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmElectricMachineFeedback,     AlarmElectricMachineFeedbackIsPresent,      NotificationLevel::Alarm, false },
    // We don't need the Propulsion vs Hybrid Unavailable distinction here, as the local variant of the text of the Alarms is identical.
    // So just raise the Propulsion Unavailable version of these Alarms, based on either Error.
    { NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable,    AlarmElectricMachineControlCommsIsPresent,   NotificationLevel::Alarm, false },
    { NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable,  AlarmElectricMachineInterfaceFaultIsPresent, NotificationLevel::Alarm, false },

    { NotificationID::AlarmJETfighterExternalThrottleDemandTooLow,  AlarmJETfighterExternalThrottleDemandTooLowIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmJETfighterExternalThrottleDemandTooHigh, AlarmJETfighterExternalThrottleDemandTooHighIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmJETfighterPumpClutchActive,  AlarmJETfighterPumpClutchActiveIsPresent,   NotificationLevel::Alarm, false },
    { NotificationID::AlarmJETfighterGearboxRatioControlFault, AlarmJETfighterGearboxRatioControlFaultIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::WarnJETfighterExternalFaultInput, WarnJETfighterExternalFaultInputIsPresent,  NotificationLevel::Warning, false },
    { NotificationID::AlarmPropulsionLineExtendedIOFault, AlarmPropulsionLineExtendedIOIsPresent,   NotificationLevel::Alarm, false },
    // NOTE that LCU doesn't bother with the 'ConfirmDPxDeniedBy...' Notifications as they are NotificationLevel::Confirmation
    // And Local Display doesn't get out of bed for anything less than a Warning...
    { NotificationID::AlarmDPxDeniedEmergencyDisengage, AlarmDPxDeniedEmergencyDisengageIsPresent,  NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedEngineLocal,        AlarmDPxDeniedEngineLocalIsPresent,         NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedGearboxNotInDrive,  AlarmDPxDeniedGearboxNotInDriveIsPresent,   NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedNoGearboxControl,   AlarmDPxDeniedNoGearboxControlIsPresent,    NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedNoEngineControl,    AlarmDPxDeniedNoEngineControlIsPresent,     NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedNoJetControl,       AlarmDPxDeniedNoJetControlIsPresent,        NotificationLevel::Alarm, false },
    { NotificationID::AlarmDPxDeniedInvalidDemand,      AlarmDPxDeniedInvalidDemandIsPresent,       NotificationLevel::Alarm, false },
    { NotificationID::AlarmNoDPxControl,                AlarmNoDPxControlIsPresent,                 NotificationLevel::Alarm, false },
    // TooManyNotifications is not included in this structure, that is handled by the Notification Controller itself.
};
const uint_fast8_t LocalNotificationController::_SecondaryNotificationMapCount = NUM_ELEMS( _SecondaryNotificationMap );


// Local Functions
namespace
{
    /// Generic 'Check for Errors' function that cycles through the System Model until it finds
    /// THIS Propulsion-Line, and then checks for specified Propulsion-Line AND/OR Backup Errors.
    /// Returns true if it detects an Error present.
    bool CheckForErrors( Collections::Span<PropulsionLineErrorID*> plineErrors, Collections::Span<BackupErrorID*> backupErrors )
    {
        SystemModel& systemModel = LCULocalControlModelManager::Instance().SystemModel();
        if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
             ppropulsionLine != nullptr )
        {
            return NotificationDataUtilities::CheckForAllPropulsionLineAndBackupErrors( *ppropulsionLine, plineErrors, backupErrors );
        }

        // No Local Propulsion Line
        return false;
    }

    bool CheckForPropulsionLineErrors( Collections::Span<PropulsionLineErrorID*> plineErrors )
    {
        SystemModel& systemModel = LCULocalControlModelManager::Instance().SystemModel();
        if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
             ppropulsionLine != nullptr )
        {
            return NotificationDataUtilities::CheckForPropulsionLineErrors( *ppropulsionLine, plineErrors );
        }

        // No Local Propulsion Line
        return false;
    }

    bool CheckForPropulsionLineErrors( Collections::Span<PropulsionLineErrorID*> plineErrors, uint_fast8_t subCode )
    {
        SystemModel& systemModel = LCULocalControlModelManager::Instance().SystemModel();
        if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
             ppropulsionLine != nullptr )
        {
            if ( auto* perrorController = ppropulsionLine->PropulsionErrorController();
                 perrorController != nullptr )
            {
                const auto& errorList = perrorController->PropulsionLineErrorList().Value();
                for ( uint_fast8_t i = 0; i < errorList.Count(); i++ )
                {
                    if ( const auto* perror = errorList.Item( i );
                         perror != nullptr )
                    {
                        for ( auto errorID : plineErrors )
                        {
                            if ( ( perror->ID == static_cast<uint8_t>( errorID ) ) &&
                                 ( perror->SubCode == subCode ) )
                            {
                                return true;
                            }
                        }
                    }
                }
            }
        }
        // No Local Propulsion Line OR no Error Controller
        return false;
    }

    bool CheckForBackupErrors( Collections::Span<BackupErrorID*> backupErrors )
    {
        SystemModel& systemModel = LCULocalControlModelManager::Instance().SystemModel();
        if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
             ppropulsionLine != nullptr )
        {
            return NotificationDataUtilities::CheckForBackupErrors( *ppropulsionLine, backupErrors );
        }

        // No Local Propulsion Line
        return false;
    }


    /// A class for cycling over the DPIs when looking for Notifications.
    /// It would be nice to only cycle over the number of DPs on THIS P-Line - but the LCU doesn't know that... yet...
    ///
    class LocalDPICycler
    {
    public:
        LocalDPICycler() = default;

        HJTypes::DirectPropulsionControlPriority Value() const { return _dpPriority; }

        bool Next()
        {
            _dpPriority = (HJTypes::DirectPropulsionControlPriority)( (uint_fast8_t)_dpPriority + 1 );
            bool moreToDo = ( _dpPriority != HJTypes::DirectPropulsionControlPriority::None );
            if ( !moreToDo )
            {
                _dpPriority = HJTypes::DirectPropulsionControlPriority::One;
}
            return moreToDo;
        }

        Notification::SubCodeKeyType NotificationSubCode() const
        {
            return NotificationSubCode::CreateKey( Context::PropulsionLineLocation(), _dpPriority );
        }

        uint_fast8_t ErrorSubCode() const
        {
            return AVX3::ErrorSubCode( Context::PropulsionLineLocation(), _dpPriority ).Value;
        }

    private:
        HJTypes::DirectPropulsionControlPriority _dpPriority = HJTypes::DirectPropulsionControlPriority::One;
    };
}

static bool AlarmControlSystemPowerFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    // Alarm will only trigger if it has been active for 30 seconds or more (for rationale see http://hamctl/trac/ticket/5098).
    static Timing::ExpiryTimer delayTimer;
    static const uint32_t controlSystemPowerFaultTimeout = 30000;

    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ExternalPower };

    if ( CheckForPropulsionLineErrors( plineErrors ) )
    {
        // The condition has just become present, start the delay timer
        delayTimer.StartIfNotAlreadyRunning( controlSystemPowerFaultTimeout );

        // The alarm is active once the condition has been present for at least as long as the delay
        isActive = delayTimer.IsExpired();
    }
    else
    {
        // The condition is no longer present, stop the timer
        delayTimer.Stop();
    }

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmHydraulicOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::HydraulicOilLevelLow };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmHydraulicOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::HydraulicOilTemperatureHigh };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmHydraulicOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] =
    {
        PropulsionLineErrorID::HydraulicOilLevelSensor,
        PropulsionLineErrorID::HydraulicOilTemperatureSensor,
        PropulsionLineErrorID::HydraulicOilPressureSensor
    };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJetSteeringControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JetSteeringPosition };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJetReverseControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JetReverseDuctPosition };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                 bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::OnOffInput };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::ThrottleInput };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::GearboxInput };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::SteeringInput };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::ReverseInput };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupInputSomeLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::MissingSomeBackup };
    BackupErrorID backupErrorsThatSupersede[] = { BackupErrorID::MissingAllBackup };

    isActive = CheckForBackupErrors( backupErrors );
    isSuperseded = isActive && CheckForBackupErrors( backupErrorsThatSupersede );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupInputAllLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::MissingAllBackup };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the BackupActivated Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
                                        {
                                            return propulsionLine.Mode().Equals( PropulsionLineMode::Backup );
                                        } );
    // Auto-ack if PropulsionLine no longer in Backup
    isAckRequired = isActive;

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool WarnDPxActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isAckRequired = false;
    isSuperseded = false;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
                                        {
                                            return propulsionLine.Mode().Equals( PropulsionLineMode::Direct ) &&
                                                   propulsionLine.DirectPropulsionInControlPriority().Equals( dpCycle.Value() );
                                        } );

    return dpCycle.Next();
}

static bool AlarmShaftRPMSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LostShaftRPM };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}
static bool AlarmJetFreewheelingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JetShaftFreewheeling };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJetShaftNotRotatingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ShaftNotRotating };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmThrottleControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ThrottleControl };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

bool AlarmHydraulicOilPressureLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                            bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::HydraulicOilPressureLow };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

bool AlarmHydraulicOilPressureHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::HydraulicOilPressureHigh };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

bool AlarmBearingOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::BearingOilLevelLow };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

bool AlarmBearingOilTempHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::BearingOilTemperatureHigh };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

bool AlarmBearingOilPressureCriticalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::BearingOilPressureCritical };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

bool AlarmBearingOilSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                         bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] =
    {
        PropulsionLineErrorID::BearingOilLevelSensor,
        PropulsionLineErrorID::BearingOilTemperatureSensor,
        PropulsionLineErrorID::BearingOilPressureSensor
    };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJetControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LostJetFunctionality };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJetSteeringFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JetSteeringFeedback };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJetReverseFeedbackFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JetReverseDuctFeedback };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmPropulsionBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] =
    {
        PropulsionLineErrorID::ForeignNodes,
        PropulsionLineErrorID::MissingNodes,
        PropulsionLineErrorID::NodeRecord
    };
    BackupErrorID backupErrors[] = { BackupErrorID::ForeignNodes };

    isActive = CheckForErrors( plineErrors, backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::GearboxControl };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmBackupInputAllLost( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LostBackupControlFunctionality };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}


// NOTE that for this one, "System" effectively means the Propulsion-Line System
static bool AlarmSystemRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static Timing::ExpiryTimer expiryTimer;

    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] =
    {
        PropulsionLineErrorID::SourceRedundancy,
        PropulsionLineErrorID::LeaderRedundancy,
        PropulsionLineErrorID::PowerRedundancy,
        PropulsionLineErrorID::ThrottleActuatorRedundancy,
        PropulsionLineErrorID::SolenoidControlRedundancy,
    };
    BackupErrorID backupErrors[] = { BackupErrorID::SourceRedundancy };

    bool isPresent = CheckForErrors( plineErrors, backupErrors );
    if ( isPresent )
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
        // Leave 'isActive' as false
    }

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalOnOffInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalThrottleInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalThrottleInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalGearboxInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalGearboxInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalSteeringInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalSteeringInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalReverseInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalReverseInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalNavigationInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalNavigationInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalAlarmSilenceInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalAlarmSilenceInput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalDisplayControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalDisplayControl };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}


bool AlarmInterlocksOverriddenIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                         bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the InterlocksOverridden Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        return propulsionLine.InterlocksOverridden().Value( false );
    } );
    // Auto-ack if Interlocks no longer overridden
    isAckRequired = isActive;

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool WarnGearShiftInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        return propulsionLine.ControlGearShiftInhibited().Value( false );
    } );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmSystemConstraintsExceededIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::SystemConstraintsExceeded };
    BackupErrorID backupErrors[] = { BackupErrorID::SystemConstraintsExceeded };

    isActive = CheckForErrors( plineErrors, backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmEngineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the EngineLocalControlActive Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        const auto* pengine = propulsionLine.Engine();
        return ( pengine != nullptr ) && pengine->InLocal().Equals( true );
    } );
    // Auto-ack if engine is no longer in local
    isAckRequired = isActive;

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool WarnPropulsionLineNetworkErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::NetworkIntegrity };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmElectricMachineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    isSuperseded = false;
    // Normally all Alarms will have isAckRequired default to true, however the ElectricMachineLocalControlActive Alarm must auto-Acknowledge
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        return propulsionLine.ElectricMachineInLocal().Equals( true );
    } );
    // Auto-ack if electric machine is no longer in local
    isAckRequired = isActive;

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool WarnShaftBrakeActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        return ( propulsionLine.ShaftBrakeStatus().Equals( HamJet::Types::HJTypes::ShaftBrakeStatus::Active ) &&
            ( LCULocalControlParameters::ShaftBrakeConfiguration() == HamJet::Types::HJTypes::ShaftBrakeConfiguration::Manual ) );
    } );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}


static bool WarnShaftBrakeInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    subCodeKey = NotificationDataUtilities::LocalPropulsionLineSubcodeKey();
    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        return propulsionLine.ShaftBrakeStatus().Equals( HamJet::Types::HJTypes::ShaftBrakeStatus::Inhibited );
    } );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmShaftBrakeEngagedFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ShaftBrakeEngaged };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    return false;
}


static bool AlarmShaftBrakeFollowupFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ShaftBrakeFollowup };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    return false;
}

static bool AlarmShaftBrakeFailureIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ShaftBrakeFailure };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    return false;
}

//PENDING:
static bool AlarmShaftBrakeOutputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ShaftBrakeOutput };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    return false;
}

static bool AlarmElectricMachineFeedbackIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ElectricMachineFeedback };

    // To avoid a race (or rather, to force this Alarm to lose the race), add a delay.
    // This gives the superseding Errors a better chance to suppress all display of this Alarm.
    // http://hamctl/trac/ticket/10056
    static Timing::ExpiryTimer delayTimer;
    // 2 second delay arbitrarily chosen to give a solid head-start to the superseding Errors.
    static const uint32_t DelayTime = 2000;

    if ( CheckForPropulsionLineErrors( plineErrors ) )
    {
        // Start the delay timer if the condition has just become present
        delayTimer.StartIfNotAlreadyRunning( DelayTime );

        // The alarm is active once the condition has been present for at least as long as the delay
        isActive = delayTimer.IsExpired();
    }
    else
    {
        // The condition is no longer present, stop the timer
        delayTimer.Stop();
    }

    // If we don't have comms to the Electric Machine, or the Interface, we won't have Feedback either.
    // No point showing this Alarm too.
    PropulsionLineErrorID errorsThatSupersede[] =
    {
        PropulsionLineErrorID::ElectricMachineControlComms,
        PropulsionLineErrorID::ElectricMachineInterface,
    };

    isSuperseded = isActive && CheckForPropulsionLineErrors( errorsThatSupersede );

    return false;
}

static bool AlarmElectricMachineControlCommsIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] =
    {
        PropulsionLineErrorID::ElectricMachineControlComms,
    };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    return false;
}

static bool AlarmElectricMachineInterfaceFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                         bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] =
    {
        PropulsionLineErrorID::ElectricMachineInterface,
    };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    return false;
}

static bool AlarmJETfighterExternalThrottleDemandTooLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JETFighterExternalThrottleDemandTooLow };
    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJETfighterExternalThrottleDemandTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JETFighterExternalThrottleDemandTooHigh };
    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmJETfighterPumpClutchActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                      bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JETFighterPumpClutchActive };
    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;

}

static bool AlarmJETfighterGearboxRatioControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::HighRatioControlFailure,
                                            PropulsionLineErrorID::UncommandedHighRatioChange };
    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool WarnJETfighterExternalFaultInputIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                       bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::JETFighterExternalFaultInput };
    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmPropulsionLineExtendedIOIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::ExtendedIO };
    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}


// NOTE that LCU doesn't bother with the 'ConfirmDPxDeniedBy...' Notifications as they are NotificationLevel::Confirmation
// And Local Display doesn't get out of bed for anything less than a Warning...

static bool AlarmDPxDeniedEmergencyDisengageIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                      bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedEmergencyDisengage };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmDPxDeniedEngineLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedEngineLocal };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmDPxDeniedGearboxNotInDriveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedGearboxNotInDrive };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmDPxDeniedNoGearboxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedNoGearboxControl };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmDPxDeniedNoEngineControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedNoEngineControl };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmDPxDeniedNoJetControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedNoJetControl };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmDPxDeniedInvalidDemandIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::DPxDeniedInvalidDemand };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}

static bool AlarmNoDPxControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                        bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static LocalDPICycler dpCycle;

    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;
    subCodeKey = dpCycle.NotificationSubCode();

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::NoDPxControl };
    isActive = CheckForPropulsionLineErrors( plineErrors, dpCycle.ErrorSubCode() );

    return dpCycle.Next();
}
