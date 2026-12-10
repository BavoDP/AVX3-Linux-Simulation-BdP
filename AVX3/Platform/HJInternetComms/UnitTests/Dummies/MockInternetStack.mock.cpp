/// Mock internet stack for ues in Unit Tests.
/// Essentially just a stub at this point
///

#include "HJInternetComms/InternetStack.h"
#include "HJInternetComms/Extensions/Win32TCPService.h"
#include "HJInternetComms/Extensions/Win32EthernetInterface.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Collections;

const uint32_t InternetStack::NetworkInterfaceCount = 1;

IPNetworkInterface* InternetStack::_pnetworkInterfaces[1] = { nullptr, };


ErrorNo InternetStack::Init()
{
    ErrorNo status = ErrorOK;

    return status;
}