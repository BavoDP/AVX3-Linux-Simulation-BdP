using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.GXIUEmulator.ViewModel;

namespace AVX3.GXIUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static GXIUEmulatorViewModel _GXIUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "GXIU0" );
            string aux1NamedPipe = null;
            string aux2NamedPipe = null;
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
                    else if ( argItems[0].ToLowerInvariant() == "-aux1pipe" )
                    {
                        // PENDING: only allow when argItems is prefixed with VDRIU
                        if ( argItems[1].ToLowerInvariant().StartsWith( "vdriu" ) )
                        {
                            aux1NamedPipe = argItems[1];
                        }
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-aux2pipe" )
                    {
                        // PENDING: only allow when argItems is prefixed with VDRIU
                        if ( argItems[1].ToLowerInvariant().StartsWith( "vdriu" ) )
                        {
                            aux2NamedPipe = argItems[1];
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
                _GXIUEmulatorApp = new GXIUEmulatorViewModel( unitInstance, appIdentifier, aux1NamedPipe, aux2NamedPipe );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _GXIUEmulatorApp;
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
