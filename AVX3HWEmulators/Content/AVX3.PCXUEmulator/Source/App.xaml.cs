using System;
using System.Windows;

using AVX3.HWEmulators.ViewModel;


namespace AVX3.PCXUEmulator
{
    /// <summary>
    /// Interaction logic for App.xaml
    /// </summary>
    public partial class App : Application
    {
        private static MainWindow _mainWindow;
        private static GPIUmainEmulatorViewModel _PCXUEmulatorApp;

        protected override void OnStartup( StartupEventArgs e )
        {
            base.OnStartup( e );

            bool resetPosition = false;
            string simIdentifier = "";
            string appIdentifier = String.Format( "PCXU0" );
            UInt32 unitInstance = 0;

            string[] dioLabels = new string[10];
            string[] ainLabels = new string[4];
            string[] aoutLabels = new string[2];

            UInt16? ain1Initial = null;
            UInt16? ain2Initial = null;
            UInt16? ain3Initial = null;
            UInt16? ain4Initial = null;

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

                    else if ( argItems[0].ToLowerInvariant().StartsWith( "-dlabel" ) )
                    {
                        uint index;
                        if ( UInt32.TryParse( argItems[0].Substring( "-dlabel=".Length - 1 ), out index ) )
                        {
                            if ( --index < dioLabels.Length )
                            {
                                dioLabels[index] = argItems[1];
                            }
                        }
                    }
                    else if ( argItems[0].ToLowerInvariant().StartsWith( "-ainlabel" ) )
                    {
                        uint index;
                        if ( UInt32.TryParse( argItems[0].Substring( "-ainlabel=".Length - 1 ), out index ) )
                        {
                            if ( --index < ainLabels.Length )
                            {
                                ainLabels[index] = argItems[1];
                            }
                        }
                    }
                    else if ( argItems[0].ToLowerInvariant().StartsWith( "-aoutlabel" ) )
                    {
                        uint index;
                        if ( UInt32.TryParse( argItems[0].Substring( "-aoutlabel=".Length - 1 ), out index ) )
                        {
                            if ( --index < aoutLabels.Length )
                            {
                                aoutLabels[index] = argItems[1];
                            }
                        }
                    }

                    else if ( argItems[0].ToLowerInvariant() == "-ain1" )
                    {
                        ain1Initial = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-ain2" )
                    {
                        ain2Initial = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-ain3" )
                    {
                        ain3Initial = Convert.ToUInt16( argItems[1] );
                    }
                    else if ( argItems[0].ToLowerInvariant() == "-ain4" )
                    {
                        ain4Initial = Convert.ToUInt16( argItems[1] );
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
                _PCXUEmulatorApp = new GPIUmainEmulatorViewModel( appIdentifier, unitInstance, dioLabels, ainLabels, aoutLabels,
                                                                  ain1Initial, ain2Initial, ain3Initial, ain4Initial );

                _mainWindow = new MainWindow( simIdentifier, appIdentifier, resetPosition )
                {
                    DataContext = _PCXUEmulatorApp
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
