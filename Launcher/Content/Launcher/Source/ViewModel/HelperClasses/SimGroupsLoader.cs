using System;
using System.Threading;
using System.IO;
using System.IO.IsolatedStorage;

using Microsoft.Win32;

using HamJet.Models.Simulation;
using HamJet.IPC.ProgramControl;
using HamJet.Diagnostics.App;

using Launcher.DataAccess;

namespace Launcher.ViewModel
{
    public class SimGroupsLoader
    {
        private SimGroupsGeneratorInfo _generatorInfo;

        private string _simGroupsFileAndPath;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SimGroupsLoader( SimGroupsGeneratorInfo generatorInfo )
        {
            _generatorInfo = generatorInfo;

            _simGroupsFileAndPath = this.RestoreSimGroupsFilePath();

            if ( _simGroupsFileAndPath != String.Empty )
            {
                // Load the SimGroups file
                this.RootProgramGroup = FileManager.LoadFromFile( _simGroupsFileAndPath );
            }

            if ( this.RootProgramGroup == null )
            {
                this.RootProgramGroup = new ProgramGroupModel();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ProgramGroupModel RootProgramGroup { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool Load()
        {
            if ( !OperatingSystem.IsWindowsVersionAtLeast( 7 ) )
            {
                throw new NotSupportedException( "SimGroupsLoader.Load is only supported on Windows 7 and above." );
            }

            Record.Info( "Load", "SimGroupsLoader.Load" );

            bool loadSuccessful = false;

            string simGroupsFileAndPath = null;

            if ( _generatorInfo != null )
            {
                if ( File.Exists( _generatorInfo.ExecutablePath ) )
                {
                    // Run SimGroupsGenerator.exe
                    var program = new DirectProgramRunner( $"{_generatorInfo.ExecutablePath}" );

                    try
                    {
                        Record.Info( $"Running SimGroupsGenerator", "SimGroupsLoader.Load" );

                        program.Run();

                        Record.Info( "Running SimGroupsGenerator - DONE", "SimGroupsLoader.Load" );

                        // Wait for it to complete
                        while ( program.ProgramState == ProgramState.Running )
                        {
                            Thread.Sleep( 500 );
                        }

                        if ( program.ProcessExitCode == 0 )
                        {
                            string generatorOutputFileAndPath = Path.Combine( _generatorInfo.OutputPath, "VesselSimPath.txt" );

                            if ( File.Exists( generatorOutputFileAndPath ) )
                            {
                                string vesselSimPath = File.ReadAllText( generatorOutputFileAndPath ).Trim();

                                if ( Directory.Exists( vesselSimPath ) )
                                {
                                    simGroupsFileAndPath = Path.Combine( vesselSimPath, "VesselSimGroups.xml" );
                                }
                            }
                        }
                    }
                    catch
                    {
                        // Ignore exception silently
                    }
                }
                else
                {
                    Record.Error( $"{_generatorInfo.ExecutablePath} does not exist", "SimGroupsLoader.Load" );
                }
            }
            else
            {
                OpenFileDialog openFileDialog = new OpenFileDialog();
                openFileDialog.DefaultExt = ".xml";
                openFileDialog.Filter = "XML Files (*.xml)|*.xml";
                openFileDialog.InitialDirectory = this.RestoreOpenFileDialoguePath();

                if ( openFileDialog.ShowDialog() == true )
                {
                    simGroupsFileAndPath = openFileDialog.FileName;
                    this.SaveOpenFileDialoguePath( Path.GetDirectoryName( openFileDialog.FileName ) );
                }
            }

            if ( simGroupsFileAndPath != null )
            {
                _simGroupsFileAndPath = simGroupsFileAndPath;

                if ( _simGroupsFileAndPath != String.Empty )
                {
                    // Load the SimGroups file
                    this.RootProgramGroup = FileManager.LoadFromFile( _simGroupsFileAndPath );
                }

                if ( this.RootProgramGroup == null )
                {
                    this.RootProgramGroup = new ProgramGroupModel();

                    this.SaveSimGroupsFilePath( String.Empty );
                }
                else
                {
                    loadSuccessful = true;

                    this.SaveSimGroupsFilePath( simGroupsFileAndPath );
                }
            }

            return loadSuccessful;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private string RestoreSimGroupsFilePath()
        {
            string simGroupsFileAndPath = String.Empty;

            // Restore sim groups xml file path from previous session
            IsolatedStorageFile storage = IsolatedStorageFile.GetUserStoreForAssembly();

            try
            {
                using ( IsolatedStorageFileStream stream = new IsolatedStorageFileStream( "SimGroupsXML.txt", FileMode.Open, storage ) )
                {
                    using ( StreamReader reader = new StreamReader( stream ) )
                    {
                        // Read config file path from file
                        try
                        {
                            string fileName = reader.ReadLine();

                            if ( fileName != null && fileName != String.Empty )
                            {
                                simGroupsFileAndPath = fileName;
                            }
                        }
                        catch
                        {
                            // Badly formatted SimGroups path file, keep defaults but otherwise do nothing.
                        }
                    }
                }
            }
            catch ( Exception )
            {
                // Handle when file is not found in isolated storage, which is when:
                // * This is first application session
                // * The file has been deleted
                //Console.WriteLine( exception );
            }

            return simGroupsFileAndPath;
        }

        private void SaveSimGroupsFilePath( string simGroupsFileAndPath )
        {
            // Save config xml file path string to file so we can reload it after closing Launcher
            if ( ( simGroupsFileAndPath != null ) &&
                 ( simGroupsFileAndPath != String.Empty ) )
            {
                IsolatedStorageFile storage = IsolatedStorageFile.GetUserStoreForAssembly();

                using ( IsolatedStorageFileStream stream = new IsolatedStorageFileStream( "SimGroupsXML.txt", FileMode.Create, storage ) )
                {
                    using ( StreamWriter writer = new StreamWriter( stream ) )
                    {
                        writer.WriteLine( simGroupsFileAndPath );
                    }
                }
            }
        }
        private string RestoreOpenFileDialoguePath()
        {
            string fileOpenDialoguePath = String.Empty;

            // Restore sim groups xml file path from previous session
            IsolatedStorageFile storage = IsolatedStorageFile.GetUserStoreForAssembly();

            try
            {
                using ( IsolatedStorageFileStream stream = new IsolatedStorageFileStream( "FileOpenDialoguePath.txt", FileMode.Open, storage ) )
                {
                    using ( StreamReader reader = new StreamReader( stream ) )
                    {
                        // Read open file dialogue path from file
                        try
                        {
                            string path = reader.ReadLine();

                            if ( path != null && path != String.Empty )
                            {
                                fileOpenDialoguePath = path;
                            }
                        }
                        catch
                        {
                            // Badly formatted SimGroups path file, keep defaults but otherwise do nothing.
                        }
                    }
                }
            }
            catch ( Exception )
            {
                // Handle when file is not found in isolated storage, which is when:
                // * This is first application session
                // * The file has been deleted
                // Default to current directory
                fileOpenDialoguePath = Directory.GetCurrentDirectory();
            }

            return fileOpenDialoguePath;
        }

        private void SaveOpenFileDialoguePath( string fileOpenDialoguePath )
        {
            // Save open file dialogue path string to file so we can reload it after closing Launcher
            if ( ( fileOpenDialoguePath != null ) &&
                 ( fileOpenDialoguePath != String.Empty ) )
            {
                IsolatedStorageFile storage = IsolatedStorageFile.GetUserStoreForAssembly();

                using ( IsolatedStorageFileStream stream = new IsolatedStorageFileStream( "FileOpenDialoguePath.txt", FileMode.Create, storage ) )
                {
                    using ( StreamWriter writer = new StreamWriter( stream ) )
                    {
                        writer.WriteLine( fileOpenDialoguePath );
                    }
                }
            }
        }
    }
}
