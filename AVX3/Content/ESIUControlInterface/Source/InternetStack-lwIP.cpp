/// Internet stack for the ESIUControlInterface using the lwIP TCP/IP stack

#include "HamRTime/Threading/ThreadHelper.h"
#include "HJInternetComms/InternetStack.h"
#include "HJInternetComms/TCPEchoServer.h"
#include "AVX3Calibration/EIUethCalibration.h"
#include "HJInternetComms/Extensions/lwIPEthernetInterface.h"
#include "HJInternetComms/Extensions/lwIPTCPService.h"
#include "HJInternetComms/Extensions/lwIPUDPService.h"
#include "HJHAL/EthernetDriver.h"
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "ESIUControlInterfaceParameters.h"

#include "lwip/init.h"
#include "lwip/apps/lwiperf.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::Types;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Threading;

using namespace AVX3;

const uint32_t InternetStack::NetworkInterfaceCount = 1;

HamJet::Comms::Internet::IPNetworkInterface* InternetStack::_pnetworkInterfaces[1] = { nullptr,  };

// Report function for lwiperf (performance tester)
// Can be used to report / record - not currently used
void lwip_report_fn( void *parg, enum lwiperf_report_type report_type,
                     const ip_addr_t *plocal_addr, u16_t local_port,
                     const ip_addr_t *premote_addr, u16_t remote_port,
                     u32_t bytes_transferred, u32_t ms_duration, u32_t
                     bandwidth_kbitpsec )
{
}

ErrorNo InternetStack::DoInit()
{
    // Lock to the thread we're running on now
    _threadID = ThreadHelper::ID();

    // Initialise the lwip stack
    lwip_init();

    EthernetDriver* pdriver = HAL::EthernetPort( HWMap::EthernetPort::ETH );
    if ( ( pdriver == nullptr ) || ( EIUethCalibration::Status != ErrorOK ) )
    {
        _status = ErrorInvalid;
        return _status;
    }

    // PENDING - If the node record settings are invalid, currently
    //           set some sensible defaults - this has been done to make
    //           testing & debugging easier. Need to consider if we want to leave this in for
    //           release, and if so move the values to consts rather than magic numbers.

    // PENDING - Need to do this following NodeRecord updated trigger - IF needed

    HJTypes::DuplexMode duplexParameter = ESIUControlInterfaceParameters::EthernetDuplexMode();
    HJTypes::DuplexMode duplex = (IsValid(duplexParameter) && ( duplexParameter != HJTypes::DuplexMode::NotFitted ) ) ?
                                 duplexParameter : HJTypes::DuplexMode::Full;

    HJTypes::EthernetSpeed speedParameter = ESIUControlInterfaceParameters::EthernetSpeed();
    HJTypes::EthernetSpeed speed = (IsValid(speedParameter) && ( speedParameter != HJTypes::EthernetSpeed::NotFitted ) ) ?
                                   speedParameter : HJTypes::EthernetSpeed::Speed100M;

    HJTypes::Discrete autoNegParameter = ESIUControlInterfaceParameters::EthernetAutoNegotiation();
    HJTypes::Discrete autonegotiation = (IsValid(autoNegParameter) && ( autoNegParameter != HJTypes::Discrete::NotFitted ) ) ?
                                        autoNegParameter : HJTypes::Discrete::On;

    EthernetInterfaceConfig ethernetConfig = EthernetInterfaceConfig::InvalidInterfaceConfig;

    if (autonegotiation == HJTypes::Discrete::On)
    {
        ethernetConfig = EthernetInterfaceConfig::AutoNegotiationOn;
    }
    else
    {
        ethernetConfig = (EthernetInterfaceConfig) ( ( (speed == HJTypes::EthernetSpeed::Speed100M) ?
                                                        EthernetInterfaceConfig::Speed100M :
                                                        EthernetInterfaceConfig::Speed10M ) |
                                                     ( (duplex == HJTypes::DuplexMode::Full) ? EthernetInterfaceConfig::ModeFullDuplex :
                                                       EthernetInterfaceConfig::ModeHalfDuplex ) );
    }

    HJTypes::IPv4Address address = ESIUControlInterfaceParameters::IPAddress();
    HJTypes::IPv4Address networkMask = ESIUControlInterfaceParameters::IPNetworkMask();
    HJTypes::IPv4Address gateway = ESIUControlInterfaceParameters::IPGateway();

    // Create Ethernet Interface
    static lwIPEthernetInterface interface( *pdriver,
                                            EIUethCalibration::MACAddressHigh, EIUethCalibration::MACAddressLow,
                                            address, networkMask, gateway,
                                            ethernetConfig );
    _pnetworkInterfaces[0] = &interface;
    auto status = _pnetworkInterfaces[0]->AddToStack();
    _pnetworkInterfaces[0]->SetDefault();

    // Create TCP and UDP Services
    static lwIPTCPService tcpService;
    static lwIPUDPService udpService;

    return status;
}

void InternetStack::DoHandleNewParametersLoaded()
{
    HJTypes::IPv4Address address = ESIUControlInterfaceParameters::IPAddress();
    HJTypes::IPv4Address networkMask = ESIUControlInterfaceParameters::IPNetworkMask();
    HJTypes::IPv4Address gateway = ESIUControlInterfaceParameters::IPGateway();

    if ( _pnetworkInterfaces[0] != nullptr )
    {
        _pnetworkInterfaces[0]->SetIPConfiguration( address, networkMask, gateway );
    }
}
