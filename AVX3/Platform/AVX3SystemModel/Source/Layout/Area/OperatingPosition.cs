using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Linq;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;

namespace HamJet.Models.SystemModels.AVX3
{
    public class OperatingPosition : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public OperatingPosition()
        {
            this.Index = UInt32.MaxValue;
            this.IsAftFacing = new BooleanDataValue( false );
            this.FiFiIsAllowed = new BooleanDataValue( false );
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
            this.AssociatedOperatorHMIIsFitted = new BooleanDataValue( false );
            this.AssociatedOperatorHMI = new AssociatedOperatorHMI();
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
        public BooleanDataValue AssociatedOperatorHMIIsFitted { get; set; }

        [XmlElement( "AssociatedOperatorHMI" )]
        public AssociatedOperatorHMI AssociatedOperatorHMI{ get; set; }

        [XmlIgnore()]
        public OperatingPositionParameters Parameters { get; set; }

        [XmlIgnore()]
        public ControlStation ParentControlStation { get; set; }

        [XmlElement( "IsAftFacing" )]
        public BooleanDataValue IsAftFacing { get; set; }

        [XmlElement( "FiFiIsAllowed" )]
        public BooleanDataValue FiFiIsAllowed { get; set; }

        [XmlIgnore]
        public bool IsEmpty => !this.OperatorHMIs.Any() &&
                               !this.GearboxInputs.Any() &&
                               !this.StandardControlSets.Any() &&
                               !this.ThreeAxisControlSets.Any() &&
                               !this.TargetedControlSets.Any() &&
                               !this.NavigationControlSets.Any() &&
                               !this.BoostControlSets.Any() &&
                               !this.AdvancedControlModeInputsCollection.Any();

        [XmlIgnore]
        public bool HasPhysicalControlSet => this.StandardControlSets.Any( controlSet => controlSet.Form.Value != ControlSetForm.External ) ||
                                             this.ThreeAxisControlSets.Any( controlSet => controlSet.Form.Value != ControlSetForm.External );

        [XmlIgnore]
        public bool HasPhysicalStandardControlSet => this.StandardControlSets.Any( controlSet => controlSet.Form.Value != ControlSetForm.External );

        [XmlIgnore]
        public bool HasExternalControlSet => ( this.TargetedControlSets.Count > 0 ) ||
                                             ( this.NavigationControlSets.Count > 0 ) ||
                                             this.StandardControlSets.Any( controlSet => controlSet.Form.Value == ControlSetForm.External ) ||
                                             this.ThreeAxisControlSets.Any( controlSet => controlSet.Form.Value == ControlSetForm.External );

        [XmlIgnore]
        public bool HasPhysicalGearboxInputs => ( this.GearboxInputs.Count > 0 ) &&
                                                this.GearboxInputs.Any( input => !input.ProviderReference.Key.Contains( "XCIU" ) );

        [XmlIgnore]
        public virtual IEnumerable<UnitReference> ProviderReferences
        {
            get => this.ControlSetProviderReferences.CollateReferences( this.AssociatedOperatorHMI )
                                                    .CollateReferences( this.OperatorHMIs )
                                                    .CollateReferences( this.GearboxInputs )
                                                    // NOTE that the use of Gearbox State Displays is DEPRECATED! It will only ever exist in ONE Waiapu vessel...
                                                    .CollateReferences( this.GearboxStateDisplays )
                                                    .CollateReferences( this.AdvancedControlModeInputsCollection );
        }

        [XmlIgnore]
        public virtual IEnumerable<UnitReference> ControlSetProviderReferences
        {
            get => Enumerable.Empty<UnitReference>().CollateReferences( this.StandardControlSets )
                                                    .CollateReferences( this.ThreeAxisControlSets )
                                                    .CollateReferences( this.TargetedControlSets )
                                                    .CollateReferences( this.NavigationControlSets )
                                                    .CollateReferences( this.BoostControlSets );
        }

        [XmlIgnore]
        public string LayoutLocation => SystemLayout.GenerateLayoutLocation( this.ParentControlStation.ParentArea.Index, this.ParentControlStation.Index, this.Index );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddGearboxInputs( PropulsionLineConfiguration propulsionLineConfiguration, Unit designedUnit )
        {
            // Assign the gearbox inputs assuming a non Aft Facing configuration
            switch ( propulsionLineConfiguration )
            {
                case PropulsionLineConfiguration.Single:
                {
                    this.AddGearboxInput( designedUnit, 0, PropulsionLineLocation.Centre );
                    break;
                }

                case PropulsionLineConfiguration.Twin:
                {
                    this.AddGearboxInput( designedUnit, 0, PropulsionLineLocation.PortOuter );
                    this.AddGearboxInput( designedUnit, 1, PropulsionLineLocation.StarboardOuter );
                    break;
                }

                case PropulsionLineConfiguration.Triple:
                {
                    this.AddGearboxInput( designedUnit, 0, PropulsionLineLocation.PortOuter );
                    this.AddGearboxInput( designedUnit, 1, PropulsionLineLocation.Centre );
                    this.AddGearboxInput( designedUnit, 2, PropulsionLineLocation.StarboardOuter );
                    break;
                }

                case PropulsionLineConfiguration.Quad:
                {
                    this.AddGearboxInput( designedUnit, 0, PropulsionLineLocation.PortOuter );
                    this.AddGearboxInput( designedUnit, 1, PropulsionLineLocation.PortInner );
                    this.AddGearboxInput( designedUnit, 2, PropulsionLineLocation.StarboardInner );
                    this.AddGearboxInput( designedUnit, 3, PropulsionLineLocation.StarboardOuter );
                    break;
                }

                case PropulsionLineConfiguration.Quin:
                {
                    this.AddGearboxInput( designedUnit, 0, PropulsionLineLocation.PortOuter );
                    this.AddGearboxInput( designedUnit, 1, PropulsionLineLocation.PortInner );
                    this.AddGearboxInput( designedUnit, 2, PropulsionLineLocation.Centre );
                    this.AddGearboxInput( designedUnit, 3, PropulsionLineLocation.StarboardInner );
                    this.AddGearboxInput( designedUnit, 4, PropulsionLineLocation.StarboardOuter );
                    break;
                }

                case PropulsionLineConfiguration.Sextet:
                {
                    // PENDING: Will require 2 Designed Units for Gearbox Control or some other solution.
                    break;
                }

                default:
                {
                    break;
                }
            }

            // Invert if Aft Facing
            if ( this.IsAftFacing.Value )
            {
                this.InvertGearboxInputs();
            }
        }

        public void InvertGearboxInputs()
        {
            // Only Invert the gearbox inputs that NOT provided by XCIUs
            var invertableGearboxInputs = this.GearboxInputs.Where( i => !i.ProviderReference.Key.Contains( "XCIU" ) );

            // Invert the gearbox inputs by reversing the provider instances
            var newInstances = invertableGearboxInputs.Select( input => input.ProviderInstance ).Reverse();
            foreach ( var pair in invertableGearboxInputs.Zip( newInstances, ( gearboxInput, newInstance ) => new { gearboxInput, newInstance } ) )
            {
                pair.gearboxInput.ProviderInstance = pair.newInstance;
            }
        }


        public void SwapInputTargets()
        {
            // Swap the input targets for all standard control sets inputs
            foreach ( var controlSet in this.StandardControlSets )
            {
                controlSet.SwapInputTargets();
            }
        }

        public void UpdateOperatingPositionReferenceKey( Unit designedUnit, int templateReferenceNumber )
        {
            if ( designedUnit != null )
            {
                string referenceKey = Reference.FormatKey( designedUnit.GetType(), templateReferenceNumber );

                foreach ( OperatorHMI operatorHMI in this.OperatorHMIs )
                {
                    if ( operatorHMI.ProviderReference.Key == referenceKey )
                    {
                        operatorHMI.ProviderReference = new UnitReference( designedUnit );
                    }
                }

                foreach ( StandardControlSet standardControlSet in this.StandardControlSets )
                {
                    standardControlSet.UpdateStandardControlSetReferenceKey( designedUnit, templateReferenceNumber );
                }

                foreach ( ThreeAxisControlSet threeAxisControlSet in this.ThreeAxisControlSets )
                {
                    if ( threeAxisControlSet.ProviderReference.Key == referenceKey )
                    {
                        threeAxisControlSet.ProviderReference = new UnitReference( designedUnit );
                    }

                    if ( threeAxisControlSet.GainInputsAreFitted.Value == true )
                    {
                        if ( threeAxisControlSet.GainInputs.ProviderReference.Key == referenceKey )
                        {
                            threeAxisControlSet.GainInputs.ProviderReference = new UnitReference( designedUnit );
                        }
                    }

                    if ( threeAxisControlSet.ThrustHoldModeInputIsFitted.Value == true )
                    {
                        if ( threeAxisControlSet.ThrustHoldModeInput.ProviderReference.Key == referenceKey )
                        {
                            threeAxisControlSet.ThrustHoldModeInput.ProviderReference = new UnitReference( designedUnit );
                        }
                    }
                }

                foreach ( TargetedControlSet targetedControlSet in this.TargetedControlSets )
                {
                    targetedControlSet.UpdateTargetedControlSetReferenceKey( designedUnit, templateReferenceNumber );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void AddGearboxInput( Unit designedUnit, uint instance, PropulsionLineLocation location )
        {
            var gearboxInput = new PropulsionLineInput();
            gearboxInput.Type = FunctionType.Input;
            gearboxInput.ProviderReference = new UnitReference( designedUnit );
            gearboxInput.ProviderInstance = instance;
            gearboxInput.PropulsionLine = location;

            this.GearboxInputs.Add( gearboxInput );
        }

    }
}
