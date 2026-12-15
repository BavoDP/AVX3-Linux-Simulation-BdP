using HamJet.Diagnostics.App;

namespace HamJet.Models.Support
{
    public enum NetworkIdentifier
    {
        Network0 = 1,
        Network1 = 2,
        None = 3,
    }

    static public class NetworkIdentifierConverters
    {
        static public Network ToNetwork( this NetworkIdentifier networkIdentifier )
        {
            var network = Network.None;

            switch ( networkIdentifier )
            {
                case NetworkIdentifier.Network0:
                    network = Network.Network0;
                    break;

                case NetworkIdentifier.Network1:
                    network = Network.Network1;
                    break;

                case NetworkIdentifier.None:
                    default:
                    // Leave at None
                    break;
            }

            return network;
        }
    }
}
