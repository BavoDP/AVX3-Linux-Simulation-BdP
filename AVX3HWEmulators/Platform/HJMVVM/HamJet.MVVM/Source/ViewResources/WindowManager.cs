using System;
using System.Windows;
using System.IO;
using System.IO.IsolatedStorage;

namespace HamJet.MVVM.ViewResources
{
    public class WindowManager
    {
        public const string BaseWindowBoundsFilename = "WindowBounds.txt";

        public static void RestoreBounds( Window window, string windowBoundsFilename, bool resetPosition )
        {
            if ( ( window != null ) &&
                 ( windowBoundsFilename != null ) &&
                 ( windowBoundsFilename != String.Empty ) &&
                 ( !resetPosition ) )
            {
                // Refresh restore bounds from previous window opening
                IsolatedStorageFile storage = IsolatedStorageFile.GetUserStoreForAssembly();

                try
                {
                    using ( IsolatedStorageFileStream stream = new IsolatedStorageFileStream( windowBoundsFilename, FileMode.OpenOrCreate, storage ) )
                    {
                        using ( StreamReader reader = new StreamReader( stream ) )
                        {
                            // Read restore bounds value from file
                            try
                            {
                                Rect restoreBounds = Rect.Parse( reader.ReadLine() );

                                if ( !restoreBounds.IsEmpty )
                                {
                                    window.Left = restoreBounds.Left;
                                    window.Top = restoreBounds.Top;
                                    window.Width = restoreBounds.Width;
                                    window.Height = restoreBounds.Height;
                                }
                            }
                            catch
                            {
                                // Ill formatted window bounds file, keep defaults but otherwise do nothing.
                            }
                        }
                    }
                }
                catch ( Exception ex )
                {
                    // Handle when file is not found in isolated storage, which is when:
                    // * This is first application session
                    // * The file has been deleted
                    Console.WriteLine( ex );
                }
            }
        }

        public static void SaveBounds( string windowBounds, string windowBoundsFilename )
        {
            if ( ( windowBounds != null ) &&
                 ( windowBounds != String.Empty ) &&
                 ( windowBoundsFilename != null ) &&
                 ( windowBoundsFilename != String.Empty ) )
            {
                // Save restore bounds for the next time this window is opened
                IsolatedStorageFile storage = IsolatedStorageFile.GetUserStoreForAssembly();

                using ( IsolatedStorageFileStream stream = new IsolatedStorageFileStream( windowBoundsFilename, FileMode.Create, storage ) )
                {
                    using ( StreamWriter writer = new StreamWriter( stream ) )
                    {
                        // Write restore bounds value to file
                        writer.WriteLine( windowBounds );
                    }
                }
            }
        }
    }
}
