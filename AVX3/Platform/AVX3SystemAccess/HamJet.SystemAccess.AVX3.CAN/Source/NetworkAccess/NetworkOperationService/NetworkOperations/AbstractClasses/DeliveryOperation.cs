using System.Threading;

using HamJet.Protocols.ISO11783Protocol;
using HamJet.Comms.NMEA2000;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    /// <summary>
    /// Wrapper around bA2.Commander class.
    /// </summary>
    public abstract class DeliveryOperation : CommanderInterop
    {
        protected ManualResetEvent _isComplete;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DeliveryOperation(NodeAddress nodeAddress)
        {
            this.ToNodeAddress = nodeAddress;

            _isComplete = new ManualResetEvent(false);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public NodeAddress ToNodeAddress { get; set; }

        public NetworkIdentifier ToNetwork
        {
            get { return ToNodeAddress.Network; }
        }

        public Address ToAddress
        {
            get { return (Address)ToNodeAddress.Address; }
        }
    }
}
