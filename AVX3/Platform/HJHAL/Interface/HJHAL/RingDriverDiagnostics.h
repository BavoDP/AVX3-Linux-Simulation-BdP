/// Diagnostics interface for Ring Driver.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"
#include "HJHAL/uPDriver.h"
// Defines

// Types

namespace HamJet {
namespace Drivers
{

/// BridgeRingOrbitTimeDiagnostic - is a class that wraps IntervalDiagnostic to implement measurement of PGN message
/// orbit time on the ring bus. Currently it uses the heartbeat PGN to do the measurement.
/// Note: depends on the uPDriver implementation having a 32-bit timer.
class BridgeRingOrbitTimeDiagnostic
{
public:
    BridgeRingOrbitTimeDiagnostic() :
        MessageOrbitTime( &HamJet::Drivers::uPDriver::Microseconds )
    {
        // The IntervalDiagnostic is a 32-bit timer with microsecond resolution. Measuring orbit time would be
        // fine with a 10 microsecond resolution.
        //
        constexpr uint32_t _TimerPreScaleValue = 10;

        // "Ring Bus Message Orbit Time is set to use HJTypes::TimeIntervalVeryLow (10 microsecond resolution)
        //  Match the resolution by setting the prescaler value.
        MessageOrbitTime.SetPrescale( _TimerPreScaleValue );
    }

    ///  starts the interval diagnostic timer when the right PGN is received and the
    void Start( uint32_t pgn )
    {
        // the measurement choses the heartbeat PGN for two reasons:
        //  1. its sent every second. Probably can choose another one that is sent at slower rate (i.e SystemCredentials?)
        //  2. It is likely to stay for long. Heartbeat message will likely be present in the long run.
        if ( !_enable || pgn != _PGNHeartBeat )
        {
            return;
        }

        // can start recording orbit time.
        MessageOrbitTime.Start();
    };

    /// Stops the interval timer.
    void Stop( uint32_t pgn )
    {
        if ( !_enable || pgn != _PGNHeartBeat )
        {
            return;
        }

        MessageOrbitTime.Stop();
    };

    /// Handles Ring broken. This clears the interval diagnostic.
    /// When ring is broken, its will mess up the statistics. Better to reset it and do the measurement again
    ///     when it returns back to normal (ring is healed)
    void HandleRingBroken()
    {
        MessageOrbitTime.Clear();
    };

    /// Enables the measurement or orbit time.
    void Enable()
    {
        _enable = true;
    }

    HamJet::RTE::Diagnostics::IntervalDiagnostic MessageOrbitTime;

private:

    ///HLDM #590. This is hard-coded to avoid bringing PGN.h into this driver scope. This must be the same as the one defined in
    ///  AVX3Protocol\Interface\AVX3Protocol\PGN.h PGNHeartbeat = 65344, /* Basic heartbeat message sent from ALL nodes.: 0xff40 */
    static constexpr uint32_t _PGNHeartBeat = 65344;

    bool _enable = false;
};


class RingDriverDiagnostics
{
public:

    /// State information
    enum class RingStatus : uint8_t
    {
        Broken = 0,
        Working = 1,
        ForcedBreak = 2,
        NotApplicable = 3
    };

    /// The default implementation will default to NotApplicable
    ///
    RingDriverDiagnostics() :
        RingBrokenCount( 0 ),
        _ringStatus( RingStatus::NotApplicable )
    {}

    BridgeRingOrbitTimeDiagnostic CANMessageOrbitTimeDiagnostic;

    /// Check the status of the Ring.
    RingStatus Status() const { return _ringStatus; }

    /// The number of times that the ring has been broken.
    /// For this to increment the ring must go from RingStatus::Working
    /// to RingStatus::Broken.
    uint16_t RingBrokenCount;

protected:
    RingStatus _ringStatus;

};

}
}
