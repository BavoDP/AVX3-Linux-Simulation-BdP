/// GearboxManager.
///
/// Static class for controlling the GearboxSTM.
/// This class exists as we can not make the GearboxSTM and BaseGearboxSTM
/// classes static due to virtual functions.
/// This class creates an instance of a GearboxSTM and provides static
/// functions to control the Gearbox.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJTypes/Types.h"
#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"

#include "OutputMonitorManager.h"
#include "GearboxSTM.h"
#include "JetMechanics.h"
#include "OperatingConditionSTM.h"
#include "PerformanceMonitor.h"


// Defines & Macros

// Types

namespace AVX3
{
    struct GearboxManagerConfigurationData
    {
        bool InputShaftIsCoupledToElectricMachine = false;
    };

    struct GearboxManagerParameterData
    {
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputDisengageLimit;
        HamJet::Types::HJTypes::PercentageUnipolar RemoteDriveIdleThrottleJack;
    };

    class GearboxManager
    {
    public:
        // Output Is Engaged: Discrete::On => Engaged, Off => Disengaged, NotFitted => Skip check
        // Arguments: bool isFullyInGear.
        // Gearbox Functions should only check for Engagement when fully in gear.
        // Other Functions that are re-using the Gearbox Outputs can of course be checked at any time.
        using OutputIsEngagedGetter = HamJet::RTE::Patterns::IFunctor1<HamJet::Types::HJTypes::Discrete, bool>;
        using RPMGetter = HamJet::RTE::Patterns::IFunctor<HamJet::Types::HJTypes::RPM>;

        /// Initialise the Gearbox and its internal State Machine.
        ///
        static void Init( RPMGetter& rpmGetter );

        /// Get whether the Parameters are supported.
        /// Returns a diagnostic string if they are not, nullptr otherwise.
        ///
        static const char* ParametersAreSupported( const GearboxManagerParameterData& parameters,
                                                   const GearboxManagerConfigurationData& configuration );

        /// Handle when the DIO Configuration is updated
        ///
        /// @attribute Handler(DIOConfigurationUpdated, Function)
        ///
        static void HandleDIOConfigurationUpdated();

        /// Check the Backflush Kick Out Timer
        /// Updates every 500ms
        ///
        /// @attribute Handler(CommandTick, 500)
        ///
        static void Tick();

        /// Handle when the GearboxOutput is updated
        ///
        /// @attribute Handler(PowertrainOutputUpdated, Function)
        ///
        static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ElectricMachineFeedbackUpdated, Function)
        ///
        static void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetControlSteeringFeedbackUpdated, Function)
        ///
        static void HandleJetControlSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when the GearboxFeedback is updated (so that we can Synchronise our STM if we're in Standby)
        ///
        /// @attribute Handler(ControlGearboxFeedbackUpdated, Function)
        ///
        static void HandleControlGearboxFeedbackUpdated( HamJet::Models::SystemModels::AVX3::Gearbox& gearbox,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handler function for state machine state changes
        ///
        /// @attribute Handler(GearboxSTMStateChanged, Function)
        ///
        static void HandleStateChanged(BaseGearboxSTM::State previous, BaseGearboxSTM::State current);

        /// Updates the physical gearbox according to the state machine.
        /// Updates every 100 ms and on state machine change.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void UpdateHardware();
        static constexpr uint32_t UpdateHardwareTickPeriod = 100;

        /// Returns the gearbox feedback
        /// Note that even when gearbox feedback is fitted this may not always be the
        /// actual measured gearbox state, as following an unexpected gear shift
        /// the feedback will latch to the demand - see http://hamctl/trac/ticket/8182
        ///
        static HamJet::Types::HJTypes::GearboxState Gear();

        /// Alternatively, the raw Gearbox Feedback is exposed.
        /// This will reflect the actual state of the Feedback pins, depending on what pins are fitted.
        /// If Gearbox Feedback is Simulated, then this will be the Simulated Feedback.
        ///
        /// PENDING: http://hamctl/trac/ticket/8182 involves some outstanding design re-work around whether Gear() should latch
        /// to the achieved demand. Usage of this alternative function should be checked with a principal/senior software engineer
        /// as it may introduce inconsistencies with the existing system design, or impede a future refactor.
        ///
        /// Gear() should still be preferred as the default Gearbox State accessor, with its limitations in mind.
        /// To repeat: THIS FUNCTION SHOULD NOT BE USED WITHOUT PRIOR CONSULTATION WITH A PRINCIPAL/SENIOR SOFTWARE ENGINEER
        ///
        static HamJet::Types::HJTypes::GearboxState RawGearboxFeedback();

        /// The Feedback from the Auxiliary Clutch. Does not (presently) latch in the same way as Gear().
        ///
        /// Will be NotFitted if there is no Auxiliary Clutch fitted,
        /// On represents the Clutch being Engaged,
        /// Off represents the Clutch being Disengaged,
        /// Error represents that the Input Pin used for Feedback is configured but could not be read.
        ///
        static HamJet::Types::HJTypes::Discrete AuxiliaryClutchFeedback() { return _auxiliaryClutch.Feedback; }

        /// The Feedback from the High/Low Ratio Control.
        ///
        /// Will be NotFitted if there is no High/Low Feedback fitted,
        /// On represents the High Ratio being engaged,
        /// Off represents the Low Ratio being engaged,
        /// Error represents that the Input Pin(s) used for Feedback are configured but could not be read, or they conflict.
        ///
        static HamJet::Types::HJTypes::Discrete HighRatioFeedback() { return _highRatioControl.Feedback; }

        /// Returns the maximum throttle that can be safely applied during a shift.
        /// Aligns with CheckThrottleShiftInhibitOk.
        /// If no shift is in progress, or if the gearbox state is unknown, invalid or can't be read,
        /// it will return Percentage::Maximum
        ///
        static LinearThrottle MaximumSafeThrottle();

        /// Returns the maximum jet shaft RPM that can be safely achieved during a shift.
        /// Aligns with CheckThrottleShiftInhibitOk (and therefore MaximumSafeThrottle).
        /// If no shift is in progress, or if the gearbox state is unknown, invalid or can't be read,
        /// it will return RPM::Maximum
        ///
        static JetShaftRPM MaximumSafeRPM();

        /// Check state of all of the Shift Inhibit sources
        ///
        /// @param toState  The gearbox state to shift to.
        ///                 If the State given is Unknown, will be interpreted as a general query.
        ///                 If a known State is given, it will enable additional checks and short-circuits.
        ///                 It may be possible to be inhibited for Unknown but not for a specific state,
        ///                 and vice-versa.
        /// @return     True if shift INHIBITED, false if shift OK.
        ///
        static bool ShiftInhibited( HamJet::Types::HJTypes::GearboxState toState );

        /// Check state of the Shift Inhibit inputs from the gearbox and engine
        ///
        /// @return     Returns false if the gearbox or engine drives their shift
        ///             inhibit line active. True if shift OK.
        ///
        static bool CheckExternalShiftInhibitsOk();

        /// Check Throttle constraints before shifting.
        /// Aligns with MaximumSafeThrottle.
        ///
        /// @return     Returns false if the throttle is too high to shift. True if shift OK.
        ///
        static bool CheckThrottleShiftInhibitOk();

        /// Check the engine and jet shafts are spinning within the engage threshold
        /// Used to allow engaging the clutch at speed for hybrid vessels
        ///
        /// @return     Returns false if the shaft speeds are not matched OR if
        ///             high-speed transitions are not enabled by parameters.
        ///             True if shift OK.
        ///
        static bool CheckShaftSpeedMatchShiftInhibitOk( HamJet::Types::HJTypes::GearboxState toState );

        /// Check state of all of the Shift Inhibit sources for the auxiliary clutch
        ///
        /// @param toState  The clutch state to shift to.
        ///                 If the State given is NotFitted, will be interpreted as a general query.
        ///                 If a known State is given, it will enable additional checks and short-circuits.
        ///                 It may be possible to be inhibited for NotFitted but not for a specific state,
        ///                 and vice-versa.
        /// @return     True if shift INHIBITED, false if shift OK.
        ///
        static bool AuxiliaryShiftInhibited( HamJet::Types::HJTypes::Discrete toState );

        /// Check if the GearboxManager is in Backflush and the Throttle is too high.
        ///
        static bool InBackflushAndThrottleExceeded();

        /// Check if the GearboxManager is in Backflush and has been so for too long.
        ///
        static bool InBackflushAndTimeExceeded();

        static uint32_t ShiftInhibitCount() { return _gearbox.ShiftInhibitCount(); };

        static uint32_t AuxiliaryShiftInhibitCount() { return _auxiliaryClutch.ShiftInhibitCount; };

        /// Is the uncommanded gear change fault present right now?
        /// The fault will set whenever the GearboxSTM is in an "achieved" state
        /// (i.e. Drive / Neutral / Backflush, not engaging/disengaging) and the feedback
        /// doesn't match what is expected in that state.
        /// It will clear as soon as the feedback matches the state again, or the STM changes to an engaging/disengaging state
        ///
        static bool UncommandedGearChangeFaultIsPresent() { return _feedbackDoesntMatchGearboxSTMState; }

        /// Is the uncommanded auxiliary clutch change fault present right now?
        /// The fault will set if the auxiliary clutch state changes unexpectedly, and clear once the demand matches the feedback again
        ///
        static bool UncommandedAuxiliaryClutchChangeFaultIsPresent() { return _auxiliaryClutch.UncommandedChangeFaultIsPresent; }

        /// Is the uncommanded High Ratio change fault present right now?
        /// The fault will set if the feedback state changes unexpectedly, and clear once the demand matches the feedback again
        ///
        static bool UncommandedHighRatioChangeFaultIsPresent() { return _highRatioControl.UncommandedChangeFaultIsPresent; }

        /// Get whether any of the Gearbox or Auxiliary Clutch Outputs have a Fault
        /// Will only detect faults for Gearbox functions that are mapped to output channels
        /// with monitoring (e.g. on PCU/CCU, the Gearbox Drive/Neutral/Backflush outputs).
        ///
        static bool AnyOutputHasFault();

        static bool DriveOutputHasFault();
        static bool NeutralOutputHasFault();
        static bool BackflushOutputHasFault();
        static bool AuxiliaryClutchOutputHasFault();

        static bool GearboxFeedbackHasFault() { return _gearboxFeedbackFault.IsFaulty(); }

        static bool AuxiliaryClutchFeedbackHasFault() { return _auxiliaryClutch.FeedbackFault.IsFaulty(); }

        static bool HighRatioFeedbackHasFault() { return _highRatioControl.FeedbackFault.IsFaulty(); }

        static bool HighRatioControlIsFaulty() { return _highRatioControlFaultIsPresent; }

        static void ForceAuxiliaryClutchContinuousOutput( bool forceContinuous ) { _auxiliaryClutch.ForceContinuousOutput = forceContinuous;  }

        static bool SetJetSetupGearState( HamJet::Types::HJTypes::GearboxState gear );

        // NotFitted means no High/Low Ratio control - (no Outputs to control it)
        // On means High Ratio selected
        // Off means Low Ratio selected
        // Error will not be returned
        static HamJet::Types::HJTypes::Discrete HighRatioSelect() { return _highRatioSelect; }
        static void SetHighRatioSelect( bool selected );
        // NotFitted means no High/Low Ratio control - (no Outputs to control it)
        // On means High Ratio selected and active (i.e. also outputting 'D')
        // Off means Low Ratio selected or High ratio not active (i.e. in 'N' or 'B')
        // Error will not be returned
        static HamJet::Types::HJTypes::Discrete HighRatioOutput() { return _highRatioControl.Output; }

    private:
        /// Private constructor as this is a static class
        GearboxManager() = delete;
        ~GearboxManager() = delete;

        /// Debug output conditional
        static const bool _Debug = false;

        static RPMGetter* _pengineRPMGetter;
        static JetShaftRPM  _jetShaftRPM;
        static JetShaftRPMBipolar _electricMachineRPM;

        /// Synchronise a Standby Gearbox Manager with the Active one
        /// If this is not done, a PCU that starts up after a shift has been achieved,
        /// and the throttles have been raised
        /// will demand the correct gear but will not think that it has been achieved!
        ///
        /// This changes the STM without taking into account any shift inhibits,
        /// therefore this should only be done off Feedback (not Demand or Output!)
        ///
        static void Synchronise( HamJet::Types::HJTypes::GearboxState feedback );

        /// Update the state machine with the current output.
        ///
        static void UpdateStateMachine( HamJet::Types::HJTypes::GearboxState output );

        static void UpdateFeedback();

        static void WriteOutput( HamJet::Types::HJTypes::GearboxState gearboxState, bool isFullyInGear );

        static void UpdateOutputs();

        static void CheckOutputs( HamJet::Types::HJTypes::GearboxState gearboxState, bool isFullyInGear );

        static bool DelayBeforeNeutral();

        static GearboxSTM _gearbox;

        struct SecondaryControl
        {
            SecondaryControl() :
                FeedbackFault( _LeakyBucketIncrement, _LeakyBucketDecrement )
            {
                Reset();
            }

            void Reset()
            {
                ShiftInhibitCount = 0;
                FeedbackFault.Reset();
                Output = HamJet::Types::HJTypes::Discrete::NotFitted;
                Feedback = HamJet::Types::HJTypes::Discrete::NotFitted;
                UncommandedChangeFaultIsPresent = false;
                AchievedOutput = false;
                ForceContinuousOutput = false;
            }

            uint32_t ShiftInhibitCount;
            HamJet::RTE::Utilities::SimpleLeakyBucket FeedbackFault;

            HamJet::Types::HJTypes::Discrete Output;
            HamJet::Types::HJTypes::Discrete Feedback;

            bool UncommandedChangeFaultIsPresent;
            bool AchievedOutput;
            bool ForceContinuousOutput;
        };

        static inline SecondaryControl _auxiliaryClutch;
        static inline SecondaryControl _highRatioControl;
        static inline HamJet::Types::HJTypes::Discrete _highRatioSelect = HamJet::Types::HJTypes::Discrete::NotFitted;
        // NOTE that this Fault requires a Timer for setting and clearing due to the way it is specified.
        // This is different to a Leaky Bucket which may end up flagging the Fault when the feedback is toggling between match / not-match.
        // It sets when "High-ratio demand does not match the High-ratio feedback for "Gear Change Wait Time" seconds".
        // And "Clears when High-ratio demand matches High-ratio feedback for 3 seconds".
        static inline bool _highRatioControlFaultIsPresent = false;
        static inline HamJet::RTE::Timing::ExpiryTimer _highRatioControlFaultTimer;
        static constexpr uint32_t _HighRatioControlFaultHealTime = 3000;

        /// Throttle Demand that should not be exceeded while in Backflush.
        /// See: "Systems\AVX\03 System Design\01 System Requirements\02 Systems Models (SYSML)\Basic Controls.vsd"
        ///     Document: AVX3_R1_ACT_011 'Act Back Flush'
        static constexpr auto _MaxBackflushThrottle = LinearThrottle{ HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageUnipolar>( 60 ) };
        /// Time in ms that should not be exceeded in Backflush.
        /// See: "Systems\AVX\03 System Design\01 System Requirements\02 Systems Models (SYSML)\Basic Controls.vsd"
        ///     Document: AVX3_R1_ACT_011 'Act Back Flush'
        static const uint32_t _BackflushErrorTime = 30000;
        /// Usually the Demand will go to Neutral soon after the Error is raised, but in case it doesn't (such as in the case where the PCU goes
        /// Not Participating or loses its Demand), kick the Gearbox out of Backflush if it's still there 10s after.
        /// http://hamctl/trac/ticket/5467
        static const uint32_t _BackflushKickOutTime = _BackflushErrorTime + 10000;

        static inline HamJet::RTE::Timing::ExpiryTimer _backflushErrorTimer;
        static inline HamJet::RTE::Timing::ExpiryTimer _backflushKickOutTimer;

        static inline HamJet::RTE::Timing::ExpiryTimer _auxiliaryEngageInhibitTimer;

        static inline bool _feedbackDoesntMatchGearboxSTMState = false;

        // Fault after 3.2s, heal after 6.4s
        // The increment & decrement is set so that the fault will be set if
        // it is present more than one time in three on average.
        static_assert( UpdateHardwareTickPeriod == 100, "Incorrect assumption about GearboxManager::UpdateHardware update period!" );
        static constexpr uint32_t _LeakyBucketIncrement = 8;
        static constexpr uint32_t _LeakyBucketDecrement = 4;
        static inline HamJet::RTE::Utilities::SimpleLeakyBucket _gearboxFeedbackFault{ _LeakyBucketIncrement, _LeakyBucketDecrement };

        // In Propulsion-Control-land, we actually don't care much about this "Automatic" Gear malarkey.
        // In this code - Drive is Drive and Neutral is Neutral. *BUT* we need to be able to feed-back the appropriate
        // state to match the Demand (or our Peer's Feedback when we're in Standby) - so just track a flag
        // for being "in an Automatic Mode".
        static inline bool _isInAutomaticMode = false;

        // Timer for delaying a transition from Drive to Neutral or Auto-Neutral
        static inline HamJet::RTE::Timing::ExpiryTimer _autoShaftDisengageDelayTimer;
    };

}
