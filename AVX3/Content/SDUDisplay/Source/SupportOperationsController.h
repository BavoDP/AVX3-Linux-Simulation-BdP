/// A static class to control the Support Operations that can be performed by this SDU.
/// A language clarification: Support 'Functions' include these Support Operations as well as
/// turning on WiFi to allow an external Support Application to perform its own set of Support Operations.
/// All of these Operations are locked behind the Support Functions Lock.
///
/// Actual functionality is implemented in the SDUSupport Node's SupportOperationsManager,
/// this class is just in charge of controlling it.
///

#pragma once

// Includes
#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/Builder.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "SupportProcedure.h"
#include "SystemRecoveryProcedure.h"
#include "UnitReplacementProcedure.h"
#include "StopSystemProcedure.h"
#include "SoftwareUpdateProcedure.h"
#include "UnitReplacementDataBackupProcedure.h"
#include "HamRTime/ProcessRunner.h"

// Types
namespace AVX3
{
    class SupportOperationsController
    {
    public:

        /// Demanding and getting feedback from the Support Node is done over the local Support Network.
        /// This class does not send or receive anything from the main System Network.
        ///
        /// @attribute Handler(SupportNetworkEstablished, Function)
        ///
        static void HandleSupportNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(CommandTick, 500)
        ///
        static void Tick();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSupportOperationsSync)
        ///
        static void HandleSupportOperationsSyncMessage( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(AllRetrievedNodeDataLoaded, Function)
        ///
        static void HandleAllRetrievedNodeDataLoaded();

        /// Get whether the Support Node is present and responding to our Support Operations Control Sync messages
        ///
        static bool SupportOperationsAreAvailable();

        /// Get the Support Operation that is currently being actioned, for feedback to the HMI.
        /// Note: this is what the Controller is currently attempting.
        ///
        static HamJet::Types::AVX3Types::SupportOperation Operation();

        /// Get the progress through the currently actioned Support Operation.
        /// Not relevant for all Operations, but hopefully correctly populated for all HMI that
        /// needs it.
        ///
        static HamJet::Types::HJTypes::PercentageShort Progress();

        /// Start the System Recovery Procedure.
        /// Will cancel any other running Procedure.
        ///
        static void StartSystemRecovery();

        /// Start the Unit Replacement Procedure.
        /// Will cancel any other running Procedure.
        ///
        static void StartUnitReplacement( HamJet::Types::HJTypes::GUID28 removedUnitGUID,
                                          HamJet::Types::HJTypes::GUID28 replacementUnitGUID );

        /// Start the Stop System Procedure.
        /// Will cancel any other running Procedure.
        ///
        static void StartStopSystem();

        /// Start the Software Update Procedure.
        /// Will cancel any other running Procedure.
        ///
        static void StartSoftwareUpdate();

        /// Return the Node GUID for programming when programming and there is a node available.
        /// None otherwise.
        ///
        static HamJet::Types::HJTypes::GUID32 ProgrammingNodeGUID();

        /// Return true if we expect other nodes in the system to be in boot.
        ///
        static bool ExpectOtherNodesInBoot();

        /// Finish any running Procedure.
        /// Sets the Support Node back to its idle state, which will return control
        /// to the control system.
        ///
        static void Finish();

        /// Get the address of our local Support Node
        ///
        static HamJet::Protocols::ISO11783Protocol::Address SupportNodeAddress() { return _supportNodeAddress; }

        /// Get the network reference of our local Support Node
        ///
        static HamJet::Comms::Network::NetworkPortReference SupportNetworkReference() { return _supportNetworkReference; }

        /// Return true if we are the backup store of Unit Replacement Data
        ///
        static bool IsUnitReplacementDataBackupStore();

        /// Return true if our Unit Replacement Data backup is OK
        ///
        static bool UnitReplacementDataBackupIsOK()
        {
            return ( _lastFeedbackSync.UnitReplacementDataIsOK == HamJet::Types::HJTypes::Discrete::On );
        }

        /// Start the Support Node process running.
        ///
        static void StartSupportNodeProcess();

        /// Stop the Support Node Process.
        ///
        static void StopSupportNodeProcess();

    private:
        static const bool _Trace = false;

        static void UpdateRunningProcedure();

        static HamJet::Comms::Network::NetworkPortReference _supportNetworkReference;
        static HamJet::Protocols::ISO11783Protocol::Address _supportNodeAddress;
        // PENDING: Consider using SystemModel instead if it can add enough value to justify it here
        static HamJet::Protocols::AVX3Protocol::SupportOperationsSync _lastFeedbackSync;

        // Command data
        static HamJet::Types::HJTypes::GUID28 _removedUnitGUID;
        static HamJet::Types::HJTypes::GUID28 _replacementUnitGUID;
        static HamJet::Types::HJTypes::GUID32 _programUnitGUID;

        // We can be doing one of several Support Operation Sequences at any given time
        using SupportProcedureBuilder = HamJet::Data::Utilities::Builder<SupportProcedure,
                                                                         SystemRecoveryProcedure,
                                                                         UnitReplacementProcedure,
                                                                         StopSystemProcedure,
                                                                         SoftwareUpdateProcedure,
                                                                         UnitReplacementDataBackupProcedure>;

        static SupportProcedureBuilder _supportProcedure;

        static HamJet::RTE::Timing::ExpiryTimer _supportNodeExpiryTimer;
        // Our comms to the Support Node should be reliable, but not sure how reliable it is...
        // Duplicated in the SDUSupport's SupportOperationsManager
        // PENDING: Figure out a reasonable expiry time - this is currently 3 x our standard Transmit Time (500 ms)
        static constexpr uint32_t _SupportNodeExpiryTime = 1500;

        static HamJet::RTE::ProcessRunner _supportNodeProcess;
    };
}
