///
/// NodeMonitor: A static class that manages all AddressRecorders
///

// Includes
#include "HJDataLinkComms/NodeMonitor.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Types

    // External Functions & Data

    // Global data

    // Local Data
    AddressRecorder* NodeMonitor::_precorders[NodeMonitor::_MaxNumPorts];

    // Constant data

    // Local Functions

    // Class Implementation

    void NodeMonitor::AddRecorder(AddressRecorder* precorder)
    {
        if ( precorder != nullptr )
        {
            uint32_t portNumber = precorder->PortNumber();
            _DEBUG_ASSERT_(portNumber < _MaxNumPorts);
            _precorders[portNumber] = precorder;
        }
    }

    void NodeMonitor::Update(HamJet::Protocols::ISO11783Protocol::Address address, HamJet::Drivers::HWMap::CANPort port, uint_fast8_t receivedPortIndex)
    {
        // Check that we have a recorder matching the port, if so add the record
        auto* precorderToUpdate = _precorders[(uint32_t)port];

        if ( ( precorderToUpdate != nullptr ) &&
             ( precorderToUpdate->Update(address, receivedPortIndex ) == true ) )
        {
            Trace::WriteLineIf(_Trace, "Address %d added", address );

            // Remove any duplicates of the address from any other recorders. Duplicates
            // can happen when a node claims an address that was previously used by a
            // node on a different bus. Having an address recorded by two recorders can
            // result in the BusStatus class mistakenly identifying a node that now owns the
            // address as being on a bus that it is not on. This causes an erroneous unexpected
            // unit fault.
            for ( auto* precorder : _precorders )
            {
                if ( ( precorder != nullptr ) &&
                     ( precorder != precorderToUpdate ) )
                {
                    precorder->Remove( address, receivedPortIndex );

                    Trace::WriteLineIf( _Trace, "Address %d removed", address );
                }
                else
                {
                    // Don't remove from the port we just added to and don't do anything to non-existent records!
                }
            }
        }
        else
        {
            // Either failed to add or merely updated an existing record
        }
    }

    void NodeMonitor::Clear(HamJet::Drivers::HWMap::CANPort port)
    {
        // Flush the records of the recorder of the given port if it exists
        if (_precorders[(uint32_t)port] == nullptr)
        {
            // No recorder on given port!
            _DEBUG_ASSERT_(false);
        }
        else
        {
            _precorders[(uint32_t)port]->Clear();
        }
    }

    void NodeMonitor::Tick()
    {
        // Tick all existing AddressRecorders, will call FireRemovedEvent for all records which expire on this Tick
        for ( auto* precorder : _precorders )
        {
            if ( precorder != nullptr )
            {
                precorder->Tick();
            }
            else
            {
                // Don't do anything to non-existent records!
            }
        }
    }

    uint_fast8_t NodeMonitor::GetActiveAddresses( HamJet::Protocols::ISO11783Protocol::Address* pinto, uint_fast8_t size,
                                                  HamJet::Drivers::HWMap::CANPort port,
                                                  uint_fast8_t receivedPortIndex /* =0 */ )
    {
        // Update the given array of active addresses on a port if a recorder for the port exists
        if (_precorders[(uint_fast8_t)port] == nullptr)
        {
            // No recorder on the given port
            _DEBUG_ASSERT_(false);
            return 0;
        }
        else
        {
            return _precorders[(uint_fast8_t)port]->GetActiveAddresses(pinto, size, receivedPortIndex );
        }
    }

    bool NodeMonitor::RecorderIsAvailableForPort( HamJet::Drivers::HWMap::CANPort port )
    {
        return _precorders[(uint_fast8_t)port] != nullptr;
    }
}
}
}
