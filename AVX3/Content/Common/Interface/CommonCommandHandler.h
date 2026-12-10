/// Common Command Handling.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Types/Types.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJProtocol/Protocol.h"
#include "HJDataUtilities/String.h"
#include "NMEA2000Protocol/Protocol.h"

#include "OperatingConditionManager.h"


// Defines

// Types
namespace AVX3
{
    struct TextLine
    {
        // We only need to support the commands we actually intend to handle, for a nice memory saving.
        // However we need to round UP to the nearest 'Block Capacity' as we ALWAYS send a FULL Block (this is what HWVDataBlock used to do)...
        static constexpr uint32_t Capacity = ALIGN( HamJet::Data::Utilities::String::MaximumLength(
            "PING",
            // And the PING response:
            "%NNNNNNNNN.N: PING"
            "pools?",
            "port?",
            // N from 0-9:
            "PortIDN",
            "reset?",
            // C from 0 to (char)0x30:
            "reset=C",
            "uptime?",
            // And the uptime response (limited to 7 digits):
            "NNNNNNN" ) + 1, HamJet::Protocols::HJProtocol::HWVDataBlock::BlockCapacity );
        // Note that the +1 may be for a '\0' or a '\n'

        uint32_t  Position;
        char Data[Capacity];
    };


    class CommonCommandHandler
    {
    public:
        /// This is the Handler for 'BootMessage' parameter group.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage)
        ///
        static void HandleBootMessage( const HamJet::Protocols::HJProtocol::BootMessage& message,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// This is the Handler for 'HWVCommandBlock' parameter group.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNHWVCommandBlock)
        ///
        static void HandleHWVCommandBlock( const HamJet::Protocols::HJProtocol::HWVCommandBlock& commandBlock,
                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// This is the Handler for 'HWVCommand' parameter group.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNHWVCommand)
        ///
        static void HandleHWVCommand( const HamJet::Protocols::HJProtocol::HWVCommand& command,
                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Reformat NV File System request message.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNReformatNVFileSystem)
        ///
        static bool HandleReformatNVFileSystemRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                       HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                                       HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

    private:
        /// Private constructor as this is a static class
        CommonCommandHandler() = delete;
        ~CommonCommandHandler() = delete;

        static constexpr uint32_t _ResetExceptionKeyPrefixLength = 2;

        static TextLine _command;
        static HamJet::Protocols::ISO11783Protocol::Address _commandSource;

        static void SendDataInBlocks( const TextLine& data,
                                    HamJet::Comms::Network::NetworkPortReference network );
        static void EchoCommand( const HamJet::Protocols::HJProtocol::HWVCommand& command,
                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork );
    };


    // Global data

    // Macros

    // Functions

    /// Handle an NMEA2000 command by saving the parameter group to the file system.
    /// Only supports commands where all fields are relevant, i.e. the whole parameter group is being commanded.
    /// Takes a validation function and a save function as parameters, which are used to
    /// validate the new values and save the parameter group respectively. These are expected to be a callable
    /// that takes a reference to the parameter group to be saved, and returns a bool indicating success or failure.
    /// Generally these will be lambda functions defined at the call site.
    ///
    /// Sets the ack to:
    ///   - AccessDenied if we're not in Not Participating (PG won't be saved)
    ///   - HJErrorIncompleteParameters if not all fields are present (PG won't be saved)
    ///   - HJErrorInvalidParameter if the new values are invalid (PG won't be saved)
    ///   - HJErrorUnknown if there was an error saving the PG (PG won't be saved)
    ///   - NoErrorAckOK if the PG was successfully saved
    ///
    template<typename ParameterPairsT, typename ValidateFunction, typename SaveFunction>
    void HandleSaveParameterGroupCommand( const ParameterPairsT& fields,
                                          HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack,
                                          ValidateFunction&& validate,
                                          SaveFunction&& save )
    {
        if ( OperatingConditionManager::OperatingCondition() != HamJet::Types::AVX3Types::OperatingCondition::NonParticipating )
        {
            ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else if ( fields.Number() < fields.MaxNumber() )
        {
            ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else
        {
            // All fields are relevant - now unpack and validate
            typename ParameterPairsT::ParameterGroup newValues{};
            fields.ApplyRelevantFieldsToParameterGroup( newValues );

            if ( !validate( newValues ) )
            {
                ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
            }
            else
            {
                // All good! Do that thang...
                // Assume success...
                ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

                if ( !save( newValues ) )
                {
                    ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
                }
            }
        }
    }

}
