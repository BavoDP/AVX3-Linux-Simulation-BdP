using System;
using System.Xml.Serialization;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.Support
{
    public abstract class PGNBasedDataItem : ModelItem
    {
        public const uint PGNInvalid = 0xffffff;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler RetrievalSucceededHandler;
        public event EventHandler RetrievalFailedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PGNBasedDataItem()
            : base()
        {
            this.PGN = PGNBasedDataItem.PGNInvalid;
        }

        public PGNBasedDataItem( INode parent, uint pgn )
            : base()
        {
            this.Parent = parent;
            this.PGN = pgn;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "PGN" )]
        public virtual uint PGN { get; set; }

        [XmlIgnore()]
        public INode Parent { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void HandleSuccess()
        {
        }

        public virtual void HandleFailure( PGNBasedOperationResult failureReason )
        {
        }

        public override string ToString() { return this.PGN.ToString(); }

        public abstract bool AssignFromPG( IParameterGroup parameterGroup );

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        public void OnRetrievalComplete( PGNBasedOperationResult status )
        {
            if ( status == PGNBasedOperationResult.Successful )
            {
                this.RetrievalSucceededHandler?.Invoke( this, EventArgs.Empty );

                this.HandleSuccess();
            }
            else
            {
                this.RetrievalFailedHandler?.Invoke( this, EventArgs.Empty );

                this.HandleFailure( status );
            }
        }
    }
}
