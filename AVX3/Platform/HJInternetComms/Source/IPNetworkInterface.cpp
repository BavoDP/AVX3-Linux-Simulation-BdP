#include "HJInternetComms/IPNetworkInterface.h"
#include "HJTypes/Convert.h"

using namespace HamJet::Comms::Internet;

bool IPNetworkInterface::SetIPConfiguration( const HamJet::Types::HJTypes::IPv4Address& address,
                                             const HamJet::Types::HJTypes::IPv4Address& networkMask,
                                             const HamJet::Types::HJTypes::IPv4Address& gateway )
{
    if ( address == HamJet::Types::HJTypes::IPv4Address::Invalid )
    {
        return false;
    }
    else
    {
        _address = address;
    }
    if ( networkMask != HamJet::Types::HJTypes::IPv4Address::Invalid )
    {
        _networkMask = networkMask;
    }
    if ( gateway != HamJet::Types::HJTypes::IPv4Address::Invalid )
    {
        _gateway = gateway;
    }

    return IPConfigurationUpdated();
}

uint32_t IPNetworkInterface::IPAddress() const
{
    return HamJet::Types::HJTypes::Convert::IPv4AddressToUInt32( _address );
}

uint32_t IPNetworkInterface::GatewayIPAddress() const
{
    return HamJet::Types::HJTypes::Convert::IPv4AddressToUInt32( _gateway );
}

uint32_t IPNetworkInterface::NetworkMask() const
{
    return HamJet::Types::HJTypes::Convert::IPv4AddressToUInt32( _networkMask );
}
