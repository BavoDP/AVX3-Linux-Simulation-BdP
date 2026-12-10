using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;

using HamJet.Types.HJTypes;
using HamJet.Models.Support.Vessels;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class StandardControlSet : RemoteControlSet
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public StandardControlSet()
        {
            this.Helm = new Helm();
            this.ThrottleInputs = new Collection<TargetedInput>();
            this.ReverseInputs = new Collection<TargetedInput>();
            this.CombinedInputs = new Collection<TargetedInput>();
            this.IsJETsenseControlPoint = new BooleanDataValue( false );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Helm" )]
        public Helm Helm { get; set; }

        [XmlArray( "ThrottleInputs" )]
        [XmlArrayItem( "ThrottleInput" )]
        public Collection<TargetedInput> ThrottleInputs { get; }

        [XmlArray( "ReverseInputs" )]
        [XmlArrayItem( "ReverseInput" )]
        public Collection<TargetedInput> ReverseInputs { get; }

        [XmlArray( "CombinedInputs" )]
        [XmlArrayItem( "CombinedInput" )]
        public Collection<TargetedInput> CombinedInputs { get; }

        [XmlElement( "IsJETsenseControlPoint" )]
        public BooleanDataValue IsJETsenseControlPoint { get; set; }

        [XmlIgnore()]
        public IEnumerable<TargetedInput> MixedInputs => this.ReverseInputs.Intersect(this.ThrottleInputs,
                                                                                new TargetedInputsReferencesEqual());
        [XmlIgnore()]
        public LeverType LeverType
        {
            get
            {
                if ( this.CombinedInputs.Any() )
                {
                    return LeverType.Combined;
                }
                else if ( this.MixedInputs.Any() )
                {
                    return LeverType.Mixed;
                }
                else
                {
                    return LeverType.Separate;
                }
            }
        }

        [XmlIgnore()]
        public StandardControlSetParameters Parameters { get; set; }

        [XmlIgnore()]
        public string LayoutLocation => SystemLayout.GenerateLayoutLocationStandard( this.ParentOperatingPosition.ParentControlStation.ParentArea.Index,
                                                                                     this.ParentOperatingPosition.ParentControlStation.Index,
                                                                                     this.ParentOperatingPosition.Index,
                                                                                     this.Index );

        public override IEnumerable<UnitReference> ProviderReferences => base.ProviderReferences.CollateReferences( this.Helm )
                                                                                                .CollateReferences( this.ThrottleInputs )
                                                                                                .CollateReferences( this.ReverseInputs )
                                                                                                .CollateReferences( this.CombinedInputs );

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateStandardControlSetReferenceKey( Unit designedUnit, int templateReferenceNumber )
        {
            if ( designedUnit != null )
            {
                string referenceKey = Reference.FormatKey( designedUnit.GetType(), templateReferenceNumber );

                if ( this.Helm.ProviderReference.Key == referenceKey )
                {
                    this.Helm.ProviderReference = new UnitReference( designedUnit );
                }

                foreach ( TargetedInput throttleInput in this.ThrottleInputs )
                {
                    if ( throttleInput.ProviderReference.Key == referenceKey )
                    {
                        throttleInput.ProviderReference = new UnitReference( designedUnit );
                    }
                }

                foreach ( TargetedInput reverseInput in this.ReverseInputs )
                {
                    if ( reverseInput.ProviderReference.Key == referenceKey )
                    {
                        reverseInput.ProviderReference = new UnitReference( designedUnit );
                    }
                }

                foreach ( TargetedInput combinedInput in this.CombinedInputs )
                {
                    if ( combinedInput.ProviderReference.Key == referenceKey )
                    {
                        combinedInput.ProviderReference = new UnitReference( designedUnit );
                    }
                }
            }
        }

        public void SwapMixedInputOrientation()
        {
            if ( this.MixedInputs.Any() )
            {
                foreach ( var input in this.ThrottleInputs.Concat( this.ReverseInputs ) )
                {
                    if ( input.ProviderInstance == 0 )
                    {
                        input.ProviderInstance = 1;
                    }
                    else if ( input.ProviderInstance == 1 )
                    {
                        input.ProviderInstance = 0;
                    }
                }
            }
        }

        public void SwapInputTargets()
        {
            foreach ( var input in this.CombinedInputs.Concat( this.ReverseInputs ).Concat( this.ThrottleInputs ) )
            {
                if ( input.Target.Value == InputTarget.Port )
                {
                    input.Target.Value = InputTarget.Starboard;
                }
                else if ( input.Target.Value == InputTarget.Starboard )
                {
                    input.Target.Value = InputTarget.Port;
                }
            }
        }
    }
}
