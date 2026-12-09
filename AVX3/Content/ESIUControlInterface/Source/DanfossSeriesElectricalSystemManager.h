/// Manages the state of a Danfoss Series/Electric-Only electrical system
///

#pragma once

// Includes
#include <stdint.h>

#include "DanfossElectricalSystemManager.h"
#include "DanfossSeriesHybridOutput.h"
#include "DanfossVesselModeControlSTM.h"
#include "GensetWarmUpRequest.h"

// Types
namespace AVX3
{
    struct ModeControlFaults
    {
    public:
        ModeControlFaults() = default;

        void SetFault( AVX3::DanfossVesselModeControlSTM::CommandResult result, bool value )
        {
            switch ( result )
            {
                case AVX3::DanfossVesselModeControlSTM::CommandResult::ResetCommandNotAccepted:
                    ResetCommandNotAccepted = value;
                    break;
                case AVX3::DanfossVesselModeControlSTM::CommandResult::ResetCommandTimedOut:
                    ResetCommandTimedOut = value;
                    break;
                case AVX3::DanfossVesselModeControlSTM::CommandResult::ModeCommandNotAccepted:
                    ModeCommandNotAccepted = value;
                    break;
                case AVX3::DanfossVesselModeControlSTM::CommandResult::ModeCommandTimedOut:
                    ModeCommandTimedOut = value;
                    break;
                default:
                    // Not a fault tracked here
                    break;
            }
        }

        bool ResetCommandNotAccepted = false;
        bool ResetCommandTimedOut = false;
        bool ModeCommandNotAccepted = false;
        bool ModeCommandTimedOut = false;
        bool ModeChangedUnexpectedly = false;
    };

    enum class NotFullyInModeFlagID
    {
        DCLinkNotOffline,
        NoBatteryStringGroupConnected,
        FaultFreeBatteryStringNotConnected,
        GensetNotRunning,
    };

    using NotFullyInModeFlags = HamJet::RTE::Collections::Flags8<NotFullyInModeFlagID>;

class DanfossSeriesElectricalSystemManager : public DanfossElectricalSystemManager
{
public:
    DanfossSeriesElectricalSystemManager();
    ~DanfossSeriesElectricalSystemManager() = default;

    /// @see ElectricalSystemManager::DCLinkStatus
    /// Note that for Series Hybrid, the DC-Link status register is mandatory
    /// and it being fitted is protected by a NRC check, so this will never
    /// return NotFitted - but it can still return Error if the source is dysfunctional
    ///
    HamJet::Types::HJTypes::OperationalStatus DCLinkStatus() const override;

    /// @see ElectricalSystemManager::HouseLoadStatus
    ///
    HamJet::Types::HJTypes::OperationalStatus HouseLoadStatus() const override;

    /// @see ElectricalSystemManager::GensetEngineStatus
    ///
    HamJet::Types::HJTypes::OperationalStatus GensetEngineStatus() const override;

    /// @see ElectricalSystemManager::GensetInverterStatus
    ///
    HamJet::Types::HJTypes::OperationalStatus GensetInverterStatus() const override;

    /// @see ElectricalSystemManager::SwitchboardAvailability
    ///
    HamJet::Types::HJTypes::Discrete SwitchboardAvailability() const override;

    /// @see ElectricalSystemManager::GensetAvailability
    ///
    HamJet::Types::HJTypes::Discrete GensetAvailability() const override;

    /// @see ElectricalSystemManager::ElectricalSystemPowerMode
    ///
    HamJet::Types::AVX3Types::ElectricalSystemPowerMode ElectricalSystemPowerModeFeedback() const override;

    /// @see ElectricalSystemManager::GensetWarmUpStatus
    ///
    HamJet::Types::HJTypes::Discrete GensetWarmUpStatus() const override;

    /// @see ElectricalSystemManager::ResetRequestHandled
    ///
    void AnyResetRequestHandled() override;

    /// Manually control the electrical system series hybrid outputs
    /// Only obeyed when stopped
    ///
    bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemSeriesHybridOutputParameterPairs& fields,
                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

    /// @see ElectricalSystemManager::IsReadyForShoreCharging
    ///
    bool IsReadyForShoreCharging() const override;

    void HandleGensetWarmUpRequest( const GensetWarmUpRequest& request ) override;
    /// Was a command to this mode not accepted by the electrical system?
    ///
    bool CommandToModeNotAccepted( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const override;

    /// Did a Command to this mode time out?
    ///
    bool CommandToModeTimedOut( HamJet::Types::DanfossECSTypes::SeriesMode mode) const override;

    /// Did reset to this mode not accepted by the electrical system?
    ///
    bool ResetToModeNotAccepted( HamJet::Types::DanfossECSTypes::SeriesMode mode) const override;

    /// Did a reset to this mode time out?
    ///
    bool ResetToModeTimedOut( HamJet::Types::DanfossECSTypes::SeriesMode mode) const override;

    /// Did the mode change unexpectedly to this mode?
    ///
    bool ChangedToModeUnexpectedly( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const override;

    /// Did a Command or Reset fail because the DC-Link failed to go Offline when required?
    ///
    bool DCLinkFailedToGoOffline() const override;

    /// Did a Command or Reset fail because the Energy Storage System failed to connect any Battery String Groups?
    ///
    bool EnergyStorageSystemFailedToConnect() const override;

    /// Did a Command or Reset fail because the Energy Storage System failed to connect all connectable Battery String Groups?
    ///
    bool EnergyStorageSystemFailedToFullyConnect() const override;

    /// Did a Command or Reset fail because the Genset was not running when required?
    ///
    bool GeneratorFailedToStart() const override;

    /// Did the generator start unexpectedly?
    ///
    bool GeneratorStartedUnexpectedly() const override;

    /// Did the generator stop unexpectedly?
    ///
    bool GeneratorStoppedUnexpectedly() const override;

    /// Did the generator start due to a battery fault?
    ///
    bool GeneratorStartedDueToBatteryFault() const override;

    /// Return true if the Battery String referred to by the cycler has SOC at or below
    /// the "dead flat" limit, and the Generator has been started to prevent further discharge
    /// Once true, this will latch until the SOC is above the "flat" limit again
    ///
    bool BatteryStringIsDeadFlatAndGeneratorStarted( const BatteryStringCycler& cycler ) const override;

    /// Return true if the Battery String referred to by the cycler has SOC at or below
    /// the "dead flat" limit, but the Generator has not been started - either because
    /// it failed to start, or because it was already running.
    /// Once true, this will latch until the SOC is above the "flat" limit again
    ///
    bool BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart( const BatteryStringCycler& cycler ) const override;

    /// Return true if the Battery String referred to by the cycler has SOC at or below
    /// the "flat" limit.
    /// Will return false if either of the DeadFlat methods return true.
    ///
    bool BatteryStringIsFlat( const BatteryStringCycler& cycler ) const override;

protected:
    void TickInstance() override;

    void HandleEnteredOperational() override;

    void HandleEnergyStorageSystemReset() override;

private:

    void HandleSTMCommandResult( DanfossVesselModeControlSTM::CommandResult result );

    /// An action has occurred (user action or fault response) which means ECS commanding should be allowed
    /// Will be automatically cleared after a timeout, if necessary
    ///
    void AllowECSCommanding();

    /// Is ECS commanding allowed right now?
    ///
    bool ECSCommandingIsAllowed() const;

    /// Get the "raw" DC-Link Status, without considering the DC-Link blackout grace timer
    HamJet::Types::HJTypes::OperationalStatus InstantaneousDCLinkStatus() const;

    /// Timer for AVX command expiry
    static constexpr uint32_t _CommandExpiryTime = 3000;
    HamJet::RTE::Timing::ExpiryTimer _seriesHybridOutputCommandTimer;

    /// A grace period to wait for valid demands after becoming operational
    /// before forcing Genset Maximum.
    ///
    static constexpr uint32_t _BecameOperationalGraceTime = 3000;
    HamJet::RTE::Timing::ExpiryTimer _becameOperationalGraceTimer;

    HamJet::RTE::Timing::ExpiryTimer _ecsCommandingAllowedTimer;

    /// A grace period to allow Danfoss to automatically bring up a producer, in the event of all producers going Offline,
    /// when the desired mode isn't Off.
    /// During this grace period, the DCLinkStatus will be reported as Pending Offline instead of Offline.
    /// Once this timer expires without any producer coming online, the DCLinkStatus will become Offline.
    ///
    /// PENDING: Parameterise. Currently hard coded. This is quite a long time: Danfoss seem to take a while to report Genset Online.
    /// Even so, the reason we fail to Off is to prevent a surprising sudden re-energisation of the DC-Link without
    /// the user doing a Start. This time still leaves events in the recent memory of the operator.
    static constexpr uint32_t _DCLinkBlackoutGraceTime = 60'000;
    HamJet::RTE::Timing::ExpiryTimer _dcLinkBlackoutGraceTimer;

    HamJet::Types::DanfossECSTypes::Power _lastValidGensetPower;

    static constexpr uint32_t _SeriesModeCount = HamJet::Types::Count<HamJet::Types::DanfossECSTypes::SeriesMode>();
    using ModeControlFaultMap = HamJet::RTE::Collections::EnumMap<HamJet::Types::DanfossECSTypes::SeriesMode, ModeControlFaults, _SeriesModeCount >;
    ModeControlFaultMap _modeControlFaultMap;

    // When a Mode or Reset Command fails (specifically with CommandResult::ResetCommandFailed | ModeCommandFailed ),
    // it's because we didn't achieve FullyInMode within the timeout. Store the reason we didn't achieve FullyInMode
    // so we can report it as an Error.
    NotFullyInModeFlags _commandFailedFaults;

    /// When determining the ElectricalSystemPowerMode, we need to know if a Start is in progress
    /// We could call StartIsInProgress() when determining the feedback, but this can lead to
    /// glitches if ElectricalSystemPowerModeFeedback() is called after the operation has completed
    /// but before the STM has updated its state. So we cache the result in Update() for use in ElectricalSystemPowerModeFeedback()
    ///
    bool _useStartRulesForFeedback;
    bool _gensetWarmUpRequested;

    /// Battery Discharge is not available when either:
    /// - Any Battery String Group is at or below SOClowlow
    /// - The number of connected Battery String Groups drops below the minimum required for DC-Link stability (at risk of blackout).
    /// Once either of these conditions are present while the DC-Link isn't Offline, the Genset goes to "Battery Fault Response" mode:
    /// If the Genset isn't running, it starts, otherwise it remains running.
    /// It cannot be stopped until Battery Discharge is available again, or Off is commanded.
    /// Once these conditions clear, the genset does not stop automatically. It needs to be stopped via either:
    /// - A mode change to a mode that doesn't use the Genset (if this is the current mode, need to leave and re-enter it)
    /// - Waiting for SOCfull (even if the fault was a disconnection, not SOClowlow)
    /// - PENDING: Writing the "Stop Charging" command register to manually stop the Genset
    /// This class tracks and latches these conditions, so we can determine whether the genset is running in this mode.
    ///
    class BatteryFaultResponseMonitor
    {
    public:
        BatteryFaultResponseMonitor() = default;

        struct BatteryFaultResponseConditions
        {
            bool DCLinkIsOffline;
            bool ModeRequiresGenset;
            bool GensetEngineIsOnline;
            bool LowSOC;
            bool FullSOC;
            bool AtRiskOfBlackout;
            bool ShoreChargingPlugIsLocked;
        };

        /// Returns whether the Genset is currently in "Battery Fault Response" mode -
        /// either enforced by us forcing Diesel-Electric, or by Danfoss running the Genset in Electric.
        /// This will occur when the Engine is running, battery discharge was not available at some point
        /// during the current run of the Genset.
        /// The Danfoss fault response mode clears if the mode is changed to a mode where the genset would normally be running,
        /// or the battery reaches full.
        /// Our fault response clears if the battery reaches full, or it is cancelled by the user doing a Reset (so long as the SOC
        /// is above an intermediate limit).
        ///
        bool Update( BatteryFaultResponseConditions conditions )
        {
            // Determine values for _expectGensetDueToLowSOC and _expectGensetDueToBlackoutRisk.
            // These flags describe what emergency genset measures we expect Danfoss to take, based on the current conditions.
            // These flags are:
            // - Cleared when DC-Link is offline (nothing to do)
            // - Cleared when mode requires genset (Danfoss latching behaviour cleared)
            // - Otherwise latched true while genset is running, or set directly when genset is off
            const bool clearExpectGensetFlags = conditions.DCLinkIsOffline || conditions.ModeRequiresGenset;
            const bool latchExpectGensetFlags = conditions.GensetEngineIsOnline;

            if ( clearExpectGensetFlags )
            {
                _expectGensetDueToLowSOC = false;
                _expectGensetDueToBlackoutRisk = false;
            }
            else
            {
                _expectGensetDueToBlackoutRisk = ( latchExpectGensetFlags && _expectGensetDueToBlackoutRisk ) ||
                                                 conditions.AtRiskOfBlackout;
                _expectGensetDueToLowSOC = ( latchExpectGensetFlags && _expectGensetDueToLowSOC ) ||
                                           conditions.LowSOC;
            }

            // Determine value for _forceDieselElectric. This flag controls our low SOC fault response.
            // This flag is:
            // - Cleared when DC-Link is offline, at full SOC, or the shore-charging plug is locked
            // - Set when low SOC (unless in a clearing condition)
            // - Otherwise: can only be set true, never cleared (until a clearing condition)
            // Note that the flag can also be cleared by our owner calling CancelForceDieselElectric() - usually in response to a Reset command.
            const bool clearForceDieselElectric = conditions.DCLinkIsOffline ||
                                                  conditions.FullSOC ||
                                                  conditions.ShoreChargingPlugIsLocked;

            if ( clearForceDieselElectric )
            {
                _forceDieselElectric = false;
            }
            else
            {
                _forceDieselElectric = _forceDieselElectric || conditions.LowSOC;
            }

            return conditions.GensetEngineIsOnline && ( _expectGensetDueToLowSOC || _expectGensetDueToBlackoutRisk || _forceDieselElectric );
        }

        /// The LowSOC condition is currently present, or was present at some point during the current run of the Genset.
        ///
        bool ExpectGensetDueToLowSOC() const { return _expectGensetDueToLowSOC; }

        /// The AtRiskOfBlackout condition is currently present, or was present at some point during the current run of the Genset.
        ///
        bool ExpectGensetDueToBlackoutRisk() const { return _expectGensetDueToBlackoutRisk; }

        /// Are we in a state where we need to force Diesel-Electric due to low SOC.
        /// The force will remain in place until either the DC-Link goes Offline, or we hit fullSOC,
        /// or our owner decides to cancel it (generally in response to a reset).
        ///
        bool ForceDieselElectric() const { return _forceDieselElectric; }

        /// Cancel any AVX-imposed force of Diesel-Electric and return to normal control
        /// We keep the _expectGensetDueToLowSOC and _expectGensetDueToBlackoutRisk flags set until
        /// we see the genset stop to avoid triggering spurious alarms.
        ///
        void CancelForceDieselElectric()
        {
            _forceDieselElectric = false;
        }

    private:
        bool _expectGensetDueToLowSOC = false;
        bool _expectGensetDueToBlackoutRisk = false;
        bool _forceDieselElectric = false;
    };

    BatteryFaultResponseMonitor _batteryMonitor;

    // This is wrapped up in its own class to keep the Genset monitor logic together
    enum class GensetMonitorState
    {
        Unknown = 0,
        GensetOffline,
        GensetOnline,
        GensetOnlineDueToLowSOC,
        GensetOnlineDueToBatteryFault,
        GensetOnlinePendingReason,
        GensetOfflinePendingReason,
        GensetOfflineUnexpectedly,
        GensetOnlineUnexpectedly,
        WaitingForGensetStartDueToLowSOC
    };

    class GensetMonitor
    {
    public:

        void Update( bool engineIsOnline,
                     bool hasReasonToBeOnline,
                     bool hasReasonToBeOffline,
                     bool inElectric,
                     bool lowSOCFlag,
                     bool batteryFaultFlag );
        GensetMonitorState State() const { return _state; }

    private:
        bool _wasOnline{ false };
        bool _wasLowSOC{ false };
        GensetMonitorState _state{ GensetMonitorState::Unknown };

        static constexpr uint32_t _GensetMonitorTimeout = 5'000;
        // PENDING - This should be a parameter really
        static constexpr uint32_t _GensetStartTimeout = 20'000;
        HamJet::RTE::Timing::ExpiryTimer _gensetMonitorTimer;
        HamJet::RTE::Timing::ExpiryTimer _gensetLowSOCStartTimer;
    };

    GensetMonitor _gensetMonitor;

    /// The per-string Battery Low State Of Charge errors are a little tricky, so we use a
    /// simple state machine to track them, and since this depends on Genset state and the Danfoss
    /// SOClowlow flag, that needs to be done here not in the Energy Storage System Manager
    /// The desired behaviour is:
    ///    1. Trigger "Flat" when the battery discharged to SOClowlow
    ///    2. Trigger "Dead Flat and Genset Started" when the battery discharges to SOClowlow, if the
    ///      Genset was started automatically by Danfoss
    ///    3. Trigger "Dead Flat and Genset Already Running or Failed to Start" when the battery discharges
    ///      to SOClowlow, if the Genset was already running, or if it failed to start.
    /// We don't want to report 1 at the same time as 2 and 3. Once reported, we want 2/3 to latch until the
    /// SOC rises above SOClow again, which means we won't re-trigger 1 as the battery increases in SOC from SOClowlow
    ///
    enum class BatteryStringNotificationState
    {
        Ok,
        Flat,
        DeadFlatAndGensetStarted,
        DeadFlatAndGensetAlreadyRunningOrFailedToStart
    };

    class BatteryStringMonitor
    {
    public:
        BatteryStringMonitor() :
            BatteryStringMonitor( UINT8_MAX, UINT8_MAX )
        {
        }

        BatteryStringMonitor( uint8_t stringIndex, uint8_t stringGroupIndex ) :
            _stringIndex( stringIndex ),
            _stringGroupIndex( stringGroupIndex )
        {
        }

        void Update( GensetMonitorState gensetState );
        BatteryStringNotificationState State() const { return _state; }

    private:
        bool IsDeadFlat() const;

        BatteryStringNotificationState _state{ BatteryStringNotificationState::Ok };
        uint8_t _stringIndex;
        uint8_t _stringGroupIndex;
    };
    using BatteryStringMonitorVector = HamJet::RTE::Collections::FixedSizeVector<
        BatteryStringMonitor,
        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStringsPerElectricalSystem>;
    BatteryStringMonitorVector _batteryStringMonitors;
    bool BatteryStringNotificationStateIs( const BatteryStringCycler& cycler, BatteryStringNotificationState state ) const;

    DanfossSeriesHybridOutput _output;

    HamJet::RTE::Patterns::Functor<DanfossSeriesElectricalSystemManager, void, DanfossVesselModeControlSTM::CommandResult> _stmCommandResultHandler;
    HamJet::RTE::Patterns::Function<bool, HamJet::Types::DanfossECSTypes::SeriesMode> _fullyInModeFunctor;
    DanfossVesselModeControlSTM _modeSTM;
    bool _ecsIsOnline;
};

}

