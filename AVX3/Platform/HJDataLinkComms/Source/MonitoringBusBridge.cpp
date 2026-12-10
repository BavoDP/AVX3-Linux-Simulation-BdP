///
/// A special version of a BusBridge that
/// supports node monitoring with NodeMonitor
///

#include "HJDataLinkComms/MonitoringBusBridge.h"
#include "HJDataLinkComms/NodeMonitor.h"
#include "ISO11783Protocol/PGN.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Data::Utilities;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    bool MonitoringBusBridge::AddCANFrameBufferPort(ICANFrameBufferPort& frameBufferPort, HamJet::Drivers::HWMap::CANPort portID)
    {
        if ( Enum::Value( portID ) != HamJet::Drivers::HWMap::PortNone )
        {
            // Add a new recorder for the port to NodeMonitor if we're given a valid port
            NodeMonitor::AddRecorder(new AddressRecorder(portID));
        }
        else
        {
            // don't add a recorder
        }
        //  tag the port with the portID, and then call the base HJComms::BusBridge equivalent function
        frameBufferPort.PortID = portID;
        return HamJet::Comms::DataLink::BusBridge::AddCANFrameBufferPort(frameBufferPort);
    }

    void MonitoringBusBridge::ProcessFrame( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame, HamJet::Drivers::HWMap::CANPort portID )
    {
        if ( frame.PGN() != HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAddressClaimed )
        {
            if ( Enum::Value( portID ) != HamJet::Drivers::HWMap::PortNone )
            {
                NodeMonitor::Update( frame.Source(), portID, frame.ReceivedPortIndex() );
            }
            else
            {
                // do nothing
            }
        }
        else
        {
            // An AddressClaim may be claiming the address of a node we already know about on another bus.
            // If we mistakenly add a record here, we may think that the node that already had this address has traveled to another bus!
            // Wait for it to really start sending something other than AddressClaimed on this address before adding or updating the record.
        }
    }

}
}
}
