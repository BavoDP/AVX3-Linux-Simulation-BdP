using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.MBUEmulator.ViewModel;
using AVX3.HWEmulators.ViewModel;

namespace AVX3.MBUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static MBUEmulatorViewModel _MBUEmulatorApp;

        // NOTE: This lines up the default Calibrations for Win32 MBU Node App.
        // See the XML Definition file in: AVX3MemoryStructrures => 'MBUmainEnvironmentHardwareTable.XML'
        // and also the Generated file in: AVX3MemoryStructrures-Win32 => 'Win32MBUmainEnvironmentHardwareTable.cpp'
        private const double _MBURAxisMaxAngleFromCentre = 24;
        private const double _MBUXAxisMaxAngleFromCentre = 12;
        private const double _MBUYAxisMaxAngleFromCentre = 12;


        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "MBU0" );
            string axis1Name = "Surge";
            string axis2Name = "Sway";
            string axis3Name = "Yaw";
            bool resetPosition = false;

            for ( uint i = 0; i < e.Args.Length; i++)
            {
                string[] argItems = ( e.Args[i] ).Split( '=' );

                if (argItems.Length == 2)
                {
                    if ( argItems[0].ToLowerInvariant() == "-simidentifier" )
                    {
                        simIdentifier = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-appidentifier" )
                    {
                        appIdentifier = argItems[1];
                    }
                    else if (argItems[0].ToLowerInvariant() == "-unitinstance")
                    {
                        unitInstance = Convert.ToUInt32( argItems[1] );
                    }
                    else if (argItems[0].ToLowerInvariant() == "-axis1name")
                    {
                        axis1Name = argItems[1];
                    }
                    else if (argItems[0].ToLowerInvariant() == "-axis2name")
                    {
                        axis2Name = argItems[1];
                    }
                    else if (argItems[0].ToLowerInvariant() == "-axis3name")
                    {
                        axis3Name = argItems[1];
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
                _MBUEmulatorApp = new MBUEmulatorViewModel(unitInstance, appIdentifier, axis1Name, _MBUYAxisMaxAngleFromCentre,
                                                                                        axis2Name, _MBUXAxisMaxAngleFromCentre,
                                                                                        axis3Name, _MBURAxisMaxAngleFromCentre );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _MBUEmulatorApp;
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
