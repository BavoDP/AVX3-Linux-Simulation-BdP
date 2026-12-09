using System;
using System.IO;
using System.Xml.Serialization;

using HamJet.Models.Simulation;
using HamJet.Diagnostics.App;
using System.Windows;

namespace Launcher.DataAccess
{
    public class FileManager
    {
        // Load
        public static ProgramGroupModel LoadFromFile( string pathAndFileName )
        {
            ProgramGroupModel data = default( ProgramGroupModel );

            FileStream file = null;

            try
            {
                if ( File.Exists( pathAndFileName ) )
                {
                    XmlSerializer serializer = new XmlSerializer( typeof( ProgramGroupModel ) );

                    file = new FileStream( pathAndFileName, FileMode.Open );

                    data = (ProgramGroupModel)serializer.Deserialize( file );
                }
                else
                {
                    Record.Error( $"Unable to load {pathAndFileName}", "FileManager.LoadFromFile" );
                    MessageBox.Show( $"Unable to load {pathAndFileName}", "Uh oh!", MessageBoxButton.OK, MessageBoxImage.Error );

                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
                MessageBox.Show( $"Exception while trying to load {pathAndFileName} - {exception.Message}" , "Uh oh!", MessageBoxButton.OK, MessageBoxImage.Error );
            }
            finally
            {
                if ( file != null )
                {
                    file.Close();
                }
            }

            return data;
        }

        // Save
        public static void SaveToFile(ProgramGroupModel data, string pathAndFileName)
        {
            XmlSerializer serializer = new XmlSerializer(typeof(ProgramGroupModel));

            // check for overwrite?
            FileStream file = new FileStream(pathAndFileName, FileMode.Create);

            serializer.Serialize(file, data);
        }
    }
}
