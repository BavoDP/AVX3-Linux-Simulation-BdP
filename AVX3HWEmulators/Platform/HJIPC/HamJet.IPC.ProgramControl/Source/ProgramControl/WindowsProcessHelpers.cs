using System;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace HamJet.IPC.ProgramControl
{
    public static class WindowsProcessHelpers
    {
        // Stolen and modified from: https://stackoverflow.com/a/78791212

        [DllImport( "kernel32.dll", SetLastError = true )]
        private static extern bool SetProcessInformation( IntPtr hProcess,
                                                          int ProcessInformationClass,
                                                          IntPtr ProcessInformation,
                                                          UInt32 ProcessInformationSize );

        // From processthreadsapi.h (for Win11+); we define only those used
        private const int _ProcessPowerThrottling = 4;
        private const UInt32 _ProcessPowerThrottlingIgnoreTimeResolution = 4;

        [StructLayout( LayoutKind.Sequential )]
        private struct ProcessPowerThrottlingState
        {
            public UInt32 Version;
            public UInt32 ControlMask;
            public UInt32 StateMask;
        }

        public static int DisablePowerThrottling( IntPtr? processHandleToDisable = null )
        {
            if ( !OperatingSystem.IsWindows() )
            {
                // Power throttling is a Windows concept - there is nothing to disable elsewhere
                return 0;
            }

            var processInfoSize = Marshal.SizeOf<ProcessPowerThrottlingState>();
            var powerStateInfo = new ProcessPowerThrottlingState()
            {
                Version = 1,
                ControlMask = _ProcessPowerThrottlingIgnoreTimeResolution,
                StateMask = 0
            };
            // Disable that flag explicitly
            var pwrInfoPtr = Marshal.AllocHGlobal( processInfoSize );
            Marshal.StructureToPtr( powerStateInfo, pwrInfoPtr, fDeleteOld: false );

            if ( !processHandleToDisable.HasValue )
            {
                // Weren't given a handle pointer - disable for the current process
                processHandleToDisable = Process.GetCurrentProcess().Handle;
            }
            var success = SetProcessInformation( processHandleToDisable.Value, _ProcessPowerThrottling, pwrInfoPtr, (uint)processInfoSize );
            Marshal.FreeHGlobal( pwrInfoPtr );

            Debug.WriteLine( $"({processHandleToDisable}) Throttling Disabled : {success}" );

            return success ? 0 : Marshal.GetLastWin32Error();
            // Note: prior to Win11, the above should return code 87 (invalid parameter).
        }
    }
}
