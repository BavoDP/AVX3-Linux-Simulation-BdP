using System;
using System.Text;
using System.Runtime.InteropServices;

namespace HamJet.Services.IPC
{
    /// <summary>
    /// Provides a C# wrapper on the shared-memory HamJet.IPC.Directory.v1.dll
    /// </summary>
    public class IPCDirectory
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static int GetChannelCount()
        {
            if ( !OperatingSystem.IsWindows() )
            {
                return 0;
            }

            try
            {
                return DllGetChannelCount();
            }
            catch (Exception)
            {
                // The Directory dll is unavailable - there'll be no Udp for you!
                return 0;
            }
        }


        public static string GetChannelName( int channelIndex )
        {
            if ( !OperatingSystem.IsWindows() )
            {
                return string.Empty;
            }

            StringBuilder channelName = new StringBuilder( 40 );
            DllGetChannelName( (ushort) channelIndex, channelName, channelName.Capacity );

            return channelName.ToString();
        }


        public static ushort GetUDPPort( string channelName )
        {
            if ( !OperatingSystem.IsWindows() )
            {
                throw new PlatformNotSupportedException( "UDP channels by name need the Windows IPC Directory; specify the UDP port explicitly instead." );
            }

            ushort port = DllGetUDPPort( channelName );
            if ( port == 0 )
            {
                throw new InsufficientMemoryException( $"Unable to allocated UDP port for {channelName}" );
            }

            return port;
        }

        ///////////////////////////////////////////////////////////////////////
        // Marshaled calls to the IPC Directory dll
        ///////////////////////////////////////////////////////////////////////

        [DllImport( @"HamJet.IPC.Directory.v1.dll",
                    CallingConvention = CallingConvention.Cdecl,
                    EntryPoint = "GetChannelCount" )]
        private static extern ushort DllGetChannelCount();


        [DllImport( @"HamJet.IPC.Directory.v1.dll",
                    CallingConvention = CallingConvention.Cdecl,
                    CharSet = CharSet.Ansi, EntryPoint = "GetChannelName" )]
        private static extern void DllGetChannelName( [MarshalAs( UnmanagedType.U2 )]ushort channelIndex,
                                                     [MarshalAs( UnmanagedType.LPStr )]StringBuilder channelName,
                                                     [MarshalAs( UnmanagedType.I4 )]int channelNameCapacity );


        [DllImport( @"HamJet.IPC.Directory.v1.dll",
                    CallingConvention = CallingConvention.Cdecl,
                    CharSet = CharSet.Ansi, EntryPoint = "GetUDPPort" )]
        private static extern ushort DllGetUDPPort( [MarshalAs( UnmanagedType.LPStr )]string channelName );
    }
}
