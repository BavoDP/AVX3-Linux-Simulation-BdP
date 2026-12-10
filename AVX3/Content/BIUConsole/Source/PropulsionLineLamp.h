/// Manages the Propulsion-Line Lamps corresponding to the state of the Propulsion-Line.
///
/// Indicators include:
///    InBackup indicator
///    Fault indicator
///    InLocal indicator
///

// Includes
#include "Indicator.h"
#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"


// Types

namespace AVX3
{
    class PropulsionLineLamp
    {
    public:
        /// Initialise the PropulsionLineLamp with the Indicators that it will use
        ///
        static void Init( AdjustableIndicator& inBackupIndicator,
                          AdjustableIndicator& faultIndicator,
                          AdjustableIndicator& inLocalIndicator );

        /// Tick at the `_TickPeriod`
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineIndication)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::PropulsionLineIndication& message,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        // Private constructor as this is a static class
        PropulsionLineLamp() = delete;

        // Keep this aligned with the Tick period on the Handler.
        static constexpr uint32_t _TickPeriod = 100;

        // The period in ms after which all lamps will be turned off after receiving no messages
        // Must be a multiple of _TickPeriod
        static constexpr uint32_t _CoolDownPeriod = 20 * _TickPeriod;
        // The current cool down state, when this hits zero all lamps will turn off
        static uint8_t _coolDownTicks;

        static Indicator* _pinBackup;
        static Indicator* _pfault;
        static Indicator* _pinLocal;

        static bool _inBackupState;
        static bool _faultState;
        static bool _inLocalState;

        /// Handle Active and Inactive Indicator states
        static void TickBinary();

    };

}
