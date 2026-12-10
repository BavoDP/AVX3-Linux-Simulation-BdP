/// A static class that provides helper functions for managing the attached DP Interface equipment and
/// sends the DP Control Feedback message.
///

#pragma once

// Includes
#include "SystemModelManager.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "HJTypes/Types.h"
#include "HJTypes/Flags.h"


namespace AVX3
{
    // Types
    class DPInterface
    {
    public:
        // PENDING: DP: ???
        ///
        static void Init();

        // Is *THIS* P-Line Available for DP as far as the Propulsion Controller is concerned?
        // See the PoO Doc - this is everything *EXCEPT* for 'Allowed' and 'Overruled' and whether or not the inputs are in-range (that is for the
        // DPIU to determine WRT its LEDs, and the Propulsion Controller checks it on activation).
        //
        static bool DPIsAvailable();

        // Is *THIS* P-Line overriding *ALL* of its DPs?
        // See the PoO Doc - this is all of 'Overruled' *EXCEPT* for being overruled by a higher-priority DP (that is for the
        // DPIU to determine WRT its LEDs, and the Propulsion Controller checks it on activation).
        //
        static bool DPIsOverridden();

        static HamJet::Types::HJTypes::DPPriorityFlags FittedDPs() { return _fittedDPs; }
        static HamJet::Types::HJTypes::DPPriorityFlags AllowedDPs() { return _allowedDPs; }

        /// @attribute Handler(CommandTick, 100)
        /// Tick updates the local copies of _azimuthFeedback and _magnitudeFeedback because it has the fastest update rate.
        ///
        static void Tick();

        /// @attribute Handler(CommandTick, 250)
        ///
        static void TickStatus();

        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// @attribute Handler(DPxIsAllowedFlagsUpdated, Function)
        ///
        static void HandleDPxIsAllowedFlagsUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:
        // Private & deleted constructor & destructor as this is a static class
        DPInterface() = delete;
        ~DPInterface() = delete;

        static HamJet::Types::HJTypes::DPPriorityFlags _fittedDPs;
        // Store a local copy of what the Remote Controller tells us - this is cheaper than storing a reference
        // to the currently leading Remote Controller - tho' probably much of a muchness...
        static HamJet::Types::HJTypes::DPPriorityFlags _allowedDPs;

        // Store a local copy of the thrust feedback - this is cheaper than running the JetModel in both the
        // Tick and TickStatus.
        static HamJet::Types::HJTypes::AngleDegreesBipolar _azimuthFeedback;
        static HamJet::Types::HJTypes::Signal _magnitudeFeedback;

    };

}
