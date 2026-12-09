using System;
using System.IO;
using System.Runtime.InteropServices;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;

namespace HamJet.MVVM.HelperClasses
{
    public static class SystemInfoLogger
    {
        private const string _LogCategory = "SystemInfo";
        // Always commit as false!
        private const bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////

        public static void LogInfo()
        {
            Record.Info( $"------------------- SYSTEM INFORMATION -------------------", _LogCategory, outputToDebug: _Trace );

            // User
            Record.Info( $"Machine Name      : {Environment.MachineName}", _LogCategory, outputToDebug: _Trace );
            Record.Info( $"User              : {Environment.UserName}", _LogCategory, outputToDebug: _Trace );
            Record.Info( $"Domain            : {Environment.UserDomainName}", _LogCategory, outputToDebug: _Trace );

            // OS
            Record.Info( $"OS                : {HumanReadableWindowsName()}", _LogCategory, outputToDebug: _Trace );
            Record.Info( $"OS Version        : {Environment.OSVersion}", _LogCategory, outputToDebug: _Trace );
            Record.Info( $"OS Architecture   : {RuntimeInformation.OSArchitecture}", _LogCategory, outputToDebug: _Trace );

            // .NET
            Record.Info( $".NET Runtime      : {RuntimeInformation.FrameworkDescription}", _LogCategory, outputToDebug: _Trace );

            // CPU
            Record.Info( $"Logical CPUs      : {Environment.ProcessorCount}", _LogCategory, outputToDebug: _Trace );

            // Drives
            var driveInfo = DriveInfo.GetDrives();
            foreach ( var drive in driveInfo )
            {
                try
                {
                    // Fixed drives only - no USB/Floppy/Network drives
                    if ( drive.IsReady && ( drive.DriveType == DriveType.Fixed ) )
                    {
                        Record.Info( $"Drive {drive.Name}         : {drive.TotalSize.ToDataSizeString(StringHelpers.DataSizeNotation.IEC)}," +
                                     $" Free: {drive.AvailableFreeSpace.ToDataSizeString( StringHelpers.DataSizeNotation.IEC )}", _LogCategory, outputToDebug: _Trace );
                    }
                }
                catch  ( Exception )
                {
                    // Drive not ready - no permissions/not mounted - skip
                }
            }

            // Uptime
            Record.Info( $"OS Uptime         : {TimeSpan.FromMilliseconds( Environment.TickCount64 )}", _LogCategory, outputToDebug: _Trace );

            Record.Info( $"--------------- END OF SYSTEM INFORMATION ----------------", _LogCategory, outputToDebug: _Trace );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////

        private static string HumanReadableWindowsName()
        {
            string versionText = "Legacy";

            if ( OperatingSystem.IsWindowsVersionAtLeast( 10, 0, 22000 ) )
            {
                // Windows 11 is version 10.0.22000 or higher
                versionText = "Windows 11";
            }
            else if ( OperatingSystem.IsWindowsVersionAtLeast( 10, 0, 10240 ) )
            {
                // Not Win11 -> Windows 10 is version 10.0.10240 or up to 22000
                versionText = "Windows 10";
            }
            else if ( OperatingSystem.IsWindowsVersionAtLeast( 6, 3 ) )
            {
                // Not Win10 -> Windows 8.1 is version 6.3, but unsupported - app probably won't run
                versionText = "Windows 8.1";
            }
            else if ( OperatingSystem.IsWindowsVersionAtLeast( 6, 2 ) )
            {
                // Not Win8.1 -> Windows 8.0 is version 6.2, but unsupported - app probably won't run
                versionText = "Windows 8.0";
            }
            else
            {
                // Very much unsupported - app probably won't run
            }

            return versionText;
        }
    }
}
