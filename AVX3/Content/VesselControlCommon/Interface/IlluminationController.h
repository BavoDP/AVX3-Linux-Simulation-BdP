/// A static class to control the Illumination of Areas in the Vessel.
///

#pragma once

// Includes
#include <stdint.h>
#include "RateLimitedSender.h"
#include "AVX3SystemModel/Layout/Area/OperatingPosition.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJDataUtilities/Enum.h"


// Types
namespace AVX3
{

    struct StationLampTest
    {
        StationLampTest()
        {
            Reset();
        }

        void Reset()
        {
            AreaIndex = HamJet::Types::HJTypes::AreaIndex::Values::None;
            StationIndex = HamJet::Types::HJTypes::ControlStationIndex::Values::None;
            TestTimer.Stop();
        }

        HamJet::Types::HJTypes::AreaIndex AreaIndex;
        HamJet::Types::HJTypes::ControlStationIndex StationIndex;

        HamJet::RTE::Timing::ExpiryTimer TestTimer;
    };

    class IlluminationController
    {
    public:
        // This is the number of Concurrent Lamp Tests this IlluminationContoller will allow.
        // Limit is based upon the current draw of BIU's on the backup buses.
        static constexpr uint32_t MaximumConcurrentStationLampTests = 3;

        /// Handle every attempt to Load a Node Record (successful or otherwise).
        /// Used to enable Indication at start-up if we don't have a valid Node Record (un-configured).
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNodeRecordLoaded();


        /// Tick the Illumination Controller to send the current Illumination Levels
        ///
        /// @attribute Handler(CommandTick, 200)
        ///
        static void Tick();

        /// Handle an update in Illumination Input (i.e. - an Operator pushing the Up/Down Button)
        ///
        /// @attribute Handler(IlluminationInputUpdated, Function)
        ///
        static void HandleIlluminationInputUpdated( HamJet::Models::SystemModels::AVX3::UserHMI& userHMI,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Lamp Test Request command messages.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTest)
        ///
        static bool HandleLampTestCommand( const HamJet::Protocols::AVX3Protocol::LampTestParameterPairs& fields,
                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        static const bool _Trace = false;

        // Private constructor as this is a static class
        IlluminationController() = delete;

        static StationLampTest* FindLampTest( HamJet::Types::HJTypes::AreaIndex areaIndex, HamJet::Types::HJTypes::ControlStationIndex stationIndex );

        static const HamJet::Types::HJTypes::IlluminationLevel _Mapping[
            HamJet::Data::Utilities::Enum::Value( HamJet::Types::HJTypes::IlluminationStep::Count ) ];
        static StationLampTest _lampTests[MaximumConcurrentStationLampTests];

        static RateLimitedSender _illuminationSender;
        static RateLimitedSender _lampTestSender;

        static void SendIllumination( bool changed );
        static void SendLampTestIndication( bool changed );
    };

}
