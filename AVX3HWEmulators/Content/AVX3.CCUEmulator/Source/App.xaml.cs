using System;
using System.Windows;

using AVX3.CCUEmulator.ViewModel;


namespace AVX3.CCUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static CCUEmulatorViewModel _CCUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "CCU0" );
            // Default to 'None'
            JetLocationSwitchValue jetLocationSwitchPosition = JetLocationSwitchValue.None;
            bool resetPosition = false;
            uint jetShaftFeatureCount = 3;

             UInt16? filtA = null;
             UInt16? powerA = null;
             UInt16? filtB = null;
             UInt16? powerB = null;
             UInt16? filtC = null;
             UInt16? powerC = null;
             UInt16? filtD = null;
             UInt16? powerD = null;
             UInt16? pt100A = null;
             UInt16? pt100B = null;

            for ( uint i = 0; i < e.Args.Length; i++ )
            {
                string[] argItems = ( e.Args[i] ).Split( '=' );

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
                    else if ( argItems[0].ToLowerInvariant() == "-jetlocation" )
                    {
                        jetLocationSwitchPosition = (JetLocationSwitchValue)Enum.Parse( typeof( JetLocationSwitchValue ), argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-jetshaftfeaturecount" )
                    {
                        jetShaftFeatureCount = Convert.ToUInt32( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-filta" )
                    {
                        filtA = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-powera" )
                    {
                        powerA = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-filtb" )
                    {
                        filtB = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-powerb" )
                    {
                        powerB = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-filtc" )
                    {
                        filtC = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-powerc" )
                    {
                        powerC = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-filtd" )
                    {
                        filtD = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-powerd" )
                    {
                        powerD = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-pt100a" )
                    {
                        pt100A = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-pt100b" )
                    {
                        pt100B = Convert.ToUInt16( argItems[1] );
                    }

                    else
                    {
                        // Unrecognized - ignore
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
                _CCUEmulatorApp = new CCUEmulatorViewModel( unitInstance, jetLocationSwitchPosition, jetShaftFeatureCount,
                                                            filtA, powerA, filtB, powerB, filtC, powerC,
                                                            filtD, powerD, pt100A, pt100B );

                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition )
                {
                    DataContext = _CCUEmulatorApp
                };
                _mainWindow.Show();
            }
            catch ( Exception )
            {
                throw;
            }
        }

        protected override void OnExit( ExitEventArgs e )
        {
            base.OnExit( e );
        }
    }
}
