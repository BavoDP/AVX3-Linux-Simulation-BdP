using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.HIUEmulator.ViewModel;
using AVX3.HWEmulators.ViewModel;

namespace AVX3.HIUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static HIUEmulatorViewModel _HIUEmulatorApp;

        // NOTE: This lines up the default Calibrations for Win32 CIU Node App.
        // See the XML Definition file in: AVX3MemoryStructrures => 'CIUmainEnvironmentHardwareTable.XML'
        // and also the Generated file in: AVX3MemoryStructrures-Win32 => 'Win32CIUmainEnvironmentHardwareTable.cpp'
        private const double _HWUMaxAngleFromCentre = 150;
        private const double _HJUMaxAngleFromCentre = 30;
        private const double _HTUMaxAngleFromCentre = 50;


        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "HIU0" );
            string axisName = "Input";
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
                    else if ( argItems[0].ToLowerInvariant() == "-axisname" )
                    {
                        axisName = argItems[1] ;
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

            double axisMaxAngleFromCentre = 0;

            if ( appIdentifier.Contains("HJU") )
            {
                axisMaxAngleFromCentre = _HJUMaxAngleFromCentre;
            }
            else if ( appIdentifier.Contains( "HTU" ) )
            {
                axisMaxAngleFromCentre = _HTUMaxAngleFromCentre;
            }
            else if ( appIdentifier.Contains( "HWU" ) )
            {
                axisMaxAngleFromCentre = _HWUMaxAngleFromCentre;
            }
            else
            {
                // Leave as 0
            }

            try
            {
                _HIUEmulatorApp = new HIUEmulatorViewModel( unitInstance, appIdentifier, axisName, axisMaxAngleFromCentre );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _HIUEmulatorApp;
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
