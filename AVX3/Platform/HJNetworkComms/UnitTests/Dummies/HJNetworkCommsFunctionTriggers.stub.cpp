#include "HJNetworkComms/NetworkService.h"
#include "NMEA2000Comms/GroupFunction.h"

void HamJet::Comms::Network::NetworkService::CommsEstablished()
{
}

void HamJet::Comms::Network::NetworkService::CommsLost()
{
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchError( GroupFunction* pfunction )
{
    (void)pfunction;
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchSuccess( GroupFunction* pfunction )
{
    (void)pfunction;
}
