
using System;
using System.Runtime.Versioning;
using Microsoft.Win32;

namespace HJDataUtilities
{
    public static class Win32SystemEventMonitor
    {
        public static EventHandler<string> SystemUnlocked;
        public static EventHandler<string> UserLoggedOn;
        public static EventHandler<string> SystemResumed;

        [SupportedOSPlatform( "windows" )]
        static Win32SystemEventMonitor()
        {
            // SystemEvents is Windows-only, elsewhere the events simply never fire
            if ( !OperatingSystem.IsWindows() )
            {
                return;
            }

            SystemEvents.PowerModeChanged += OnPowerModeChanged;
            SystemEvents.SessionSwitch += OnSessionSwitched;
        }


        [SupportedOSPlatform( "windows" )]
        private static void OnSessionSwitched( object sender, SessionSwitchEventArgs e )
        {
            if ( e.Reason == SessionSwitchReason.SessionUnlock )
            {
                SystemUnlocked?.Invoke( null, "Unlocked" );
            }

            if ( e.Reason == SessionSwitchReason.SessionLogon )
            {
                UserLoggedOn?.Invoke( null, "Logged On" );
            }
        }

        [SupportedOSPlatform( "windows" )]
        private static void OnPowerModeChanged( object sender, PowerModeChangedEventArgs e )
        {
            if ( e.Mode == PowerModes.Resume )
            {
                SystemResumed?.Invoke( null, "Resumed" );
            }
        }
    }
}
