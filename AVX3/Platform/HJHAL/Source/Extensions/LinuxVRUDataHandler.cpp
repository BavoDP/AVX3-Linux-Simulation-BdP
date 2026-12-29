/// A DataHandler for Linux which uses a PipeDriver to send VRU PipeMessages.
/// All LinuxVRUDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxVRUDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;

namespace HamJet {
namespace Drivers
{
// Local routines
void RunVRUReactor( void * arg );

/// LinuxVRUDataHandler Constructor
///
LinuxVRUDataHandler::LinuxVRUDataHandler( const char* ppipeName, HamJet::RTE::Blocking::ISettable* prxEvent, HamJet::RTE::Blocking::ISettable* pupEvent )
{
    _notConnected = true;
    // Check that we're given good values for the pipe, if not, we just won't use a pipe!
    if ( ppipeName != nullptr && prxEvent != nullptr && pupEvent != nullptr )
    {
        // Create pipe driver and reactor
        _preactor = new Reactor();

        ClientPipe * ppipe = new ClientPipe( ppipeName, this, pupEvent );

        _ppipeDriver = new FormattedPipeDriver<IPCProtocol::VRUMessage>( *ppipe, BaseProtocol::MessageFormat::VRU, prxEvent );

        _preactor->Add( ppipe );

        // Start thread for the reactor
        DWORD reactorThreadId;

        _reactorThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)RunVRUReactor, _preactor, 0, &reactorThreadId );
    }
    else
    {
        _ppipeDriver = nullptr;
    }

    for ( uint32_t i = 0; i < _MaximumVRUPorts; i++ )
    {
        _measurements[i].Port = _Invalid;
    }

} // LinuxVRUDataHandler


LinuxVRUDataHandler::~LinuxVRUDataHandler()
{
    // Stop the reactor thread
    _preactor->WaitStopped();

    CloseHandle( _reactorThread );

} // ~LinuxVRUDataHandler

/// Called by reactor when data received event is triggered
///
bool LinuxVRUDataHandler::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
{
    if ( _ppipeDriver != nullptr )
    {
        // This call to Dispatch causes the rxEvent passed into this object to
        // be set. This unblocks the consumer which can then call Fetch to fetch
        // frames to process.
        _ppipeDriver->Dispatch( psource, pbuffer, count );

        IPCProtocol::VRUMessage message;
        int readCount = _ppipeDriver->Read( &message );

        bool added = false;
        for ( uint32_t i = 0; i < _MaximumVRUPorts; i++ )
        {
            // Overwrite the last message from this port, or put it in an empty slot.
            if ( ( _measurements[i].Port == message.Port ) ||
                 ( _measurements[i].Port == _Invalid ) )
            {
                _measurements[i] = message;
                added = true;
                break;
            }
        }
        _DEBUG_ASSERT_(added);
    }

    return true;

} // Dispatch

bool LinuxVRUDataHandler::Acceleration( uint16_t port, AccelerationBipolar & accelerationX,
                                              AccelerationBipolar & accelerationY, AccelerationBipolar & accelerationZ ) const
{
    const IPCProtocol::VRUMessage* pmeasurements = Measurements( port );
    if ( pmeasurements == nullptr )
    {
        return false;
    }
    accelerationX = pmeasurements->AccelerationX;
    accelerationY = pmeasurements->AccelerationY;
    accelerationZ = pmeasurements->AccelerationZ;

    return true;
}

bool LinuxVRUDataHandler::AngularVelocity( uint16_t port, AngularVelocityBipolar & velocityRoll,
                                           AngularVelocityBipolar & velocityPitch, AngularVelocityBipolar & velocityYaw ) const
{
    const IPCProtocol::VRUMessage* pmeasurements = Measurements( port );
    if ( pmeasurements == nullptr )
    {
        return false;
    }
    velocityRoll = pmeasurements->VelocityRoll;
    velocityPitch = pmeasurements->VelocityPitch;
    velocityYaw = pmeasurements->VelocityYaw;

    return true;
}

bool LinuxVRUDataHandler::AngularOrientation( uint16_t port, AngleRadiansBipolar & orientationRoll,
                                              AngleRadiansBipolar & orientationPitch, AngleRadiansBipolar & orientationYaw ) const
{
    const IPCProtocol::VRUMessage* pmeasurements = Measurements( port );
    if ( pmeasurements == nullptr )
    {
        return false;
    }
    orientationRoll = pmeasurements->OrientationRoll;
    orientationPitch = pmeasurements->OrientationPitch;
    orientationYaw = pmeasurements->OrientationYaw;

    return true;
}

const IPCProtocol::VRUMessage* LinuxVRUDataHandler::Measurements( uint16_t port ) const
{
    const IPCProtocol::VRUMessage* msg = nullptr;

    for ( uint32_t i = 0; i < _MaximumVRUPorts; i++ )
    {
        if ( _measurements[i].Port == port )
        {
            msg = &_measurements[i];
            break;
        }
    }
    return msg;
}


/// Run the reactor
///
void RunVRUReactor( void * arg )
{
    Reactor * preactor = (Reactor *)arg;

    preactor->Run();

} // RunReactor

}
}
