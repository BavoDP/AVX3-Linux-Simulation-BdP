using System;
using System.IO;
using System.Text;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class TuningLog : IDisposable
    {
        private StreamWriter _writer;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TuningLog( string filename, bool createDirectory )
        {
            this.Initialise( filename, createDirectory );
        }

        protected TuningLog()
        {
            // For use by derived classes that implement other means of
            // determining the filename
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string FilePath { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////
        public bool WriteTabSeperatedLine( params object[] variables )
        {
            // Note: Automatically calls ToString on the variables passed in:
            string line = String.Join( "\t", variables );
            return this.WriteLine( line );
        }

        public bool WriteTabSeperatedLine( double[] variables )
        {
            // Note: Automatically calls ToString on the variables passed in:
            string line = String.Join( "\t", variables );
            return this.WriteLine( line );
        }

        public bool WriteCommaSeperatedLine( params object[] variables )
        {
            // Note: Automatically calls ToString on the variables passed in:
            string line = String.Join( ",", variables );
            return this.WriteLine( line );
        }

        public bool WriteLine( string line )
        {
            bool success = false;
            try
            {
                // Deliberately don't throw on null writer here, we've already caught and logged the exception
                // that will have caught it.
                _writer?.WriteLine( line );
                success = true;
            }
            catch ( Exception exception )
            {
                // This relies on the user stopping after this function returns false to avoid spamming the log
                // with the same exception.
                Record.Exception( exception );
                Alert.Info( "Unable to export data.", "AutotuneLog" );
            }
            return success;
        }

        public void Close()
        {
            if ( _writer != null )
            {
                Alert.Info( String.Format( "Data exported to {0}", this.FilePath ), "AutotuneLog" );
                _writer.Close();
                _writer.Dispose();
                _writer = null;
            }
        }

        public void Dispose()
        {
            this.Close();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private & Protected Methods
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Create a brand-new Tuning Log file with the given path.
        /// Creates a new directory if needed.
        /// </summary>
        /// <param name="prefix"></param>
        protected void Initialise( string path, bool createDirectory )
        {
            this.FilePath = path;

            try
            {
                if ( createDirectory && !Directory.Exists( Path.GetDirectoryName( path ) ) )
                {
                    Directory.CreateDirectory( Path.GetDirectoryName( path ) );
                }
                var dataFile = new FileStream( this.FilePath, FileMode.Create, FileAccess.Write );
                _writer = new StreamWriter( dataFile, Encoding.ASCII );
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
                Alert.Info( "Unable to create file to export data.", "AutotuneLog" );
            }
        }

        /// <summary>
        /// Create a new tuning Log file, with the file path based off an existing log file path and an extra prefix and suffix.
        /// Will not create a new directory as it is expected to have already been created by the original log.
        /// </summary>
        protected void Initialise( string prefix, string path, string suffix )
        {
            string directory = Path.GetDirectoryName( path );
            string existingFilename = Path.GetFileNameWithoutExtension( path );
            string filename = $"{prefix}-{existingFilename}_{suffix}.txt";
            string newPath = Path.Combine( directory, filename );
            this.Initialise( newPath, false );
        }
    }
}
