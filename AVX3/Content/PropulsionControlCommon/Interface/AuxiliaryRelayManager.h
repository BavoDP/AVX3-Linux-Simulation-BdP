/// Class for managing the auxiliary relay.
/// In general, Auxiliary relays may refer to the 2 Aux Relay Interfaces on the PCU as well as any Idle Switch Outputs which are basically a relay.
///

#pragma once

#include "AVX3SystemModel/Layout/RemoteController.h"
#include "HamRTime/ErrorNo.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Collections/Array.h"


namespace AVX3
{
    class AuxiliaryRelayManager
    {
    public:
        /// Update any of the subset of Output Functions that are not handled elsewhere (aka Auxiliary Relay Functions,
        /// yes this is now tautological!).
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @attribute Handler(InControlSetUpdated, Function)
        ///
        static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );
    private:

        static const bool _Trace = false;

        /// Private constructor as this is a static class
        AuxiliaryRelayManager() = delete;

        static bool PropulsionLineFaultIsPresent();

        static bool JetFaultIsPresent();

        static bool SystemFaultIsPresent();

        static bool _standardControlSetIsInControl;
    };

}
