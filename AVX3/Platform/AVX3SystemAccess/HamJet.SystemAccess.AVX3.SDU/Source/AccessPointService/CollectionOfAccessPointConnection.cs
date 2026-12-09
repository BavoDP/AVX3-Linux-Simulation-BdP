using System;
using System.Collections.ObjectModel;
using System.Runtime.Serialization;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class CollectionOfAccessPointConnection : Collection<AccessPointConnection>
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static CollectionOfAccessPointConnection Deserialise( string serialisedData )
        {
            //Notify.Info( String.Format( "ACCESS POINT COLLECTION: {0}", serialisedData ), NotificationCategory.Other );

            string[] separators = new string[1];

            separators[0] = "\r\n";

            string[] serialisedDataItems = serialisedData.Split( separators, StringSplitOptions.RemoveEmptyEntries );

            var connections = new CollectionOfAccessPointConnection();

            for ( int index = 0; index < serialisedDataItems.Length; index++ )
            {
                AccessPointConnection connection = AccessPointConnection.Deserialise( serialisedDataItems[index] );

                connections.Add( connection );
            }

            return connections;
        }
    }
}
