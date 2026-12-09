using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Configuration;

using Microsoft.Win32;

using HamJet.Diagnostics.App;

namespace HamJet.Data.Utilities
{
    // This implementation defines a comparison between two FileInfo objects.
    // It compares the name of the files, their length in bytes and the last
    // time they were written.
    class FileComparer : IEqualityComparer<FileInfo>
    {
        public FileComparer() { }

        public bool Equals( System.IO.FileInfo f1, System.IO.FileInfo f2 )
        {
            return ( ( f1.Name == f2.Name ) &&
                     ( f1.Length == f2.Length ) &&
                     ( f1.LastWriteTime == f2.LastWriteTime ) );
        }

        // Return a hash that reflects the comparison criteria. According to the
        // rules for IEqualityComparer<T>, if Equals is true, then the hash codes must
        // also be equal. Because equality as defined here is a simple value equality, not
        // reference identity, it is possible that two or more objects will produce the same
        // hash code.
        public int GetHashCode( System.IO.FileInfo fileInfo )
        {
            string s = $"{fileInfo.Name}{fileInfo.Length}{fileInfo.LastWriteTime}";
            return s.GetHashCode();
        }
    }

    public static class FolderHelpers
    {
        private const bool _Trace = false;

        private const string _CopyLogCategory = "CopyFiles";

        static FolderHelpers()
        {
            FolderHelpers.ApplicationFolder = Path.GetDirectoryName( Assembly.GetExecutingAssembly().Location );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public static string ApplicationFolder { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Finds a path of a specific AVX Manufacturing Support App
        /// </summary>
        /// <returns>The install path of the expected AVX Manufacturing Support App if found, otherwise the current running directory</returns>
        public static string ManufacturingAppPath( string executableName, string subDirectory = "" )
        {
            bool isPackaged = !string.IsNullOrEmpty( ConfigurationManager.AppSettings["PackageVersion"] );

            // HLDM #1052:
            // For packaged builds of AVXInteract look for SystecCANAdapter and HJProgrammer in the same folder as AVXInteract.
            // For non-packaged builds also look in the expected install location of Manufacturing Support Apps.
            var appFullPath = Path.Combine( AppContext.BaseDirectory, subDirectory, executableName );

            if ( !isPackaged && !File.Exists( appFullPath ) )
            {
                var appsPath = FolderHelpers.ManufacturingAppsPath();
                if ( !appsPath.Equals( AppContext.BaseDirectory ) )
                {
                    appFullPath = Path.Combine( appsPath, executableName );
                }
            }
            else
            {
                // Leave as current directory
            }

            return appFullPath;
        }

        /// <summary>
        /// Finds the install Path of the AVX Manufacturing Support Apps from the registry Uninstall section
        /// </summary>
        /// <returns>The install Path of the AVX Manufacturing Support Apps if extracted, otherwise the current running directory</returns>
        public static string ManufacturingAppsPath()
        {
            string appsPath = null;

            // The install location is only recorded in the Windows registry
            if ( !OperatingSystem.IsWindows() )
            {
                return AppContext.BaseDirectory;
            }

            try
            {
                // Will be null if the InstallLocation doesn't exist
#pragma warning disable CA1416 // Validate platform compatibility
                appsPath = (string)Registry.GetValue( @"HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\CWF Hamilton AVX Manufacturing Support",
                                                      "InstallLocation", null );
#pragma warning restore CA1416 // Validate platform compatibility

                if ( !string.IsNullOrWhiteSpace( appsPath ) )
                {
                    // Sanitise that path - side effect of the path string returned from the registry
                    appsPath = appsPath.RemoveFromStart( "\"" ).RemoveFromEnd( "\"" );
                }
            }
            catch ( Exception e )
            {
                Record.Exception( e, outputToDebug: true );
            }

            return string.IsNullOrWhiteSpace( appsPath ) ? AppContext.BaseDirectory : appsPath;
        }

        // PENDING: Move other calls to iconpath/imagepath in ViewModels to use this one
        public static string IconPath( string iconName )
        {
            return Path.Combine( FolderHelpers.ApplicationFolder, Path.Combine( "Images", iconName ) );
        }

        public static bool FoldersAreInSync( string folder1Path, string folder2Path, bool compareSubFolders = false )
        {
            if ( string.IsNullOrEmpty( folder1Path ) ||
                 !Directory.Exists( folder1Path ) ||
                 string.IsNullOrEmpty( folder2Path ) ||
                 !Directory.Exists( folder2Path ) )
            {
                return false;
            }
            else
            {
                var folder1 = new DirectoryInfo( folder1Path );
                var folder2 = new DirectoryInfo( folder2Path );

                // Take a snapshot of the file system.
                IEnumerable<FileInfo> folder1Files = folder1.GetFiles( "*.*", SearchOption.TopDirectoryOnly );
                IEnumerable<FileInfo> folder2Files = folder2.GetFiles( "*.*", SearchOption.TopDirectoryOnly );

                var fileComparer = new FileComparer();

                // This query determines whether there are any files in folder1 missing from folder2
                var filesInFolder1Only = folder1Files.Except( folder2Files, fileComparer );

                if ( filesInFolder1Only.Any() )
                {
                    return false;
                }

                if ( compareSubFolders )
                {
                    string[] folder1SubfolderPaths = Directory.GetDirectories( folder1Path );

                    foreach ( string folder1SubfolderPath in folder1SubfolderPaths )
                    {
                        // Extract only the folder name from the path.
                        string folder2SubfolderName = Path.GetFileName( folder1SubfolderPath );
                        string folder2SubfolderPath = Path.Combine( folder2Path, folder2SubfolderName );

                        if ( !FolderHelpers.FoldersAreInSync( folder1SubfolderPath, folder2SubfolderPath, true ) )
                        {
                            return false;
                        }
                    }
                }

                return true;
            }

        }

        /// <summary>
        /// Copies the contents of one folder path to another path
        /// Will create targetPath if it does not exist
        /// </summary>
        /// <param name="sourcePath">The full path of the folder to be copied</param>
        /// <param name="targetPath">The full path of the new folder that sourcePath will be copied to</param>
        /// <param name="copySubFolders">Specifies whether subfolders should be copied</param>
        /// <param name="overwriteIfRequired">Specifies whether to overwrite any existing files</param>
        /// <param name="sizeLimitInBytes">The maximum size of files to be copied, in Bytes.
        ///                                A size limit of zero bytes is interpreted as no size limit</param>
        /// <param name="splitOversizedFiles">Specifies that files of a size greather than sizeLimitInBytes
        ///                                   should be split into smaller files of sizeLimitInBytes size.
        ///                                   If set to false, files of a size greater than
        ///                                   sizeLimitInBytes will be skipped</param>
        /// <param name="truncateOversizedFiles"></param>
        /// <param name="deleteSourceFiles"></param>
        /// <param name="onCopyAction"></param>
        public static bool CopySourceFolderToTarget( string sourcePath,
                                                     string targetPath,
                                                     bool copySubFolders = true,
                                                     bool overwriteIfRequired = true,
                                                     uint sizeLimitInBytes = 0,
                                                     bool splitOversizedFiles = false,
                                                     bool truncateOversizedFiles = false,
                                                     bool deleteSourceFiles = false,
                                                     Action<string> onCopyAction = null )
        {
            if ( string.IsNullOrEmpty( sourcePath ) )
            {
                Record.Error( "Unable to copy - source folder is NULL or empty", "FolderHelpers" );
                return false;
            }

            if ( string.IsNullOrEmpty( targetPath ) )
            {
                Record.Error( "Unable to copy - target folder is NULL or empty", "FolderHelpers" );
                return false;
            }

            bool copySuccessful = true;

            try
            {
                // Only copy if there is somewhere to copy from
                if ( !Directory.Exists( sourcePath ) )
                {
                    Record.Error( $"Unable to copy - missing source folder {sourcePath}", _CopyLogCategory, outputToDebug: _Trace );
                    return false;
                }

                if ( overwriteIfRequired )
                {
                    // Clear out the old files and folders to remove any that are in the targetPath but
                    // not in sourcePath
                    _ = FolderHelpers.DeleteFilesAndFolders( targetPath );
                }

                // Ensure the targetPath folder exists
                _ = Directory.CreateDirectory( targetPath );

                // Copy the files from the sourcePath folder to the targetPath folder
                copySuccessful = FolderHelpers.CopyFiles( sourcePath: sourcePath,
                                                          targetPath: targetPath,
                                                          overwriteIfRequired: overwriteIfRequired,
                                                          deleteSourceFiles: deleteSourceFiles,
                                                          sizeLimitInBytes: sizeLimitInBytes,
                                                          splitOversizeFiles: splitOversizedFiles,
                                                          truncateOversizedFiles: truncateOversizedFiles,
                                                          onCopyAction: onCopyAction );

                // Copy the subfolder if required
                if ( copySubFolders )
                {
                    copySuccessful &= FolderHelpers.CopySubfolders( sourcePath: sourcePath,
                                                                    targetPath: targetPath,
                                                                    deleteSourceFiles: deleteSourceFiles,
                                                                    overwriteIfRequired: overwriteIfRequired,
                                                                    sizeLimitInBytes: sizeLimitInBytes,
                                                                    splitOversizedFiles: splitOversizedFiles,
                                                                    truncateOversizedFiles: truncateOversizedFiles,
                                                                    onCopyAction: onCopyAction ) ;
                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception, outputToDebug: _Trace );
            }

            return copySuccessful;
        }

        public static bool DeleteFolder( string targetPath )
        {
            return FolderHelpers.DeleteFilesAndFolders( targetPath );
        }

        public static string GetPlatformFolder()
        {
            // Unit tests can run in-place in the output folder, or in a test deployment folder ... so here,
            // we step up thru the folder hierarchy looking for the 'Platform' folder
            var exeFolder = AppDomain.CurrentDomain.BaseDirectory;
            var projectFolder = Directory.GetParent( exeFolder );
            while ( projectFolder != null && !projectFolder.GetDirectories( "Platform" ).Any() )
            {
                projectFolder = projectFolder.Parent;
            }

            if ( projectFolder == null )
            {
                return string.Empty;
            }
            else
            {
                var platformFolder = Path.Combine( projectFolder.FullName, "Platform" );
                return platformFolder;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        private static bool CopySubfolders( string sourcePath,
                                            string targetPath,
                                            bool deleteSourceFiles,
                                            bool overwriteIfRequired = true,
                                            uint sizeLimitInBytes = 0,
                                            bool splitOversizedFiles = false,
                                            bool truncateOversizedFiles = false,
                                            Action<string> onCopyAction = null )
        {
            if ( !Directory.Exists( sourcePath ) )
            {
                Record.Error( $"Unable to copy - missing source folder {sourcePath}",
                              _CopyLogCategory, outputToDebug: _Trace );
                return false;
            }

            if ( !Directory.Exists( targetPath ) )
            {
                Record.Error( $"Unable to copy - missing target folder {targetPath}",
                              _CopyLogCategory, outputToDebug: _Trace );
                return false;
            }

            bool copySuccessful = true;

            var sourceSubfolderPaths = Directory.GetDirectories( sourcePath );

            foreach ( string sourceSubfolderPath in sourceSubfolderPaths )
            {
                // Extract only the folder name from the path.
                string targetSubfolderName = Path.GetFileName( sourceSubfolderPath );
                string targetSubfolderPath = Path.Combine( targetPath, targetSubfolderName );

                // Ensure the targetPath folder exists
                Directory.CreateDirectory( targetSubfolderPath );

                // Copy the files from the sourcePath folder to the targetPath folder
                copySuccessful &= FolderHelpers.CopyFiles( sourcePath: sourceSubfolderPath,
                                                           targetPath: targetSubfolderPath,
                                                           overwriteIfRequired: overwriteIfRequired,
                                                           deleteSourceFiles: deleteSourceFiles,
                                                           sizeLimitInBytes: sizeLimitInBytes,
                                                           splitOversizeFiles: splitOversizedFiles,
                                                           truncateOversizedFiles: truncateOversizedFiles,
                                                           onCopyAction: onCopyAction );

                copySuccessful &= FolderHelpers.CopySubfolders( sourcePath: sourceSubfolderPath,
                                                                targetPath: targetSubfolderPath,
                                                                deleteSourceFiles:deleteSourceFiles,
                                                                overwriteIfRequired: overwriteIfRequired,
                                                                sizeLimitInBytes: sizeLimitInBytes,
                                                                splitOversizedFiles: splitOversizedFiles,
                                                                truncateOversizedFiles: truncateOversizedFiles,
                                                                onCopyAction: onCopyAction );
            }

            return copySuccessful;
        }


        // sizeLimitInBytes of 0 is assumed to mean no limit
        private static bool CopyFiles( string sourcePath,
                                       string targetPath,
                                       bool overwriteIfRequired,
                                       bool deleteSourceFiles,
                                       uint sizeLimitInBytes = 0,
                                       bool splitOversizeFiles = false,
                                       bool truncateOversizedFiles = false,
                                       Action<string> onCopyAction = null )
        {
            if ( !Directory.Exists( sourcePath ) )
            {
                Record.Error( $"Unable to copy - missing source folder {sourcePath}",
                              _CopyLogCategory, outputToDebug: _Trace );
                return false;
            }

            if ( !Directory.Exists( targetPath ) )
            {
                Record.Error( $"Unable to copy - missing target folder {targetPath}",
                              _CopyLogCategory, outputToDebug: _Trace );
                return false;
            }

            bool copySuccessful = true;

            string[] sourceFilePaths = Directory.GetFiles( sourcePath );

            foreach ( string sourceFilePath in sourceFilePaths )
            {
                // Extract only the file name from the path.
                string targetFileName = Path.GetFileName( sourceFilePath );
                string destinationFilePath = Path.Combine( targetPath, targetFileName );

                try
                {
                    // zero means infinite size limit
                    if ( sizeLimitInBytes > 0 )
                    {
                        copySuccessful &= FolderHelpers.CopySizeLimitedFile( sourceFilePath: sourceFilePath,
                                                                             destinationFilePath: destinationFilePath,
                                                                             sizeLimitInBytes: sizeLimitInBytes,
                                                                             splitOversizeFiles: splitOversizeFiles,
                                                                             overwriteIfRequired: overwriteIfRequired,
                                                                             deleteSourceFile: deleteSourceFiles,
                                                                             truncateOversizedFiles: truncateOversizedFiles );
                    }
                    else
                    {
                        // No size limit - just copy
                        copySuccessful &= FolderHelpers.CopyFileAndLog( sourceFilePath: sourceFilePath,
                                                                        destinationFilePath: destinationFilePath,
                                                                        overwriteIfRequired: overwriteIfRequired,
                                                                        deleteSourceFile: deleteSourceFiles,
                                                                        onCopyAction: onCopyAction ); ;
                    }
                }
                catch ( Exception exception )
                {
                    Record.Exception( exception );
                    copySuccessful = false;
                }
            }

            return copySuccessful;
        }

        private static bool CopySizeLimitedFile( string sourceFilePath,
                                                 string destinationFilePath,
                                                 uint sizeLimitInBytes,
                                                 bool splitOversizeFiles,
                                                 bool overwriteIfRequired,
                                                 bool deleteSourceFile,
                                                 bool truncateOversizedFiles )
        {
            bool copySuccessful = true;

            // File has a size limit
            var fileSize = new FileInfo( sourceFilePath )?.Length ?? 0;

            if ( fileSize < 1 )
            {
                // File doesn't have any content
                return false;
            }

            if ( fileSize <= sizeLimitInBytes )
            {
                // File size isn't over limit, just copy
                copySuccessful &= FolderHelpers.CopyFileAndLog( sourceFilePath: sourceFilePath,
                                                                destinationFilePath: destinationFilePath,
                                                                overwriteIfRequired: overwriteIfRequired,
                                                                deleteSourceFile: deleteSourceFile );
            }
            else if ( splitOversizeFiles )
            {
                // Split and Copy the file
                copySuccessful &= FolderHelpers.SplitCopyFile( sourceFilePath: sourceFilePath,
                                                               destinationFilePath: destinationFilePath,
                                                               sizeLimitInBytes: sizeLimitInBytes,
                                                               overwriteIfRequired: overwriteIfRequired,
                                                               deleteSourceFile: deleteSourceFile );
            }
            else if( truncateOversizedFiles )
            {
                copySuccessful &= FolderHelpers.TruncateCopyFile( sourceFilePath: sourceFilePath,
                                                                  destinationFilePath: destinationFilePath,
                                                                  sizeLimitInBytes: sizeLimitInBytes,
                                                                  overwriteIfRequired: overwriteIfRequired,
                                                                  deleteSourceFile: deleteSourceFile );
            }
            else
            {
                // File is too large and not to be split or truncated - skip
                Record.Info( $"Copy: {sourceFilePath} is too large at {fileSize} bytes - will be skipped", _CopyLogCategory );
                copySuccessful = false;
            }

            return copySuccessful;
        }

        private static bool SplitCopyFile( string sourceFilePath,
                                           string destinationFilePath,
                                           uint sizeLimitInBytes,
                                           bool overwriteIfRequired,
                                           bool deleteSourceFile )
        {
            bool splitCopySuccessful = true;

            // Split and copy
            var splitFilePaths = FolderHelpers.SplitFile( sourceFilePath, destinationFilePath, sizeLimitInBytes );

            // Get the folder where the file needs to go...
            var destinationFolderName = Path.GetDirectoryName( destinationFilePath );

            foreach ( var splitFilePath in splitFilePaths )
            {
                // Generate the destination path for the split file -
                // combine existing destination folder with the split file's name
                var splitDestinationFileName = Path.GetFileName( splitFilePath );
                var splitDestinationPath = Path.Combine( destinationFolderName, splitDestinationFileName );

                try
                {
                    splitCopySuccessful &= FolderHelpers.CopyFileAndLog( sourceFilePath: splitFilePath,
                                                                         destinationFilePath: splitDestinationPath,
                                                                         overwriteIfRequired: overwriteIfRequired,
                                                                         deleteSourceFile: deleteSourceFile );
                }
                catch ( Exception e )
                {
                    Record.Exception( e, outputToDebug: _Trace );
                    splitCopySuccessful = false;
                }
            }

            // Split and copied the whole file OK, it is safe to delete if required
            if ( splitCopySuccessful && deleteSourceFile )
            {
                try
                {
                    File.Delete( sourceFilePath );
                }
                catch ( Exception e )
                {
                    Record.Exception( e, outputToDebug: _Trace );
                }
            }

            return splitCopySuccessful;
        }

        private static List<string> SplitFile( string sourceFilePath,
                                               string destinationFilePath,
                                               uint sizeLimitInBytes )
        {
            var splitFilePaths = new List<string>();

            if ( !File.Exists( sourceFilePath ) )
            {
                Record.Error( $"Unable to split file - file is missing: {sourceFilePath}", _CopyLogCategory, outputToDebug: _Trace );
                return splitFilePaths;
            }

            Record.Info( $"Splitting {sourceFilePath} into {sizeLimitInBytes} byte files", _CopyLogCategory, outputToDebug: _Trace );

            int suffixIndex = 0;
            var destinationFileName = Path.GetFileNameWithoutExtension( destinationFilePath );
            var destinationFileExtension = Path.GetExtension( destinationFilePath );

            // Put in temp location
            var tempFolder = Path.Combine( Environment.GetFolderPath( Environment.SpecialFolder.LocalApplicationData ), "Temp", "HJFS", "Split" );
            Directory.CreateDirectory( tempFolder );

            try
            {
                // Set up initial values
                bool endOfSourceFile = false;
                FileStream targetFile = null;
                int bytesRead = 0;
                int writePosition = 0;
                byte[] readBytesBuffer = new byte[sizeLimitInBytes];

                var targetPath = Path.Combine( tempFolder, $"{destinationFileName}_{suffixIndex:D4}{destinationFileExtension}" );

                // Open our file
                using ( var sourceReader = File.OpenRead( sourceFilePath ) )
                {
                    while ( !endOfSourceFile )
                    {
                        // Target file already exists - increment file name
                        while ( File.Exists( targetPath ) )
                        {
                            suffixIndex++;
                            targetPath = Path.Combine( tempFolder, $"{destinationFileName}_{suffixIndex:D4}{destinationFileExtension}" );
                        }

                        // No filestream to write to - create file
                        if ( targetFile == null )
                        {
                            writePosition = 0;
                            targetFile = File.Create( targetPath );
                            // Add to paths at creation so even if splitting gets interrupted we get as much data as possible
                            splitFilePaths.Add( targetPath );
                            Record.Info( $"Created {Path.GetFileName( targetPath )}", _CopyLogCategory, outputToDebug: _Trace );

                        }

                        if ( targetFile.Length >= sizeLimitInBytes )
                        {
                            // Too big, close this file and trigger creating a new file
                            targetFile.Flush();
                            targetFile.Close();
                            targetFile.Dispose();
                            targetFile = null;
                        }
                        else
                        {
                            // This little block is five lines of headache;
                            // To avoid loading the entirety of large files into memory,
                            // we must follow a very specific set of actions:

                            // Clear the buffer because the entire buffer may not be filled by a Read
                            // This wipes any 'noise' bytes from the previous Read
                            // This is significantly more efficient than creating a new array every read
                            Array.Clear( readBytesBuffer, 0, readBytesBuffer.Length );

                            // We want to Read from the Stream to fill our buffer, or until the end of the Stream.
                            // Note the Zero - "offset" is where to start writing into the buffer.
                            // the Stream Read automatically moves its Position for the next Read call.
                            // Because the buffer is reused only for the data we're Reading this loop,
                            // we start at zero every time.
                            bytesRead = sourceReader.Read( readBytesBuffer, 0, (int)sizeLimitInBytes );

                            // Write as many bytes as we got from the Read to the file
                            // Note this isn't necessarily the full buffer, only what the Read call told us it read -
                            // that is anywhere from byte 0 to byte sizeLimitInBytes.
                            //
                            // FileStream.Write does move its Position, BUT, FileStream.Flush wipes its Position -
                            // so we have to keep track of the actual write position with an independent variable.
                            targetFile.Write( readBytesBuffer, writePosition, bytesRead );
                            writePosition = (int)targetFile.Position;

                            // We flush here so the file contains as much data as possible in case of
                            // unexpected application termination
                            targetFile.Flush();

                            // and if you've bothered to read this far I'd like a small bag of Salt and Vinegar chips
                        }

                        // FileStream.Read returns zero when reaching the end of the stream
                        if ( bytesRead == 0 )
                        {
                            endOfSourceFile = true;

                            targetFile.Flush();
                            targetFile.Close();
                            targetFile.Dispose();
                            targetFile = null;
                        }
                    }
                }
            }
            catch ( Exception e )
            {
                Record.Exception( e, outputToDebug: _Trace );
            }


            return splitFilePaths;
        }

        private static bool TruncateCopyFile( string sourceFilePath,
                                              string destinationFilePath,
                                              uint sizeLimitInBytes,
                                              bool overwriteIfRequired,
                                              bool deleteSourceFile )
        {
            bool successful = true;


            try
            {
                if ( !overwriteIfRequired && File.Exists( destinationFilePath ) )
                {
                    Record.Error( $"Destination already exists. Unable to copy to {destinationFilePath}", _CopyLogCategory, outputToDebug: true );
                    successful = false;
                }
                else
                {
                    using ( var reader = new StreamReader( sourceFilePath ) )
                    using ( var writer = new StreamWriter( destinationFilePath, false )
                    {
                        AutoFlush = true
                    } )
                    {
                        while ( true )
                        {
                            string line = reader.ReadLine();
                            if ( line is null )
                            {
                                // End of source file - we should never actually hit this, given
                                // we're truncating, but if we do we're all done!
                                break;
                            }
                            if ( writer.BaseStream.Length + line.Length + 150 >= sizeLimitInBytes )
                            {
                                writer.WriteLine( $"{DateTime.Now:dd_MM_yyyy HH:mm:ss.fff} - None     | LogProcessing     | 0   | Error | Log Truncated - over sized! - data has been lost |#" );
                                break;
                            }
                            else
                            {
                                writer.WriteLine( line );
                            }
                        }
                    }
                }
            }
            catch ( Exception e )
            {
                Record.Exception( e, outputToDebug: _Trace );
                successful = false;
            }

            // Split and copied the whole file OK, it is safe to delete if required
            if ( successful && deleteSourceFile )
            {
                try
                {
                    File.Delete( sourceFilePath );
                }
                catch ( Exception e )
                {
                    Record.Exception( e, outputToDebug: _Trace );
                }
            }

            return successful;
        }

        private static bool CopyFileAndLog( string sourceFilePath,
                                            string destinationFilePath,
                                            bool overwriteIfRequired,
                                            bool deleteSourceFile,
                                            Action<string> onCopyAction = null )
        {
            bool copyOK = true;

            // Discern if we need to overwrite
            bool doOverwrite = File.Exists( destinationFilePath ) && overwriteIfRequired;
            // Discern if we need to run the copy operation
            bool doCopy = ( doOverwrite || !File.Exists( destinationFilePath ) );

            try
            {
                if ( doCopy )
                {
                    File.Copy( sourceFilePath, destinationFilePath, doOverwrite );

                    Record.Info( $"Copy: {( doOverwrite ? "Overwriting" : "Copying" )} - Source: {sourceFilePath}; Destination: {destinationFilePath}. Deleting source file: {deleteSourceFile}",
                                 _CopyLogCategory,
                                 outputToDebug: _Trace );

                    if ( onCopyAction != null )
                    {
                        onCopyAction( destinationFilePath );
                    }
                }
                else
                {
                    // Don't overwrite and don't throw IOException
                    Record.Info( $"Copy: Already exists, not overwriting: {destinationFilePath}", _CopyLogCategory, outputToDebug: _Trace );
                }

                if ( deleteSourceFile )
                {
                    Record.Info( $"Deleting Source: {sourceFilePath}", _CopyLogCategory, outputToDebug: _Trace );
                    File.Delete( sourceFilePath );
                }
            }
            catch ( Exception e )
            {
                Record.Exception( e, outputToDebug: _Trace );
                copyOK = false;
            }

            return copyOK;
        }

        private static bool DeleteFilesAndFolders( string folderPath )
        {
            bool deleteOK = true;

            if ( Directory.Exists( folderPath ) )
            {
                string[] filePaths = Directory.GetFiles( folderPath );

                foreach ( string filePath in filePaths )
                {
                    try
                    {
                        File.Delete( filePath );

                        Record.Info( $"Delete {filePath}", "DeleteFilesAndFolders" );
                    }
                    catch ( Exception exception )
                    {
                        Record.Exception( exception );
                        deleteOK = false;
                    }
                }

                string[] subFolderPaths = Directory.GetDirectories( folderPath );

                foreach ( string subFolderPath in subFolderPaths )
                {
                    try
                    {
                        deleteOK &= FolderHelpers.DeleteFilesAndFolders( subFolderPath );
                    }
                    catch ( Exception exception )
                    {
                        Record.Exception( exception );
                        deleteOK = false;
                    }
                }

                try
                {
                    Directory.Delete( folderPath );
                }
                catch ( Exception exception )
                {
                    Record.Exception( exception );
                    deleteOK = false;
                }
            }

            return deleteOK;
        }
    }
}
