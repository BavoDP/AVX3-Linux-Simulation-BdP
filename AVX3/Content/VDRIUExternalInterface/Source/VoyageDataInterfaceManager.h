/// Manages the Voyage Data Interface
/// Reference document: " AVX3_R1_MISC_033_External Interfaces.xlsx "
///

#pragma once

// Includes
#include "VoyageDataReporter.h"
#include "RecorderNotificationTracker.h"
#include "SystemFaultTracker.h"
#include "SystemFaultTracker.h"

#include "Notification.h"

#include "HamRTime/Utilities/WrapCounter.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Math/Average.h"
#include "HamRTime/Collections/MinQueue.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"

// Defines

// Types

namespace AVX3
{
    class VoyageDataInterfaceManager
    {
    public:
        /// Voyage Data Reporter Types
        using AlarmReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::Alarm, 1>;
        using PropulsionRemoteControlReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::PropulsionRemoteControl,
                                                                   HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using RevolutionsPerMinuteReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::RevolutionsPerMinute,
                                                                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using RudderOrderAngleReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::RudderOrderAngle, 1>;
        using RudderSensorAngleReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::RudderSensorAngle, 1>;
        using TransducerJetBearingOilSwitchTempReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::TransducerJetBearingOilSwitchTemp,
                                                                             HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using TransducerJetBearingOilPT100TempReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::TransducerJetBearingOilPT100Temp,
                                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using TransducerJetHydraulicOilReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::TransducerJetHydraulicOil,
                                                                     HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using TransducerFeedbackReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::TransducerFeedback,
                                                              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using TransducerDemandReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::TransducerDemand,
                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using TimeAndDateReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::TimeAndDate, 1>;
        using ActiveFaultReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::ActiveFault, 1>;
        using JetSensorDataReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::JetSensorData,
                                                         HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using JetSteeringDemandReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::JetSteeringDemand,
                                                             HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using JetSteeringFeedbackReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::JetSteeringFeedback,
                                                               HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using FireFightingReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::FireFighting,
                                                        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using StationMappingReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::StationMapping, 1>;
        using SystemVersionReporter = VoyageDataReporter<HamJet::Protocols::NMEA0183Protocol::SystemVersion, 1>;

        // PENDING: We may need to increase the capacity in the future.
        // PENDING: Add fault handling when queue is full.
        using VoyageDataAlarmQueue = HamJet::RTE::Collections::MinQueue<HamJet::Protocols::NMEA0183Protocol::Alarm, 32>;
        using VoyageDataFaultQueue = HamJet::RTE::Collections::MinQueue<HamJet::Protocols::NMEA0183Protocol::ActiveFault, 64>;

        /// Initialise comms for the manager
        ///
        static void InitComms();

        /// Handle when new Parameters are Loaded
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Produce jobs for the reporters.
        /// This is ticked at the fastest report rate we support = 4Hz.
        ///
        /// @attribute Handler(CommandTick, 250)
        ///
        static void ProduceJobs();

        /// Dispatch pending voyage data from the reporters
        /// This fills out the mailbox (TX buffer) until it is full.
        /// This needs to be polled fast enough to fill up the TX buffer at the fastest baud rate
        /// Example: buffer size = 256 bytes, for NMEA0183 that is 256 * 9 = 2304 bits
        ///          Max baud rate = 230400. To send 2304 bits, 2304/230400 = 0.01 s = 10 ms required.
        ///          This needs to be polled at <= 10 ms.
        /// PENDING: The chance for getting a 100% full TX buffer is very small because a sentence can't be
        ///          stored in parts. AX: Set the period to 10ms and test this!
        ///
        /// @attribute Handler(CommandTick, 10)
        ///
        static void DispatchData();

        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Handle RemotePropulsionDemand source updates. If we are in remote it will map demands
        /// from Remote to the outputs.
        ///
        /// @attribute Handler(RemotePropulsionDemandUpdated, Function)
        ///
        static void HandleRemotePropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Propulsion Control Response change
        ///
        /// @attribute Handler(PropulsionControlResponseUpdated, Function)
        ///
        static void HandlePropulsionControlResponseUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Jet Bearing Oil Sensor change
        ///
        /// @attribute Handler(JetBearingOilSensorsUpdated, Function)
        ///
        static void HandleJetBearingOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Jet Hydraulic Oil Sensor change
        ///
        /// @attribute Handler(JetHydraulicOilSensorsUpdated, Function)
        ///
        static void HandleJetHydraulicOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle propulsion indication feedback updated
        ///
        /// @attribute Handler(IndicationFeedbackUpdated, Function)
        ///
        static void HandleIndicationFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine &propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle propulsion control feedback updated
        ///
        /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
        ///
        static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a change in a timed faulty node
        ///
        /// @attribute Handler(TimedFaultyNodeUpdated, Function)
        ///
        static void HandleTimedFaultyNodeUpdated( const SystemFaultTracker::TimedFaultyNode& node );

        /// Handle an upcoming removal of a timed faulty node
        ///
        /// @attribute Handler(TimedFaultyNodeBeingRemoved, Function)
        ///
        static void HandleTimedFaultyNodeBeingRemoved( const SystemFaultTracker::TimedFaultyNode& node );

        /// Handle a change in a tracked notification
        ///
        /// @attribute Handler(TrackedNotificationUpdated, Function)
        ///
        static void HandleTrackedNotificationUpdated( const RecorderNotificationTracker::TimeTrackedNotification& notification );

        /// Handle an upcoming removal of a tracked notification
        ///
        /// @attribute Handler(TrackedNotificationBeingRemoved, Function)
        ///
        static void HandleTrackedNotificationBeingRemoved( const RecorderNotificationTracker::TimeTrackedNotification& notification );

    private:
        // Private constructor as this is a static class
        VoyageDataInterfaceManager() = delete;
        ~VoyageDataInterfaceManager() = default;

        /// Check if it is time for the reporter to report.
        ///
        static void CheckTimeToReport( IVoyageDataReporter* preporter );

        /// Actively populate voyage data
        static void PopulateFromNodeRecord();
        static void PopulateNextActiveNotification();
        static void PopulateNextActiveFault();
        static void PopulateTime();

        /// Add steering to the correct location
        ///
        static constexpr uint_fast8_t _MaximumPropulsionLinesOnOneSide =
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines / 2;

        static void RecalculateAverageSteering();

        static void AddSteering( HamJet::Types::HJTypes::PropulsionLineLocation location, float steering,
            HamJet::RTE::Math::FloatAverage<_MaximumPropulsionLinesOnOneSide>& averagePortSteering,
            HamJet::RTE::Math::FloatAverage<_MaximumPropulsionLinesOnOneSide>& averageStbdSteering,
            bool& averagePortSteeringIsValid,
            bool& averageStbdSteeringIsValid );

        // Convert HJTypes RPM to NMEA0183Types::RPMBipolar
        // RPM is deemed to be negative if gearbox is in back flush.
        //
        static HamJet::Types::NMEA0183Types::RPMBipolar ToRPMBipolar( std::optional<HamJet::Types::HJTypes::RPM> rpm,
                                                                      std::optional<HamJet::Types::HJTypes::GearboxState> gearboxState,
                                                                      bool* pisValid=nullptr);

        // Convert bool source to NMEA0183Types::TransducerSwitchState
        // @param okSource System model bool source
        // @param pisValid Output value indicates the converted value is valid
        //
        static HamJet::Types::NMEA0183Types::TransducerSwitchState ToTransducerSwitchState( const HamJet::Models::SystemModels::AVX3::Source<bool>& okSource,
                                                                                            bool* pisValid=nullptr );

        // Convert bool source to other type
        // Return trueValue if source value is true
        // Return falseValue if source value is false
        // Return fallback if source value is nullopt
        // Output pisValid indicates the converted value is valid
        //
        template<typename T>
        static T BoolSourceTo( const HamJet::Models::SystemModels::AVX3::Source<bool>& source,
                               T trueValue, T falseValue, T fallback, bool* pisValid=nullptr );

        // Convert source type value to NMEA0183Type value
        // @param source   System model source
        // @param fallback  The fallback value when source is not functional
        // @param pisValid  Output value indicates the converted value is valid
        //
        template<typename NMEA0183T, typename SourceT>
        static NMEA0183T SourceTo( const SourceT& source, NMEA0183T fallback, bool* pisValid=nullptr );

        /// Convert Gearbox State enum value from HJTypes to NMEA0183Types
        ///
        static HamJet::Types::NMEA0183Types::GearboxState ToNMEA0183GearboxState( HamJet::Types::HJTypes::GearboxState state,
                                                                                  bool isFeedback, bool* pisValid=nullptr );

        static HamJet::Drivers::USARTDriver* _pser1;
        static HamJet::Drivers::USARTDriver* _pser2;

        static bool _isInitialised;

        static constexpr uint32_t _MilliSecondsPerHour = 1000 * 60 * 60;
        static HamJet::RTE::Timing::ExpiryTimer _hourlyTimer;

        static bool _allPeriodicReportersDoneReporting;

        static constexpr uint_fast8_t _FastestRate = 4;
        static_assert( _FastestRate == 4, "Need a different tick allocation method if supporting faster rate." );
        static HamJet::RTE::Utilities::WrapCounter<uint_fast8_t> _fastestRateTickCounter;

        // Queue to store the alarm/fault state change
        static VoyageDataAlarmQueue _alarmChangeQueue;
        static VoyageDataFaultQueue _faultChangeQueue;

        // Track the last reported ones to cycle through the lists
        static const SystemFaultTracker::TimedFaultyNode* _plastPeriodicallyLoadedFaultyNode;
        static const RecorderNotificationTracker::TimeTrackedNotification* _plastPeriodicallyLoadedNotification;

        // Data reporters
        static AlarmReporter _alarmReporter;
        static PropulsionRemoteControlReporter _propulsionRemoteControlReporter;
        static RevolutionsPerMinuteReporter _revolutionsPerMinuteReporter;
        static RudderOrderAngleReporter _rudderOrderAngleReporter;
        static RudderSensorAngleReporter _rudderSensorAngleReporter;
        static TransducerJetBearingOilSwitchTempReporter _transducerJetBearingOilSwitchTempReporter;
        static TransducerJetBearingOilPT100TempReporter _transducerJetBearingOilPT100TempReporter;
        static TransducerJetHydraulicOilReporter _transducerJetHydraulicOilReporter;
        static TransducerFeedbackReporter _transducerFeedbackReporter;
        static TransducerDemandReporter _transducerDemandReporter;
        static TimeAndDateReporter _timeAndDateReporter;
        static ActiveFaultReporter _activeFaultReporter;
        static JetSensorDataReporter _jetSensorDataReporter;
        static JetSteeringDemandReporter _jetSteeringDemandReporter;
        static JetSteeringFeedbackReporter _jetSteeringFeedbackReporter;
        static FireFightingReporter _fireFightingReporter;
        static StationMappingReporter _stationMappingReporter;
        static SystemVersionReporter _systemVersionReporter;

        static AlarmReporter _alarmChangeReporter;
        static ActiveFaultReporter _activeFaultChangeReporter;

        static constexpr uint_fast8_t _MaxNumberOfPeriodicReporters = 18;
        static IVoyageDataReporter* _preporters[_MaxNumberOfPeriodicReporters];
    };

}