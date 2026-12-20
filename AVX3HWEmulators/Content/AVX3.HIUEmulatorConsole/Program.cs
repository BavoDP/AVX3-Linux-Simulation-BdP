using AVX3.HIUEmulator.Model;

namespace AVX3.HIUEmulatorConsole
{
    internal class Program
    {
        private static HIUEmulatorModel? _HIUEmulatorApp;

        // NOTE: This lines up the default Calibrations for Win32 CIU Node App.
        // See the XML Definition file in: AVX3MemoryStructrures => 'CIUmainEnvironmentHardwareTable.XML'
        // and also the Generated file in: AVX3MemoryStructrures-Win32 => 'Win32CIUmainEnvironmentHardwareTable.cpp'
        private const double _HWUMaxAngleFromCentre = 150;
        private const double _HJUMaxAngleFromCentre = 30;
        private const double _HTUMaxAngleFromCentre = 50;

        static async Task Main( string[] args )
        {
            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "HIU0" );
            string axisName = "Input";
            bool resetPosition = false;

            for ( uint i = 0; i < args.Length; i++ )
            {
                string[] argItems = ( args[i] ).Split( '=' );

                if ( argItems.Length == 2 )
                {
                    if ( argItems[0].ToLowerInvariant() == "-simidentifier" )
                    {
                        simIdentifier = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-appidentifier" )
                    {
                        appIdentifier = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-unitinstance" )
                    {
                        unitInstance = Convert.ToUInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-axisname" )
                    {
                        axisName = argItems[1];
                    }
                    else
                    {
                        // Unrecognised - Ignore
                    }
                }
                else if ( argItems.Length == 1 )
                {
                    if ( argItems[0].ToLowerInvariant() == "-resetPosition" )
                    {
                        resetPosition = true;
                    }
                }
                else
                {
                    // Not supported - Ignore
                }
            }

            double axisMaxAngleFromCentre = 0;

            if ( appIdentifier.Contains( "HJU" ) )
            {
                axisMaxAngleFromCentre = _HJUMaxAngleFromCentre;
            }
            else if ( appIdentifier.Contains( "HTU" ) )
            {
                axisMaxAngleFromCentre = _HTUMaxAngleFromCentre;
            }
            else if ( appIdentifier.Contains( "HWU" ) )
            {
                axisMaxAngleFromCentre = _HWUMaxAngleFromCentre;
            }
            else
            {
                // Leave as 0
            }

            try
            {
                _HIUEmulatorApp = new HIUEmulatorModel( unitInstance, appIdentifier, axisName, axisMaxAngleFromCentre );
                if ( _HIUEmulatorApp.InitialisationException != null )
                {
                    Console.Error.WriteLine( $"HIU emulator failed to initialise: {_HIUEmulatorApp.InitialisationException}" );
                    return;
                }
            }
            catch ( Exception )
            {
                throw;
            }

            using var cts = new CancellationTokenSource();

            Console.CancelKeyPress += ( sender, e ) =>
            {
                Console.WriteLine( "\nCtrl+C detected. Shutting down gracefully..." );

                // Prevent the process from terminating immediately
                e.Cancel = true;

                // Signal your app's tasks to stop
                cts.Cancel();
            };

            try
            {
                // Pass cts.Token to your long-running work
                await DoWorkAsync( cts.Token );
            }
            catch ( OperationCanceledException )
            {
                Console.WriteLine( "Operation canceled." );
            }
            finally
            {
                Console.WriteLine( "Cleanup complete. Exiting." );
            }

            static async Task DoWorkAsync( CancellationToken token )
            {
                while ( !token.IsCancellationRequested )
                {
                    Console.WriteLine( "Emulating..." );
                    await Task.Delay( 60000, token );
                }
            }
        }
    }
}
