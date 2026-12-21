using AVX3.SDUEmulator.Model;

namespace AVX3.SDUEmulatorConsole
{
    internal class Program
    {
        private static SDUEmulatorModel _SDUEmulatorApp;

        static async Task Main( string[] args )
        {

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "SDU0" );
            string guiDir = String.Format( ".\\" );
            string nvStorePath = "";
            bool apOnDefault = false;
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
                    else if ( argItems[0].ToLowerInvariant() == "-guidir" )
                    {
                        guiDir = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-nvstore" )
                    {
                        nvStorePath = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-apondefault" )
                    {
                        try
                        {
                            apOnDefault = Convert.ToBoolean( argItems[1] );
                        }
                        catch ( FormatException )
                        {
                            // Convert.ToBoolean expect a string like "True" or "False" (case-insensitive)
                            // For maximum user friendliness, we'll also accept any non-zero integer as true
                            apOnDefault = Convert.ToInt32( argItems[1] ) != 0;
                        }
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
                _SDUEmulatorApp = new SDUEmulatorModel( unitInstance, appIdentifier, guiDir, nvStorePath, apOnDefault );
                if ( _SDUEmulatorApp.InitialisationException != null )
                {
                    Console.Error.WriteLine( $"SDU emulator failed to initialise: {_SDUEmulatorApp.InitialisationException}" );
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
