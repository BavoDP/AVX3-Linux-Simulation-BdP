/// Static class to watch for Expiry of Display sources.
/// Must be Initialised AFTER the SystemModel
///
/// Used to Reset the node app if buttons dissapear.
///
///

// Includes
#include "DisplayExpiryWatcher.h"
#include "SupportOperationsController.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "DisplayModelManager.h"
#include "WifiAccessPoint.h"
#include "HJHAL/uPDriver.h"
#include "HJTypes/Types.h"
#include "HamRTime/Compatibility.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;

bool DisplayExpiryWatcher::_rebootingForProgramming = false;

// Types

// External Functions & Data

// Global data

// Local data
// We expect HandleSystemModelUpdated to be called before HandleDisplayButtonInputsUpdated
// but just in case it isn't pre-load the grace period.
uint32_t DisplayExpiryWatcher::_initialGraceRemaining = _GracePeriod;

// Constant data

// Local Functions

// Class Implementation

void DisplayExpiryWatcher::HandleSystemModelUpdated()
{
    // Just make sure the new binding data hasn't taken away our Local DisplayController
    // or the Button State Sources.
    if ( !WatchedSourcesExist() && !_rebootingForProgramming )
    {
        ResetIfWifiIsOff( true );
    }

    // When doing a binding the Sources will not be populated straight away.
    // Start/Restart the grace period from when the SystemModel is updated to account for this.
    _initialGraceRemaining = _GracePeriod;
}

bool DisplayExpiryWatcher::WatchedSourcesExist()
{
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    return ( ( systemModel.LocalDisplayController() != nullptr ) &&
             ( systemModel.LocalDisplayController()->ButtonStateSourcesExist() ) );
}


void DisplayExpiryWatcher::RebootingForProgramming( bool rebootings )
{
    _rebootingForProgramming = rebootings;
    _initialGraceRemaining = _ProgrammingRebootGracePeriod;
}

void DisplayExpiryWatcher::Tick()
{
    if ( SupportOperationsController::ExpectOtherNodesInBoot() )
    {
        _initialGraceRemaining = _GracePeriod;
    }
    else
    {
        if ( _initialGraceRemaining > 0 )
        {
            _initialGraceRemaining--;
        }
        else
        {
            // We have given the Local SDUConsole a grace period to reboot
            // if it isn't back by now there is probably something wrong and we should
            // allow a reset
            _rebootingForProgramming = false;
        }
    }
}

void DisplayExpiryWatcher::HandleDisplayButtonInputsUpdated( DisplayController& displayController, const SourceEvents& eventFlags )
{
    // Check the DisplayController Button Input sources
    // We need to reset if these expire to ensure we don't brick a unit if
    // we can't turn on WiFi.
    if ( ( !displayController.NavUpInput().Latched().has_value() ) ||
         ( !displayController.NavSelectInput().Latched().has_value() ) ||
         ( !displayController.NavDownInput().Latched().has_value() ) )
    {
        // Only reset if there's no grace period remaining
        if ( _initialGraceRemaining <= 0 )
        {
            ResetIfWifiIsOff( false );
        }
    }
    else
    {
        // We've seen it not expired, the grace period is over
        _initialGraceRemaining = 0;
    }
}

void DisplayExpiryWatcher::ResetIfWifiIsOff( bool toServiceMode )
{
    // Blessed by HLDM #862:
    // Always ignore for Windows targets: Resetting has no benefit in simulation and is often triggered by poor performance.
    // For all other toolchains (realistically, LINUX_GCC for the real target) then ignore only if Wifi is enabled.
#ifndef TOOLCHAIN_IS_MSVS
    if ( WifiAccessPoint::DemandingEnabled() )
#endif
    {
        // We already have WiFi on, there's no point in resetting.
        // If someone turns Wifi off, it will reset immediately.
        HamJet::RTE::Diagnostics::Trace::WriteLine( "DisplayExpiryWatcher Reset: Ignored" );
        return;
    }

    HamJet::RTE::Diagnostics::Trace::WriteLine( "DisplayExpiryWatcher Reset" );

    ResetType resetType = ( toServiceMode ) ? ResetType::ToBoot
                                            : ResetType::SoftwareReset;
    // Note this will TRACE_ASSERT for us if there is no uPDriver instance.
    HamJet::Drivers::uPDriver::Instance().Reset( resetType );

    // If we hit the end of this function, our reset did nothing!
    // If we can't get into service mode now the unit may be bricked!
    HamJet::RTE::Diagnostics::Trace::WriteLine( "DisplayExpiryWatcher Reset: Hail Mary" );
    _TRACE_ASSERT_( false );
}