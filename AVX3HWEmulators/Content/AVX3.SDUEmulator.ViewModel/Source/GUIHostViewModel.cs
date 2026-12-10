using System;
using System.Windows.Interop;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Threading;
using System.IO;
using System.Drawing;
using System.Drawing.Imaging;
using System.Threading.Tasks;
using System.Linq;
using System.Management;
using HamJet.Data.Utilities;
using HamJet.MVVM.ViewModel;

namespace AVX3.SDUEmulator.ViewModel
{
    public class GUIHostViewModel : HwndHost
    {
        Process _process;
        UInt32 _unitInstance;
        string _nvStorePath;
        static string _GUIExecutable = "SDUQTGUI.exe";
        static string _GUIDir = ".\\";

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GUIHostViewModel( UInt32 unitInstance, string guiDir, string nvStorePath = "" )
        {
            _unitInstance = unitInstance;
            _GUIDir = guiDir;
            _nvStorePath = nvStorePath;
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
            return File.Exists(Path.Combine(guiDir, _GUIExecutable) );
        }

        public void TakeScreenshot()
        {
            var rect = new Rect();
            IntPtr error = GetWindowRect( _process.MainWindowHandle, ref rect );

            while ( error == IntPtr.Zero )
            {
                error = GetWindowRect( _process.MainWindowHandle, ref rect );
            }

            int width = rect.right - rect.left;
            int height = rect.bottom - rect.top;

            if ( !OperatingSystem.IsWindowsVersionAtLeast( 7 ) )
            {
                throw new PlatformNotSupportedException( "Bitmap is only supported on Windows 6.1+ - limited to 7 for AVX3HWEmulators" );
            }

            Bitmap bmp = new Bitmap( width, height, PixelFormat.Format32bppArgb );
            Graphics.FromImage( bmp ).CopyFromScreen( rect.left,
                                                   rect.top,
                                                   0,
                                                   0,
                                                   new Size( width, height ),
                                                   CopyPixelOperation.SourceCopy );

            var directory = Directory.CreateDirectory( $"Screenshots\\SDU{_unitInstance}" );
            bmp.Save( $"{directory.FullName}\\{DateTime.Now:yyyy-MM-dd_hh-mm-ss}.bmp" );
        }

        ///////////////////////////////////////////////////////////////////////
        // PInvoke declarations
        ///////////////////////////////////////////////////////////////////////
        [DllImport("user32.dll", EntryPoint = "DestroyWindow", CharSet = CharSet.Unicode)]
        internal static extern bool DestroyWindow(IntPtr hwnd);

        [DllImport("user32.dll")]
        private static extern int SetWindowLong(IntPtr hWnd, int nIndex, int dwNewLong);

        [DllImport("user32.dll", SetLastError = true)]
        private static extern int GetWindowLong(IntPtr hWnd, int nIndex);

        [DllImport("user32")]
        private static extern IntPtr SetParent(IntPtr hWnd, IntPtr hWndParent);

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
        static int WS_BORDER = 0x00800000; //window with border
        static int WS_DLGFRAME = 0x00400000; //window with double border but no title
        static int WS_CAPTION = WS_BORDER | WS_DLGFRAME; //window with a title bar

        protected const int SW_SHOWNORMAL = 1;

        ///////////////////////////////////////////////////////////////////////
        // HwndHost implementation
        ///////////////////////////////////////////////////////////////////////
        protected override System.Runtime.InteropServices.HandleRef BuildWindowCore(System.Runtime.InteropServices.HandleRef hwndParent)
        {
            string arguments = _unitInstance.ToString();
            if ( !String.IsNullOrEmpty( _nvStorePath ) )
            {
                arguments = arguments + " " + _nvStorePath;
            }
            // Find and kill any other zombie instances of the GUI with the same Unit Instance
            // These can be left behind in a crash or during development
            // This is made easy by the fact we only have one argument
            var processes = Process.GetProcesses();
            var zombies = processes.
                                 Where( pr => pr.ProcessName == _GUIExecutable.Replace(".exe", "" ) );

            foreach ( var zombie in zombies )
            {
                string commandLine = this.GetCommandLine( zombie );
                if ( commandLine != null )
                {
                    // PENDING:(WLF:) Will this split on spaces in the path???
                    // Now that we also pass in the NVStore the Instance may have been the last OR the second-to-last...
                    string[] commandLineElements = commandLine.Split( ' ' );
                    string zombieInstance = commandLineElements.Last();
                    if ( zombieInstance == _unitInstance.ToString() )
                    {
                        zombie.Kill();
                    }
                    if ( commandLineElements.Count() > 2 )
                    {
                        zombieInstance = commandLineElements[commandLineElements.Count() - 2];
                        if ( zombieInstance == _unitInstance.ToString() )
                        {
                            zombie.Kill();
                        }
                    }
                }
            }
            // Start the process minimised with the provided arguments (unit instance and NV Store Path)
            ProcessStartInfo psi = new ProcessStartInfo( Path.Combine( _GUIDir, _GUIExecutable ) );
            psi.Arguments = arguments;
            psi.WindowStyle = ProcessWindowStyle.Minimized;
            _process = Process.Start(psi);
            _process.WaitForInputIdle();

            // The main window handle may be unavailable for a while, just wait for it
            while (_process.MainWindowHandle == IntPtr.Zero)
            {
                Thread.Yield();
            }

            IntPtr guiHandle = _process.MainWindowHandle;
            // Set the style to WS_CHILD so we can SetParent to ourselves
            SetWindowLong( guiHandle, GWL_STYLE, WS_CHILD );
            SetParent( guiHandle, hwndParent.Handle );

            this.InvalidateVisual();

            ShowWindowAsync( _process.MainWindowHandle, SW_SHOWNORMAL );

            HandleRef hwnd = new HandleRef(this, guiHandle);
            return hwnd;
        }

        protected override void DestroyWindowCore(System.Runtime.InteropServices.HandleRef hwnd)
        {
            // Make sure to kill the GUI process when the main window closes
            DestroyWindow(hwnd.Handle);
            _process.Kill();
        }

        // Stolen wholesale from https://stackoverflow.com/questions/2633628/can-i-get-command-line-arguments-of-other-processes-from-net-c
        // Returns the command line via WMI.
        private string GetCommandLine( Process process )
        {
            if ( !RuntimeInformation.IsOSPlatform( OSPlatform.Windows ) )
            {
                throw new PlatformNotSupportedException( $"Not running on Windows - this method is unsupported: {StringHelpers.MethodName()}" );
            }

            string cmdLine = null;
            using ( var searcher = new ManagementObjectSearcher(
              $"SELECT CommandLine FROM Win32_Process WHERE ProcessId = {process.Id}" ) )
            {
                // By definition, the query returns at most 1 match, because the process
                // is looked up by ID (which is unique by definition).
                using ( var matchEnum = searcher.Get().GetEnumerator() )
                {
                    if ( matchEnum.MoveNext() ) // Move to the 1st item.
                    {
                        cmdLine = matchEnum.Current["CommandLine"]?.ToString();
                    }
                }
            }
            return cmdLine;
        }
    }
}
