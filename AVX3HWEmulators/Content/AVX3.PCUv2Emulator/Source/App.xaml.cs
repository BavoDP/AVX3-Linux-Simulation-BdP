using System;
using System.Windows;

using AVX3.HWEmulators.ViewModel;
using AVX3.PCUEmulator.ViewModel;

namespace AVX3.PCUv2Emulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static PCUv2EmulatorViewModel _PCUv2EmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            int location = 0;

            string simIdentifier = "";
            string appIdentifier = String.Format( "PCU0" );
            // We will default to using the installed BT8XXLCDEmulator if nothing has been specifically specified
            string guiDir = null;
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
                _PCUv2EmulatorApp = new PCUv2EmulatorViewModel( unitInstance, appIdentifier, location, guiDir );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _PCUv2EmulatorApp;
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
