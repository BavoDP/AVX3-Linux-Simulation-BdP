/// A static class that handles the command and request messaging for other operations.
///

#pragma once

// Includes

#include "VesselIdentityManager.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJTypes/Types.h"
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Comms/GroupFunction.h"
#include "NMEA2000Comms/Requestor.h"
#include "NMEA2000Comms/Commander.h"
#include "HamRTime/Patterns/Functor.h"

// Types
namespace AVX3
{
    class CommandAndRequestOperations
    {
    public:

        /// Handle an error from a Group Function
        ///
        /// @attribute Handler(GroupFunctionError, Function)
        ///
        static void HandleError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// Handle a success from a Group Function
        ///
        /// @attribute Handler(GroupFunctionSuccess, Function)
        ///
        static void HandleSuccess( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// Start the requester to send the reformat NV file system request to the specific node.
        ///
        static void SendReformatNVFileSystemRequest( uint8_t networkID, HamJet::Protocols::ISO11783Protocol::Address address,
                                                     HamJet::RTE::Patterns::IFunctor0<void>* psuccessCallback,
                                                     HamJet::RTE::Patterns::IFunctor0<void>* pfailureCallback );

        /// Start the requester to send the Vessel Identity request to the specific node.
        ///
        static void SendVesselIdentityRequest( uint8_t networkID, HamJet::Protocols::ISO11783Protocol::Address address,
                                               VesselIdentityManager::VesselGUID& receivedVesselGUID,
                                               HamJet::RTE::Patterns::IFunctor0<void>* psuccessCallback,
                                               HamJet::RTE::Patterns::IFunctor0<void>* pfailureCallback );

        /// Start the commander to send the Vessel Identity to the specific node.
        ///
        static void SendVesselIdentityCommand( uint8_t networkID, HamJet::Protocols::ISO11783Protocol::Address address,
                                               VesselIdentityManager::VesselGUID& vesselGUID,
                                               HamJet::RTE::Patterns::IFunctor0<void>* psuccessCallback,
                                               HamJet::RTE::Patterns::IFunctor0<void>* pfailureCallback );


        /// Handle the receipt of a Vessel Identity message. Most likely 'cos we requested it
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselIdentity)
        ///
        static void HandleVesselIdentity( const HamJet::Protocols::AVX3Protocol::VesselIdentity& message,
                                          const HamJet::Comms::ISO11783::PDU& pdu,
                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        // True to turn debug/trace messages on.
        static const bool _Trace = false;

        static HamJet::Comms::NMEA2000::Requestor _requestor;
        static HamJet::Comms::NMEA2000::Commander _commander;

        // Functors for Caller notification
        static HamJet::RTE::Patterns::IFunctor0<void>* _psuccessCallback;
        static HamJet::RTE::Patterns::IFunctor0<void>* _pfailureCallback;

        static VesselIdentityManager::VesselGUID* _preceivedVesselGUID;
    };
}
