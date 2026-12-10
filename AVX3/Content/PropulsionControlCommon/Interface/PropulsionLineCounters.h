/// A class for tracking persistent counters related to the Propulsion-Line.
///
/// Currently the only implemented counter is Jet Operating Time, but more could be added in the future if needed.
/// These are stored in non-volatile memory and are only ever incremented (apart from via explicit command).
/// The counters are broadcast every second when operational and leading - this is almost certainly overkill for Jet Operating Time,
/// but it is simple and minimal change.
/// The counters are written to non-volatile memory every 60 seconds when the jet is engaged,
/// as well as when the jet transitions from engaged to disengaged.
/// A non-leading PropulsionController will synchronise to the values sent by the leader,
/// but only if they are greater than the current values.
/// Currently propulsion-line counters are only enabled on vessels with an Electric Machine fitted
///
/// PENDING - This is a "minimal viable" implementation.
///           There is currently no support for unit replacement: if a PCU is replaced
///           the counters will be reset to zero (or whatever the replacement PCU has in its non-volatile),
///           and if a PCU is swapped to a different boat it will carry it's counter values with it.
///           The counters _can_ be set/reset via command, but this is currently a manual operation that would need to be done with factory guidance.
///
#pragma once

#include <optional>

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "NMEA2000Protocol/Protocol.h"

namespace AVX3
{
    class PropulsionLineCounters
    {
    public:
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        static constexpr uint32_t TickPeriod = 1000;
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        /// Handle a command. This will overwrite ANY existing counter measurements!
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineCounters)
        ///
        static bool HandlePropulsionLineCountersCommand( const HamJet::Protocols::AVX3Protocol::PropulsionLineCountersParameterPairs& fields,
                                                         HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// @attribute Handler(JetOperatingTimeUpdated, Function)
        ///
        static void HandleJetOperatingTimeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:
        static constexpr bool _Trace = false;

        // How often to save the counters to NV
        static constexpr uint32_t _FlushTimeSeconds = 60;

        static inline bool _wasEngaged = false;

        static inline std::optional<HamJet::Protocols::AVX3Protocol::PropulsionLineCounters> _counters = {};

    };
}
