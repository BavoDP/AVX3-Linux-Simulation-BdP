/// Controls the operator jet setup measurement process
///

#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

namespace AVX3
{

    class LCUJetSetupController
    {
    public:
        /// Tick the LCUJetSetupController
        /// (and the JetSetupController too)
        ///
        static void Tick();

        /// Start entering setup
        ///
        static void EnterSetup();

        /// Exit Jetsetup
        /// Performs any cleanup, cancels and 'Overriden' and 'Stopped' states
        ///
        static void Exit();

        /// Handle Requesting Local changes
        ///
        /// @attribute Handler(RequestingLocalChanged, Function)
        ///
        static void HandleRequestingLocalChanged();

        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:
        static constexpr bool _Trace = false;

        // Enter setup timeout can be shorter than SDU as we are only putting the PLine into
        // setup (which includes PCU, JCU(s), BIUs and DPIUs)
        static constexpr uint32_t _SetupEntryTimeout = 10000;
        static HamJet::RTE::Timing::ExpiryTimer _entryTimer;

        static bool _inLocal;

        /// Private deleted constructor and destructor as static class
        LCUJetSetupController() = delete;
        ~LCUJetSetupController() = delete;
    };
}
