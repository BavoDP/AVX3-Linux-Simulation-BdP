using System.Threading;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Comms.NMEA2000;
using HamJet.Models.SystemModels.AVX3;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    /// <summary>
    /// Wrapper around RequestorInterop class.
    /// </summary>
    public abstract class RetrievalOperation : RequestorInterop
    {
        protected ManualResetEvent _isComplete;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public RetrievalOperation(NodeAddress nodeAddress)
        {
            this.FromNodeAddress = nodeAddress;

            _isComplete = new ManualResetEvent(false);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public NodeAddress FromNodeAddress { get; set; }

        public NetworkIdentifier FromNetwork
        {
            get { return FromNodeAddress.Network; }
        }

        public Address FromAddress
        {
            get { return (Address)FromNodeAddress.Address; }
        }
    }
}

