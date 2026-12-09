/// PENDING: CAP
/// Throw away this when CAP comes in. It will then get replaced by the real deal.
/// This is just here so that Jet-Bus Nodes can find their Measurements Backup...
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Types

namespace AVX3
{
    class ParameterManager
    {
    public:

        static void Init();

        /// @attribute Handler(CommandTick, 100)
        static void Tick();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNParametersBackupStatus)
        ///
        static void HandleParametersBackupStatus( const HamJet::Protocols::AVX3Protocol::ParametersBackupStatus& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle a change of Vessel
        ///
        /// @attribute Handler(NewVesselKeyDetected, Function)
        static void HandleNewVesselKeyDetected();

        /// Handle file system reformatted
        ///
        /// @attribute Handler(FileSystemReformatted, Function)
        static void HandleFileSystemReformatted();

        /// NetworkInfo for the source of the backup
        ///
        static HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* BackupStoreNetworkInfo();

    private:
        ParameterManager() = delete;

        static constexpr bool _Trace = false;

        static HamJet::Models::SystemModels::AVX3::NodeNetworkInfo _backupStoreAddress;
        static HamJet::Types::HJTypes::GenericStatus _backupStoreStatus;

        // Allow to miss up to 3 messages at the slowest rate
        static constexpr uint32_t _BackupStoreExpiryTime = 1000u * 3u;
        static HamJet::RTE::Timing::ExpiryTimer _backupStoreExpiryTimer;
    };

}

