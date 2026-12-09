/// A static class to manage Support Operations that can be performed by this SDU.
/// Controlled by the SDUDisplay's SupportOperationsController.
///

#pragma once

// Includes
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJDataUtilities/Builder.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "SupportOperation.h"
#include "OverrideSystem.h"
#include "StopSystem.h"
#include "ReformatNVFileSystem.h"
#include "WaitForSystemCredentialSynchronisation.h"
#include "ReplaceUnit.h"
#include "CheckAndCorrectVesselIdentifier.h"
#include "ScanProgramImages.h"
#include "DoReset.h"
#include "IdentifyAndProgramNode.h"
#include "WaitForNetworkExitBoot.h"
#include "RetrieveNodeRecordsAndMemberMap.h"
#include "RetrieveVesselIdentifier.h"
#include "WaitForURDBackupCompletion.h"


// Types
namespace AVX3
{
    class SupportOperationsManager
    {
    public:

        /// Being commanded and sending feedback from Support Operations is done over the local Support Network.
        ///
        /// @attribute Handler(SupportNetworkEstablished, Function)
        ///
        static void HandleSupportNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(SystemNetwork0Established, Function)
        ///
        static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(SystemNetwork1Established, Function)
        ///
        static void HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(CommandTick, 500)
        ///
        static void Tick();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSupportOperationsSync)
        ///
        static void HandleSupportOperationsSyncMessage( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        /// Several of the usual static classes need to be deactivated and only reactivated when a Support Operation is in progress.
        ///
        static void EnableSupportOperations( bool enable );

        static HamJet::Comms::Network::NetworkPortReference _supportNetworkReference;
        static HamJet::Comms::Network::NetworkPortReference _system0NetworkReference;
        static HamJet::Comms::Network::NetworkPortReference _system1NetworkReference;

        // PENDING: Consider using SystemModel instead if it can add value here
        // The running operation is ONLY ever set by the Support Operations Control Sync from the SDUDisplay
        static HamJet::Protocols::AVX3Protocol::SupportOperationsSync _lastCommandSync;

        using SupportOperationBuilder = HamJet::Data::Utilities::Builder<SupportOperation,
                                                                         OverrideSystem,
                                                                         StopSystem,
                                                                         ReformatNVFileSystem,
                                                                         WaitForSystemCredentialSynchronisation,
                                                                         ReplaceUnit,
                                                                         CheckAndCorrectVesselIdentifier,
                                                                         ScanProgramImages,
                                                                         DoReset,
                                                                         IdentifyAndProgramNode,
                                                                         WaitForNetworkExitBoot,
                                                                         RetrieveNodeRecordsAndMemberMap,
                                                                         RetrieveVesselIdentifier,
                                                                         WaitForURDBackupCompletion>;

        static SupportOperationBuilder _supportOperation;

        static HamJet::RTE::Timing::ExpiryTimer _displayNodeExpiryTimer;
        // Our comms to the Display Node should be reliable, but not sure how reliable it is...
        // Duplicated in the SDUDisplay's SupportOperationsController
        // PENDING: Figure out a reasonable expiry time - this is currently 6 x our standard Transmit Time (500 ms)
        static constexpr uint32_t _DisplayNodeExpiryTime = 3000;

    };
}
