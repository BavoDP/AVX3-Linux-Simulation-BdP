using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

using AVX3.DLUEmulator.ViewModel;
using AVX3.HWEmulators.ViewModel;

namespace AVX3.DLUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static DLUEmulatorViewModel _DLUEmulatorApp;

        // NOTE: This lines up the default Calibrations for Win32 CIU Node App.
        // See the XML Definition file in: AVX3MemoryStructrures => 'CIUmainEnvironmentHardwareTable.XML'
        // and also the Generated file in: AVX3MemoryStructrures-Win32 => 'Win32CIUmainEnvironmentHardwareTable.cpp'
        private const double _DLUMaxAngleFromCenter = 65;


        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            UInt32 unitInstance = 0;
            string simIdentifier = "";
            string appIdentifier = String.Format( "DLU0" );
            string axis1Name = "Left";
            string axis2Name = "Right";
            double axis1Default = 0;
            double axis2Default = 0;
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
                    else if ( argItems[0].ToLowerInvariant() == "-axis1name" )
                    {
                        axis1Name = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-axis2name" )
                    {
                        axis2Name = argItems[1];
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-axisdefault" )
                    {
                        // If there is only one value - use that for BOTH sides.
                        // We allow separate values for left and right (separated by ':') to accommodate Mixed Levers.
                        // E.g. -axisDefault=-100:0
                        var values = argItems[1].Split( ':' );
                        axis1Default = Convert.ToDouble( values[0] );
                        if ( values.Length > 1 )
                        {
                            axis2Default = Convert.ToDouble( values[1] );
                        }
                        else
                        {
                            axis2Default = axis1Default;
                        }
                    }
                    else
                    {
                        // Unrecognized - ignore
                    }
                }
                else if ( argItems.Length == 1 )
                {
                    if ( argItems[0].ToLowerInvariant() == "-resetposition" )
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
                _DLUEmulatorApp = new DLUEmulatorViewModel( unitInstance, appIdentifier, axis1Name, _DLUMaxAngleFromCenter,
                                                                                         axis2Name, _DLUMaxAngleFromCenter,
                                                                                         axis1Default, axis2Default );
                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition );
                _mainWindow.DataContext = _DLUEmulatorApp;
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
