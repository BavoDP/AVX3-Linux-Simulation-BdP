using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using System.Threading;
using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DPIUExternalInterfaceNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DPIUExternalInterfaceNode()
            : base()
        {
            // Sources
            this.AllowedOutput = new EnumDataValue<Discrete>( Discrete.Error );
            this.AvailableOutput = new EnumDataValue<Discrete>( Discrete.Error );
            this.EnableInput = new EnumDataValue<Discrete>( Discrete.Error );
            this.ReadyOutput = new EnumDataValue<Discrete>( Discrete.Error );

            this.AzimuthDemand = new NumericDataValue<SignalShortishish, SignalShortishish.Values>( SignalShortishish.Values.Error );
            this.MagnitudeDemand = new NumericDataValue<SignalShortishish, SignalShortishish.Values>( SignalShortishish.Values.Error );
            this.AzimuthFeedback = new NumericDataValue<SignalShortishish, SignalShortishish.Values>( SignalShortishish.Values.Error );
            this.MagnitudeFeedback = new NumericDataValue<SignalShortishish, SignalShortishish.Values>( SignalShortishish.Values.Error );

            // Diagnostics
            this.Diagnostics = new DPIUExternalInterfaceDiagnostics();

            // Faults
            base.Faults = new DPIUExternalInterfaceFaults( this );

            // Measurements

            // Parameters
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // xxxInput, xxxOutput Allowed,Available,Enable and Ready values are used in setup and are derived from
        // the DirectPropulsionControlSetup PG, In normal operational modes, see the 'Direct Propulsion Control
        // Input/Output Status' PG's from the PCU

        [XmlIgnore()]
        public EnumDataValue<Discrete> AllowedOutput { get; }

        [XmlIgnore()]
        public EnumDataValue<Discrete> AvailableOutput { get; }

        [XmlIgnore()]
        public EnumDataValue<Discrete> EnableInput { get; }

        [XmlIgnore()]
        public EnumDataValue<Discrete> ReadyOutput { get; }


        [XmlIgnore()]
        public NumericDataValue<SignalShortishish, SignalShortishish.Values> AzimuthDemand { get; }

        [XmlIgnore()]
        public NumericDataValue<SignalShortishish, SignalShortishish.Values> MagnitudeDemand { get; }

        [XmlIgnore()]
        public NumericDataValue<SignalShortishish, SignalShortishish.Values> AzimuthFeedback { get; }

        [XmlIgnore()]
        public NumericDataValue<SignalShortishish, SignalShortishish.Values> MagnitudeFeedback { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            bool processed = false;

            if ( parameterGroup is DirectPropulsionControlSetup dpSetup )
            {
                // This message is only present in setup (i.e. Stopped state).
                // In operational states, these are derived from DirectPropulsionControlInputStatus and
                // DirectPropulsionControlOutputStatus in PCUPropulsionLineNode
                this.AllowedOutput.AssignRetrievedValue( dpSetup.AllowedOutput );
                this.AvailableOutput.AssignRetrievedValue( dpSetup.AvailableOutput );
                this.EnableInput.AssignRetrievedValue( dpSetup.EnableInput );
                this.ReadyOutput.AssignRetrievedValue( dpSetup.ReadyOutput );

                this.AzimuthDemand.AssignRetrievedValue( dpSetup.AzimuthInput );
                this.MagnitudeDemand.AssignRetrievedValue( dpSetup.MagnitudeInput );
                this.AzimuthFeedback.AssignRetrievedValue( dpSetup.AzimuthOutput );
                this.MagnitudeFeedback.AssignRetrievedValue( dpSetup.MagnitudeOutput );

                processed = true;
            }


            if ( !processed )
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
