/// Win32 Ethernet interface
/// In Win32 land we use the hosts TCP/IP stack so have no control over the
/// interface/ This class is still needed though as we need something to call
/// ProcessEvents on the TCPService and the most appropriate way to do this is
/// using the FetchFramesFromInternet job which calls IPNetworkInterface::Fetch


#include "HJInternetComms/Extensions/Win32EthernetInterface.h"
#include "HJInternetComms/Extensions/Win32TCPService.h"

using namespace HamJet::Comms::Internet;

/// Fetch frames and pass them up the stack
/// Returns true if there are more frames to fetch
///
bool Win32EthernetInterface::Fetch()
{
    if ( _isEnabled && Win32TCPService::Exists() )
    {
        return static_cast<Win32TCPService&>( Win32TCPService::Instance() ).ProcessEvents();
    }
    return false;
}
