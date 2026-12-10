using System;
using System.IO;
using System.Xml.Serialization;

using HamJet.Diagnostics.App;

namespace HamJet.Models.Support
{
    public abstract class ModelItem
    {
    }

    public static class ModelItemExtension
    {
        public static ModelItem Copy( this ModelItem modelItem )
        {
            ModelItem modelItemCopy = null;

            using ( MemoryStream stream = new MemoryStream() )
            {
                XmlSerializer serializer = new XmlSerializer( modelItem.GetType() );

                using ( StreamWriter writer = new StreamWriter( stream ) )
                {
                    try
                    {
                        serializer.Serialize( writer, modelItem );

                        stream.Position = 0;

                        modelItemCopy = serializer.Deserialize( stream ) as ModelItem;
                    }
                    catch ( Exception exception )
                    {
                        Record.Exception( exception, outputToDebug: true );
                    }
                }
            }

            return modelItemCopy;
        }
    }
}
