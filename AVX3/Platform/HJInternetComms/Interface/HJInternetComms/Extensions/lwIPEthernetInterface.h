/// IP Network Interface implemenation for an ethernet interface using the lwIP
/// TCP/IP stack and a HJHAL ethernet driver.
///
/// This implementation uses the lwIP "Raw API". This API is NOT
/// thread safe, and so must only be called from ONE thread. This class
/// comes with the same restriction.
///

#pragma once

#include "HJInternetComms/IPNetworkInterface.h"
#include "HJHAL/EthernetDriver.h"

#include "lwip/netif.h"

namespace HamJet::Comms::Internet
{

class lwIPEthernetInterface : public IPNetworkInterface
{
public:
    /// Constructor.
    /// Specifies the driver and the MAC address for the interface. Note that the
    /// interface will not be operational until AddToStack has been called
    ///
    lwIPEthernetInterface( HamJet::Drivers::EthernetDriver& driver,
                           uint16_t macAddressHigh, uint32_t macAddressLow,
                           const HamJet::Types::HJTypes::IPv4Address& address,
                           const HamJet::Types::HJTypes::IPv4Address& networkMask,
                           const HamJet::Types::HJTypes::IPv4Address& gateway,
                           HamJet::Drivers::EthernetInterfaceConfig interfaceConfig );


    /// Set the interface ethernet configuration
    /// This may be called at any time if the configuration changes at run-time
    /// (e.g. following a re-binding), but calling it may cause the link to go
    /// down for some time (up to a few seconds) while the interface is
    /// re-configured.
    ///
    void SetInterfaceConfiguration( HamJet::Drivers::EthernetInterfaceConfig interfaceConfig );

    /// @see IPNetworkInterface::AddToStack
    ///
    ErrorNo AddToStack() override;

    /// @see IPNetworkInterface::Enable
    ///
    void Enable() override;

    /// @see IPNetworkInterface::Disable
    ///
    void Disable() override;

    /// @see IPNetworkInterface::Tick
    ///
    void Tick() override;

    /// @see IPNetworkInterface::HasFramesToFetch
    ///
    bool HasFramesToFetch() override;

    /// @see IPNetworkInterface::Fetch
    ///
    bool Fetch() override;

    /// @see IPNetworkInterface::SetDefault
    ///
    void SetDefault() override;

private:
    bool IPConfigurationUpdated() override;

    /// Check whether the driver thinks the ethernet link is up
    void CheckLinkUp();

    HamJet::Drivers::EthernetDriver& _driver;

    uint16_t _macAddressHigh;
    uint32_t _macAddressLow;

    netif _lwipNetIf;

    bool _linkIsUp;
    bool _isInitialised;

public:
    // These are only public as they need to be called by lwIP and we can't
    // directly pass callbacks to C++ class instances to C code

    /// Initialise the lwIP netif
    err_t NetIfInit(struct netif* pnetif);

    /// Called by lwip when it wants to send some data
    err_t Send(struct netif* pnetif, pbuf* ppbuf);
};

}