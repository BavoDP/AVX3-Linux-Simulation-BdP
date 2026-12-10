/// Backup specific notification controlling.
///

// Includes
#include "BackupNotificationController.h"
#include "BackupModelManager.h"
#include "PCUBackupControl.h"
#include "NotificationDataUtilities.h"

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
static bool AlarmJetControlLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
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
static bool AlarmShaftRPMSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmPropulsionBindingErrorIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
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
static bool AlarmLocalDisplayControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmLocalInputLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmSystemConstraintsExceededIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                     bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmEngineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );
static bool AlarmElectricMachineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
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

const NotificationMapItem BackupNotificationController::_NotificationMap[] =
{
    { NotificationID::AlarmControlSystemPowerFault,     AlarmControlSystemPowerFaultIsPresent,      NotificationLevel::Alarm },
    // NOTE that for this one, "System" effectively means the Propulsion-Line System
    { NotificationID::AlarmSystemRedundancyLost,        AlarmSystemRedundancyLostIsPresent,         NotificationLevel::Alarm },
    { NotificationID::AlarmHydraulicOilLevelLow,        AlarmHydraulicOilLevelLowIsPresent,         NotificationLevel::Alarm },
    { NotificationID::AlarmHydraulicOilTempHigh,        AlarmHydraulicOilTempHighIsPresent,         NotificationLevel::Alarm },
    { NotificationID::AlarmHydraulicSensorLost,         AlarmHydraulicOilSensorLostIsPresent,       NotificationLevel::Alarm },
    { NotificationID::AlarmJetControlLost,              AlarmJetControlLostIsPresent,               NotificationLevel::Alarm },
    { NotificationID::AlarmJetSteeringControlFault,     AlarmJetSteeringControlFaultIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmJetReverseControlFault,      AlarmJetReverseControlFaultIsPresent,       NotificationLevel::Alarm },
    { NotificationID::AlarmBackupOnOffInputFault,       AlarmBackupOnOffInputFaultIsPresent,        NotificationLevel::Alarm },
    { NotificationID::AlarmBackupThrottleInputFault,    AlarmBackupThrottleInputFaultIsPresent,     NotificationLevel::Alarm },
    { NotificationID::AlarmBackupGearboxInputFault,     AlarmBackupGearboxInputFaultIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmBackupSteeringInputFault,    AlarmBackupSteeringInputFaultIsPresent,     NotificationLevel::Alarm },
    { NotificationID::AlarmBackupReverseInputFault,     AlarmBackupReverseInputFaultIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmBackupInputSomeLost,         AlarmBackupInputSomeLostIsPresent,          NotificationLevel::Alarm },
    { NotificationID::AlarmBackupInputAllLost,          AlarmBackupInputAllLostIsPresent,           NotificationLevel::Alarm },
    { NotificationID::AlarmShaftRPMSensorLost,          AlarmShaftRPMSensorLostIsPresent,           NotificationLevel::Alarm },
    { NotificationID::AlarmPropulsionBindingError,      AlarmPropulsionBindingErrorIsPresent,       NotificationLevel::Alarm },
    { NotificationID::AlarmJetFreewheeling,             AlarmJetFreewheelingIsPresent,              NotificationLevel::Alarm },
    { NotificationID::AlarmJetShaftNotRotating,         AlarmJetShaftNotRotatingIsPresent,          NotificationLevel::Alarm },
    { NotificationID::AlarmThrottleControl,             AlarmThrottleControlIsPresent,              NotificationLevel::Alarm },
    { NotificationID::AlarmHydraulicOilPressureLow,     AlarmHydraulicOilPressureLowIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmHydraulicOilPressureHigh,    AlarmHydraulicOilPressureHighIsPresent,     NotificationLevel::Alarm },
    { NotificationID::AlarmBearingOilLevelLow,          AlarmBearingOilLevelLowIsPresent,           NotificationLevel::Alarm },
    { NotificationID::AlarmBearingOilTempHigh,          AlarmBearingOilTempHighIsPresent,           NotificationLevel::Alarm },
    { NotificationID::AlarmBearingOilPressureCritical,  AlarmBearingOilPressureCriticalIsPresent,   NotificationLevel::Alarm },
    { NotificationID::AlarmBearingOilSensorLost,        AlarmBearingOilSensorLostIsPresent,         NotificationLevel::Alarm },
    { NotificationID::AlarmLocalOnOffInputFault,        AlarmLocalOnOffInputFaultIsPresent,         NotificationLevel::Alarm },
    { NotificationID::AlarmLocalThrottleInputFault,     AlarmLocalThrottleInputFaultIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmLocalGearboxInputFault,      AlarmLocalGearboxInputFaultIsPresent ,      NotificationLevel::Alarm },
    { NotificationID::AlarmLocalSteeringInputFault,     AlarmLocalSteeringInputFaultIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmLocalReverseInputFault,      AlarmLocalReverseInputFaultIsPresent,       NotificationLevel::Alarm },
    { NotificationID::AlarmLocalNavigationInputFault,   AlarmLocalNavigationInputFaultIsPresent,    NotificationLevel::Alarm },
    { NotificationID::AlarmLocalDisplayControlFault,    AlarmLocalDisplayControlFaultIsPresent ,    NotificationLevel::Alarm },
    { NotificationID::AlarmLocalInputLost,              AlarmLocalInputLostIsPresent,               NotificationLevel::Alarm },
    { NotificationID::AlarmSystemConstraintsExceeded,   AlarmSystemConstraintsExceededIsPresent,    NotificationLevel::Alarm },
    { NotificationID::AlarmEngineLocalControlActive,    AlarmEngineLocalControlActiveIsPresent,     NotificationLevel::Alarm },
    { NotificationID::AlarmElectricMachineLocalControlActive, AlarmElectricMachineLocalControlActiveIsPresent, NotificationLevel::Alarm },
    { NotificationID::AlarmShaftBrakeEngagedFault,      AlarmShaftBrakeEngagedFaultIsPresent,       NotificationLevel::Alarm },
    { NotificationID::AlarmShaftBrakeFollowupFault,     AlarmShaftBrakeFollowupFaultIsPresent,      NotificationLevel::Alarm },
    { NotificationID::AlarmShaftBrakeFailure,           AlarmShaftBrakeFailureIsPresent,            NotificationLevel::Alarm },
    { NotificationID::AlarmShaftBrakeOutputFault,       AlarmShaftBrakeOutputFaultIsPresent,        NotificationLevel::Alarm },
    { NotificationID::AlarmElectricMachineFeedback,      AlarmElectricMachineFeedbackIsPresent,       NotificationLevel::Alarm, false },
    // We don't need the Propulsion vs Hybrid Unavailable distinction here, as the "display" of the Alarms is identical:
    { NotificationID::AlarmElectricMachineControlCommsPropulsionUnavailable, AlarmElectricMachineControlCommsIsPresent, NotificationLevel::Alarm, false },
    { NotificationID::AlarmElectricMachineInterfaceFaultPropulsionUnavailable, AlarmElectricMachineInterfaceFaultIsPresent, NotificationLevel::Alarm, false },
    // TooManyNotifications is not included in this structure, that is handled by the Notification Controller itself.
};
const uint_fast8_t BackupNotificationController::_NotificationMapCount = NUM_ELEMS( _NotificationMap );


// Local Functions
namespace
{
    /// Generic 'Check for Errors' function that cycles through the System Model until it finds
    /// THIS Propulsion-Line, and then checks for specified Propulsion-Line AND/OR Backup Errors.
    /// Returns true if it detects an Error present.
    bool CheckForErrors( Collections::Span<PropulsionLineErrorID*> plineErrors, Collections::Span<BackupErrorID*> backupErrors )
    {
        SystemModel& systemModel = BackupModelManager::Instance().SystemModel();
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
        SystemModel& systemModel = BackupModelManager::Instance().SystemModel();
        if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
             ppropulsionLine != nullptr )
        {
            return NotificationDataUtilities::CheckForPropulsionLineErrors( *ppropulsionLine, plineErrors );
        }

        // No Local Propulsion Line
        return false;
    }

    bool CheckForBackupErrors( Collections::Span<BackupErrorID*> backupErrors )
    {
        SystemModel& systemModel = BackupModelManager::Instance().SystemModel();
        if ( const auto* ppropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );
             ppropulsionLine != nullptr )
        {
            return NotificationDataUtilities::CheckForBackupErrors( *ppropulsionLine, backupErrors );
        }

        // No Local Propulsion Line
        return false;
    }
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
    isAckRequired = false;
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

// NOTE that for this one, "System" effectively means the Propulsion-Line System
static bool AlarmSystemRedundancyLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    static Timing::ExpiryTimer expiryTimer;

    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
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
        // The condition has just become present, start the delay timer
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

static bool AlarmHydraulicOilLevelLowIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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

static bool AlarmJetSteeringControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                   bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
    hasRetriggered = false;

    BackupErrorID backupErrors[] = { BackupErrorID::MissingAllBackup };

    isActive = CheckForBackupErrors( backupErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmShaftRPMSensorLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                              bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LostShaftRPM };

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
    isAckRequired = false;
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

static bool AlarmJetFreewheelingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                           bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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
    isAckRequired = false;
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

static bool AlarmLocalOnOffInputFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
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
    subCodeKey = Notification::SubCodeKeyType::Invalid;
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
    subCodeKey = Notification::SubCodeKeyType::Invalid;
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
    subCodeKey = Notification::SubCodeKeyType::Invalid;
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
    subCodeKey = Notification::SubCodeKeyType::Invalid;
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
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalNavigationInput,
    };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalDisplayControlFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalDisplayControl };

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmLocalInputLostIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    isActive = false;
    subCodeKey = Notification::SubCodeKeyType::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    PropulsionLineErrorID plineErrors[] = { PropulsionLineErrorID::LocalInputLost };

    isActive = CheckForPropulsionLineErrors( plineErrors );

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
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        const auto* pengine = propulsionLine.Engine();
        return ( pengine != nullptr ) && pengine->InLocal().Equals( true );
    } );

    // Even if this attempt didn't work, there is no reason to try again.
    return false;
}

static bool AlarmElectricMachineLocalControlActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
{
    subCodeKey = NotificationSubCode::Key::Invalid;
    isSuperseded = false;
    isAckRequired = true;
    hasRetriggered = false;

    isActive = CheckLocalPropulsionLine( []( const PropulsionLine& propulsionLine )
    {
        return propulsionLine.ElectricMachineInLocal().Equals( true );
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

    // Even if this attempt didn't work, there is no reason to try again.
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

    // Even if this attempt didn't work, there is no reason to try again.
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

    // Even if this attempt didn't work, there is no reason to try again.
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

    // Even if this attempt didn't work, there is no reason to try again.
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

    isActive = CheckForPropulsionLineErrors( plineErrors );

    // No point superseding in the Backup Notification Controller: Unlike Remote/Local it doesn't actually matter which Alarm code we raise.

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
