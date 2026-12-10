/// Common Command Handling.
///

// Includes
#include "CommonCommandHandler.h"
#include "OperatingConditionManager.h"
#include "NodeIdentity.h"
#include "PowerSupplyManager.h"

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDUPool.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HJNetworkComms/NetworkService.h"

#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJHAL/uPDriver.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJNetworkComms/NetworkStack.h"
#include "ISO11783Comms/PDUPool.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms;
using namespace HamJet::Characteristics;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::DataAccess;
using namespace HamJet::RTE::Utilities;


// Defines

// Types

// External data

// Local data
AVX3::TextLine AVX3::CommonCommandHandler::_command = { 0, { '\0' } };
ISO11783Protocol::Address AVX3::CommonCommandHandler::_commandSource = ISO11783Protocol::Address::AddressNull;


// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation

namespace AVX3
{

    void CommonCommandHandler::HandleBootMessage( const HJProtocol::BootMessage& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  ISO11783Protocol::Address sourceAddress )
    {
        // See HJBootloader BootProtocol.h:
        constexpr uint8_t bootProtocolRevision = 8;

        // The SDUDisplay and SDUSupport Nodes do not respond to Boot messages for a few reasons:
        // 1) They cannot be reprogrammed by HJProgrammer so does not need to reset to boot.
        // 2) They cannot be reprogrammed over CAN by the Software Update process, so it shouldn't
        //    count as far as the SoftwareCompatibilityChecker is concerned (the SDUConsole and API Nodes
        //    will respond on behalf of the unit). The best way to remove it is to have it not respond.
        // 3) Additionally to 2, an incompatible SDU Display will just not function, but there is value in
        //    having the Console and API functionality restored ie a partial replacement is better than nothing.
        // 4) Linux Node Identity doesn't implement the same Package record checks and defaulting as Win32 and STM32,
        //    so an unpackaged distribution will report all 0xFF, which would add complexity to handle (needlessly as
        //    per 2 and 3). It also means that Simulation would behave differently to the hardware target which impacts testing.
        if ( ( NodeIdentity::NodeType() == AVX3Types::NodeType::SDUDisplay ) ||
             ( NodeIdentity::NodeType() == AVX3Types::NodeType::SDUSupport ) )
        {
            return;
        }

        switch ( message.MessageID )
        {
        case HJTypes::BootMessageID::CommandResetProcessor:
        {
            // Only allow command RESET when NOT Operational.
            // Note that Auto Test will send HWV Command Blocks which do not have this restriction.
            if ( !OperatingConditionManager::IsOperational() )
            {
                // Key is 5 ASCII readable bytes
                char key[6];
                memset( key, '\0', sizeof( key ) );
                memcpy( key, message.Data.Data(), Math::Min<uint32_t>( message.Data.Count(), sizeof( key ) - 1 ) );
                if ( strcmp( key, uPDriver::ResetUnlockKey ) != 0 )
                {
                    // Not the universal reset unlock key, check further...
                    // Prefix is 2 ASCII readable bytes
                    char exceptionKeyPrefix[_ResetExceptionKeyPrefixLength + 1];
                    memset( exceptionKeyPrefix, '\0', sizeof( exceptionKeyPrefix ) );
                    memcpy( exceptionKeyPrefix, message.Data.Data(),
                            Math::Min<uint32_t>( message.Data.Count(), sizeof( exceptionKeyPrefix ) - 1 ) );
                    if ( strcmp( exceptionKeyPrefix, uPDriver::ResetExceptionKeyPrefix ) == 0 )
                    {
                        // Unpack the rest.
                        HamJet::Data::Utilities::Unpacker unpacker( ( message.Data.Data() )+ _ResetExceptionKeyPrefixLength,
                                                                    HJProtocol::BootMessage::DataCapacity - _ResetExceptionKeyPrefixLength );
                        HJTypes::GUID32 exceptionNodeGUID = unpacker.GetUInt32();
                        if ( exceptionNodeGUID == Identity::NodeIdentity::NodeGUID() )
                        {
                            // Matches the exception GUID! Do nothing.
                        }
                        else
                        {
                            // Issue the reset
                            uPDriver::GetInstance()->Reset( HJTypes::ResetType::ToBoot );
                        }
                    }
                }
                else
                {
                    // Issue the reset
                    uPDriver::GetInstance()->Reset( HJTypes::ResetType::ToBoot );
                }
            }
            else
            {
                // Not safe to reset
            }
            break;
        }
        case HJTypes::BootMessageID::CommandPingBoot:
        {
            // Respond to Boot Pings with a Boot Pong containing the "BootGUID".
            // which is the NodeGUID in application-land. This is required so that
            // SDU software updates can detect all Nodes (whether in Boot or App) uniformly.
            // See AVX3Bootloaders Boot.cpp for the canonical implementation that this needs to mimic.
            HJTypes::GUID32 nodeGUID = Identity::NodeIdentity::NodeGUID();
            // Boot.cpp: " To help reduce this we try to stagger the responses of the Nodes:
            // Thus, 'findMatch' is used to randomize which 'Find Nodes' command a Node will respond to."
            uint8_t findMatch = ( ( (uint8_t)( nodeGUID >> 8 ) ) ^ ( (uint8_t)nodeGUID ) ) & 7;
            if ( ( message.Sequence & 7 ) == findMatch )
            {
                uint8_t data[HJProtocol::BootMessage::DataCapacity];
                HamJet::Data::Utilities::Packer packer( data, HJProtocol::BootMessage::DataCapacity );
                packer.AddUInt8( bootProtocolRevision );
                packer.AddUInt32( nodeGUID );
                // This byte is un-used at this stage, and the Bootloader fills with 0:
                packer.AddUInt8( 0 );

                Collections::Blob blob;
                blob.Set( data, HJProtocol::BootMessage::DataCapacity );

                HJProtocol::BootMessage response( HJTypes::BootMessageID::ResponseBootPong, message.Sequence, &blob );
                Network::NetworkService::Send( &response, sourceNetwork );
            }
            break;
        }
        case HJTypes::BootMessageID::CommandGetPackageVersion:
        {
            // Respond to Boot Command to Get Package Version with a response containing the Package Version.
            // This is required so that SDU software updates can detect all Nodes (whether in Boot or App) uniformly.
            // See AVX3Bootloaders Boot.cpp for the canonical implementation that this needs to mimic.
            HamJet::Data::Utilities::Unpacker unpacker( message.Data.Data(), message.Data.Count() );
            HJTypes::GUID32 targetNodeGUID = unpacker.GetUInt32();
            if ( Identity::NodeIdentity::NodeGUID() == targetNodeGUID )
            {
                // It's asking about us! Deviate from the Bootloader behaviour and just let NodeIdentity
                // report our PackageVersion, even in the case of an invalid record. This allows all bytes
                // set to 0xFF to indicate absolutely no application.
                uint8_t data[HJProtocol::BootMessage::DataCapacity];
                HamJet::Data::Utilities::Packer packer( data, HJProtocol::BootMessage::DataCapacity );
                Identity::PackageVersion packageVersion = Identity::NodeIdentity::PackageVersion();
                packer.AddUInt16( packageVersion.Set );
                // Limit the build to 20 bits:
                uint32_t build = HamJet::RTE::Math::Min( packageVersion.Build, 0xFFFFFu );
                packer.Add( build, 20 );
                // And limit the stage to 4 bits:
                uint8_t stage = HamJet::RTE::Math::Min<uint8_t>( (uint8_t)packageVersion.Stage, 0xF );
                packer.Add( stage, 4 );
                packer.AddUInt8( packageVersion.Patch );

                Collections::Blob blob;
                blob.Set( data, HJProtocol::BootMessage::DataCapacity );

                HJProtocol::BootMessage response( HJTypes::BootMessageID::ResponsePackageVersion, message.Sequence, &blob );
                Network::NetworkService::Send( &response, sourceNetwork );
            }
            break;
        }
        default:
            // Do nothing: We don't handle any other part of Boot Protocol.
            // In fact, we deliberately don't handle CommandFindNodes, as we don't
            // want to show up in HJProgrammer!
            break;
        }
    }


    void CommonCommandHandler::HandleHWVCommandBlock( const HJProtocol::HWVCommandBlock& commandBlock,
                                                        Network::NetworkPortReference sourceNetwork,
                                                        ISO11783Protocol::Address sourceAddress )
    {
        if ( _commandSource == ISO11783Protocol::Address::AddressNull )
        {
            _commandSource = sourceAddress;
            _command.Position = 0;
        }

        if ( _commandSource == sourceAddress )
        {
            // Copy each character from the command block into the Text line corresponding to the
            // HVW Server sending the command block
            for ( uint32_t i = 0; i < commandBlock.EncodedSize(); i++ )
            {
                uint8_t dataByte = commandBlock.Block.Byte(i);

                if ( dataByte != '\n' )
                {
                    // Copy into our message-assembly space...
                    if ( _command.Position < (_command.Capacity - 1) )
                    {
                        _command.Data[_command.Position++] = (char)dataByte;
                    }
                }
                else
                {
                    // Process the assembled message...
                    _command.Data[_command.Position] = '\0';

                    if ( strcasecmp( _command.Data, "PING" ) == 0 )
                    {
                        StringHelper::Format( _command.Data, _command.Capacity, "%09u.%u: PING",
                                            (uint32_t)Identity::NodeIdentity::UnitGUID(), (uint32_t)Identity::NodeIdentity::NodeNumber() );
                        _command.Position = strlen(_command.Data);
                    }
                    else if ( strcasecmp( _command.Data, "pools?" ) == 0 )
                    {
                        DataLink::RXCANFramePool::DisplayMetrics("--- DataLink::RXCANFramePool ---");
                        DataLink::TXCANFramePool::DisplayMetrics("--- DataLink::TXCANFramePool ---");
                        ISO11783::PDUPool::DisplayMetrics("--- ISO11783::PDUPool ---");
                        DataLink::FastPacketDatablockPool::DisplayMetrics("--- DataLink::DatablockPool ---");
                        {
                            HJProtocol::PoolCounters counters;
                            counters.RXCANFramePoolMaxClaimed = DataLink::RXCANFramePool::MaxClaimedCount();
                            counters.RXCANFramePoolRejectedClaims = DataLink::RXCANFramePool::RejectedClaimCount();
                            counters.TXCANFramePoolMaxClaimed = DataLink::TXCANFramePool::MaxClaimedCount();
                            counters.TXCANFramePoolRejectedClaims = DataLink::TXCANFramePool::RejectedClaimCount();
                            counters.PDUPoolMaxClaimed = ISO11783::PDUPool::MaxClaimedCount();
                            counters.PDUPoolRejectedClaims = ISO11783::PDUPool::RejectedClaimCount();
                            Network::NetworkService::Send( &counters, sourceNetwork );
                            // Don't echo
                            _command.Position = 0;
                        }
                    }
                    else if ( strcasecmp( _command.Data, "port?" ) == 0 )
                    {
                        Network::NetworkService::DumpCounters();
                        // Don't echo
                        _command.Position = 0;
                    }
                    else if ( strncasecmp( _command.Data, "PortID", 6 ) == 0 )
                    {
                        // Extract Port ID and send comms counters on the network if it exists
                        if ('0' <= _command.Data[6] && _command.Data[6] <= '9' && _command.Data[7] == '\0')
                        {
                            Network::BusPortID portID = static_cast<Network::BusPortID>(_command.Data[6] - '0');
                            HJProtocol::PortCounters counters;
                            DataLink::BusPort* pport = Network::NetworkStack::BusPort( portID );
                            if ( pport != nullptr )
                            {
                                counters.PortID = HamJet::Data::Utilities::Enum::Value( portID );
                                pport->GetCounters( counters );
                                Network::NetworkService::Send( &counters, sourceNetwork );
                                // Don't echo
                                _command.Position = 0;
                            }
                        }
                    }
                    else if ( strcasecmp( _command.Data, "reset?" ) == 0 )
                    {
                        static bool do2ndHalfOfLine = false;

                        HJProtocol::HWVDataBlock resetData;
                        uint8_t response[8];
                        uPDriver* puPDriver = uPDriver::GetInstance();

                        // Try to get this as human-readable text
                        response[0] = (uint8_t)puPDriver->LastReset + 0x30;
                        response[1] = '\n';
                        // This is just raw numbers - otherwise it wouldn't fit in one message
                        // Use CANLogger to view the data...
                        if (do2ndHalfOfLine && Trace::AssertionLine() > UINT16_MAX)
                        {
                            // Yes, this bit is f'ugly - but I didn't want to send 2 messages
                            response[2] = (uint8_t)(Trace::AssertionLine() >> 16);
                            response[3] = (uint8_t)(Trace::AssertionLine() >> 24);
                        }
                        else
                        {
                            response[2] = (uint8_t)(Trace::AssertionLine());
                            response[3] = (uint8_t)(Trace::AssertionLine() >> 8);
                        }
                        do2ndHalfOfLine = !do2ndHalfOfLine;
                        // I would love to do this:
                        //      *((AssertionReferenceType*)(&resetData.Block[4])) = Trace::AssertionReference();
                        // And I believe I should be able to - But the Linux build won't let me!!!
                        // It's because of GCC's strict pointer aliasing rules - C++20's std::bit_cast is what we really want.
                        response[4] = (uint8_t)((uint32_t)Trace::AssertionReference());
                        response[5] = (uint8_t)((uint32_t)Trace::AssertionReference() >> 8);
                        response[6] = (uint8_t)((uint32_t)Trace::AssertionReference() >> 16);
                        response[7] = (uint8_t)((uint32_t)Trace::AssertionReference() >> 24);

                        resetData.Block.Set( response, 8 );
                        Network::NetworkService::Send( &resetData, sourceNetwork );
                        // Don't echo
                        _command.Position = 0;
                    }
                    else if ( strncasecmp( _command.Data, "reset=", 6 ) == 0 )
                    {
                        // Reset even if we're currently operational! HLDM #468
                        // This is deliberately like this so that the Auto Tests can inject resetting faults into the system.
                        // Note that HJProgrammer sends a BootMessage, not a HWVCommandBlock: --do_reset will still only work when not Operational.
                        uPDriver::GetInstance()->Reset( (HJTypes::ResetType)(_command.Data[6] - 0x30) );
                    }
                    else if ( strcasecmp( _command.Data, "uptime?" ) == 0 )
                    {
                        // Reply in seconds and limit to 7 digits to keep it in a single frame
                        StringHelper::Format(_command.Data, _command.Capacity, "%d", (Timing::SystemTick::GetTickCount() / 1000) % 10000000 );
                        _command.Position = strlen(_command.Data);
                    }
                    else if ( strncasecmp( _command.Data, "cycle=", 6 ) == 0 )
                    {
                        // Allow power cycles even if we're currently operational! This is here to allow remote recovery of a misbehaving rig.
                        // This is ONLY allowed in the case that this is Development or Beta code:
                        // This functionality should never be exposed on a customer's boat!
                        HJTypes::VersionStage stage = Identity::NodeIdentity::PackageVersion().Stage;
                        if ( ( stage == HJTypes::VersionStage::InDevelopment ) ||
                             ( stage == HJTypes::VersionStage::Beta ) )
                        {
                            // Note that this means the user has to know the different PowerSupplyRoles to use this functionality effectively
                            PowerSupplyManager::StartPowerCycle( static_cast<PowerSupplyRole>( _command.Data[6] - 0x30 ) );
                        }
                        // Don't echo
                        _command.Position = 0;
                    }
                    else
                    {
                        // Unrecognised command - Don't echo
                        _command.Position = 0;
                    }

                    // Send reply (if any)
                    if (_command.Position > 0)
                    {
                        _command.Data[_command.Position++] = '\n';
                    }
                    SendDataInBlocks( _command, sourceNetwork );

                    // Clear the buffer
                    _command.Position = 0;
                    // Clear the 'receive-from' address
                    _commandSource = ISO11783Protocol::Address::AddressNull;

                    // Break out of the byte-processing 'for' loop (means we ignore the
                    // rest of this Rx'ed frame)
                    break;
                }
            }
        }
    }


    void CommonCommandHandler::HandleHWVCommand( const HJProtocol::HWVCommand& command,
                                                 Network::NetworkPortReference sourceNetwork,
                                                 ISO11783Protocol::Address sourceAddress )
    {
        // Echo the Command straight back as Data
        EchoCommand( command, sourceNetwork );
    }



    bool CommonCommandHandler::HandleReformatNVFileSystemRequest( Network::NetworkPortReference sourceNetwork,
                                                                  ISO11783Protocol::Address destinationAddress,
                                                                  ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // NV Reformat NV File System Requests MUST be to a specific address - can't be to 'Broadcast' or 'Null Address'
        if ( destinationAddress > ISO11783Protocol::AddressLast )
        {
            // DO NOT ACKNOWLEDGE! Simply ignore it and hope it goes away...
            return false;
        }
        if ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating )
        {
            if ( FileSystemManager::ReformatNVFileSystem() )
            {
                ack.ControlByte = ISO11783Types::AcknowledgementType::ACK;
            }
            else
            {
                // The reformat was not successful, let the requester know that it was denied
                ack.ControlByte = ISO11783Types::AcknowledgementType::NACK_AD;
            }
        }
        else
        {
            // We are in the wrong operating condition to allow this to happen
            ack.ControlByte = ISO11783Types::AcknowledgementType::NACK_Busy;
        }
        // We ensure an acknowledgement is sent here as this is a request to perform an action that does not require a specific message
        // in response. The GroupFunctionManager is setup to handle acknowledgements with the GroupFunction::HandleAcknowledge() to allow
        // the requester to know the result of the action.
        return true;
    }

    void CommonCommandHandler::SendDataInBlocks( const TextLine& data, Network::NetworkPortReference network )
    {
        const char* pdataPosition = data.Data;
        uint32_t bytesLeftToSend = data.Position;
        uint32_t bytesToSend = 0;

        while (bytesLeftToSend > 0)
        {
            // Determine how many bytes to send
            if (bytesLeftToSend > HJProtocol::HWVDataBlock::BlockCapacity )
            {
                bytesToSend = HJProtocol::HWVDataBlock::BlockCapacity;
            }
            else
            {
                bytesToSend = bytesLeftToSend;
            }

            // Send Data Block PG message - NOTE that we ALWAYS send a full Block (this is what HWVDataBlock used to do)...
            HJProtocol::HWVDataBlock dataBlock;
            dataBlock.Block.Set( (uint8_t*)pdataPosition, HJProtocol::HWVDataBlock::BlockCapacity );
            // Pad out the Block if necessary...
            for ( uint_fast8_t i = bytesToSend; i < HJProtocol::HWVDataBlock::BlockCapacity; i++ )
            {
                dataBlock.Block.SetByte( i, '\0' );
            }

            Network::NetworkService::Send( &dataBlock, network );

            pdataPosition += bytesToSend;
            bytesLeftToSend -= bytesToSend;
        }
    }


    void CommonCommandHandler::EchoCommand( const HJProtocol::HWVCommand& command,
                                            Network::NetworkPortReference network )
    {
        // Send Data PG message
        HJProtocol::HWVData data( const_cast<Collections::Blob*>(&command.Text) );
        Network::NetworkService::Send( &data, network );
    }

}
// namespace AVX3
