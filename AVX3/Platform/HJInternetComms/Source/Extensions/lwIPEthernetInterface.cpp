/// IP Network Interface implemenation for an ethernet interface using the lwIP
/// TCP/IP stack and a HJHAL ethernet driver.
///
/// This implementation uses the lwIP "Raw API". This API is NOT
/// thread safe, and so must only be called from ONE thread. This class
/// comes with the same restriction.
///
#include <cstring>

#include "lwip/ip_addr.h"
#include "lwip/err.h"
#include "netif/etharp.h"
#include "netif/ethernet.h"
#include "lwip/netif.h"
#include "lwip/timeouts.h"
#include "lwip/pbuf.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"

#include "HJDataUtilities/ByteRepresentation.h"

#include "HJInternetComms/Extensions/lwIPEthernetInterface.h"
#include "HJInternetComms/Extensions/lwIPAddress.h"


using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms::Internet;
using namespace HamJet::Types::HJTypes;

// Callback functions for use with lwIP. They call methods
// on the lwIPEthernetInterface which we set as the "state"
// pointer on the netif
extern "C"
{
    err_t NetIfInit( struct netif* pnetif )
    {
        err_t result = ERR_ARG;
        lwIPEthernetInterface* pinterface = (lwIPEthernetInterface*) pnetif->state;
        if ( pinterface != nullptr )
        {
            result = pinterface->NetIfInit( pnetif );
        }
        return result;
    }

    err_t LinkOutput(struct netif *pnetif, struct pbuf *ppbuf )
    {
        err_t result = ERR_ARG;
        lwIPEthernetInterface* pinterface = (lwIPEthernetInterface*) pnetif->state;
        if ( pinterface != nullptr )
        {
            result = pinterface->Send( pnetif, ppbuf );
        }
        return result;

    }
}

lwIPEthernetInterface::lwIPEthernetInterface( HamJet::Drivers::EthernetDriver& driver,
                        uint16_t macAddressHigh, uint32_t macAddressLow,
                        const HamJet::Types::HJTypes::IPv4Address& address,
                        const HamJet::Types::HJTypes::IPv4Address& networkMask,
                        const HamJet::Types::HJTypes::IPv4Address& gateway,
                        HamJet::Drivers::EthernetInterfaceConfig interfaceConfig ) :
    IPNetworkInterface( address, networkMask, gateway ),
    _driver( driver ),
    _macAddressHigh( macAddressHigh ), _macAddressLow( macAddressLow ),
    _linkIsUp( false ), _isInitialised( false )
{
    SetInterfaceConfiguration( interfaceConfig );
}

bool lwIPEthernetInterface::IPConfigurationUpdated()
{
    bool success = false;

    if ( _isInitialised )
    {
        // If we've already initialised we need to call netif_set_addr to change the IP addresses.
        // Otherwise they'll get set when AddToStack is called
        ip_addr_t address = ConvertToIPAddr( _address );
        ip_addr_t networkMask = ConvertToIPAddr( _networkMask );
        ip_addr_t gateway = ConvertToIPAddr( _gateway );

        netif_set_addr( &_lwipNetIf, &address, &networkMask, &gateway);
        success = true;
    }
    return success;
}

void lwIPEthernetInterface::SetInterfaceConfiguration( HamJet::Drivers::EthernetInterfaceConfig interfaceConfig )
{
    _driver.Init( interfaceConfig, _macAddressHigh, _macAddressLow );
}

ErrorNo lwIPEthernetInterface::AddToStack()
{
    ip_addr_t address = ConvertToIPAddr( _address );
    ip_addr_t networkMask = ConvertToIPAddr( _networkMask );
    ip_addr_t gateway = ConvertToIPAddr( _gateway );

    // Add the interface to lwIP
    // state = pointer to this instance to be used by callbacks
    // init = function pointer to the initialise function
    // input = lwIP ethernet_input function - this is the recommended choice for ethernet drivers
    netif* padded = netif_add( &_lwipNetIf, &address, &networkMask, &gateway, this, ::NetIfInit, ethernet_input );

    if ( padded != &_lwipNetIf )
    {
        // netif_add should return the same pointer we passed to it. It will
        // return nullptr on failures. If it returns anything else something is
        // very wrong
        return ErrorInternal;
    }
    // Set down initially
    netif_set_down( &_lwipNetIf );
    _isInitialised = true;
    CheckLinkUp();

    return ErrorOK;
}

void lwIPEthernetInterface::Enable()
{
    if ( _isInitialised )
    {
        // There are two similar sounding netif functions:
        //   - netif_set_up (/down): "Bring an interface up, available for processing"
        //   - netif_set_link_up (/down): "Called by a driver when its link goes up"
        // The STCube drivers check for link up before calling netif_set_up, and
        // then NEVER call it if the link isn't up at config time, but I think
        // that is a bug and they should be calling netif_set_link_up. From
        // https://lwip.fandom.com/wiki/Network_interfaces_management sounds
        // like we should just call set_up here whatever the link status, and
        // call netif_set_link_up when the link is up!
        // See also http://lwip.100.n7.nabble.com/how-to-set-the-link-up-td30060.html
        netif_set_up( &_lwipNetIf );
        CheckLinkUp();
    }
}

void lwIPEthernetInterface::Disable()
{
    if ( _isInitialised )
    {
        netif_set_down( &_lwipNetIf );
        CheckLinkUp();
    }
}

void lwIPEthernetInterface::Tick()
{
    _driver.Tick();

    CheckLinkUp();

    sys_check_timeouts();
}

void lwIPEthernetInterface::SetDefault()
{
    netif_set_default( &_lwipNetIf );
}

bool lwIPEthernetInterface::HasFramesToFetch()
{
    return ( _driver.RxFrameLength() != 0 );
}

bool lwIPEthernetInterface::Fetch()
{
    uint32_t length = _driver.RxFrameLength();

    // Allocate a chain of pbufs from the lwIP pool
    pbuf* ppbuf = pbuf_alloc(PBUF_RAW, length, PBUF_POOL);

    if (ppbuf == nullptr)
    {
        // Didn't get a buffer
        // Drop the incoming frame & log error
        _unfetchedFrames++;
    }
    else
    {
        uint32_t rxBufferLength = 0;
        uint8_t* prxBuffer = nullptr;

        pbuf* pcurrentpbuf = ppbuf;
        uint32_t pbufOffset = 0;

        uint32_t bytesLeftToCopy = length;

        bool success = true;

        while( ( bytesLeftToCopy > 0 ) && success )
        {
            prxBuffer = _driver.RxFrame( length - bytesLeftToCopy, rxBufferLength );
            uint32_t bytesLeftFromThisBuffer = rxBufferLength;
            uint32_t rxBufferOffset = 0;

            success = (prxBuffer != nullptr);

            while( ( bytesLeftFromThisBuffer > 0 ) && success )
            {
                // Copy as many bytes as we can into this pbuff
                uint32_t toCopy = Min(bytesLeftFromThisBuffer, pcurrentpbuf->len - pbufOffset);
                memcpy( ((uint8_t*)pcurrentpbuf->payload + pbufOffset), prxBuffer + rxBufferOffset, toCopy );

                pbufOffset += toCopy;
                rxBufferOffset += toCopy;
                bytesLeftFromThisBuffer -= toCopy;

                if ( (pbufOffset >= pcurrentpbuf->len) && (bytesLeftFromThisBuffer > 0) )
                {
                    pcurrentpbuf = pcurrentpbuf->next;
                    pbufOffset = 0;

                    success = (pcurrentpbuf != nullptr);
                }
            }
            bytesLeftToCopy -= rxBufferLength;
        }

        // Pass up the stack!
        if (success)
        {
            success = (_lwipNetIf.input( ppbuf, &_lwipNetIf ) == ERR_OK);
        }
        if (!success)
        {
            // lwIP didn't like the pbuf so we'd better free it
            pbuf_free(ppbuf);
            ppbuf = nullptr;
            _unfetchedFrames++;
        }
        else
        {
            _fetchedFrames++;
        }
    }

    // Free the Rx buffer - whether or not we succesfully sent the frame
    _driver.RxFrameFetched();

    return HasFramesToFetch();
}

err_t lwIPEthernetInterface::NetIfInit(struct netif* pnetif)
{
    if ((pnetif == nullptr) || (pnetif != & _lwipNetIf))
    {
        return ERR_ARG;
    }

    static const uint32_t hwAddressLength = 6;
    static_assert( sizeof(pnetif->hwaddr) >= hwAddressLength, "lwIP netif hwaddr too small!");

    pnetif->hwaddr_len = hwAddressLength;

    // HamiltonJet's 36-bit MA-S assignment is 70-B3-D5-82-A.
    // In the Hardware Tables, High (the top 16 bits) is always 0x70B3,
    // and Low (the bottom 32 bits) is always some number in the range 0xD582Annn.
    // Combining these values gives us the MAC in the CPU native little-endian, 8 byte form,
    // represented by the bytes [nn, An, 82, D5, B3, 70, 00, 00].
    // To re-order this into the canonical big-endian order (0x70 first, 0xnn last),
    // take the first 6 bytes (to exclude the empty 2 bytes at the end), then reverse the order.
    const auto mac = ByteRepresentation{ ( (uint64_t)_driver.MACAddressHigh() << 32 ) | _driver.MACAddressLow() }
        .Slice<6>( 0 )
        .Reverse();

    // Once it's been ordered correctly, copy it to the lwip struct
    for ( uint_fast8_t i = 0; i < hwAddressLength; i++ )
    {
        pnetif->hwaddr[i] = mac.Bytes[i];
    }

    // Set the function to be called by the lwIP by the IP module when it wants
    // to send a packet on the interface. Set to lwIP etharp_output(), as
    // recommended for ethernet physical layer.
    pnetif->output = etharp_output;

    // Set the function to be called byt lwIP when it wants to send
    // a packet on the ethernet interface.
    pnetif->linkoutput = LinkOutput;

    // maximum transfer unit - MAGIC NUMBER
    pnetif->mtu = 1500;

    // Enable broadcast and ARP
    pnetif->flags |= NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP;

    return ERR_OK;
}

/// This method is called by lwIP when it wants to send a packet.
/// The packet is contained in ppbuf, which may actually be a chain of buffers.
///
err_t lwIPEthernetInterface::Send(struct netif* pnetif, pbuf* ppbuf)
{
    if ((pnetif == nullptr) || (pnetif->state != this) ||
        (ppbuf == nullptr) )
    {
        _DEBUG_ASSERT_( false );
        return ERR_ARG;
    }

    if ( ppbuf->tot_len > _driver.MaxTxFrameSize() )
    {
        // Too big!
        _DEBUG_ASSERT_( false );
        _unsentFrames++;
        return ERR_VAL;
    }
    uint32_t txBufferLength = 0;
    uint32_t txBufferOffset = 0;
    uint8_t* ptxBuffer = _driver.NextTxBuffer(txBufferLength);

    err_t result = ERR_OK;
    if ( ptxBuffer == nullptr )
    {
        result = ERR_MEM;
    }
    else
    {
        // This method ASSUMES that the driver is set-up in such
        // a way that the MaxTxFrameSize fits in a single Tx Buffer.
        // This is currently the case, and it simplifies the code below a lot
        // It's not possible to static assert on this (as the actual driver is
        // hidden behind an interface).
        _DEBUG_ASSERT_( txBufferLength >= _driver.MaxTxFrameSize() );

        // Loop over buffers and copy into th Tx buffer
        for( pbuf* pthispbuf = ppbuf; (pthispbuf != nullptr) && (result == ERR_OK); pthispbuf = pthispbuf->next )
        {
            uint32_t bytesToCopy = pthispbuf->len;

            if ( bytesToCopy > (txBufferLength - txBufferOffset ) )
            {
                _DEBUG_ASSERT_(false);
                result = ERR_MEM;
            }
            else
            {
                memcpy( (ptxBuffer + txBufferOffset), pthispbuf->payload, bytesToCopy );
                txBufferOffset += bytesToCopy;
            }
        }
    }

    if ( result == ERR_OK )
    {
        _sentFrames++;
        _driver.StartTransmit( txBufferOffset );
    }
    else
    {
        _unsentFrames++;
    }

    return result;
}

void lwIPEthernetInterface::CheckLinkUp()
{
    if ( !_isInitialised )
    {
        return;
    }
    if ( _driver.LinkIsUp() && !_linkIsUp)
    {
        netif_set_link_up(&_lwipNetIf);
        _linkIsUp = true;
    }
    else if ( !_driver.LinkIsUp() && _linkIsUp )
    {
        netif_set_link_down(&_lwipNetIf);
        _linkIsUp = false;
    }
}
