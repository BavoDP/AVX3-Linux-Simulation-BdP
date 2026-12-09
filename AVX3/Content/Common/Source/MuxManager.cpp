/// Manages the multiplexer that controls which node is physically connected to the outputs.
/// Allows control to be requested, relinquished, and determined.
///
/// Multiplexer logic table:
/// A  B  Switch
/// 0  0  Stay
/// 0  1  B
/// 1  0  A
/// 1  1  Stay
///
/// Nodes with Muxes:   CIUConsole      CCUControl          JCUControl      GPIUCommon (PCXU + DPIU)
///                     MBUConsole      PCUPropulsionLine   SDUConsole      xJUCommon (SMJU, MJU, HRJU, FFCU)

// Includes
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "FaultMonitor.h"

#include "MuxManager.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Protocols;

using namespace HamJet::RTE::Diagnostics;


// Defines

namespace AVX3
{
    // Local data

    bool MuxManager::_initialised = false;
    bool MuxManager::_requestIsNoRequest;
    HJTypes::NodeNumber MuxManager::_nodeNumber;
    HWMap::OutputPin MuxManager::_request = HWMap::OutputPin( HWMap::ChannelNone );
    HWMap::InputPin MuxManager::_muxStatus = HWMap::InputPin( HWMap::ChannelNone );
    HWMap::InputPin MuxManager::_requestStatus = HWMap::InputPin( HWMap::ChannelNone );
    HWMap::InputPin MuxManager::_peerOperationalStatus = HWMap::InputPin( HWMap::ChannelNone );
    HWMap::OutputPin MuxManager::_localOperationalStatus = HWMap::OutputPin( HWMap::ChannelNone );
    HamJet::RTE::Collections::Flags<AVX3Types::GenericFaultFlagID> MuxManager::_nonMuxCriticalFaults;


    // Partial Class Implementation

    void MuxManager::Init( HJTypes::NodeNumber nodeNumber,
                           HWMap::OutputPin request,
                           HWMap::InputPin muxStatus,
                           HWMap::InputPin requestStatus,
                           HWMap::InputPin peerOperationalStatus,
                           HWMap::OutputPin localOperationalStatus,
                           HamJet::RTE::Collections::Flags<AVX3Types::GenericFaultFlagID> nonMuxCriticalFaults,
                           bool requestIsNoRequest /*=true*/ )
    {
        // These Pins MUST be defined - 'peerOperationalStatus' MUST be defined to call 'RequestOrRelinquishMux()' (which Leaders never call)
        if ( ((uint32_t)request != HWMap::ChannelNone) &&
             ((uint32_t)muxStatus != HWMap::ChannelNone)  )
        {
            _initialised = true;
            _nodeNumber = nodeNumber;
            _request = request;
            _muxStatus = muxStatus;
            _requestStatus = requestStatus;
            _peerOperationalStatus = peerOperationalStatus;
            _localOperationalStatus = localOperationalStatus;
            _nonMuxCriticalFaults = nonMuxCriticalFaults;
            _requestIsNoRequest = requestIsNoRequest;

            // We don't want the Mux until something else tells us to get it
            // BUT we want to make sure that we gain the Mux if the other node is dead
            // so request it briefly
            RequestMux();
            // No Sleep needed here
            RelinquishMux();
        }
    }


    bool MuxManager::HaveMux()
    {
        return ( MuxState() == HJTypes::Discrete::On );
    }

    HJTypes::Discrete MuxManager::MuxState()
    {
        HJTypes::Discrete muxState = HJTypes::Discrete::NotFitted;

        if ( _initialised )
        {
            bool pinState;
            if ( HAL::ReadPin( _muxStatus, pinState, true ) )
            {
                if ( !pinState )
                {
                    // Mux Status pin = LOW - 'A' has Mux
                    muxState = (_nodeNumber == 0) ? HJTypes::Discrete::On : HJTypes::Discrete::Off;
                }
                else
                {
                    // Mux Status pin = HI - 'B' has Mux
                    muxState = (_nodeNumber == 1) ? HJTypes::Discrete::On : HJTypes::Discrete::Off;
                }
            }
            else
            {
                // Cannot tell who has mux (should never happen - we're reading a uP Pin)
                muxState = HJTypes::Discrete::Error;
            }
        }
        return muxState;
    }


    void MuxManager::Tick()
    {
        if ( _initialised && !LeadershipManager::IsALeader() )
        {
            // We are NOT a Leader...
            if ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::OperationalWithNonCriticalFaults )
            {
                // We are in a less-than-perfect state, but possibly perfect enough, and possibly more perfect than our peer...
                RequestOrRelinquishMux();
            }
        }
    }

    void MuxManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                              OperatingConditionSTM::State previous,
                                                              OperatingConditionSTM::State current )
    {
        if ( _initialised )
        {
            if ( current == OperatingConditionSTM::State::Init )
            {
                // In Init
                // We can't request or relinquish the Mux yet as the hardware isn't initialised
            }
            else if ( psignallingSTM->SubstateOfNonFunctional( current ) )
            {
                // In Non-Functional
                // Can't guarantee that we can control the Mux at this point as functional initialisation hasn't finished.
                // However the Mux Request pin will be 0 because it initialised that way and we haven't touched it yet
                // This relies on the assumption that the only way into Non-Functional state is from Init.
                _DEBUG_ASSERT_( ( previous == OperatingConditionSTM::State::Init ) || psignallingSTM->SubstateOfNonFunctional( previous ) );
            }
            else if ( psignallingSTM->SubstateOfNonParticipating( current ) )
            {
                if ( LeadershipManager::IsALeader() )
                {
                    // We are a Leader. Request the Mux if we are an Active or Stand-down leader
                    // *even though we are non-Participating* (Mux follows Leadership - ALWAYS)
                    if ( LeadershipManager::IsLeadingMainOrLocalGroup() )
                    {
                        RequestMux();
                    }
                    else
                    {
                        RelinquishMux();
                    }
                }
                else
                {
                    // Not a Leader. ALWAYS Relinquish the Mux when non-Participating,
                    RelinquishMux();
                }
            }
            else if ( psignallingSTM->SubstateOfOperational( current ) )
            {
                if ( LeadershipManager::IsALeader() )
                {
                    // We are a Leader. Request the Mux if we are an Active or Stand-down leader
                    // *even if we have NonCriticalFaults* (Mux follows Leadership - ALWAYS)
                    if ( LeadershipManager::IsLeadingMainOrLocalGroup() )
                    {
                        RequestMux();
                    }
                    else
                    {
                        RelinquishMux();
                    }
                }
                else
                {
                    // Not a Leader. Request the Mux if in FullyOperational,
                    // else only request if our peer is Non-Operational OR we have non-Mux-critical Faults...
                    if ( current == OperatingConditionSTM::State::FullyOperational )
                    {
                        RequestMux();
                    }
                    else if ( current == OperatingConditionSTM::State::OperationalWithNonCriticalFaults )
                    {
                        RequestOrRelinquishMux();
                    }
                    else
                    {
                        // Should never happen - Probably means a new sub-state has been added to "Operational"
                        _DEBUG_ASSERT_( false );
                    }
                }
            }
            else if ( current == OperatingConditionSTM::State::Reset )
            {
                // We're about to go down, but relinquish anyway for the hell of it
                RelinquishMux();
            }
            else
            {
                // current state is Invalid which should never happen, or
                // some other state we missed.
                _DEBUG_ASSERT_( false );
            }

            // Signal our operational state to our peer
            if ( _localOperationalStatus != HWMap::ChannelNone )
            {
                // PENDING - Signaling our operational status could be done as part of the OperatingConditionSTM,
                //           but currently the only user of this functionality is this class, and it's unit specific
                //           so currently easier and cleaner to do it here.
                HAL::WritePin( _localOperationalStatus,
                                psignallingSTM->SubstateOfOperational( current ) ? _IsOperationalSense : ! _IsOperationalSense, true );
            }
        }
    }

    void MuxManager::HandleLeadershipStateChanged()
    {
        if ( _initialised && LeadershipManager::IsALeader() )
        {
            // We are a Leader (we must be or this wouldn't be called - Dur!)
            // Request the Mux if we are an Active or Stand-down leader
            // *even if we are non-Participating OR have non-critical faults* (Mux follows Leadership - ALWAYS)
            if ( OperatingConditionManager::OperatingCondition() != AVX3Types::OperatingCondition::NonFunctional )
            {
                if ( LeadershipManager::IsLeadingMainOrLocalGroup() )
                {
                    RequestMux();
                }
                else
                {
                    RelinquishMux();
                }
            }
            else
            {
                // Non-Functional Operating Condition
                // Don't change our requesting of the Mux
            }
        }
    }


    /// Manually request or relinquish the Mux. Node must be Stopped.
    /// NOTE that this will only apply until the next change of Operating Condition STM State OR Leadership State
    ///
    bool MuxManager::HandleSetupMuxRequestCommand( const AVX3Protocol::SetupMuxRequestParameterPairs& fields,
                                                   HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( _initialised )
        {
            if ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped )
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
            }
            else if ( fields.Number() < fields.MaxNumber() )
            {
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
            }
            else
            {
                // All good! Do that thang...
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

                if ( fields.RequestMux.GetValue() )
                {
                    MuxManager::RequestMux();
                }
                else
                {
                    MuxManager::RelinquishMux();
                }
            }
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
        }

        // This is a Command - we ALWAYS send an Ack
        return true;
    }


    //========================================================================
    // NOTE: MuxManager::RequestMux() has a target-specific implementation
    //========================================================================

    void MuxManager::RelinquishMux()
    {
        if ( _initialised )
        {
            Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
            if ( _request == HWMap::OutputPin( HWMap::ChannelNone ) )
            {
                // Request pin channel hasn't been initialised (or initialised badly)
                // Won't try to relinquish, and will rely on the fact that the hardware
                // won't request until told to - so we're probably not requesting.

                // However, if we get here it suggests someone thinks they can manipulate the Mux
                // when they can't so assert so they know they can't
                _DEBUG_ASSERT_( false );
            }
            else
            {
                HAL::WritePin( _request, false, true );
            }
        }
    }

    void MuxManager::RequestOrRelinquishMux()
    {
        auto currentFaults = FaultMonitor::Faults();
        currentFaults.Remove( _nonMuxCriticalFaults );

        if ( _peerOperationalStatus == HWMap::ChannelNone )
        {
            // No means of checking whether the peer is Non-Operational (Leaders never call this function)
            _DEBUG_ASSERT_( false );
        }
        else if ( currentFaults.IsEmpty() )
        {
            // We have no mux critical faults - continue to request the Mux...
            RequestMux();
        }
        else
        {
            // Read the _peerOperationalStatus pin to see whether our peer is operational
            bool peerOperational;
            if ( HAL::ReadPin( _peerOperationalStatus, peerOperational, true ) )
            {
                if ( peerOperational == _IsOperationalSense )
                {
                    RelinquishMux();
                }
                else
                {
                    // Peer is not Operational (i.e. is Non-Participating, Non-Function, Init or dead)
                    RequestMux();
                }
            }
            else
            {
                // Couldn't read the pin to determine our peer's health.
                // This is just a plain old GPIO pin, so if we can't read it something is very
                // wrong so relinquish the Mux.
                RelinquishMux();
            }
        }
    }

}
// namespace AVX3
