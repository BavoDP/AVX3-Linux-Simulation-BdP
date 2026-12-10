using System;
using System.Collections.ObjectModel;
using System.Runtime.Serialization;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class AccessPointConnection
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AccessPointConnection()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SystemAccessPointIdentifier { get; set; }

        public bool IsCANAccessPoint { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static AccessPointConnection Deserialise( string serialisedData )
        {
            AccessPointConnection connection = new AccessPointConnection();

            connection.SystemAccessPointIdentifier = ExtractSystemAccessPointIdentifier( serialisedData );
            connection.IsCANAccessPoint = ExtractIsCANAccessPoint( serialisedData );

            return connection;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static string ExtractSystemAccessPointIdentifier( string serialisedData )
        {
            char[] separators = new char[1];

            separators[0] = ',';

            string[] serialisedDataItems = serialisedData.Split( separators );

            string systemAccessPointIdentifier = "";

            if ( serialisedDataItems.Length > 1 )
            {
                systemAccessPointIdentifier = serialisedDataItems[1];
            }

            return systemAccessPointIdentifier;
        }

        private static bool ExtractIsCANAccessPoint( string serialisedData )
        {
            char[] separators = new char[1];

            separators[0] = ',';

            string[] serialisedDataItems = serialisedData.Split( separators );

            bool isCANConnection = false;

            if ( serialisedDataItems.Length > 5 )
            {
                isCANConnection = Convert.ToBoolean( serialisedDataItems[5] );
            }

            return isCANConnection;
        }
    }
}
