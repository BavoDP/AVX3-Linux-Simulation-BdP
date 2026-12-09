using System;
using System.Windows;
using System.IO;
using System.Runtime.InteropServices;
using Microsoft.Extensions.Hosting;

using Launcher.Views;
using Launcher.ViewModel;
using HamJet.MVVM;
using HamJet.Diagnostics.App;

namespace Launcher
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _simulationAppWindow = default!;
        private static LauncherSettingsWindow _settingsWindow = default!;
        private static LauncherAppViewModel _launcherApp = default!;
        private static LauncherSettingsViewModel _launcherSettings = default!;

        private static IHost _appHost = default!;

        [StructLayout( LayoutKind.Sequential, CharSet = CharSet.Unicode )]
        internal struct WSAData
        {
            internal short version;
            internal short highVersion;

            [MarshalAs( UnmanagedType.ByValTStr, SizeConst = 257 )]
            internal string description;

            [MarshalAs( UnmanagedType.ByValTStr, SizeConst = 129 )]
            internal string systemStatus;

            internal short maxSockets;
            internal short maxUdpDg;
            internal IntPtr vendorInfo;
        }

        [DllImport( "ws2_32.dll", CharSet = CharSet.Auto, SetLastError = true )]
        static extern int WSAStartup( short wVersionRequested, out WSAData wsaData );

        protected override void OnStartup(StartupEventArgs e)
        {
            _appHost = ProcessHelpers.LoadHost<LauncherSettings>();

            SimGroupsGeneratorInfo generatorInfo = null;
            string nodeAppPath = ".";
            string hwEmulatorPath = ".";
            string busEmulatorPath = ".";
            RunnerMode runnerMode = RunnerMode.Direct;

            base.OnStartup( e );

            for ( int argIndex = 0; argIndex < e.Args.Length; argIndex++ )
            {
                if ( e.Args[argIndex] == "-g" )
                {
                    string generatorPath = "";
                    string outputPath = "";

                    if ( argIndex < ( e.Args.Length - 1 ) )
                    {
                        argIndex += 1;

                        generatorPath = e.Args[argIndex];

                        argIndex += 1;

                        outputPath = e.Args[argIndex];
                    }


                    if ( File.Exists( generatorPath ) &&
                         Directory.Exists( outputPath ) )
                    {
                        generatorInfo = new SimGroupsGeneratorInfo( generatorPath, outputPath );
                    }
                }
                else if ( e.Args[argIndex] == "-n" )
                {
                    if ( argIndex < ( e.Args.Length - 1 ) )
                    {
                        argIndex += 1;

                        nodeAppPath = e.Args[argIndex];
                    }
                }
                else if ( e.Args[argIndex] == "-h" )
                {
                    if ( argIndex < ( e.Args.Length - 1 ) )
                    {
                        argIndex += 1;

                        hwEmulatorPath = e.Args[argIndex];
                    }
                }
                else if ( e.Args[argIndex] == "-b" )
                {
                    if ( argIndex < ( e.Args.Length - 1 ) )
                    {
                        argIndex += 1;

                        busEmulatorPath = e.Args[argIndex];
                    }
                }
                else if ( e.Args[argIndex] == "-ir" )
                {
                    runnerMode = RunnerMode.Indirect;
                }
                else if ( e.Args[argIndex] == "-sr" )
                {
                    runnerMode = RunnerMode.UserSelectable;
                }
            }

            try
            {
                int res = WSAStartup( 2 << 8 | 2, out WSAData data );

                Notify.Initialise( "Launcher", @"C:\temp" );

                _launcherApp = new LauncherAppViewModel( runnerMode,
                                                         generatorInfo,
                                                         nodeAppPath, hwEmulatorPath, busEmulatorPath );
                _launcherApp.HandleOpenSettings += OpenSettings;

                _launcherSettings = new LauncherSettingsViewModel( _launcherApp.UserEnvironment, this.CloseSettings );
                _simulationAppWindow = new MainWindow( "Launcher" );
                _simulationAppWindow.DataContext = _launcherApp;
                _simulationAppWindow.Show();
            }
            catch ( Exception )
            {
                throw;
            }
        }

        private void OpenSettings( object sender, EventArgs e )
        {
            _settingsWindow = new LauncherSettingsWindow();
            _settingsWindow.DataContext = _launcherSettings;
            _settingsWindow.ShowDialog();
        }

        private void CloseSettings()
        {
            _settingsWindow.Close();
        }

        protected override async void OnExit( ExitEventArgs e )
        {

            try
            {
                _launcherApp.Close();
            }
            catch (Exception)
            {
            }

            Notify.Stop();

            await _appHost.StopAsync();
            _appHost.Dispose();

            base.OnExit(e);
        }
    }
}
