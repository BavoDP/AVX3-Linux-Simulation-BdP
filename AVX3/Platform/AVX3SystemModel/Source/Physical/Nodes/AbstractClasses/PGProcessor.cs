using System;
using HamJet.Models.Support;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PGReceivedArgs : EventArgs
    {
        public PGReceivedArgs( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            this.SourceAddress = sourceAddress;
            this.ParameterGroup = parameterGroup;
        }

        public NodeAddress SourceAddress { get; private set; }

        public IParameterGroup ParameterGroup { get; private set; }
    }

    public abstract class PGProcessor : NetworkAddressableItem, INodeDataProcessor<IParameterGroup>
    {
        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<PGReceivedArgs> PGReceivedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PGProcessor()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Process( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            this.HandlePG( sourceAddress, parameterGroup );

            if ( this.PGReceivedHandler != null )
            {
                this.PGReceivedHandler( this, new PGReceivedArgs( sourceAddress, parameterGroup ) );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected virtual void HandlePG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
        }
    }
}
