using AVX3.PCUEmulator.Model;

namespace AVX3.PCUEmulatorConsole
{
    internal class Program
    {
        private static PCUv2EmulatorModel? _PCUEmulatorApp;
        static async Task Main( string[] args )
        {

            UInt32 unitInstance = 0;
            int location = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "PCU0" );
            // We will default to using the installed BT8XXLCDEmulator if nothing has been specifically specified
            string guiDir = null;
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
                    else if ( argItems[0].ToLowerInvariant() == "-location" )
                    {
                        location = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-guidir" )
                    {
                        guiDir = argItems[1];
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
                    else if ( argItems[0].ToLowerInvariant() == "-verbose" )
                    {
                        HamJet.IPC.NamedPipes.PipeLog.Verbose = true;
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-verbose-messages" )
                    {
                        HamJet.IPC.NamedPipes.PipeLog.VerboseMessages = true;
                    }
                    //else if ( argItems[0].ToLowerInvariant() == "-resetposition" )
                    //{
                    //    resetPosition = true;
                    //}
                    else
                    {
                        // Unrecognized - ignore
                    }
                }
                else
                {
                    // Not supported - Ignore
                }
            }

            try
            {
                _PCUEmulatorApp = new PCUv2EmulatorModel( unitInstance, appIdentifier, location, guiDir );
                if ( _PCUEmulatorApp.InitialisationException != null )
                {
                    Console.Error.WriteLine( $"PCU emulator failed to initialise: {_PCUEmulatorApp.InitialisationException}" );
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
