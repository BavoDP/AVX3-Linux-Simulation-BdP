// Manages the Demand State-Machines for ALL of the Propulsion-Lines in the Vessel whilst providing a generic control interface
//

#pragma once

//Includes
#include "GenericGearboxDemandSTM.h"
#include "GearboxDemandSTM.h"
#include "AutomaticGearboxDemandSTM.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJDataUtilities/Builder.h"

namespace AVX3
{
    class GearboxSTMManager
    {
    public:
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        static void ClearSTMs();

        /// NOTE: Requires a valid location and will _TRACE_ASSERT_() if given an Invalid location
        static AVX3::GenericGearboxDemandSTM* CreateSTM( HamJet::Types::HJTypes::PropulsionLineLocation location, bool shaftEngagementIsAutomatic );

        /// NOTE: Requires a valid location and will _TRACE_ASSERT_() if given an Invalid location
        static AVX3::GenericGearboxDemandSTM* STMAt( HamJet::Types::HJTypes::PropulsionLineLocation location );

        static void CheckExpiry();

        /// Return true if at least one propulsion line has automatic shaft engagement enabled
        ///
        static bool AutomaticShaftEngagementEnabled();

        /// Update automatic engagement enable/disable and auto engage or not
        ///
        static void UpdateAutomaticEngagement();

        /// NOTE: Requires a valid location and will _TRACE_ASSERT_() if given an Invalid location
        static void Update( HamJet::Types::HJTypes::PropulsionLineLocation location,
                            HamJet::Types::HJTypes::GearboxState gearboxFeedbackState,
                            bool forceNeutral, bool allowForceUnknown );

        /// NOTE: Requires a valid location and will _TRACE_ASSERT_() if given an Invalid location
        static void Update( HamJet::Types::HJTypes::PropulsionLineLocation location,
                            HamJet::Types::HJTypes::GearboxState gearboxOutputState,
                            bool propulsionLineNotUnderControl );

        /// NOTE: Requires a valid location and will _TRACE_ASSERT_() if given an Invalid location
        static void Update( HamJet::Types::HJTypes::PropulsionLineLocation location,
                            HamJet::Types::HJTypes::GearboxState gearboxDemandState );

        /// NOTE: Requires a valid location and will _TRACE_ASSERT_() if given an Invalid location
        static void Command( HamJet::Types::HJTypes::PropulsionLineLocation location,
                             HamJet::Types::HJTypes::GearboxState gearboxCommandState,
                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle changes in Automatic Gearbox STMs (so we know to Stop the Auto-Engagement Timer when one of them
        /// goes to N or Nauto).
        ///
        /// @attribute Handler(AutomaticGearboxDemandSTMStateChanged, Function)
        ///
        static void HandleStateChanged( BaseAutomaticGearboxDemandSTM::State previous, BaseAutomaticGearboxDemandSTM::State current );

    private:
        // Private constructor/destructor as this is a static class
        GearboxSTMManager() = delete;
        ~GearboxSTMManager() = delete;

        // One per possible PLine location:
        using GearboxDemandSTMBuilder = HamJet::Data::Utilities::Builder<GenericGearboxDemandSTM, GearboxDemandSTM, AutomaticGearboxDemandSTM>;
        static inline HamJet::Models::System::PropulsionLineSpecific<GearboxDemandSTMBuilder> _gearboxDemandStateMachines{};

        // Timer that will insert a gap between all p-lines meeting auto-engagement requirements, and auto-engagement demands being triggered
        static inline HamJet::RTE::Timing::ExpiryTimer _autoEngagementTimer;

        static inline bool _parametersAllowAutoEngagement{ false };

        // Tracks if *ANY* of the Gearbox Demand STMs are Automatic ones so we can optimise out the extra
        // runtime processing that would otherwise just be pointless busy work...
        static inline bool _hasAutomaticShaftEngagement{ false };

    };
}
// namespace AVX3