/// Stub implementation for MuxManager.
///
/// @file   StubNodeIdentity.stub.cpp
/// @date   22/11/16
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"
#include "MuxManager.h"

using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

// Types

// Local data

namespace AVX3
{

HamJet::Types::HJTypes::NodeNumber MuxManager::_nodeNumber;
HamJet::Drivers::HWMap::OutputPin MuxManager::_request = HamJet::Drivers::HWMap::OutputPin( HamJet::Drivers::HWMap::ChannelNone );
HamJet::Drivers::HWMap::InputPin MuxManager::_muxStatus = HamJet::Drivers::HWMap::InputPin( HamJet::Drivers::HWMap::ChannelNone );
HamJet::Drivers::HWMap::InputPin MuxManager::_noRequestStatus = HamJet::Drivers::HWMap::InputPin( HamJet::Drivers::HWMap::ChannelNone );
HamJet::Drivers::HWMap::InputPin MuxManager::_peerOperationalStatus = HamJet::Drivers::HWMap::InputPin( HamJet::Drivers::HWMap::ChannelNone );
HamJet::Drivers::HWMap::OutputPin MuxManager::_localOperationalStatus = HamJet::Drivers::HWMap::OutputPin( HamJet::Drivers::HWMap::ChannelNone );


// Class Implementation

void MuxManager::Init( HamJet::Types::HJTypes::NodeNumber nodeNumber,
    HamJet::Drivers::HWMap::OutputPin request,
    HamJet::Drivers::HWMap::InputPin muxStatus,
    HamJet::Drivers::HWMap::InputPin noRequestStatus,
    HamJet::Drivers::HWMap::InputPin peerOperationalStatus,
    HamJet::Drivers::HWMap::OutputPin localOperationalStatus )
{
    _nodeNumber = nodeNumber;
    _request = request;
    _muxStatus = muxStatus;
    _noRequestStatus = noRequestStatus;
    _peerOperationalStatus = peerOperationalStatus;
    _localOperationalStatus = localOperationalStatus;
}

void MuxManager::RelinquishMux()
{
}

bool MuxManager::HaveMux()
{
    return false;
}

void MuxManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
    OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    (void)psignallingSTM;
    (void)previous;
    (void)current;
}

void MuxManager::RequestMux()
{
    Trace::WriteLine( "Requesting Sink MUX." );
}

} // namespace AVX3
