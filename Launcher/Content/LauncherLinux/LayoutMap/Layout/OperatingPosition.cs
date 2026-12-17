using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Linq;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    public class OperatingPosition
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public OperatingPosition()
        {
            this.Index = UInt32.MaxValue;
            this.IsAftFacing = string.Empty;
            this.FiFiIsAllowed = string.Empty;
            this.OperatorHMIs = new Collection<OperatorHMI>();
            // For backwards compatibility between old vessels and Waiapu vessels, an SDU may have Gearbox Inputs AND/OR Gearbox State Displays.
            // Gearbox Inputs set the SDUConsole buttons / XCIU control AND SDUDisplay display.
            // Gearbox State Displays set JUST the SDUDisplay display.
            // If an SDU has Gearbox Inputs then it is ASSUMED to ALSO have corresponding Gearbox State Displays.
            // NOTE that the use of Gearbox State Displays is DEPRECATED! It will only ever exist in ONE Waiapu vessel...
            this.GearboxInputs = new Collection<PropulsionLineInput>();
            this.GearboxStateDisplays = new Collection<PropulsionLineInput>();
            this.StandardControlSets = new Collection<StandardControlSet>();
            this.ThreeAxisControlSets = new Collection<ThreeAxisControlSet>();
            this.AdvancedControlModeInputsCollection = new Collection<AdvancedControlModeInputs>();
            this.AssociatedOperatorHMIIsFitted = string.Empty;
            this.AssociatedOperatorHMI = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlArray( "OperatorHMIs" )]
        [XmlArrayItem( "OperatorHMI" )]
        public Collection<OperatorHMI> OperatorHMIs { get; set; }

        [XmlArray( "GearboxInputs" )]
        [XmlArrayItem( "GearboxInput" )]
        public Collection<PropulsionLineInput> GearboxInputs { get; set; }

        // NOTE that the use of Gearbox State Displays is DEPRECATED! It will only ever exist in ONE Waiapu vessel...
        [XmlArray( "GearboxStateDisplays" )]
        [XmlArrayItem( "GearboxStateDisplay" )]
        public Collection<PropulsionLineInput> GearboxStateDisplays { get; set; }

        [XmlArray( "StandardControlSets" )]
        [XmlArrayItem( "StandardControlSet" )]
        public Collection<StandardControlSet> StandardControlSets { get; set; }

        [XmlArray( "ThreeAxisControlSets" )]
        [XmlArrayItem( "ThreeAxisControlSet" )]
        public Collection<ThreeAxisControlSet> ThreeAxisControlSets { get; set; }

        [XmlArray( "TargetedControlSets" )]
        [XmlArrayItem( "TargetedControlSet" )]
        public Collection<TargetedControlSet> TargetedControlSets { get; set; }

        [XmlArray( "NavigationControlSets" )]
        [XmlArrayItem( "NavigationControlSet" )]
        public Collection<NavigationControlSet> NavigationControlSets { get; set; }

        [XmlArray( "BoostControlSets" )]
        [XmlArrayItem( "BoostControlSet" )]
        public Collection<BoostControlSet> BoostControlSets { get; set; }

        [XmlArray( "AdvancedControlModeInputsCollection" )]
        [XmlArrayItem( "AdvancedControlModeInputs" )]
        public Collection<AdvancedControlModeInputs> AdvancedControlModeInputsCollection { get; set; }

        [XmlElement( "AssociatedOperatorHMIIsFitted" )]
        public string AssociatedOperatorHMIIsFitted { get; set; }

        [XmlElement( "AssociatedOperatorHMI" )]
        public string AssociatedOperatorHMI{ get; set; }

        [XmlElement( "IsAftFacing" )]
        public string IsAftFacing { get; set; }

        [XmlElement( "FiFiIsAllowed" )]
        public string FiFiIsAllowed { get; set; }


    }
}
