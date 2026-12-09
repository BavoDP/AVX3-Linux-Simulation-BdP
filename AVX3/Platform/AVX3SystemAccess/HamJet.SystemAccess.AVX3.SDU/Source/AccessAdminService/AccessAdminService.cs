using System;
using System.Runtime.InteropServices;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.SDU.AccessAdmin
{
    public class AccessAdminService
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static bool StartAccess( SystemAccessMode mode,
                                        string logFolderName,
                                        string userId,
                                        bool closeConnections = true )
        {
            bool startOk = false;

            Record.TaskDetail( "Calling interop Start" );

            try
            {
                int errorCode = AccessAdminServiceInterop.StartAccess( mode, closeConnections ? 1 : 0, logFolderName, userId );

                Record.TaskDetail( String.Format( "Error code = {0}", errorCode.ToString() ) );

                if ( errorCode == 0 )
                {
                    startOk = true;
                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
            }

            return startOk;
        }

        public static void StopAccess( bool closeConnections = true )
        {
            Record.Detail( String.Format("Calling interop Stop (closeConnections = {0}", closeConnections), "Startup" );

            AccessAdminServiceInterop.StopAccess( closeConnections ? 1 : 0 );

            Record.Detail( "SystemAccessService Stopped", "ServiceControl" );
        }

        public static bool ResetDeviceDriver()
        {
            Record.Detail( "Calling interop ResetDeviceDriver", "SystemAccess" );

            int errorCode = AccessAdminServiceInterop.ResetDeviceDriver();

            Record.Detail( $"Error code = {errorCode}", "SystemAccess", outputToDebug: true );

            return ( errorCode == 0 );
        }

        public static bool SelectWifiInterface( Guid guid )
        {
            Record.Detail( $"Selecting Wifi Adapter {guid}", "SystemAccess" );

            var guidData = guid.ToByteArray();

            int errorCode = AccessAdminServiceInterop.WifiSelectInterface( guidData, guidData.Length );

            Record.Detail( $"Error code = {errorCode}", "SystemAccess", outputToDebug: true );

            return ( errorCode == 0 );
        }


        ///////////////////////////////////////////////////////////////////////
        // Unmanaged Library Wrapper
        ///////////////////////////////////////////////////////////////////////
        private class AccessAdminServiceInterop
        {
            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "StartSystemAccessWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int StartAccess( SystemAccessMode mode, int closeConnections, string logFolderName, string userId );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "StopSystemAccessWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void StopAccess( int closeConnections );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "ResetWifiWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int ResetDeviceDriver();

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "WifiSelectInterfaceWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int WifiSelectInterface( byte[] guidData, int guidDataLength );
        }
    }
}
