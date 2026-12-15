using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SDUAPINode : DualNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SDUAPINode()
            : base()
        {
            // Diagnostics
            this.Diagnostics = new SDUAPIDiagnostics();

            // Active Parameters
            //this.DimmerSettings = new DimmerNodeSettings( bA2.PGNumber.HJSDUAPISettings );
            //this.AutopilotSettings = new AutopilotNodeSettings( bA2.PGNumber.HJAutopilotSettings );

            this.Position = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();

            // Faults
            base.Faults = new SDUAPIFaults(this);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Position { get; set; }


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
            if ( parameterGroup is AutopilotInput autopilotInput )
            {
                this.Position.AssignRetrievedValue( autopilotInput.Position );

                this.SignalPropertyChanged( "Position" );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
