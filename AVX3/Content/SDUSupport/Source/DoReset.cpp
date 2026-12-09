/// The Support Operation to reset the rest of the system
///

// Includes
#include "DoReset.h"

#include "HJHAL/uPDriver.h"
#include "HJDataUtilities/Packer.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Characteristics;

// Class Implementation
DoReset::DoReset( HamJet::Comms::Network::NetworkPortReference networkReference, NodeNumber nodeNumber ) :
    _networkReference( networkReference ),
    _sendResetCallback( this, &DoReset::SendReset ),
    _sendResetTimer( _sendResetCallback ),
    _sentCounter( 0 )
{
    Trace::WriteLine( __FUNCTION__ );
    // Prepare the reset message data
    memset( _data, 0x00, HJProtocol::BootMessage::DataCapacity );
    Packer packer( _data, HJProtocol::BootMessage::DataCapacity );
    if ( HamJet::Types::IsInRange( nodeNumber ) )
    {
        packer.AddRange( uPDriver::ResetExceptionKeyPrefix,
                         StringHelper::Length( uPDriver::ResetExceptionKeyPrefix,
                                               HJProtocol::BootMessage::DataCapacity ) );
        packer.AddUInt32( HamJet::Types::HJTypes::Convert::ToNodeGUID( Identity::NodeIdentity::UnitGUID(), nodeNumber ) );
    }
    else
    {
        packer.AddRange( uPDriver::DoResetKey, StringHelper::Length( uPDriver::DoResetKey, HJProtocol::BootMessage::DataCapacity ) );
    }
    _blob.Set( _data, HJProtocol::BootMessage::DataCapacity );

    // Start timer and kick off now!
    _sendResetTimer.StartPeriodic( _ResetDelayInMs );
}

DoReset::~DoReset()
{
    Trace::WriteLine( __FUNCTION__ );

    // Stop the timer!
    _sendResetTimer.Stop();
}

void DoReset::SendReset()
{
    // Sequence number is not used for this command. Set to ZERO.
    HJProtocol::BootMessage command( BootMessageID::CommandResetProcessor, 0, &_blob );
    NetworkService::Send( &command, _networkReference );

    // Count
    _sentCounter++;
    if ( _sentCounter >= _ResetCount )
    {
        // Have sent all. Now stop.
        _sendResetTimer.Stop();
    }

    Trace::WriteLine( "%s: %u", __FUNCTION__, _sentCounter);
}

PercentageShort DoReset::Poll()
{
    return Progress( _sentCounter, _ResetCount );
}
