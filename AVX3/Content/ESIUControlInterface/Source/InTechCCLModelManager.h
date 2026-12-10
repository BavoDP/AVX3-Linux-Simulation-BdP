#pragma once

#include "HamRTime/Patterns/Highlander.h"
#include "HJNetworkComms/NetworkPort.h"
#include "InTechSystemModel/SystemModel.h"

namespace AVX3
{
    class InTechCCLModelManager : public HamJet::RTE::Patterns::Highlander<InTechCCLModelManager>
    {
    public:
        // Must be constructed to determine memory location and lifetime, however accessible via the static Highlander interface.
        InTechCCLModelManager() = default;

        /// Handle new parameters are loaded - calls UpdateSystemModel
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        /// (Re)Build the SystemModel
        ///
        void UpdateSystemModel();

        const HamJet::Models::System::InTech::SystemModel& SystemModel() const { return _model; }

        bool FailedToAcquire() const { return _failedToAcquire; }

        static_assert( HamJet::Models::System::InTech::ExpectedTickRate == 100 );
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        static void HandleCCLResetStarted();

        /// Templated handler for multiple ParameterGroups, calls the appropriate Handle function when coming from a bound CCL.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_SafePlugStates)
        /// @attribute Handler(CommandPG, HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_ChargingState)
        /// @attribute Handler(CommandPG, HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_EVSEChargingValues_1)
        /// @attribute Handler(CommandPG, HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_EVSEChargingValues_2)
        /// @attribute Handler(CommandPG, HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_Temperature)
        /// @attribute Handler(CommandPG, HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_Shutdown)
        ///
        template<typename ParameterGroup>
        static void HandleParameterGroup( const ParameterGroup& message,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
        {
            if ( Exists() )
            {
                auto& model = Instance()._model;

                if ( ( sourceNetwork & _networkReference ) != 0 )
                {
                    if ( auto pccl = model.FindChargeController( sourceAddress );
                         pccl != nullptr )
                    {
                        Handle( message, *pccl );
                    }
                }
            }
        }

        /// The In-Tech CCL is hard-coded to the NMEA B (Network 1) plug.
        /// @attribute Handler(ExternalNetwork1Established, Function)
        ///
        static void HandleExternalNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    private:
        static void Handle( const HamJet::Protocols::InTechCCLProtocol::CCL_SafePlugStates& message,
                            HamJet::Models::System::InTech::ChargeController& chargeController );

        static void Handle( const HamJet::Protocols::InTechCCLProtocol::CCL_ChargingState& message,
                            HamJet::Models::System::InTech::ChargeController& chargeController );

        static void Handle( const HamJet::Protocols::InTechCCLProtocol::CCL_EVSEChargingValues_1& message,
                            HamJet::Models::System::InTech::ChargeController& chargeController );

        static void Handle( const HamJet::Protocols::InTechCCLProtocol::CCL_EVSEChargingValues_2& message,
                            HamJet::Models::System::InTech::ChargeController& chargeController );

        static void Handle( const HamJet::Protocols::InTechCCLProtocol::CCL_Temperature& message,
                            HamJet::Models::System::InTech::ChargeController& chargeController );

        static void Handle( const HamJet::Protocols::InTechCCLProtocol::CCL_Shutdown& message,
                            HamJet::Models::System::InTech::ChargeController& chargeController );

        HamJet::Models::System::InTech::SystemModel _model;
        bool _failedToAcquire = false;
        static inline HamJet::Comms::Network::NetworkPortReference _networkReference;
    };
}
