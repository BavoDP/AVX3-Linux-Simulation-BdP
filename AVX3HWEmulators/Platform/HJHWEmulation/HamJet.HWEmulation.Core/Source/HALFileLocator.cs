using System;
using System.IO;

namespace HamJet.HWEmulation
{
    /// <summary>
    /// Locates the HAL definition XML files that describe each emulated micro.
    /// </summary>
    public static class HALFileLocator
    {
        public const string DefaultDirectory = "./HJHardwareDefinitions";

        public static string GetHALFilePath( string processorName, string version = "h100", string directory = DefaultDirectory )
        {
            directory = Path.GetFullPath( directory, AppContext.BaseDirectory );
            string[] files = Directory.GetFiles( directory, String.Format( "{0}*{1}*.xml", processorName, version ) );

            if ( files.Length == 0 )
            {
                throw new FileNotFoundException( String.Format( "Unable to find HAL definition file for {0} [{1}]", processorName, version ) );
            }

            return files[0];
        }
    }
}
