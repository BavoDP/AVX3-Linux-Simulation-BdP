using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.BIUEmulator.ViewModel;

namespace AVX3.BIUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static BIUEmulatorViewModel _BIUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "BIU0" );
            bool resetPosition = false;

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
                _BIUEmulatorApp = new BIUEmulatorViewModel( unitInstance, appIdentifier );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _BIUEmulatorApp;
                _mainWindow.Show();

                _BIUEmulatorApp.UpdateArrowKeyBindings();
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
