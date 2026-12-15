using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

using HamJet.Diagnostics.System;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    [XmlInclude( typeof( FaultReason<string> ) )]
    [XmlInclude( typeof( FaultReason<Diagnostic> ) )]
    [XmlInclude( typeof( FaultReason<EnumDataValue<ButtonState>> ) )]
    [XmlInclude( typeof( FaultReason<NumericDataValue<RPM, RPM.Values>> ) )]
    public class NodeFault : BooleanDataValue
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> UpdatedEventHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NodeFault()
        {
            this.Reasons = new Collection<FaultReason>();
            this.ReasonsAreFailureBased = false;
        }
        public NodeFault( Collection<FaultReason> faultReasons, bool reasonsAreFailureBased = false )
        {
            this.Reasons = faultReasons;
            this.ReasonsAreFailureBased = reasonsAreFailureBased;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "IsSet" )]
        public bool IsSet
        {
            get { return base.Value; }
        }

        [XmlArray( "Reasons" )]
        [XmlArrayItem( "Reason" )]
        public Collection<FaultReason> Reasons { get; set; }

        [XmlIgnore()]
        public bool ReasonsAreFailureBased { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AssignPGValue( bool pgValue )
        {
            base.Value = pgValue;
            base.IsRetrieved = true;

            if ( this.UpdatedEventHandler != null )
            {
                this.UpdatedEventHandler( this, EventArgs.Empty );
            }
        }
    }
}
