/// Controls the CAN Termination on the NTU
///

#pragma once

#include "HJTypes/Types.h"
#include "HJProtocol/Protocol.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "Generated/NetworkMap.h"

namespace AVX3
{

    struct NTUCANTerminationInfo
    {
        HamJet::Types::HJTypes::GUID28 UnitGUID;
        HamJet::Types::HJTypes::Discrete TerminationState;
        HamJet::RTE::Timing::ExpiryTimer ExpiryTimer;
    };

    class NTUCANTerminationController
    {
    public:

        /// Set the controller to active.
        /// When active, the controller will periodically request the
        /// CAN termination state from both networks, and will attempt to
        /// set the CAN termination state if SetTerminationState has been called.
        ///
        static void SetActive( bool active );

        /// Tick the controller
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        /// Get information about the CAN Termination of the NTU on Network 0
        ///
        static const NTUCANTerminationInfo& NTU0CANTerminationInfo() { return _ntu0CANTerminationInfo; }

        /// Get information about the CAN Termination of the NTU on Network 1
        ///
        static const NTUCANTerminationInfo& NTU1CANTerminationInfo() { return _ntu1CANTerminationInfo; }

        /// Attempt to set the termination state of the NTUs on both networks.
        /// Will have no effect until the controller is set active.
        ///
        static void SetTerminationState( bool enabled );

        /// Handle CAN Termination parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNCANTermination)
        ///
        static void HandleCANTerminationMessage( const HamJet::Protocols::HJProtocol::CANTermination& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:

        /// Time in milliseconds after which the CAN Termination info expires
        ///
        static const uint32_t _ExpiryTime = ( 3 * 1000 );

        /// Key to unlock the terminator on the NTU
        ///
        static const uint16_t _TerminatorKey = 0xDEAD;

        /// Private deleted constructor and destructor as static class
        NTUCANTerminationController() = delete;
        ~NTUCANTerminationController() = delete;

        /// Indicate to any handlers that the CAN Termination state has changed
        ///
        /// @attribute Trigger(NTUCANTerminationStateChanged, Function)
        ///
        static void CANTerminationStateChanged();

        static void CheckExpiry( NTUCANTerminationInfo& state );
        static void RequestState( HamJet::Comms::Network::NetworkPortID port );
        static bool SendStateCommandIfRequired( HamJet::Comms::Network::NetworkPortID port, NTUCANTerminationInfo& info );

        static NTUCANTerminationInfo _ntu0CANTerminationInfo;
        static NTUCANTerminationInfo _ntu1CANTerminationInfo;

        static bool _active;
        static HamJet::Types::HJTypes::Discrete _desiredState;
    };
}
