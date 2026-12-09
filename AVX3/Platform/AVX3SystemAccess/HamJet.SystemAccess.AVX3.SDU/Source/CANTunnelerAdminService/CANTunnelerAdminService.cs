using System.Text;
using System.Runtime.InteropServices;

namespace HamJet.SystemAccess.AVX3.SDU.CANTunnelerAdmin
{
    public class CANTunnelerAdminService
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static void StartTunneler( string logFolderName, string userId )
        {
            CANTunnelerServiceInterop.Start( logFolderName, userId );
        }

        public static void StopTunneler()
        {
            CANTunnelerServiceInterop.Stop();
        }

        public static CANTunnelCounters GetTunnelCounters( int instance )
        {
            const int MaximumConnectionListLength = 5000;

            StringBuilder serialisedData = new StringBuilder( MaximumConnectionListLength );

            CANTunnelerServiceInterop.GetTunnelerCounters( instance, serialisedData, MaximumConnectionListLength );

            return CANTunnelCounters.Deserialise( serialisedData.ToString() );
        }

        public static void EnableLogging( int instance )
        {
            CANTunnelerServiceInterop.EnableLogging( instance );
        }

        public static void DisableLogging( int instance )
        {
            CANTunnelerServiceInterop.DisableLogging( instance );
        }

        ///////////////////////////////////////////////////////////////////////
        // Unmanaged Library Wrapper
        ///////////////////////////////////////////////////////////////////////
        private class CANTunnelerServiceInterop
        {
            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "StartCANTunnelerWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void Start( string logFolderName, string userId );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "StopCANTunnelerWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void Stop();

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "GetCANTunnelerCountersWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void GetTunnelerCounters( int instance, StringBuilder serialisedDataString, int stringCapacity );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "EnableCANTunnelerLoggingWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void EnableLogging( int instance );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "DisableCANTunnelerLoggingWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void DisableLogging( int instance );
        }
    }
}
