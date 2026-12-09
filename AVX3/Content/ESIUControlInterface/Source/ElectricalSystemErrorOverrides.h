/// During Commissioning, while Overridden, this class provides a facility to selectively mask
/// Electrical System Errors, by their Electrical System Error ID.
/// This is necessary because the number of Errors and Notifications that can be raised
/// simultaneously is limited to values that are suitable for normal operation, but are insufficient
/// during the initial stages of Electrical System Commissioning where components or entire systems are not yet operational.
///

#pragma once

#include "AVX3Types/Types.h"
#include "HamRTime/Collections/EnumMap.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"

namespace AVX3
{
    class ElectricalSystemErrorOverrides
    {
    public:
        /// Check whether an Error is masked.
        /// O(1) lookup, and always returns false when not Overridden.
        /// Therefore no need to check for IsOverridden first.
        ///
        static bool ErrorIsMasked( HamJet::Types::AVX3Types::ElectricalSystemErrorID errorID )
        {
            const bool* pentry = _isMasked.At( errorID );
            return ( pentry != nullptr ) && *pentry;
        }

        /// When Overridden, we accept commands to mask/unmask specific Electrical System Error IDs.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorOverrides)
        ///
        static bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorOverridesParameterPairs& fields,
                                   HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// These masks apply only while Override is active, and need to be re-applied when overridde starts again.
        ///
        /// @attribute Handler(OverrideCancelled, Function)
        ///
        static void HandleOverrideCancelled()
        {
            _isMasked.Fill( false );
        }

    private:
        // Right now, prefer speed over storage: It would be possible to limit the number of Errors that can be masked,
        // or pack this into a dense bitset. This also provides storage for None=0, but this isn't optimised so we can have fast lookup.
        static inline HamJet::RTE::Collections::EnumMap<
            HamJet::Types::AVX3Types::ElectricalSystemErrorID, bool,
            HamJet::Types::AVX3Types::ElectricalSystemErrorID::Count> _isMasked;

    };
}
