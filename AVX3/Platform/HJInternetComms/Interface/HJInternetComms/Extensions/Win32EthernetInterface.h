/// IP Network interface implemenation for Win32
/// Doesn't actually do anything except for poke the TCPService.
/// This is a little bit messy because in Win32 we don't manage the interface
/// directly, but with lwIP the TCP layer is triggered by receiving a message
/// on the interface and doing it this way lets us use the same
/// FetchFramesFromInternet job on both platforms.
///

#pragma once

#include "HJInternetComms/IPNetworkInterface.h"

namespace HamJet::Comms::Internet
{

class Win32EthernetInterface : public IPNetworkInterface
{
public:
    /// Note that the address, networkMask and gateway are all dummies, only
    /// used for diagnostic purposes (i.e. to check IP addresses set in the
    /// node record are bing applied) In reality the Win32 node will always use
    /// the hosts IP stack and use whatever the Operating System network configuration is
    ///
    Win32EthernetInterface( const HamJet::Types::HJTypes::IPv4Address& address,
                            const HamJet::Types::HJTypes::IPv4Address& networkMask,
                            const HamJet::Types::HJTypes::IPv4Address& gateway )
    : IPNetworkInterface( address, networkMask, gateway ) {}

    /// @see IPNetworkInterface::AddToStack
    ///
    ErrorNo AddToStack() override { return ErrorOK; }

    /// @see IPNetworkInterface::Disable
    ///
    void Enable() override { _isEnabled = true; }

    /// @see IPNetworkInterface::Disable
    ///
    void Disable() override { _isEnabled = false; }

    /// @see IPNetworkInterface::Tick
    ///
    void Tick() override {};

    /// @see IPNetworkInterface::HasFramesToFetch
    ///
    bool HasFramesToFetch() override { return true; }

    /// @see IPNetworkInterface::Fetch
    ///
    bool Fetch() override;

    /// @see IPNetworkInterface::SetDefault
    ///
    void SetDefault() override {};

private:
    bool _isEnabled = false;
};

}
