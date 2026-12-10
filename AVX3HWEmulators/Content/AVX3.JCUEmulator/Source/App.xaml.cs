using System;
using System.Windows;

using AVX3.JCUEmulator.ViewModel;

namespace AVX3.JCUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static JCUEmulatorViewModel _JCUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            int location = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "JCU0" );
            // NOTE: These are 'nullable' purely in order to retain existing functionality (where specifying BOTH `-issteering` AND `-isreverse` is
            // equivalent to specifying NEITHER and means BOTH are fitted)
            bool? steeringFitted = null;
            bool? reverseFitted = null;
            bool resetPosition = false;
            int jhpu_lvlInitial = -1;
            int jhpu_tempInitial = -1;
            int mon_flex_12vInitial = -1;
            int mon_sns_5vInitial = -1;
            int brng_lvlInitial = -1;
            int flex_resInitial = -1;
            int flex_4to20maInitial = -1;
            uint jetShaftFeatureCount = 3;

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
                    else if ( argItems[0].ToLowerInvariant() == "-isboost" )
                    {
                        // If someone has already specified "-issteering", retain that - otherwise treat as 'Non-steerable Boost'.
                        steeringFitted = steeringFitted ?? false;
                        reverseFitted = false;
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-resetposition" )
                    {
                        resetPosition = true;
                    }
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
                _JCUEmulatorApp = new JCUEmulatorViewModel( appIdentifier, unitInstance, location,
                                                            steeringFitted ?? false, reverseFitted ?? false,
                                                            jhpu_lvlInitial, jhpu_tempInitial, mon_flex_12vInitial, mon_sns_5vInitial,
                                                            brng_lvlInitial, flex_resInitial, flex_4to20maInitial,
                                                            jetShaftFeatureCount );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition )
                {
                    DataContext = _JCUEmulatorApp
                };
                _mainWindow.Show();
            }
            catch ( Exception )
            {
                throw;
            }
        }

        protected override void OnExit(ExitEventArgs e)
        {
            base.OnExit(e);
        }
    }
}
