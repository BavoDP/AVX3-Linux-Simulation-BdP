using System;
using System.Collections.ObjectModel;
using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class CollectionOfAccessPointIdentifier : Collection<string>
    {
        const string SDUIdentifierPrefix = "SDU-";
        const string DefaultSDUIdentifier = "SDU_xyz";
        const int UnitSerialNumberLength = 8;

        public static CollectionOfAccessPointIdentifier Deserialise( string serialisedData )
        {
            int sduIdentifierLength = SDUIdentifierPrefix.Length + UnitSerialNumberLength;

            // serialisedData contains a list of identiers split by the null character (\0).
            // After the last identifier the rest of the string is null, so we can use String.Split with StringSplitOptions.RemoveEmptyEntries
            // to get a list of the identifiers.
            string[] separators = new string[1] { "\0" };
            string[] serialisedDataItems = serialisedData.Split( separators, StringSplitOptions.RemoveEmptyEntries);

            var accessPointIdentifiers = new CollectionOfAccessPointIdentifier();

            Record.Detail( String.Format( "CollectionOfAccessPointIdentifier serialisedDataItemsCount={0}", serialisedDataItems.Length ), "SystemAccess" );

            foreach (var identifier in serialisedDataItems )
            {
                // Only return identifiers that start with the SDUIdentifierPrefix
                // or are equal to the Unidentified SDU Identifier
                if (identifier.StartsWith(SDUIdentifierPrefix))
                {
                    if (identifier.Length == sduIdentifierLength)
                    {
                        accessPointIdentifiers.Add(identifier);
                        Record.Detail(String.Format("   * {0} [Valid SDU identifier]", identifier), "SystemAccess");
                    }
                    else
                    {
                        Record.Error(String.Format("    * {0} [Not an SDU identifier - too short]", identifier), "SystemAccess");
                    }
                }
                else if (identifier == DefaultSDUIdentifier)
                {
                    accessPointIdentifiers.Add(identifier);
                    Record.Detail(String.Format("   * {0} [Valid SDU identifier]", identifier), "SystemAccess");
                }
                else
                {
                    Record.Error(String.Format("    * {0} [Not an SDU identifier - wrong prefix]", identifier), "SystemAccess");
                }
            }

            return accessPointIdentifiers;
        }
    }
}
