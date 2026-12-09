/// A wrapper around the IlluminationManager that adds handlers for SystemModel updates.
/// Required as the Remote and Backup systems do things a little differently
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/RemoteController.h"


// Types

namespace AVX3
{
class RemoteIlluminationManager
{
public:
    /// Handle every attempt to Load a Node Record (successful or otherwise).
    /// Used to enable Indication at start-up if we don't have a valid Node Record (un-configured), and to read the Area Index if we do.
    ///
    /// @attribute Handler(NewNodeRecordLoaded, Function)
    ///
    static void HandleNodeRecordLoaded();

    /// @attribute Handler(AreaIlluminationUpdated, Function)
    ///
    static void HandleAreaIlluminationUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    static uint8_t _areaIndex;
};

}
// namespace AVX3
