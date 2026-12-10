using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.SDUEmulator.ViewModel;

namespace AVX3.SDUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static SDUEmulatorViewModel _SDUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "SDU0" );
            string guiDir = String.Format( ".\\" );
            string nvStorePath = "";
            bool apOnDefault = false;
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
                _SDUEmulatorApp = new SDUEmulatorViewModel( unitInstance, appIdentifier, guiDir, nvStorePath, apOnDefault );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _SDUEmulatorApp;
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
