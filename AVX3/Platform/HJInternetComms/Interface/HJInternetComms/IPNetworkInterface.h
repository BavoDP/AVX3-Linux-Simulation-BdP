/// IP Network Interface
/// Represents a network interface which can be used as part of a TCP/IP stack
///
#pragma once

#include "HJInternetComms/IPNetworkInterfaceDiagnostics.h"

#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

namespace HamJet::Comms::Internet
{

class IPNetworkInterface : public IPNetworkInterfaceDiagnostics
{
public:
    IPNetworkInterface( const HamJet::Types::HJTypes::IPv4Address& address,
                        const HamJet::Types::HJTypes::IPv4Address& networkMask,
                        const HamJet::Types::HJTypes::IPv4Address& gateway )
        : _address( HamJet::Types::HJTypes::IPv4Address::Invalid),
          _networkMask( HamJet::Types::HJTypes::IPv4Address::Invalid),
          _gateway( HamJet::Types::HJTypes::IPv4Address::Invalid)
    {
        SetIPConfiguration( address, networkMask, gateway );
    }

    /// Register this interface with the TCP/IP stack.
    ///
    virtual ErrorNo AddToStack() = 0;

    /// Enable the interface
    ///
    virtual void Enable() = 0;

    /// Disable the interface
    ///
    virtual void Disable() = 0;

    /// Tick the interface
    ///
    virtual void Tick() = 0;

    /// Are there frames ready to be fetched? If so, call Fetch!
    ///
    virtual bool HasFramesToFetch() = 0;

    /// Fetch frames and pass them up the stack
    /// Returns true if there are more frames to fetch
    ///
    virtual bool Fetch() = 0;

    /// Make this interface the default
    ///
    virtual void SetDefault() = 0;

    /// Set the IP address, network mask and gateway. May be called at any time.
    ///
    bool SetIPConfiguration( const HamJet::Types::HJTypes::IPv4Address& address,
                             const HamJet::Types::HJTypes::IPv4Address& networkMask = HamJet::Types::HJTypes::IPv4Address::Invalid,
                             const HamJet::Types::HJTypes::IPv4Address& gateway = HamJet::Types::HJTypes::IPv4Address::Invalid );

    /// @see IPNetworkInterfaceDiagnostics::IPAddress
    ///
    uint32_t IPAddress() const override;

    /// @see IPNetworkInterfaceDiagnostics::GatewayIPAddress
    ///
    uint32_t GatewayIPAddress() const override;

    /// @see IPNetworkInterfaceDiagnostics::NetworkMask
    ///
    uint32_t NetworkMask() const override;

protected:
    virtual bool IPConfigurationUpdated() { return true; }

    HamJet::Types::HJTypes::IPv4Address _address;
    HamJet::Types::HJTypes::IPv4Address _networkMask;
    HamJet::Types::HJTypes::IPv4Address _gateway;
};

}