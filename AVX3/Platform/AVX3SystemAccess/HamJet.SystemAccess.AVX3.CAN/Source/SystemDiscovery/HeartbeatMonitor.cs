using System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Models.SystemModels.AVX3;
using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.SystemDiscovery
{
    public class HeartbeatReceivedEventArgs : EventArgs
    {
        public NodeAddress Address { get; set; }
        public GUID28 UnitGUID { get; set; }
        public NodeNumber NodeNumber { get; set; }
        public NodeType NodeType { get; set; }
    }

    public class HeartbeatMonitor : PGProcessor
    {
        private readonly NetworkIdentifier _network;
        private readonly NodeAddress _nodeAddress;

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<HeartbeatReceivedEventArgs> HeartbeatReceivedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HeartbeatMonitor( NetworkIdentifier network )
        {
            _network = network;
            _nodeAddress = new NodeAddress( _network, (Byte)HamJet.Protocols.ISO11783Protocol.Address.AddressGlobal );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public override NodeAddress CurrentAddress
        {
            get => _nodeAddress;
            // This is like this because we can't make the set private as it
            // is public in PGProcessor, but we don't want anyone to change our address
            // so make the set do nothing.
            set {}
        }

        ///////////////////////////////////////////////////////////////////////
        // Private & Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void HandlePG( NodeAddress sourceNodeAddress, IParameterGroup pg )
        {
            if ( pg is HamJet.Protocols.AVX3Protocol.Heartbeat heartbeat )
            {
                this.HeartbeatReceivedHandler?.Invoke( this, new HeartbeatReceivedEventArgs
                    {
                        Address = sourceNodeAddress,
                        UnitGUID = heartbeat.UnitGUID,
                        NodeNumber = heartbeat.NodeNumber,
                        NodeType = heartbeat.NodeType
                    } );
            }
        }
    }
}
