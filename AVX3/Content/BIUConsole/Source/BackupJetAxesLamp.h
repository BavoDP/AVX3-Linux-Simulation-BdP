/// Manages the Jet Axes Indicators corresponding to the state of the Steering Axis
/// and Reverse Axis of the Jet for the BIU.
///
/// Indicators include:
///    Jet Steering Trackbar
///    Jet Reverse Trackbar
///    Trackbar center indicator
///

#pragma once

// Includes
#include "JetAxesLamp.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"


namespace AVX3
{
    class BackupJetAxesLamp : public JetAxesLamp
    {

    public:
        /// Initialise the BackupJetAxesLamp with the Indicators that it will use
        ///
        static void Init( TrackbarIndicator& steeringLeftTrackbar,
                          TrackbarIndicator& steeringRightTrackbar,
                          TrackbarIndicator& bucketTopTrackbar,
                          TrackbarIndicator& bucketBottomTrackbar,
                          AdjustableIndicator& centerIndicator );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetAxesIndication)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::JetAxesIndication& jetAxesIndication,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Tick at the `JetAxesLamp::_TickPeriod`
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

    private:
        // Private constructor as this is a static class
        BackupJetAxesLamp() = delete;

        /// 'Local' control means another class in this Node App - I.e. NOT this class.
        /// See JetAxesLamp::IsLocallyControlled.
        ///
        static bool IsUnderLocalControl();

        // The period in ms after which all lamps will be turned off after receiving no messages
        // Must be a multiple of JetAxesLamp::_TickPeriod
        static constexpr uint32_t _CoolDownPeriod = 20 * _TickPeriod;
        // The current cool down state, when this hits zero all lamps will turn off
        static uint8_t _coolDownTicks;

    };

}
// namespace AVX3
