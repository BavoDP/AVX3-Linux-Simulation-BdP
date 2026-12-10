/// PENDING: CAP
/// Throw away this when CAP comes in. It will get replaced by the real deal in Common.
///
/// Class for reporting the status of the Parameters Backup Store
///

#pragma once

// Includes
#include "RateLimitedSender.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace AVX3
{
class ParametersBackupStore
{
public:
    /// Enable / Disable setter and getter
    ///
    static void Enable( bool enable );
    static bool IsEnabled() { return _enabled; }

    /// Report the status of the backup store
    ///
    /// @attribute Handler(CommandTick, 100)
    static void Poll();

    /// Handle a change of Vessel
    ///
    /// @attribute Handler(NewVesselKeyDetected, Function)
    static void HandleNewVesselKeyDetected();

    /// @attribute Handler(LeadershipStateChanged, Function)
    ///
    static void HandleLeadershipStateChanged();

private:

    /// Private constructor as this is a static class
    ParametersBackupStore() = delete;
    virtual ~ParametersBackupStore() = default;

    /// Send status message
    ///
    static void SendStatus( bool changed );

    static bool _enabled;
    static HamJet::Types::HJTypes::GenericStatus _status;
    static RateLimitedSender _statusSender;

};
}
