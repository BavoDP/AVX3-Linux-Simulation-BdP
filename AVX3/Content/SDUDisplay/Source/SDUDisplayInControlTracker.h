/// Tracks whether the control-set this SDUDisplay is part of is in-control
///

#pragma once
#include "AVX3SystemModel/Layout/RemoteController.h"


namespace AVX3
{
class SDUDisplayInControlTracker
{
public:
    /// Handle when the In-Control Control Set is updated
    ///
    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    static bool IsInControl() { return _inControl; }

private:
    /// Indicate to any handlers that the InControl status changed
    ///
    /// @attribute Trigger(InControlStateChanged, Function)
    ///
    static void InControlStateChanged( bool isInControlNow );

    static bool _inControl;

};
}
