/// Manages the Multiplexer that controls which node is physically connected to the outputs and
/// external devices.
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

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HamRTime/Collections/Flags.h"

#include "OperatingConditionSTM.h"


// Defines

// Types

namespace AVX3
{
    class MuxManager
    {
    public:
        /// Initialises the MuxManager
        /// @param nodeNumber              The node number of the node this is
        /// @param request                 Mux request output pin (usually ***_REQ)
        /// @param muxStatus               Mux status input pin (usually ***_CTRL)
        /// @param requestStatus           Mux request/no-request status input pin (usually ***_NOREQ or ***_IS_REQD).
        ///                                Use InputNone if not fitted.
        /// @param peerOperationalStatus   Input pin for reading the operational status of the peer node.
        ///                                May be set to InputNone on leader nodes.
        /// @param localOperationalStatus  Output pin for signaling the operational status to the peer node.
        ///                                May be set to InputNone on leader nodes.
        /// @param nonMuxCriticalFaults    64-bit Faults Mask that indicates which Faults (if any) may be present and still allow the Mux to be
        ///                                 requested
        /// @param requestIsNoRequest      Indicates sense of 'requestStatus' input pin:
        ///                                 - 'true' (default) means input indicates NO-ONE is requesting the Mux ("NOREQ")
        ///                                 - 'false' means input indicates SOMEONE is requesting the Mux ("IS_REQD")
        ///
        /// NOTE:- Specific implementations currently use 'requestStatus' simply to send out a
        ///         Trace line, but we may want to raise faults based on its state later.
        ///
        static void Init( HamJet::Types::HJTypes::NodeNumber nodeNumber,
                          HamJet::Drivers::HWMap::OutputPin request,
                          HamJet::Drivers::HWMap::InputPin muxStatus,
                          HamJet::Drivers::HWMap::InputPin requestStatus,
                          HamJet::Drivers::HWMap::InputPin peerOperationalStatus,
                          HamJet::Drivers::HWMap::OutputPin localOperationalStatus,
                          HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> nonMuxCriticalFaults,
                          bool requestIsNoRequest =true );

        /// Read the current state of the Mux.
        /// @return     'On' if this Node has the Mux; 'Off' if it doesn't; 'Not Fitted' if the Node has no Mux
        ///
        static HamJet::Types::HJTypes::Discrete MuxState();

        /// Get the current state of the mux from this node's perspective: Do we have the mux or not?
        ///
        static bool HaveMux();


        /// Tick the MuxManager. Used for non-Leaders to check that *someone* has the Mux when in
        /// Operational with Non-Critical faults.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Handler for changes to the Operating Condition which affects whether we request the Mux
        /// or not.
        ///
        /// @param psignallingSTM    Pointer to the OperatingConditionSTM
        /// @param previous          The Previous state of the state machine
        /// @param current           The Current (new) state of the state machine
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        /// Handler for changes to the Leadership State which (for Leaders) affects whether we request the Mux or not.
        /// NEVER called for non-Leader Node Apps.
        ///
        /// @attribute Handler(LeadershipStateChanged, Function)
        ///
        static void HandleLeadershipStateChanged();

        /// Manually control the Mux state. Node must be 'Non-Participating' ('Stopped' or have no Leader).
        /// NOTE that this will only apply until the next change of Operating Condition STM State OR Leadership State
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSetupMuxRequest)
        ///
        static bool HandleSetupMuxRequestCommand( const HamJet::Protocols::AVX3Protocol::SetupMuxRequestParameterPairs& fields,
                                                  HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        static const bool _Trace = false;


        /// Value of the MAIN_TX / MAIN_RX pins that indicate that the node is Operational
        ///
        static const bool _IsOperationalSense = false;

        /// Private constructor as this is a static class
        ///
        MuxManager() = delete;

        /// Request control of the mux for ourselves
        /// Will only cause a change in the state of the mux if we weren't already requesting, and the other node isn't requesting
        ///
        static void RequestMux();

        /// Relinquish control of the mux
        /// Will only cause a change in the state of the mux if we were requesting, and the other node is requesting
        ///
        static void RelinquishMux();

        /// Request control of the Mux IF the peer node is Non-Operational, otherwise Relinquish it.
        /// Reads the peerOperationalStatus pin to determine the peer node status. Will assert if
        /// _peerOperationalStatus is set to InputNone.
        ///
        static void RequestOrRelinquishMux();

        static bool _initialised;
        static bool _requestIsNoRequest;
        static HamJet::Types::HJTypes::NodeNumber _nodeNumber;
        static HamJet::Drivers::HWMap::OutputPin _request;
        static HamJet::Drivers::HWMap::InputPin _muxStatus;
        static HamJet::Drivers::HWMap::InputPin _requestStatus;
        static HamJet::Drivers::HWMap::InputPin _peerOperationalStatus;
        static HamJet::Drivers::HWMap::OutputPin _localOperationalStatus;
        static HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> _nonMuxCriticalFaults;

    };

}
// namespace AVX3

// Global data

// Macros

// Functions
