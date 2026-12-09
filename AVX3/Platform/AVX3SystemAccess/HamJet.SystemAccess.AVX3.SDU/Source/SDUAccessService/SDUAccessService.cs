using System;
using System.Text;
using System.Runtime.InteropServices;

namespace HamJet.SystemAccess.AVX3.SDU.SDUAccess
{
    public class SDUAccessService
    {
        public const SDUSessionHandle InvalidSDUSession = null;

        private const int _ReceiveLimit = 30000;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static SDUSessionHandle OpenSDUSession( string sduIdentifier, int port )
        {
            SDUSessionHandle session = InvalidSDUSession;

            int sessionHandleValue = SDUAccessServiceInterop.OpenSDUSession( sduIdentifier, port );

            if ( sessionHandleValue >= 0 )
            {
                session = new SDUSessionHandle( sessionHandleValue );
            }

            return session;
        }

        public static void CloseSDUSession( SDUSessionHandle session )
        {
            SDUAccessServiceInterop.CloseSDUSession( session.Value );
        }

        public static int SendToSDU( SDUSessionHandle session, byte[] data, int dataLength )
        {
            return SDUAccessServiceInterop.SendToSDU( session.Value, data, dataLength );
        }

        public static void EnableRateLimiting()
        {
            SDUAccessServiceInterop.SetSDURxRateLimit( _ReceiveLimit );
        }

        public static void DisableRateLimiting()
        {
            SDUAccessServiceInterop.SetSDURxRateLimit( 0 );
        }

        public static DataChunk ReceiveFromSDU( SDUSessionHandle session, int maximumChunkSize = 1000 )
        {
            var dataChunk = new DataChunk( maximumChunkSize );

            dataChunk.Length = SDUAccessServiceInterop.ReceiveFromSDU( session.Value, dataChunk.Data, dataChunk.ReceiveChunkCapacity );

            return dataChunk;
        }

        public static void DumpLWIPStatistics()
        {
            SDUAccessServiceInterop.DumpLWIPStatistics();
        }

        ///////////////////////////////////////////////////////////////////////
        // Unmanaged Library Wrapper
        ///////////////////////////////////////////////////////////////////////
        private class SDUAccessServiceInterop
        {
            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "OpenSDUSessionWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int OpenSDUSession( string sduIdentifier, int port );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "CloseSDUSessionWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void CloseSDUSession( int session );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "SendToSDUWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int SendToSDU( int session, char[] dataBuffer, int dataLength );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "SendToSDUWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int SendToSDU( int session, byte[] dataBuffer, int dataLength );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "SetSDURxRateLimitWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void SetSDURxRateLimit( uint bytesPerSecond );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "ReceiveFromSDUWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int ReceiveFromSDU( int session, StringBuilder dataString, int stringCapacity );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "ReceiveFromSDUWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern int ReceiveFromSDU( int session, byte[] dataBuffer, int bufferCapacity );

            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "DumpLWIPStatisticsWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern void DumpLWIPStatistics();
        }
    }
}
