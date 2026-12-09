/// Manages the Backup Availability Indicators.
/// Its purpose is to show the Backup Availability state.
///

#pragma once

// Includes
#include "Indicator.h"

#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"


namespace AVX3
{
    // Types
    class BackupAvailabilityLamp
    {
    public:
        /// Initialise the BackupAvailabilityLamp with pointers to the Indicators that it will use
        ///
        static void Init( AdjustableIndicator& onOffAvailabilityIndicator,
                          AdjustableIndicator& rpmPlusAvailabilityIndicator,
                          AdjustableIndicator& rpmMinusAvailabilityIndicator,
                          AdjustableIndicator& steeringLeftAvailabilityIndicator,
                          AdjustableIndicator& steeringRightAvailabilityIndicator,
                          AdjustableIndicator& bucketTopAvailabilityIndicator,
                          AdjustableIndicator& bucketBottomAvailabilityIndicator );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Set the state of the lamps manually.
        /// NOTE: the states will be overwritten if lamps are NOT controlled locally
        ///       (i.e. they ARE listening to external messages).
        ///
        static void SetIndicators( bool onOffAvailable,
                                   bool steeringPortAvailable,
                                   bool steeringStartboardAvailable,
                                   bool bucketUpAvailable,
                                   bool bucketDownAvailable );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupAvailabilityIndication)
        ///
        static void HandleBackupAvailabilityIndicationMessage( HamJet::Protocols::AVX3Protocol::BackupAvailabilityIndication& message,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        // private constructor as this is a static class
        BackupAvailabilityLamp();

        // Keep this aligned with the Tick period on the Handler.
        static constexpr uint32_t _TickPeriod = 100;

        // The period in ms after which all lamps will be turned off after receiving no messages
        // Must be a multiple of _TickPeriod
        static constexpr uint32_t _CoolDownPeriod = 20 * _TickPeriod;
        // The current cool down state, when this hits zero all lamps will turn off
        static uint8_t _coolDownTicks;

        struct IsAvailable
        {
        public:
            bool OnOff = false;
            bool Input = false;
            bool SteeringInput = false;
            bool ReverseInput = false;

            IsAvailable() = default;
        };
        static IsAvailable _isAvailable;

        static Indicator* _ponOffAvailability;
        static Indicator* _prpmPlusAvailabilityIndicator;
        static Indicator* _prpmMinusAvailabilityIndicator;
        static Indicator* _psteeringPortAvailabilityIndicator;
        static Indicator* _psteeringStarboardAvailabilityIndicator;
        static Indicator* _pbucketUpAvailabilityIndicator;
        static Indicator* _pbucketDownAvailabilityIndicator;

        /// Handle Active and Inactive Indicator states
        static void TickBinary();
    };

}
// namespace AVX3
