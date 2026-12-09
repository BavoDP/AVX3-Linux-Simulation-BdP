using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class MBUConsoleNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public MBUConsoleNode()
            : base()
        {
            this.HoldButton = new EnumDataValue<ButtonState>();
            this.GainIncrementButton = new EnumDataValue<ButtonState>();
            this.GainDecrementButton = new EnumDataValue<ButtonState>();


            // Three Axis Node Inputs must be constructed first or things'll break
            this.ThreeAxisNodeInputs = new ThreeAxisNodeInputs();

            // Diagnostics
            this.Diagnostics = new MBUConsoleDiagnostics();

            // Faults
            base.Faults = new MBUConsoleFaults(this);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public virtual byte BindingDataField => 0;


        [XmlIgnore()]
        public EnumDataValue<ButtonState> HoldButton { get; set; }

        [XmlIgnore()]
        public EnumDataValue<ButtonState> GainIncrementButton { get; set; }

        [XmlIgnore()]
        public EnumDataValue<ButtonState> GainDecrementButton { get; set; }

        [XmlIgnore()]
        public ThreeAxisNodeInputs ThreeAxisNodeInputs { get; private set; }

        public bool SurgeAndSwayInputsAreInvertedStoredValue
        {
            get
            {
                bool surgeSwayInputsAreInvertedStoredValue = false;

                bool found = false;

                if ( this.NodeRecord.NodeRecordItem != null )
                {
                    foreach ( var section in this.NodeRecord.NodeRecordItem.Sections )
                    {
                        if ( section.Name.ToLowerInvariant() == "configuration" )
                        {
                            foreach ( var data in section.Datas )
                            {
                                if ( data.Name.ToLowerInvariant() == "local" )
                                {
                                    foreach ( var @field in data.Fields )
                                    {
                                        if ( @field.Name.ToLowerInvariant().Replace( " ", "" ) == "surgeandswayinputsareinverted" )
                                        {
                                            if ( bool.TryParse( @field.Value, out bool booleanValue ) )
                                            {
                                                surgeSwayInputsAreInvertedStoredValue = booleanValue;
                                            }

                                            found = true;
                                        }
                                    }
                                }

                                if ( found )
                                {
                                    break;
                                }
                            }
                        }
                    }
                }

                return surgeSwayInputsAreInvertedStoredValue;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            // Readings
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is ControlInput controlInput )
            {
                this.ThreeAxisNodeInputs.ProcessControlInput( controlInput );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }
    }
}



