/// A static class that does the programming operation.
///

// Includes
#include "Programmer.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Collections/Blob.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HJHAL/uPInternalFlashLayout.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Characteristics;


// Class Implementation
NetworkPortReference Programmer::_programmingNetwork( NoNetwork );
HJTypes::PercentageShort Programmer::_progress( HJTypes::PercentageShort::Error );
Programmer::State Programmer::_state( Programmer::State::Inactive );
Programmer::NodeIdentity Programmer::_programmingNodeIdendity;
Programmer::UPProgrammingInfo Programmer::_uPProgrammingInfo;
Programmer::SectorsToBeProgrammed Programmer::_sectorsToBeProgrammed;
uint_fast8_t Programmer::_totalSectionToProgram;
uint_fast8_t Programmer::_numberOfRetries;
HamJet::RTE::Timing::ExpiryTimer  Programmer::_timer;

void Programmer::Tick()
{
    if ( _timer.IsExpired() )
    {
        Trace::WriteLine( "Programmer Timeout on state %d on node GUID %u", _state, _programmingNodeIdendity.NodeGUID.BaseValue() );
        if ( _numberOfRetries < _MaximumNumberOfRetries )
        {
            // Retry Abort when last abort timed out.
            // Otherwise retry programming starting from AttemptSelect.
            if ( _state != State::Abort )
            {
                SetState( State::AttemptSelect );
            }
            else
            {
                SetState( State::Abort );
            }
            _numberOfRetries++;
        }
        else if ( _state == State::Abort )
        {
            Trace::WriteLine( "Failed to abort." );
            SetState( State::Error );
        }
        else
        {
            Trace::WriteLine( "Maximum retires reached. Abort now." );
            SetState( State::Abort );
        }
    }
}

void Programmer::Start( HJTypes::GUID32 nodeGUID, NetworkPortReference networkReference )
{
    Trace::WriteLine( "%s, GUID: %u", __FUNCTION__, nodeGUID.BaseValue() );

    if ( IsInRange( nodeGUID ) )
    {
        _programmingNetwork = networkReference;
        _progress = HJTypes::PercentageShort::Minimum;
        _programmingNodeIdendity = NodeIdentity();
        _programmingNodeIdendity.NodeGUID = nodeGUID;
        _uPProgrammingInfo = UPProgrammingInfo();
        _totalSectionToProgram = 0;
        _numberOfRetries = 0;
        AppletRunner::SetNetwork( networkReference );

        // Start with selecting a node.
        SetState( State::AttemptSelect );
    }
    else
    {
        SetState( State::Error );
    }
}

void Programmer::Stop()
{
    Trace::WriteLine( __FUNCTION__ );
    SetState( State::Inactive );
}

HJTypes::PercentageShort Programmer::Progress()
{
    // PENDING: Check with Adam on the percentage feedback HMI
    constexpr auto Zero = Convert::ConstantTo<HJTypes::PercentageShort>( 0 );
    constexpr auto SelectingOverallPercentage = Convert::ConstantTo<HJTypes::PercentageShort>( 2 );
    constexpr auto CheckingCRCOverallPercentage = Convert::ConstantTo<HJTypes::PercentageShort>( 8 );
    constexpr auto ProgrammingOverallPercentage = Convert::ConstantTo<HJTypes::PercentageShort>( 80 );
    constexpr auto VerifyingOverallPercentage = Convert::ConstantTo<HJTypes::PercentageShort>( 8 );
    constexpr auto DeselectingOverallPercentage = Convert::ConstantTo<HJTypes::PercentageShort>( 1 );
    constexpr auto DeselectedOverallPercentage = Convert::ConstantTo<HJTypes::PercentageShort>( 1 );

    static_assert( SelectingOverallPercentage +
                   CheckingCRCOverallPercentage +
                   ProgrammingOverallPercentage +
                   VerifyingOverallPercentage +
                   DeselectingOverallPercentage +
                   DeselectedOverallPercentage == Convert::ConstantTo<HJTypes::PercentageShort>( 100 ),
                   "All states do not add up to 100%." );

    switch ( _state )
    {
    case State::Inactive:
        _progress = HJTypes::PercentageShort::Error;
        break;
    case State::AttemptSelect:
        _progress = SelectingOverallPercentage;
        break;
    case State::CheckingCRC:
        _progress = SelectingOverallPercentage +
            CheckingCRCOverallPercentage;
        break;
    case State::Programming:
        _progress = SelectingOverallPercentage +
            CheckingCRCOverallPercentage +
            Convert::ScaleToReducedRange( Convert::FractionTo<HJTypes::PercentageShort>( ( _totalSectionToProgram -
                                                                                           _sectorsToBeProgrammed.Count() ) * 100,
                                                                                           _totalSectionToProgram ),
                                          Zero, ProgrammingOverallPercentage );
        break;
    case State::Verify:
        _progress = SelectingOverallPercentage +
            CheckingCRCOverallPercentage +
            ProgrammingOverallPercentage +
            VerifyingOverallPercentage;
        break;
    case State::AttemptDeselect:
        _progress = SelectingOverallPercentage +
            CheckingCRCOverallPercentage +
            VerifyingOverallPercentage +
            DeselectingOverallPercentage;
        break;
    case State::Deselected:
        _progress = HJTypes::PercentageShort::OK;
        break;
    case State::Abort:
        // Do nothing.
        break;
    case State::Error:
        _progress = HJTypes::PercentageShort::Error;
        break;
    default:
        _progress = HJTypes::PercentageShort::Error;
        _DEBUG_ASSERT_( false );
        break;
    }

    Trace::WriteLineIf( _progress == HJTypes::PercentageShort::Error, "Programmer report Error. State %d", _state );

    return _progress;
}

void Programmer::HandleBootMessage( const HJProtocol::BootMessage & message, NetworkPortReference sourceNetwork,
    ISO11783Protocol::Address sourceAddress )
{
    if ( _state == State::Inactive )
    {
        // Not processing any messages while inactive.
        return;
    }

    if ( ( _state == State::AttemptSelect ) && ( message.MessageID == HJTypes::BootMessageID::ResponseSelected ) )
    {
        _programmingNodeIdendity.AssignFromBootMessage( message );
        Trace::WriteLine( "Node Selected. PF:%d, uT:%d, ED:%d, AP:%d",
            _programmingNodeIdendity.NodeProductFamily,
            _programmingNodeIdendity.NodeuPType,
            _programmingNodeIdendity.NodeEnvDescriptor,
            _programmingNodeIdendity.NodeAppType );

        if ( _programmingNodeIdendity.NodeProductFamily != HJTypes::ProductFamily::AVX3 )
        {
            // Not an AVX3 node!
            SetState( State::Abort );
        }
        else
        {
            SetState( State::CheckingCRC );
        }
    }
    else if ( ( _state == State::AttemptDeselect ) && ( message.MessageID == HJTypes::BootMessageID::ResponseDeselected ) )
    {
        // Response doesn't come with GUID. Assume it is the one we asked for.
        Trace::WriteLine( "Node Deselected. GUID:%u", _programmingNodeIdendity.NodeGUID.BaseValue() );
        SetState( State::Deselected );
    }
    else if ( _state == State::CheckingCRC || _state == State::Verify )
    {
        HandleBootCRCMessages( message );
    }
    else if ( _state == State::Programming )
    {
        HandleBootProgrammingMessages( message );
    }
    else if ( ( _state == State::Abort ) && ( message.MessageID == HJTypes::BootMessageID::ResponseDeselected ) )
    {
        // Abort success!
        SetState( State::Error );
    }
    else
    {
        // We are not expecting to receive anything else.
        // But in the case of a timeout, we may. Just ignore it.
    }

}

void Programmer::NodeIdentity::AssignFromBootMessage( const HJProtocol::BootMessage& message )
{
    Unpacker unpacker( message.Data.Data(), message.Data.Count() );
    NodeProductFamily = ( HJTypes::ProductFamily )unpacker.GetUInt8();
    NodeuPType = ( HJTypes::uPType )unpacker.GetUInt8();
    NodeEnvDescriptor = ( AVX3Types::EnvironmentDescriptor )unpacker.GetUInt16();
    NodeAppType = ( AVX3Types::AppType )unpacker.GetUInt16();
}

void Programmer::SetState( State state )
{
    Trace::WriteLine( "Programmer::SetState from %d to %d", _state, state );
    _state = state;
    switch ( state )
    {
    case State::AttemptSelect:
        _timer.Start( _TimeOutPerActionInMs );
        AppletRunner::Reset();
        SelectNode();
        break;
    case State::CheckingCRC:
        _timer.Start( _TimeOutCheckingCRCInMs );
        CheckCRC();
        break;
    case State::AttemptDeselect:
        _timer.Start( _TimeOutPerActionInMs );
        DeselectNode();
        break;
    case State::Programming:
        _timer.Start( _TimeOutPerSectionProgrammingInMs );
        ProgramNode();
        break;
    case State::Verify:
        _timer.Start( _TimeOutCheckingCRCInMs );
        CheckCRC();
        break;
    case State::Abort:
        _timer.Start( _TimeOutPerActionInMs );
        AppletRunner::Reset();
        DeselectNode();
        break;
    case State::Deselected:
    case State::Error:
        _timer.Stop();
        AppletRunner::Reset();
        break;
    case State::Inactive:
    default:
        _timer.Stop();
        AppletRunner::Reset();
        // Not handled
        break;
    }
}

void Programmer::SelectNode()
{
    Trace::WriteLine( __FUNCTION__ );
    uint8_t data[HamJet::Protocols::HJProtocol::BootMessage::DataCapacity]{};
    HamJet::RTE::Collections::Blob blob;

    Packer packer( data, HJProtocol::BootMessage::DataCapacity );
    packer.AddUInt32( _programmingNodeIdendity.NodeGUID );
    blob.Set( data, HJProtocol::BootMessage::DataCapacity );

    // Sequence number is not used here.
    HJProtocol::BootMessage command( HJTypes::BootMessageID::CommandSelect, 0, &blob );
    NetworkService::Send( &command, _programmingNetwork );
    // If this (or the response) fails to get through, it will retry after _TimeOutPerActionInMs
}

void Programmer::CheckCRC()
{
    if ( SetupuPPrgrammingInfo() )
    {
        _sectorsToBeProgrammed.Clear();

        Packer packer( _uPProgrammingInfo.ExtraProgramInfo, Applet::ExtraProgrammingInfoLength );
        packer.AddUInt32( _uPProgrammingInfo.CurrentImageAddress );
        packer.AddUInt32( _uPProgrammingInfo.WriteSize );

        Trace::WriteLine( "Check CRC of %u", _uPProgrammingInfo.CurrentImageAddress );

        if ( !AppletRunner::Setup( Applet::AppletType::CRC, _programmingNodeIdendity.NodeuPType, _uPProgrammingInfo.ExtraProgramInfo,
             nullptr, 0, 0, 0 ) )
        {
            Trace::WriteLine( "Failed to Start Next CRC" );
            SetState( State::Abort );
        }
    }
    else
    {
        Trace::WriteLine( "Unsupported micro selected" );
        SetState( State::Abort );
    }

}

void Programmer::ProgramNode()
{
    uint32_t page, offset;
    _uPProgrammingInfo.CurrentImageAddress = *_sectorsToBeProgrammed.Item( 0 );

    if (uPInternalFlashLayout::CalculatePage( _programmingNodeIdendity.NodeuPType, _uPProgrammingInfo.CurrentImageAddress, page ) &&
        uPInternalFlashLayout::CalculateOffset( _programmingNodeIdendity.NodeuPType, _uPProgrammingInfo.CurrentImageAddress, offset ) )
    {
        Packer packer( _uPProgrammingInfo.ExtraProgramInfo, Applet::ExtraProgrammingInfoLength );
        packer.AddUInt16( page );
        packer.AddUInt16( offset >> 16 );
        packer.AddUInt16( offset );
        packer.AddUInt16( DetermineWriteSize() );

        Trace::WriteLine( "Programming page %u, offset %u, amount %u", page, offset, DetermineWriteSize() );

        if ( !AppletRunner::Setup( Applet::AppletType::EraseAndProgram, _programmingNodeIdendity.NodeuPType,
             _uPProgrammingInfo.ExtraProgramInfo, _uPProgrammingInfo.ImageData.pData,
             ( _uPProgrammingInfo.CurrentImageAddress - _uPProgrammingInfo.ImageData.StartAddress ),
               _uPProgrammingInfo.ImageData.DataCount, DetermineWriteSize() ) )
        {
            Trace::WriteLine( "Failed to Start Programming" );
            SetState( State::Abort );
        }
        _timer.Start( _TimeOutPerSectionProgrammingInMs );
    }
    else
    {
        Trace::WriteLine( "Failed to get Page and Offset" );
        SetState( State::Abort );
    }
}

void Programmer::DeselectNode()
{
    Trace::WriteLine( __FUNCTION__ );
    uint8_t data[HamJet::Protocols::HJProtocol::BootMessage::DataCapacity]{};
    HamJet::RTE::Collections::Blob blob;

    Packer packer( data, HJProtocol::BootMessage::DataCapacity );
    packer.AddUInt32( _programmingNodeIdendity.NodeGUID );
    blob.Set( data, HJProtocol::BootMessage::DataCapacity );

    // Sequence number is not used here.
    HJProtocol::BootMessage command( HJTypes::BootMessageID::CommandDeselect, 0, &blob );
    NetworkService::Send( &command, _programmingNetwork );
    // If this (or the response) fails to get through, it will timeout and retry
}

bool Programmer::SetupuPPrgrammingInfo()
{
    bool success = true;
    if ( _programmingNodeIdendity.NodeuPType == HamJet::Types::HJTypes::uPType::STM32F3xx )
    {
        _uPProgrammingInfo.WriteSize = HamJet::Drivers::uPInternalFlashLayout::STM32F3xxWriteSize;
        _uPProgrammingInfo.FlashSize = HamJet::Drivers::uPInternalFlashLayout::STM32F3xxFlashCapacity;
        _uPProgrammingInfo.FlashStartAddress = HamJet::Drivers::uPInternalFlashLayout::STM32F3xxFlashStartAddress;
    }
    else if ( _programmingNodeIdendity.NodeuPType == HamJet::Types::HJTypes::uPType::STM32F4xx )
    {
        _uPProgrammingInfo.WriteSize = HamJet::Drivers::uPInternalFlashLayout::STM32F4xxWriteSize;
        _uPProgrammingInfo.FlashSize = HamJet::Drivers::uPInternalFlashLayout::STM32F4xxFlashCapacity;
        _uPProgrammingInfo.FlashStartAddress = HamJet::Drivers::uPInternalFlashLayout::STM32F4xxFlashStartAddress;
    }
    else
    {
        Trace::WriteLine( "Node Type %d is not recognised", _programmingNodeIdendity.NodeuPType );
        success = false;
    }

    if ( !ImageLoader::FindAndPrepareMatchingImage( _programmingNodeIdendity.NodeuPType,
         _programmingNodeIdendity.NodeAppType,
         _programmingNodeIdendity.NodeEnvDescriptor,
         _uPProgrammingInfo.ImageData ) )
    {
        Trace::WriteLine( "Failed to find image" );
        success = false;
    }
    else
    {
        _uPProgrammingInfo.CurrentImageAddress = _uPProgrammingInfo.ImageData.StartAddress;
    }
    return success;
}

void Programmer::HandleBootCRCMessages( const HJProtocol::BootMessage& message )
{
    if ( !AppletRunner::IsExpectedResponse( message.Sequence ) )
    {
        // Ignore this message. It's possible the AppletRunner retried too soon,
        // in which case we don't want to double trigger anything.
        return;
    }

    if ( _state == State::CheckingCRC || _state == State::Verify )
    {
        if ( message.MessageID == HJTypes::BootMessageID::ResponseStarted )
        {
            /// Node is ready to receive, write the next section of Applet to node
            AppletRunner::RunApplet( ProgrammingLocalSDUConsoleNode() );
        }
        else if ( message.MessageID == HJTypes::BootMessageID::ResponseCRC )
        {
            /// Check that the CRC of the data sent is correct
            /// This forces us to wait for slower nodes so ensuring that our
            /// fast transmit rate does not overflow their message buffers...
            Unpacker unpacker( message.Data.Data(), message.Data.Count() );
            AppletRunner::HandleMessageCRC( unpacker.GetUInt32() );
        }
        else if ( message.MessageID == HJTypes::BootMessageID::ResponseDone )
        {
            bool continueChecking = true;
            Unpacker unpacker( message.Data.Data(), message.Data.Count() );
            /// CRC the image vs the actual image
            CRC32STM crc( &_uPProgrammingInfo.ImageData.pData[_uPProgrammingInfo.CurrentImageAddress - _uPProgrammingInfo.ImageData.StartAddress],
                          DetermineWriteSize() );
            if ( crc.Hash() != unpacker.GetUInt32() )
            {
                if ( !_sectorsToBeProgrammed.Add( _uPProgrammingInfo.CurrentImageAddress ) )
                {
                    Trace::WriteLine( "Too many sectors to program" );
                    continueChecking = false;
                }
            }

            if ( continueChecking )
            {
                /// Move on to next section
                _uPProgrammingInfo.CurrentImageAddress += _uPProgrammingInfo.WriteSize;
                if ( ( _uPProgrammingInfo.CurrentImageAddress -
                       _uPProgrammingInfo.ImageData.StartAddress ) < _uPProgrammingInfo.ImageData.DataCount )
                {
                    Packer packer( _uPProgrammingInfo.ExtraProgramInfo, Applet::ExtraProgrammingInfoLength );
                    packer.AddUInt32( _uPProgrammingInfo.CurrentImageAddress );
                    packer.AddUInt32( DetermineWriteSize() );

                    Trace::WriteLine( "Check CRC of %u, size %u", _uPProgrammingInfo.CurrentImageAddress, DetermineWriteSize() );

                    if ( !AppletRunner::Setup( Applet::AppletType::CRC, _programmingNodeIdendity.NodeuPType, _uPProgrammingInfo.ExtraProgramInfo,
                         nullptr, 0, 0, 0 ) )
                    {
                        Trace::WriteLine( "Failed to Start Next CRC" );
                        SetState( State::Abort );
                    }
                    else
                    {
                        _timer.Start( _TimeOutPerSectionProgrammingInMs );
                    }
                }
                else
                {
                    if ( !_sectorsToBeProgrammed.IsEmpty() )
                    {
                        if ( _state == State::CheckingCRC )
                        {
                            /// If there are sections where the CRC doesn't match then these should be
                            /// reprogrammed with the stored image
                            Trace::WriteLine( "Number of sectors to be programmed %u", _sectorsToBeProgrammed.Count() );
                            Trace::WriteLine( "start programming" );
                            _totalSectionToProgram = _sectorsToBeProgrammed.Count();
                            SetState( State::Programming );
                        }
                        else if ( _state == State::Verify )
                        {
                            /// After programming if there are still sections where the CRC doesn't
                            /// match something went wrong
                            Trace::WriteLine( "Failed to verify image there are %u invalid sectors", _sectorsToBeProgrammed.Count() );
                            SetState( State::Abort );
                        }
                        else
                        {
                            // We should never reach this.
                            _DEBUG_ASSERT_( false );
                        }
                    }
                    else
                    {
                        /// Either there is nothing to program or the programming successful
                        /// completed and we can move on
                        SetState( State::AttemptDeselect );
                    }
                }
            }
            else
            {
                SetState( State::Abort );
            }
        }
        else
        {
            // We are not expected to receive anything else.
            _DEBUG_ASSERT_( false );
        }
    }
}

void Programmer::HandleBootProgrammingMessages( const HJProtocol::BootMessage& message )
{
    if ( !AppletRunner::IsExpectedResponse( message.Sequence ) )
    {
        // Ignore this message. It's possible the AppletRunner retried too soon,
        // in which case we don't want to double trigger anything.
        return;
    }

    if ( _state == State::Programming )
    {
        if ( message.MessageID == HJTypes::BootMessageID::ResponseStarted )
        {
            AppletRunner::RunApplet( ProgrammingLocalSDUConsoleNode() );
        }
        else if ( message.MessageID == HJTypes::BootMessageID::ResponseCRC )
        {
            Unpacker unpacker( message.Data.Data(), message.Data.Count() );
            AppletRunner::HandleMessageCRC( unpacker.GetUInt32() );
        }
        else if ( message.MessageID == HJTypes::BootMessageID::ResponseDone )
        {
            /// Previous section was successful programmed, move on to next one
            _sectorsToBeProgrammed.RemoveAt( 0 );
            Trace::WriteLine( "progress %u", _progress.BaseValue() );

            /// Either write next section or verify that image has been written correctly
            if ( !_sectorsToBeProgrammed.IsEmpty() )
            {
                _numberOfRetries = 0;
                ProgramNode();
            }
            else
            {
                Trace::WriteLine( "Programming complete" );
                SetState( State::Verify );
            }
        }
        else
        {
            // We are not expected to receive anything else.
            _DEBUG_ASSERT_( false );
        }
    }
}

uint32_t Programmer::DetermineWriteSize()
{
    if ( ( _uPProgrammingInfo.CurrentImageAddress +
           _uPProgrammingInfo.WriteSize -
           _uPProgrammingInfo.ImageData.StartAddress ) > _uPProgrammingInfo.ImageData.DataCount )
    {
        return ( _uPProgrammingInfo.ImageData.DataCount -
                 ( _uPProgrammingInfo.CurrentImageAddress -
                 _uPProgrammingInfo.ImageData.StartAddress ) );
    }
    else
    {
        return _uPProgrammingInfo.WriteSize;
    }
}

bool Programmer::ProgrammingLocalSDUConsoleNode()
{
    return ( HJTypes::Convert::ToUnitGUID( _programmingNodeIdendity.NodeGUID ) == Identity::NodeIdentity::UnitGUID() ) &&
            ( ( HJTypes::Convert::ToNodeNumber( _programmingNodeIdendity.NodeGUID ) == 0 ) ||
            ( HJTypes::Convert::ToNodeNumber( _programmingNodeIdendity.NodeGUID ) == 1 ) );
}
