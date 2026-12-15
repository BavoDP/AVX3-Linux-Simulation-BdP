using System;
using System.Text.Json;
using System.IO;
using System.Dynamic;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;

namespace HJDataUtilities
{
    public class JsonHelpers
    {
        private static readonly JsonSerializerOptions _defaultSerialisationOptions = new() { WriteIndented = true };

        /// <summary>
        /// Saves appsettings to appsettings.json, which lives beside the exe.
        /// The settings will be wrapped in an object with a property named after the type, so that they can be deserialised back out of that file using the LoadAppSettings method.
        /// </summary>
        /// <typeparam name="T">The Settings class as as loaded from IHost.Services.GetRequiredService(...)</typeparam>
        /// <param name="settings">The applications settings to be saved to appsettings.json</param>
        public static void SaveAppSetting<T>( T settings )
        {
            // appsettings.json lives beside the exe
            var settingsPath = Path.Combine( FolderHelpers.ApplicationFolder, "appsettings.json" );

            SaveFile( settings, settingsPath, wrapInObject: true );
        }

        /// <summary>
        /// Serialises given data to a JSON file
        /// </summary>
        /// <typeparam name="T"></typeparam>
        /// <param name="data"></param>
        /// <param name="filePath">The full file path to save</param>
        /// <param name="writeBackup">Indicates whether to make a backup of the file in the same directory before saving</param>
        /// <param name="wrapInObject">Wraps the data in an outer JSON oject with the name of type T</param>
        public static void SaveFile<T>( T data, string filePath, bool writeBackup = false, bool wrapInObject = false )
        {
            // How wrap works:
            //
            // T IsAClass with Property1, Property2
            //////////////////////////////////////////////////
            // wrap = false:
            //
            // file.json contains:
            //
            // {
            //     "Property1": "Hello",
            //     "Property2": "World",
            // }
            //////////////////////////////////////////////////
            // wrap = true:
            //
            // file.json contains:
            //
            // {
            //     "IsAClass": {
            //     "Property1": "Hello",
            //     "Property2": "World",
            //     }
            // }

            string fileDataToWrite = string.Empty;

            if ( wrapInObject )
            {
                // Wrap the data in an anonymous object with a property named after the type
                dynamic dataObject = new ExpandoObject();
                var dataObjectDict = (IDictionary<string, object>)dataObject;
                // Give that object a property named after the type, with the value of the data to serialise
                dataObjectDict[typeof( T ).Name] = data;
                fileDataToWrite = JsonSerializer.Serialize( dataObject, _defaultSerialisationOptions );
            }
            else
            {
                // Write the data as is
                fileDataToWrite = JsonSerializer.Serialize( data, _defaultSerialisationOptions );
            }


            // backup the last one
            if ( writeBackup && File.Exists( filePath ) )
            {
                try
                {
                    // save to %fileName%.backup in the same directory as the original file
                    var backupFilePath = $"{filePath}.backup";

                    // Delete existing previous backup
                    if ( File.Exists( backupFilePath ) )
                    {
                        File.Delete( backupFilePath );
                    }

                    File.Copy( filePath, backupFilePath );
                }
                catch ( Exception )
                {
                    // Failed to copy/delete... May as well try to carry on
                }
            }

            try
            {
                File.WriteAllText( filePath, fileDataToWrite );
            }
            catch ( Exception e )
            {
                Record.Error( $"Failed to write file {filePath} with data {fileDataToWrite} : {e.Message}", "SaveFile", outputToDebug: true );
            }
        }
    }
}
