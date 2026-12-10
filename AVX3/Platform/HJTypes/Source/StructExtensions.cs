using HamJet.Data.Utilities;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Types.HJTypes
{
    public static class StructExtensions
    {
        public static string SerialisedValue( this IPv4Address ipAddress ) => $"{ipAddress.Address0}.{ipAddress.Address1}.{ipAddress.Address2}.{ipAddress.Address3}";

        public static string SerialisedValue( this PropulsionPowerGensetContributionPair pair )
        {
            // This has advantages for the user interface, but also means that the ArrayParameter behaviour of removing
            // any 'DisabledDefault' values from the end Just Works.
            return NormaliseAndJoinWith( " : ", new string[]{ pair.RequiredPropulsionPower.ToString( false ), pair.GensetContribution.ToString( false ) } );
        }

        private static string NormaliseAndJoinWith( string separator, IEnumerable<string> tokens )
        {
            var cleanedUp = tokens
                              .Select( t => t.RemoveWhitespaceAndPunctuationExcept( '.' ) )
                              .Where( t => !string.IsNullOrEmpty( t ) );

            var identicalGroups = cleanedUp.GroupBy( x => x );
            if ( identicalGroups.Count() == 1 && !double.TryParse( identicalGroups.First().Key, out var _ ) )
            {
                // All cleaned up tokens are identical, and not parseable to double.
                // This case is canonically serialised as just that one value.
                return identicalGroups.First().Key;
            }
            else
            {
                return string.Join( separator, cleanedUp );
            }
        }

    }
}
