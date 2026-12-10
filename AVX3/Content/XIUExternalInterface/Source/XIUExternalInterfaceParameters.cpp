/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   XIUExternalInterfaceParameters.cpp
/// @date   11/12/17
///

#include "XIUExternalInterfaceParameters.h"
#include "XIUExternalInterface.h"

using namespace AVX3;

DataItem<bool> XIUExternalInterfaceParameters::_ibsIsFitted(false);
DataItem<HamJet::Types::HJTypes::ExternalProtocolType> XIUExternalInterfaceParameters::_ibsProtocol( HamJet::Types::HJTypes::ExternalProtocolType::Invalid );

void XIUExternalInterfaceParameters::Init()
{
    if ( XIUExternalInterface::NodeRecordExists() )
    {
        _ibsIsFitted.Set( XIUExternalInterface::Parameters().IntegratedBridgeSystemInterfaceIsFitted );
        if ( XIUExternalInterface::Parameters().IntegratedBridgeSystemInterfaceIsFitted )
        {
            _ibsProtocol.Set( XIUExternalInterface::Parameters().IntegratedBridgeSystemInterface.Protocol );
        }
        else
        {
            _ibsProtocol.ResetToDefault();
        }
    }
    else
    {
        _ibsIsFitted.ResetToDefault();
        _ibsProtocol.ResetToDefault();
    }
    NewParametersLoaded();
}

bool XIUExternalInterfaceParameters::IBSIsFitted()
{
    return _ibsIsFitted.Value();
}

HamJet::Types::HJTypes::ExternalProtocolType XIUExternalInterfaceParameters::IBSProtocol()
{
    return _ibsProtocol.Value();
}
