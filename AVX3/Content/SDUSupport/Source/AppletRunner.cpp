/// The Support Operation to load the applet immage for CRC
/// checking and programming.
/// Note that in the event that a message is dropped or an incorrect CRC is supplied as a response, it will continue retrying
/// from the last valid point indefinitely. It is up to the user to put a sensible timeout on programming overall.
///

// Includes
#include "AppletRunner.h"

#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Collections;

NetworkPortReference AppletRunner::_network( NoNetwork );
AppletRunner::State AppletRunner::_state( AppletRunner::State::NotInitialised );
Timing::ExpiryTimer AppletRunner::_expectedResponseTimer;
uint8_t AppletRunner::_expectedResponseSequenceNumber;
bool AppletRunner::_runSlow(false);
Applet AppletRunner::_applet;
WrapCounter<uint8_t> AppletRunner::_messageSequence( _MaxSequenceNumber, 0 );
uint32_t AppletRunner::_messagesSentPerBurst = 0;

void AppletRunner::SetNetwork( NetworkPortReference networkReference )
{
    _network = networkReference;
}

bool AppletRunner::IsExpectedResponse( uint8_t responseSequenceNumber )
{
    return ( responseSequenceNumber == _expectedResponseSequenceNumber );
}

bool AppletRunner::Setup( Applet::AppletType appletType, uPType nodeuPType, uint8_t* pextraInfo,
                          uint8_t* pdataImage, uint32_t imageOffset, uint32_t imagesize,
                          uint16_t writeSize )
{
    // Expected Entry: Any
    // Possible Exits: Not Initialised
    //                 Awaiting Started
    _expectedResponseTimer.Stop();

    if ( pextraInfo == nullptr )
    {
        Trace::WriteLine( "Invalid information used to setup applet" );
        return false;
    }

    bool setupOK = true;
    if ( _applet.Type != appletType ||
         _applet.NodeuPType != nodeuPType )
    {
        setupOK = _applet.Setup( appletType, nodeuPType, pextraInfo, pdataImage, imagesize, writeSize );
    }
    else
    {
        // Applet already loaded. The WriteSize may have changed on us however.
        // This assumes that if the Applet is the same, all the other data except the imageOffset is also the same
        _applet.SetWriteSize( writeSize );
    }

    if ( setupOK )
    {
        if ( _applet.TotalWriteSize() == 0 )
        {
            Trace::WriteLine( "%s,Total Applet size too big", __FUNCTION__ );
            _state = State::NotInitialised;
        }
        else
        {
            // Write down the next block of the Data Image
            _applet.ExtraInfoImage.StartWritingFrom( 0 );
            _applet.DataImage.StartWritingFrom( imageOffset );
            _messageSequence.Reset();
            SendStartWriteMessage();
        }
    }

    // If everything went OK, SendStartWriteMessage will have kicked us into AwaitingStarted
    return ( _state == State::AwaitingStarted );
}

void AppletRunner::RunApplet(bool slow /* =false */)
{
    // Expected Entry: Awaiting Started
    // Exit: Running
    if ( _state != State::AwaitingStarted )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    // We don't expect any responses while Running
    _expectedResponseTimer.Stop();
    _state = State::Running;
    _runSlow = slow;
}

bool AppletRunner::ProgramApp()
{
    // Expected Entry: Running
    // Possible Exits: Running
    //                 Awaiting CRC
    if ( _state != State::Running )
    {
        // We should not try to run this when we are not supposed to!
        _DEBUG_ASSERT_( false );
        return false;
    }

    bool success = true;
    if ( _applet.IsReady() )
    {
        if ( ( _applet.RemainingBytes() > 0 ) &&
             ( _messagesSentPerBurst < _MaximumMessagesPerBurst ) )
        {
            uint8_t data[HJProtocol::BootMessage::DataCapacity]{};
            Packer packer( data, HJProtocol::BootMessage::DataCapacity );

            // This will pack as much data from each Image as it can, in the order given.
            // Once the packer is full, the calls after that point will have no effect.
            // Once the Image has already been packed, future calls with that image will have no effect.
            PackProgramData( packer, _applet.AppletImage );
            PackProgramData( packer, _applet.ExtraInfoImage );
            PackProgramData( packer, _applet.DataImage );

            Blob blob;
            blob.Set( data, HJProtocol::BootMessage::DataCapacity );

            HJProtocol::BootMessage command( BootMessageID::CommandWrite, _messageSequence.Value(), &blob );
            _messageSequence.Increment();

            if ( NetworkService::Send( &command, _network ) )
            {
                _applet.AppletImage.ConfirmSent();
                _applet.ExtraInfoImage.ConfirmSent();
                _applet.DataImage.ConfirmSent();
                _messagesSentPerBurst++;
            }
            // else, the next call to Program we'll try the same block again
        }
        else
        {
            // The block is finished, start the process to get the CRC to confirm and continue
            SendGetCRCMessage();
        }
    }
    else
    {
        success = false;
    }
    return success;
}

void AppletRunner::Tick()
{
    if ( _state == State::Running )
    {
        if ( _runSlow )
        {
            static uint32_t slowCount = 1;
            // Note the first slow send is delayed by almost one cycle and that's OK.
            if ( ( slowCount % SlowFactor ) == 0 )
            {
                // Reset counter and continue.
                slowCount = 1;
                ProgramApp();
            }
            else
            {
                slowCount++;
                // Not yet, keep counting...
            }
        }
        else
        {
            ProgramApp();
        }
    }
    else if ( _expectedResponseTimer.IsExpired() )
    {
        if ( _state == State::AwaitingStarted )
        {
            Trace::WriteLine( "%s: No timely ResponseStarted from Node. Retrying...", __FUNCTION__ );
            SendStartWriteMessage();
        }
        else if ( _state == State::AwaitingCRC )
        {
            Trace::WriteLine( "%s: No timely ResponseCRC from Node. Retrying...", __FUNCTION__ );
            SendGetCRCMessage();
        }
        else if ( _state == State::AwaitingDone )
        {
            Trace::WriteLine( "%s: No timely ResponseDone from Node. Retrying...", __FUNCTION__ );
            SendGoMessage();
        }
        else
        {
            _DEBUG_ASSERT_( false );
        }
    }
    else
    {
        // Do nothing
    }
}

void AppletRunner::HandleMessageCRC( uint32_t receivedCRC )
{
    // Expected Entry: Awaiting CRC
    // Possible Exits: Awaiting Started
    //                 Awaiting Done
    if ( _state != State::AwaitingCRC )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    if ( receivedCRC == _applet.GetCRCOfBytesSent() )
    {
        // We're good! Continue to the next write block or finalise the write
        _applet.AppletImage.ConfirmKnownGood();
        _applet.ExtraInfoImage.ConfirmKnownGood();
        _applet.DataImage.ConfirmKnownGood();

        if ( _applet.RemainingBytes() > 0 )
        {
            SendStartWriteMessage();
        }
        else
        {
            SendGoMessage();
        }
    }
    else
    {
        // PENDING: Add a Diagnostic or something else here to track how often this is happening.
        // For now, the below line will make it into the log:
        Trace::WriteLine( "Message CRC not correct, rolling back to retry!" );
        // Roll-back all the Images to the last confirmed value
        _applet.AppletImage.RollBackToLastKnownGood();
        _applet.ExtraInfoImage.RollBackToLastKnownGood();
        _applet.DataImage.RollBackToLastKnownGood();
        // And try do this block again
        SendStartWriteMessage();
    }
}

void AppletRunner::Reset()
{
    _expectedResponseTimer.Stop();
    _state = State::NotInitialised;
    _applet.Setup( Applet::AppletType::Unknown, uPType::Unknown, nullptr, nullptr, 0, 0 );
}

void AppletRunner::SendStartWriteMessage()
{
    constexpr uint32_t startWriteSize = sizeof( uint16_t );
    uint8_t data[startWriteSize]{};
    Packer packer( data, startWriteSize );

    packer.AddUInt16( _applet.BytesSent() );

    Blob blob;
    blob.Set( data, startWriteSize );

    _expectedResponseSequenceNumber = _messageSequence.Value();
    HJProtocol::BootMessage command( BootMessageID::CommandStartWrite,
                                     _expectedResponseSequenceNumber, &blob );
    _messageSequence.Increment();
    _messagesSentPerBurst = 0;

    // If this fails to get through, it will retry
    NetworkService::Send( &command, _network );

    _state = State::AwaitingStarted;
    _expectedResponseTimer.Start( _WaitForResponseTimeInMs );
}

void AppletRunner::SendGetCRCMessage()
{
    constexpr uint32_t getCRCDataSize = sizeof( uint16_t );
    uint8_t data[getCRCDataSize]{};
    Packer packer( data, getCRCDataSize );
    packer.AddUInt16( _applet.BytesSent() );

    Blob blob;
    blob.Set( data, getCRCDataSize );

    _expectedResponseSequenceNumber = _messageSequence.Value();
    HJProtocol::BootMessage command( BootMessageID::CommandGetCRC,
                                     _expectedResponseSequenceNumber, &blob );
    _messageSequence.Increment();
    _messagesSentPerBurst = 0;

    NetworkService::Send( &command, _network );

    _state = State::AwaitingCRC;
    _expectedResponseTimer.Start( _WaitForResponseTimeInMs );
}

void AppletRunner::SendGoMessage()
{
    Blob blob;

    _expectedResponseSequenceNumber = _messageSequence.Value();
    HJProtocol::BootMessage command( BootMessageID::CommandGo,
                                     _expectedResponseSequenceNumber, &blob );
    _messageSequence.Increment();

    // If this fails to get through, it will timeout waiting for ResponseDone. PENDING: There might be smarter way to retry.
    NetworkService::Send( &command, _network );

    _state = State::AwaitingDone;
    _expectedResponseTimer.Start( _WaitForResponseTimeInMs );
}

void AppletRunner::PackProgramData( Packer& packer, Image& image )
{
    uint16_t bytesToPack = 0;
    if ( image.HasDataToSend() )
    {
        uint16_t availableSpace = HJProtocol::BootMessage::DataCapacity - packer.Size();
        uint16_t remainingBytesToPack = _applet.RemainingBytes() - _applet.BytesWaitingToBeSent();
        // Check against the total RemainingBytes too, as the remainingBytesToPack may be larger than
        // what we're allowed to write with a single run of the applet (aka WriteSize).
        // Use uint32_t Minimum to handle the case where there are a lot of bytes remaining in the image.
        // The result is still guaranteed to fit properly in a uint16_t.
        bytesToPack = Math::Min<uint32_t>( availableSpace, image.RemainingBytes(), remainingBytesToPack );
    }

    if ( bytesToPack > 0 )
    {
        packer.AddRange( image.DataToPack(), bytesToPack );
        image.ConfirmPacked( bytesToPack );
    }
}
