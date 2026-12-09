///
/// A static class to test lamps. Lamps should add their Indicators on Initialisation.
/// This allows the operator to notice any malfunctioning lamps.
///

#pragma once

// Includes
#include <stdint.h>
#include "Indicator.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"


namespace AVX3
{
class LampTester
{
public:

    /// Class to manage the Lamp Test Duration (always specified in Seconds).
    /// Separated out so that different implementing Nodes get the exact same behaviour.
    ///
    /// With a little extra work this could use a new HamRTime Steppable that allowed setting the Min and Max.
    /// E.g. IntegerSteppable<Min, Max, Step/Steps>( default )
    /// That is left as a job for later (if we ever have another use-case).
    ///
    class Duration
    {
    public:
        static constexpr uint_fast8_t Maximum = 30;
        static constexpr uint_fast8_t Minimum = 5;

        Duration() = default;

        void Increment();
        void Decrement();

        uint_fast8_t Seconds() { return _seconds; }

    private:
        static constexpr uint_fast8_t _Default = 15;
        static constexpr uint_fast8_t _Step = 5;

        uint8_t _seconds = _Default;
    };


    /// Add Indicators to this Tester.
    static void AddIndicator( Indicator& indicator );

    /// Setting the station will allow (enable) this LampTester to respond to station-wide Lamp Test messages from the
    /// Vessel Controller (via the LampTestIndication PG).
    /// This class may still by used without setting the station, in which case the LampTestIndication PGs will be ignored.
    /// Parameters `area` and `station` uniquely identify the Control Station.
    /// Setting just the Area will enable the Lamp Test for ANY Station in that Area.
    ///
    static void EnableForStationWide( HamJet::Types::HJTypes::AreaIndex area,
                                      HamJet::Types::HJTypes::ControlStationIndex station );
    static void DisableForStationWide();


    /// Start (or restart) a Lamp Test for the specified duration (in Seconds).
    /// Once the test is complete the state of the Indicators will be set to false (OFF).
    /// Do NOT use this to cancel a Test as that may interfere with actual Lamp usage - use `CancelTest()` instead.
    ///
    static void StartTest( uint_fast8_t seconds );

    /// Cancel any running test.
    /// Once the test is complete the state of the Indicators will be set to false (OFF).
    /// If no test is running the Indicators will not be affected.
    ///
    static void CancelTest();

    /// Returns true if the test is currently running.
    /// Lamps should not attempt to control their Indicators if the test is in progress.
    ///
    static bool TestInProgress() { return _testTimer.IsRunning(); }

    /// Returns the amount of time remaining in a running Lamp Test in milliseconds (ms).
    ///
    static uint32_t Remaining() { return _testTimer.IsRunning() ? _testTimer.Remaining() : 0; }


    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Handle Lamp Test Indication parameter group messages.
    /// These are used to start and stop Station-wide Lamp Tests.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTestIndication)
    ///
    static void HandleLampTestIndicationMessage( const HamJet::Protocols::AVX3Protocol::LampTestIndication& message );

    /// Handle Lamp Test Command messages to this specific Node.
    /// Used to start and stop Lamp Tests on this specific Node only.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTest)
    ///
    static bool HandleLampTestCommand( const HamJet::Protocols::AVX3Protocol::LampTestParameterPairs& fields,
                                       HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

private:
    // This is a static class
    LampTester() = delete;
    ~LampTester() = delete;

    static constexpr uint8_t _MaximumIndicatorCount = 20;
    static HamJet::RTE::Collections::ReferenceVector<Indicator, _MaximumIndicatorCount> _indicators;

    static HamJet::RTE::Timing::ExpiryTimer _testTimer;

    static HamJet::Types::HJTypes::AreaIndex _area;
    static HamJet::Types::HJTypes::ControlStationIndex _station;

};

}
