using AVX3.JCUEmulator.Model;

namespace AVX3.JCUEmulatorConsole
{
    internal class Program
    {
private static JCUEmulatorModel? _JCUEmulatorApp;

        static async Task Main( string[] args )
        {

            UInt32 unitInstance = 0;
            int location = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "JCU0" );
            // NOTE: These are 'nullable' purely in order to retain existing functionality (where specifying BOTH `-issteering` AND `-isreverse` is
            // equivalent to specifying NEITHER and means BOTH are fitted)
            bool? steeringFitted = null;
            bool? reverseFitted = null;
//            bool resetPosition = false;
            int jhpu_lvlInitial = -1;
            int jhpu_tempInitial = -1;
            int mon_flex_12vInitial = -1;
            int mon_sns_5vInitial = -1;
            int brng_lvlInitial = -1;
            int flex_resInitial = -1;
            int flex_4to20maInitial = -1;
            uint jetShaftFeatureCount = 3;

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
                    else if ( argItems[0].ToLowerInvariant() == "-jhpu_lvl" )
                    {
                        jhpu_lvlInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-jhpu_temp" )
                    {
                        jhpu_tempInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-mon_flex_12v" )
                    {
                        mon_flex_12vInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-mon_sns_5v" )
                    {
                        mon_sns_5vInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-brng_lvl" )
                    {
                        brng_lvlInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-flex_res" )
                    {
                        flex_resInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-flex_4to20ma" )
                    {
                        flex_4to20maInitial = Convert.ToInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-jetshaftfeaturecount" )
                    {
                        jetShaftFeatureCount = Convert.ToUInt32( argItems[1] );
                    }
                    else
                    {
                        // Unrecognized - ignore
                    }
                }
                else if ( argItems.Length == 1 )
                {
                    if ( argItems[0].ToLowerInvariant() == "-issteering" )
                    {
                        steeringFitted = true;
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-isreverse" )
                    {
                        reverseFitted = true;
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-verbose" )
                    {
                        HamJet.IPC.NamedPipes.PipeLog.Verbose = true;
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-verbose-messages" )
                    {
                        HamJet.IPC.NamedPipes.PipeLog.VerboseMessages = true;
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-isboost" )
                    {
                        // If someone has already specified "-issteering", retain that - otherwise treat as 'Non-steerable Boost'.
                        steeringFitted = steeringFitted ?? false;
                        reverseFitted = false;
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

            if ( ( null == steeringFitted ) && ( null == reverseFitted ) )
            {
                steeringFitted = true;
                reverseFitted = true;
            }
            try
            {
                _JCUEmulatorApp = new JCUEmulatorModel( appIdentifier, unitInstance, location,
                                                        steeringFitted ?? false, reverseFitted ?? false,
                                                        jhpu_lvlInitial, jhpu_tempInitial, mon_flex_12vInitial, mon_sns_5vInitial,
                                                        brng_lvlInitial, flex_resInitial, flex_4to20maInitial,
                                                        jetShaftFeatureCount );
                if ( _JCUEmulatorApp.InitialisationException != null )
                {
                    Console.Error.WriteLine( $"JCU emulator failed to initialise: {_JCUEmulatorApp.InitialisationException}" );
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
