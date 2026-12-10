using System;
using System.IO;
using System.Xml;
using System.Xml.Serialization;

using HamJet.Diagnostics.App;

namespace HamJet.Data.Utilities
{
    public static class XmlSerialisationHelpers
    {
        public const int _MaxWindowsPathLength = 260;

        public static T LoadFromFile<T>( string pathAndFileName, XmlAttributeOverrides overrides = null )
        {
            T data = default( T );

            FileStream file = null;

            try
            {
                if ( File.Exists( pathAndFileName ) )
                {
                    XmlSerializer serializer;
                    if ( overrides != null )
                    {
                        serializer = new XmlSerializer( typeof( T ), overrides );
                    }
                    else
                    {
                        serializer = new XmlSerializer( typeof( T ) );
                    }

                    file = new FileStream( pathAndFileName, FileMode.Open );

                    data = (T)serializer.Deserialize( file );
                }
                else
                {
                    Record.Error( $"Load failed - {pathAndFileName} does not exist", "XmlSerialisation" );
                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
                Record.Info( $"Load failed - {pathAndFileName}", "XmlSerialisation" );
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

        public static bool StoreInFile( string pathAndFileName, object data )
        {
            bool result = true;

            StreamWriter writer = null;

            if ( pathAndFileName.Length > _MaxWindowsPathLength )
            {
                Record.Error( $"Unable to write file. {pathAndFileName} is too long ({pathAndFileName.Length}).", "XmlSerialisation", outputToDebug: true );

                return false;
            }

            Record.Detail( $"Storing ({pathAndFileName.Length}) {pathAndFileName}", "XmlSerialisation" );

            try
            {
                XmlSerializer serializer = new XmlSerializer( data.GetType() );

                writer = new StreamWriter( pathAndFileName );

                serializer.Serialize( writer, data );
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );

                result = false;
            }
            finally
            {
                if ( writer != null )
                {
                    writer.Close();
                }
            }

            return result;
        }

        public static T DeserialiseToObject<T>( XmlDocument document )
        {
            try
            {
                // Deserialise back to the object
                var serializer = new XmlSerializer( typeof( T ) );
                var deserialisedObject = (T)serializer.Deserialize( new XmlNodeReader( document ) );
                return deserialisedObject;
            }
            catch ( Exception e )
            {
                Record.Exception( e, outputToDebug: true );
                return default(T);
            }

        }
    }
}
