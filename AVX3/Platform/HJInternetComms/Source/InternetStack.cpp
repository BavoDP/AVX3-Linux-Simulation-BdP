/// Internet Stack
/// The InternetStack initialises HJInternetComms objects and assembles them into
/// a stack. This has a node & target specific implementation. This follows the
/// model of NetworkStack, which currently builds the J1939 / ISO11783 network
/// stack. Potentially the two classes could be merged, or the implementation of
/// this class could be code-gen'd like NetworkStack.
///

// Includes
#include "HJInternetComms/InternetStack.h"
#include "HJInternetComms/TCPService.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Diagnostics;


static const IPNetworkInterfaceDiagnostics DefaultNetworkInterfaceDiagnostics;

ErrorNo InternetStack::Init()
{
    if ( _status != ErrorNotInitialised )
    {
        // Already initialised (possibly with errors)
        // Return OK if we're enabled or disabled, otherwise the specific error case
        return ( IsInitialised() ) ? ErrorOK : _status;
    }
    auto result = DoInit();
    if ( result == ErrorOK )
    {
        // Go to disabled
        _status = ErrorNotSupported;
    }
    else
    {
        _status = result;
    }
    return result;
}


IPNetworkInterface* InternetStack::NetworkInterface( IPNetworkInterfaceID id )
{
    if ( !IsInitialised() || static_cast<uint32_t>( id ) >= NetworkInterfaceCount )
    {
        return nullptr;
    }
    else
    {
        return _pnetworkInterfaces[static_cast<uint32_t>( id )];
    }
}

const IPNetworkInterfaceDiagnostics& InternetStack::NetworkInterfaceDiagnostics( IPNetworkInterfaceID id )
{
    if ( !IsInitialised() || static_cast<uint32_t>( id ) >= NetworkInterfaceCount )
    {
        return DefaultNetworkInterfaceDiagnostics;
    }
    else
    {
        return *( _pnetworkInterfaces[static_cast<uint32_t>( id )] );
    }
}

ErrorNo InternetStack::Enable()
{
    if ( IsDisabled() )
    {
        // Only attempt to enable if we were disabled - which means initialisation has happened
        for ( uint32_t i = 0; i < NetworkInterfaceCount; i++ )
        {
            if ( _pnetworkInterfaces[i] != nullptr )
            {
                _pnetworkInterfaces[i]->Enable();
            }
        }
        _status = ErrorOK;
    }
    return _status;
}


void InternetStack::Disable()
{
    if ( IsEnabled() )
    {
        // Only disable if we are actually enabled
        for ( uint32_t i = 0; i < NetworkInterfaceCount; i++ )
        {
            if ( _pnetworkInterfaces[i] != nullptr )
            {
                _pnetworkInterfaces[i]->Disable();
            }
        }
        _status = ErrorNotSupported;
    }
}

void InternetStack::Tick()
{
    if ( _newParametersLoaded )
    {
        // Handle new parameters loaded here rather than in
        // HandleNewParametersLoaded directly as that will be called from
        // different threads at different times.
        _newParametersLoaded = false;
        DoHandleNewParametersLoaded();
    }
    // Attempt to Tick even when not enabled
    for( uint32_t i = 0; i < NetworkInterfaceCount; i++ )
    {
        if ( _pnetworkInterfaces[i] != nullptr )
        {
            _pnetworkInterfaces[i]->Tick();
        }
    }

    if ( TCPService::Exists() )
    {
        TCPService::Instance().Tick();
    }
}
