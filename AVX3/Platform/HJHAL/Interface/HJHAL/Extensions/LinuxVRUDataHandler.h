/// A DataHandler for Linux which uses a PipeDriver to send VRU messages.
/// The LinuxVRUDrriver uses this
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/ISettable.h"
#include "LinuxFormattedPipeDriver.h"
#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"
#include "HamRTime/Extensions/Blocking/LinuxReactor.h"
#include <thread>

// Defines

// Types
namespace HamJet {
namespace Drivers
{
class LinuxVRUDataHandler : public HamJet::RTE::Comms::DataHandler
{
public:

    /// The maximum number of intervals is one less than the buffer depth
    /// (due to the fencepost thing). E.g. A buffer depth of 25 gives
    /// maximum intervals of 24.
    static const uint_fast8_t BufferDepth = 25;

    LinuxVRUDataHandler( const char* ppipeName, HamJet::RTE::Blocking::ISettable* prxEvent, HamJet::RTE::Blocking::ISettable* pupEvent );

    ~LinuxVRUDataHandler();

    /// @see    DataHandler::Dispatch()
    ///
    bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

    /// @see    DataHandler::Connected()
    ///
    void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {};

    /// Get the acceleration for the specified port
    /// Returns false if port not found
    ///
    bool Acceleration(uint16_t port,
                            HamJet::Types::HJTypes::AccelerationBipolar& accelerationX,
                            HamJet::Types::HJTypes::AccelerationBipolar& accelerationY,
                            HamJet::Types::HJTypes::AccelerationBipolar& accelerationZ ) const;

    /// Get the angular velocity for the specified port
    /// Returns false if port not found
    ///
    bool AngularVelocity(uint16_t port,
                            HamJet::Types::HJTypes::AngularVelocityBipolar& velocityRoll,
                            HamJet::Types::HJTypes::AngularVelocityBipolar& velocityPitch,
                            HamJet::Types::HJTypes::AngularVelocityBipolar& velocityYaw ) const;

    /// Get the angular orientation for the specified port
    /// Returns false if port not found
    ///
    bool AngularOrientation(uint16_t port,
                            HamJet::Types::HJTypes::AngleRadiansBipolar& orientationRoll,
                            HamJet::Types::HJTypes::AngleRadiansBipolar& orientationPitch,
                            HamJet::Types::HJTypes::AngleRadiansBipolar& orientationYaw ) const;

private:

    static const uint32_t _MaximumVRUPorts = 2;
    static const int _Invalid = 0xFFFF;

    const HamJet::Protocols::IPCProtocol::VRUMessage* Measurements(uint16_t port) const;

    HamJet::Protocols::IPCProtocol::VRUMessage _measurements[_MaximumVRUPorts];

    FormattedPipeDriver<HamJet::Protocols::IPCProtocol::VRUMessage>* _ppipeDriver;
    HamJet::RTE::Blocking::Reactor* _preactor;
    std::thread _reactorThread;
    bool _notConnected;

};
}
}
