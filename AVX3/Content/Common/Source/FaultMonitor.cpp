/// Monitors all the Faults within a Node and publishes the state of the faults periodically
/// on the bus.
///
/// A Node specific .cpp file defines CheckCriticalFault() and CheckNonCritical().
///

// Includes
#include "FaultMonitor.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "PerformanceMonitor.h"

#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/ByteRepresentation.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::RTE;
using namespace HamJet::Data::Utilities;


ErrorNo FaultMonitor::Status = ErrorNotInitialised;
RateLimitedSender FaultMonitor::_faultSender;
RateLimitedSender FaultMonitor::_extendedFaultSender;
Network::NetworkPortReference FaultMonitor::_networkReference( Network::NoNetwork );

FaultMonitor::GenericFaultFlags FaultMonitor::_criticalFaults;
FaultMonitor::GenericFaultFlags FaultMonitor::_nonCriticalFaults;
FaultMonitor::GenericFaultFlags* FaultMonitor::_pmuxSwitchingFaults;

bool FaultMonitor::_leaderMissing = false;


void FaultMonitor::Init( bool trackMuxSwitchingFaults /*=false*/ )
{
    // Like all good `Init()` functions this is only ever called before we lock the Heap - so 'new' is fine.
    // And it seems rude to use up 16 bytes of RAM for all of the things that don't even HAVE a Mux...
    _pmuxSwitchingFaults = trackMuxSwitchingFaults ? new GenericFaultFlags : nullptr;

    // 'Status' is only used to prevent a Poll() before Init() - ALWAYS succeed...
    Status = ErrorOK;

    // Only check Critical faults on Init - we don't care about the others yet
    // and may not be able to read them all (and forcing reading all faults at startup would be slow).
    Poll( true );
}


void FaultMonitor::HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void FaultMonitor::Poll( bool criticalOnly /*= false*/ )
{
    if ( Status == ErrorNo::ErrorOK )
    {
        Diagnostics::ScopedInterval interval( PerformanceMonitor::Diagnostic( PerformanceMonitor::DedicatedSlot::FaultPoll ) );
        GenericFaultFlags criticalFaults;
        GenericFaultFlags nonCriticalFaults;

        for ( uint_fast8_t i = 0; i < _TotalNumberOfFaults; i++ )
        {
            GenericFaultFlags fault( static_cast<HamJet::Types::AVX3Types::GenericFaultFlagID>(i) );

            if ( CheckCriticalFault( i ) )
            {
                criticalFaults.Add( fault );
            }

            if ( !criticalOnly )
            {
                if ( CheckNonCriticalFault( i ) )
                {
                    nonCriticalFaults.Add( fault );
                }
            }
        }

        bool changed = (criticalFaults != _criticalFaults) || (nonCriticalFaults != _nonCriticalFaults);

        // Check and fire triggers
        if ( criticalFaults != _criticalFaults )
        {
            _criticalFaults = criticalFaults;

            if ( criticalFaults.IsEmpty() )
            {
                CriticalFaultsHealed();
            }
            else
            {
                CriticalFault();
            }
        }

        if ( !criticalOnly )
        {
            if ( nonCriticalFaults != _nonCriticalFaults )
            {
                _nonCriticalFaults = nonCriticalFaults;

                if ( nonCriticalFaults.IsEmpty() )
                {
                    NonCriticalFaultsHealed();
                }
                else
                {
                    NonCriticalFault();
                }
            }
        }

        // Don't worry if it can't be sent, just try again next time.
        Send( changed );
    }
}

void FaultMonitor::Send( bool changed /* =false */ )
{
    // Faults are 64-bit flags on the wire, but represented internally with 4 32-bit flags.
    // The first two are the Faults, the second two are the Extended Faults.
    const auto allFaults = ( _criticalFaults + _nonCriticalFaults );
    // Handle the first set first:
    {
        const auto faults = ByteRepresentation(
        {
            allFaults.BaseValue<0>(),
            allFaults.BaseValue<1>()
        } ).Cast<uint64_t>();

        AVX3Protocol::NodeFaults msg( faults );
        bool sent = _faultSender.Send( &msg, changed, _networkReference );
        if ( sent )
        {
            NodeTracker::HandleNodeFaults( msg, NodeTracker::LocalNetworkPortReference, NodeTracker::LocalAddress );
            // PENDING: Count success
        }
        else
        {
            // PENDING: Count failure
        }
    }

    // PENDING:(ALM) Ticket #7637. When all nodes are sending NodeFaults and ExtendedNodeFaults it causes several issues in extremely large vessel.
    //  One approach to mitigate the issue is to only send Extended when the unit has Extended fault.
    //  Ticket #7670 is raised as technical debt ticket for possible better implementation of sending ExtendedNodeFaults.
    if ( _TotalNumberOfFaults > StandardFaultCount )
    {
        const auto extendedFaults = ByteRepresentation(
        {
            allFaults.BaseValue<2>(),
            allFaults.BaseValue<3>()
        } ).Cast<uint64_t>();

        AVX3Protocol::ExtendedNodeFaults extendedMsg( extendedFaults );
        bool sent = _extendedFaultSender.Send( &extendedMsg, changed, _networkReference );
        if ( sent )
        {
            NodeTracker::HandleNodeFaults( extendedMsg, NodeTracker::LocalNetworkPortReference, NodeTracker::LocalAddress );

            // PENDING: Count success
        }
        else
        {
            // PENDING: Count failure
        }
    }
}

void FaultMonitor::SetMuxSwitchingFault( uint8_t flag, bool faultIsActive )
{
    if ( _pmuxSwitchingFaults != nullptr )
    {
        GenericFaultFlags fault( static_cast<HamJet::Types::AVX3Types::GenericFaultFlagID>( flag ) );
        if ( faultIsActive )
        {
            _pmuxSwitchingFaults->Add( fault );
        }
        else
        {
            _pmuxSwitchingFaults->Remove( fault );
        }
    }
}


void FaultMonitor::HandleLeaderFound()
{
    _leaderMissing = false;
}

void FaultMonitor::HandleLeaderMissing()
{
    _leaderMissing = true;
}
