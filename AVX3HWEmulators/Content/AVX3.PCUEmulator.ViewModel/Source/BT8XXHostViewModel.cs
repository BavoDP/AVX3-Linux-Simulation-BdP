using System;
using System.IO;
using System.Drawing;
using System.Drawing.Imaging;
using System.Windows.Interop;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Threading;
using System.Threading.Tasks;
using Microsoft.Win32;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.IPC.NamedPipes;

namespace AVX3.PCUEmulator.ViewModel
{
    public class BT8XXHostViewModel : HwndHost
    {
        private Process _process;
        private PipeServer _bt8xxSPIPipeServer;

        private UInt32 _unitInstance;
        private SPI _spi;
        private bool _writingTheLastBT8XXMessage;

        private string _preferredGUIDir = null;

        private const string _BT8XXExecutable = "BT8XXLCDEmulator";
        private const string _BT8XXExecutableInstallDirRoot = "HKEY_LOCAL_MACHINE";
        private const string _BT8XXExecutableInstallDirSubkey = "SOFTWARE\\WOW6432Node\\CWF Hamilton\\Hardware Emulation\\" + _BT8XXExecutable;
        private const string _BT8XXExecutableInstallDirKeyName = _BT8XXExecutableInstallDirRoot + "\\" + _BT8XXExecutableInstallDirSubkey;
        private const string _BT8XXExecutableFileName = _BT8XXExecutable + ".exe";

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BT8XXHostViewModel( UInt32 unitInstance, string guiDir, string rootPipeName, SPI spi )
        {
            if ( !OperatingSystem.IsWindows() )
            {
                throw new PlatformNotSupportedException( "BT8XX Emulator is only supported on Windows platforms." );
            }

            _unitInstance = unitInstance;
            // Set the directory where the BT8XXLCDEmulator lives - it is assumed this has already been checked with `ExecutableExists()`.
            // If a directory is supplied - the Emulator MUST be there - we will not silently default to using the Installed one as that would
            // be misleading...
            _preferredGUIDir = guiDir != null ? guiDir
                                              : (string)Registry.GetValue( _BT8XXExecutableInstallDirKeyName, "", null );

            _spi = spi;
            spi.DataReceivedEvent += this.OnDataReceivedFromNode;

            _bt8xxSPIPipeServer = new PipeServer( $"{rootPipeName}BT8XXSPI" );
            _bt8xxSPIPipeServer.WriteCompletedEvent += this.OnBT8XXSPIWriteCompleted;
            _bt8xxSPIPipeServer.Start();

            _writingTheLastBT8XXMessage = false;

            this.TakeScreenshotCommand = new CommandViewModel( "", new RelayCommand( param => this.TakeScreenshotCommandHandler() ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel TakeScreenshotCommand { get; private set; }

        private void TakeScreenshotCommandHandler()
        {
            Task pressTask = Task.Run( () =>
            {
                this.TakeScreenshot();
            } );
        }


        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////
        public static bool ExecutableExists( string guiDir )
        {
            if ( !OperatingSystem.IsWindows() )
            {
                throw new PlatformNotSupportedException( "BT8XX Emulator is only supported on Windows platforms." );
            }

            // If a directory is supplied - the Emulator MUST be there - we will not silently default to using the Installed one as that would
            // be misleading...
            if ( guiDir != null )
            {
                return File.Exists( Path.Combine( guiDir, _BT8XXExecutableFileName ) );
            }
            return ( Registry.GetValue( _BT8XXExecutableInstallDirKeyName, "", null ) != null );
        }

        public void TakeScreenshot()
        {
            if ( !OperatingSystem.IsWindowsVersionAtLeast( 7 ) )
            {
                throw new PlatformNotSupportedException( "Bitmap is only supported on Windows 6.1+ - limited to 7 for AVX3HWEmulators" );
            }

            var rect = new Rect();
            IntPtr error = GetWindowRect( _process.MainWindowHandle, ref rect );

            while ( error == IntPtr.Zero )
            {
                error = GetWindowRect( _process.MainWindowHandle, ref rect );
            }

            int width = rect.right - rect.left;
            int height = rect.bottom - rect.top;

            Bitmap bmp = new Bitmap( width, height, PixelFormat.Format32bppArgb );
            Graphics.FromImage( bmp ).CopyFromScreen( rect.left,
                                                      rect.top,
                                                      0,
                                                      0,
                                                      new Size( width, height ),
                                                      CopyPixelOperation.SourceCopy );

            var directory = Directory.CreateDirectory( $"Screenshots\\LCU{_unitInstance}" );
            bmp.Save( $"{directory.FullName}\\{DateTime.Now:yyyy-MM-dd_hh-mm-ss}.bmp" );
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////
        private void OnDataReceivedFromNode( object sender, EventArgs arguments )
        {
            if ( _bt8xxSPIPipeServer.IsConnected && !_writingTheLastBT8XXMessage )
            {
                if ( _spi.RXLengthBuffer[0] == 5 &&
                     _spi.RXBuffer[0] == 0x30 &&
                     _spi.RXBuffer[1] == 0x20 &&
                     _spi.RXBuffer[2] == 0x00 )
                {
                    // Memory read command of address 0x302000 (REG_ID)
                    // Return the response with 0x7C FT810 id
                    _spi.AddBytesToTXBuffer( new byte[] { 0x00, 0x00, 0x00, 0x00, 0x7C } );

                    _spi.RXBuffer.RemoveRange( 0, _spi.RXLengthBuffer[0] );
                    _spi.RXLengthBuffer.RemoveAt( 0 );
                }
                else
                {
                    // Send the data through to the bt8xx emulator
                    _bt8xxSPIPipeServer.Write( _spi.RXBuffer.GetRange( 0, _spi.RXLengthBuffer[0] ).ToArray() );
                    _spi.RXBuffer.RemoveRange( 0, _spi.RXLengthBuffer[0] );
                    _spi.RXLengthBuffer.RemoveAt( 0 );

                    _writingTheLastBT8XXMessage = true;
                }
            }
        }

        private void OnBT8XXSPIWriteCompleted( object sender, EventArgs e )
        {
            // Flick the writing flag to false and send the next one if there is more data
            _writingTheLastBT8XXMessage = false;
            if ( _spi.RXBuffer.Count > 0 )
            {
                this.OnDataReceivedFromNode( null, null );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // PInvoke declarations
        ///////////////////////////////////////////////////////////////////////
        [DllImport( "user32.dll", EntryPoint = "DestroyWindow", CharSet = CharSet.Unicode )]
        internal static extern bool DestroyWindow(IntPtr hwnd);

        [DllImport( "user32.dll" )]
        private static extern int SetWindowLong( IntPtr hWnd, int nIndex, int dwNewLong );

        [DllImport( "user32.dll", SetLastError = true )]
        private static extern int GetWindowLong( IntPtr hWnd, int nIndex );

        [DllImport( "user32" )]
        private static extern IntPtr SetParent( IntPtr hWnd, IntPtr hWndParent );

        [DllImport( "user32.dll" )]
        protected static extern bool ShowWindowAsync( IntPtr hWnd, int nCmdShow );

        [StructLayout( LayoutKind.Sequential )]
        public struct Rect
        {
            public int left;
            public int top;
            public int right;
            public int bottom;
        }

        [DllImport( "user32.dll" )]
        public static extern IntPtr GetWindowRect( IntPtr hWnd, ref Rect rect );

        ///////////////////////////////////////////////////////////////////////
        // Win32 API constants
        ///////////////////////////////////////////////////////////////////////
        static int GWL_STYLE = -16;
        static int WS_CHILD = 0x40000000; //child window

        protected const int SW_HIDE = 0;
        protected const int SW_SHOWNORMAL = 1;
        protected const int SW_MINIMISE = 2;
        protected const int SW_MAXIMISE = 3;
        protected const int SW_SHOW = 5;

        ///////////////////////////////////////////////////////////////////////
        // HwndHost implementation
        ///////////////////////////////////////////////////////////////////////
        protected override HandleRef BuildWindowCore( HandleRef hwndParent )
        {
            // Start the process minimised with the unit instance as the only argument.
            // NOTE that we ALWAYS specify a directory and don't rely on using PATH as this will prefer a stray executable
            // in the same directory as the Emulator over the Installed one - and this is NOT what we want - we specifically
            // want to discourage this and force use of the Installed Release version (while still allowing an alternative to
            // be specified when absolutely necessary).
            // PENDING:(WLF:) If we ever use this device in something other than the AVX3 LCU, we will need to pass in more than just
            // the "Unit Instance"...
            ProcessStartInfo psi = new ProcessStartInfo( Path.Combine( _preferredGUIDir, _BT8XXExecutableFileName ) );
            psi.Arguments = _unitInstance.ToString();
            psi.CreateNoWindow = true;
            psi.UseShellExecute = false;
            _process = Process.Start( psi );

            // The emulator GUI window handle is not available on the start, just wait for it
            // PENDING - Sometimes when started from a script the MainWindow this loop
            // doesn't exit until the user clicks on the emulator (which isn't ideal for scripted running)
            // The way I (NE) *think* this works is that the initial window has title with
            // the full path to the emulator executable, and this shows the Console/debug output. At some point
            // it spawns a new window with title "BT8XX Emulator" with a different handle to the initial one.
            // For some reason this doesn't always happen if the app doesn't have focus
            while ( _process.MainWindowTitle != "BT8XX Emulator" )
            {
                Thread.Sleep( 300 );
                _process.Refresh();
            }

            IntPtr guiHandle = _process.MainWindowHandle;

            // Set the style to WS_CHILD so we can SetParent to ourselves
            SetWindowLong( guiHandle, GWL_STYLE, WS_CHILD );
            SetParent( guiHandle, hwndParent.Handle );

            this.InvalidateVisual();

            ShowWindowAsync( _process.MainWindowHandle, SW_SHOWNORMAL );

            HandleRef hwnd = new HandleRef( this, guiHandle );
            return hwnd;
        }

        protected override void DestroyWindowCore( HandleRef hwnd )
        {
            // Make sure to kill the GUI process when the main window closes
            DestroyWindow( hwnd.Handle );
            _process.Kill();
        }
    }
}
