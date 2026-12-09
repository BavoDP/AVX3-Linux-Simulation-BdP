using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.ACUEmulator.ViewModel;

namespace AVX3.ACUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static ACUEmulatorViewModel _ACUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "ACU0" );
            string defaultGPSPort = null;
            bool resetPosition = false;
            bool useHJVesselEmulator = false;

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
                    else if ( argItems[0].ToLowerInvariant() == "-gpsport" )
                    {
                        defaultGPSPort = argItems[1];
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
                    else if ( argItems[0].ToLowerInvariant() == "-hjve" )
                    {
                        useHJVesselEmulator = true;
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

            try
            {
                // Don't serve external USARTs if we want to use the HJVesselEmulator.
                // It will take over that job from us.
                _ACUEmulatorApp = new ACUEmulatorViewModel( unitInstance, !useHJVesselEmulator, defaultGPSPort );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _ACUEmulatorApp;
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
