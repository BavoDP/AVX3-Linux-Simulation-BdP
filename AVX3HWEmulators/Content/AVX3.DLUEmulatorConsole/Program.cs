using AVX3.DLUEmulator.Model;

namespace AVX3.DLUEmulatorConsole
{
    internal class Program
    {
        private static DLUEmulatorModel? _DLUEmulatorApp;

        // NOTE: This lines up the default Calibrations for Win32 CIU Node App.
        // See the XML Definition file in: AVX3MemoryStructrures => 'CIUmainEnvironmentHardwareTable.XML'
        // and also the Generated file in: AVX3MemoryStructrures-Win32 => 'Win32CIUmainEnvironmentHardwareTable.cpp'
        private const double _DLUMaxAngleFromCenter = 65;

        static async Task Main( string[] args )
        {

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "DLU0" );
            string axis1Name = "Left";
            string axis2Name = "Right";
            double axis1Default = 0;
            double axis2Default = 0;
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
                    else if ( argItems[0].ToLowerInvariant() == "-axis1name" )
                    {
                        axis1Name = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-axis2name" )
                    {
                        axis2Name = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-axisdefault" )
                    {
                        // If there is only one value - use that for BOTH sides.
                        // We allow separate values for left and right (separated by ':') to accommodate Mixed Levers.
                        // E.g. -axisDefault=-100:0
                        var values = argItems[1].Split( ':' );
                        axis1Default = Convert.ToDouble( values[0] );
                        if ( values.Length > 1 )
                        {
                            axis2Default = Convert.ToDouble( values[1] );
                        }
                        else
                        {
                            axis2Default = axis1Default;
                        }
                    }
                    else
                    {
                        // Unrecognized - ignore
                    }
                }
                else if ( argItems.Length == 1 )
                {
                    if ( argItems[0].ToLowerInvariant() == "-resetposition" )
                    {
                        resetPosition = true;
                    }
                }
                else
                {
                    // Not supported - Ignore
                }
            }

            try
            {
                _DLUEmulatorApp = new DLUEmulatorModel( unitInstance, appIdentifier, axis1Name, _DLUMaxAngleFromCenter,
                                                                                         axis2Name, _DLUMaxAngleFromCenter,
                                                                                         axis1Default, axis2Default );
                if ( _DLUEmulatorApp.InitialisationException != null )
                {
                    Console.Error.WriteLine( $"DLU emulator failed to initialise: {_DLUEmulatorApp.InitialisationException}" );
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
