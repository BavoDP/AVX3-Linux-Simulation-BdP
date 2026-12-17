using AVX3.VCUEmulator.Model;

namespace AVX3.VCUEmulatorConsole
{
    internal class Program
    {
        private static VCUEmulatorModel? _VCUEmulatorApp;

        static async Task Main( string[] args )
        {

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "VCU0" );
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

            try
            {
                _VCUEmulatorApp = new VCUEmulatorModel( unitInstance );
                if ( _VCUEmulatorApp.InitialisationException != null )
                {
                    Console.Error.WriteLine( $"VCU emulator failed to initialise: {_VCUEmulatorApp.InitialisationException}" );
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
