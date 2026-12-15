using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System;


namespace HamJet.Models.Support.Vessels
{
    public class ControlSystemDescription
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ControlSystemDescription()
        {
            // Target Package Version
            this.TargetPackageVersion = new TextDataValue( "18.0" );

            // Unit/Cable-dependent Features
            this.DynamicPositioningInput = new EnumDataValue<DPICount>( DPICount.None );
            this.IntegratedBridgeSystem = new EnumDataValue<IBSType>( IBSType.None );
            this.LocalControlIsFitted = new BooleanDataValue( true );
            this.JetAnchorIsFitted = new BooleanDataValue( false );
            this.JetLinkIsFitted = new BooleanDataValue( false );
            this.VoyageDataRecorderInterfaceIsFitted = new BooleanDataValue( false );

            // Software-only Features
            this.BackupGearboxInputsAreShared = new BooleanDataValue( false );
            this.HeadingAndSpeedIsFitted = new BooleanDataValue( false ) ;

            // Global Options
            this.UseCombinedControl = new BooleanDataValue( false );
            this.LeverType = new EnumDataValue<LeverType>( Vessels.LeverType.Combined );

            // Descriptions
            this.AutopilotDescription = new AutopilotDescription();
            this.AHReferenceDescriptions = new Collection<AHReferenceDescription>();

            this.LayoutIsNonStandard = new BooleanDataValue();
            this.NonStandardLayoutRequests = new TextDataValue();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public ControlSystemDescription( ControlSystemDescription source, bool? isOwnedByPLSRepo = null )
        {
            // Target Package Version
            this.TargetPackageVersion = new TextDataValue( source.TargetPackageVersion, isOwnedByPLSRepo );

            // Unit/Cable-dependent Features
            this.DynamicPositioningInput = new EnumDataValue<DPICount>( source.DynamicPositioningInput, isOwnedByPLSRepo );
            this.IntegratedBridgeSystem = new EnumDataValue<IBSType>( source.IntegratedBridgeSystem, isOwnedByPLSRepo );
            this.JetAnchorIsFitted = new BooleanDataValue( source.JetAnchorIsFitted, isOwnedByPLSRepo );
            this.JetLinkIsFitted = new BooleanDataValue( source.JetLinkIsFitted, isOwnedByPLSRepo );
            this.LocalControlIsFitted = new BooleanDataValue( source.LocalControlIsFitted, isOwnedByPLSRepo );
            this.VoyageDataRecorderInterfaceIsFitted = new BooleanDataValue( source.VoyageDataRecorderInterfaceIsFitted, isOwnedByPLSRepo );

            // Software-Only Features
            this.BackupGearboxInputsAreShared = new BooleanDataValue( source.BackupGearboxInputsAreShared, isOwnedByPLSRepo );
            this.HeadingAndSpeedIsFitted = new BooleanDataValue( source.HeadingAndSpeedIsFitted, isOwnedByPLSRepo );

            // Global Options
            this.UseCombinedControl = new BooleanDataValue( source.UseCombinedControl, isOwnedByPLSRepo );
            this.LeverType = new EnumDataValue<LeverType>( source.LeverType, isOwnedByPLSRepo );

            // Descriptions
            this.AutopilotDescription = new AutopilotDescription( source.AutopilotDescription, isOwnedByPLSRepo );
            this.AHReferenceDescriptions = new Collection<AHReferenceDescription>();
            foreach ( AHReferenceDescription description in source.AHReferenceDescriptions )
            {
                this.AHReferenceDescriptions.Add( new AHReferenceDescription( description, isOwnedByPLSRepo ) );
            }

            this.LayoutIsNonStandard = new BooleanDataValue( source.LayoutIsNonStandard, isOwnedByPLSRepo );
            this.NonStandardLayoutRequests = new TextDataValue( source.NonStandardLayoutRequests, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Target Package Version
        [XmlElement( "TargetPackageVersion" )]
        public TextDataValue TargetPackageVersion { get; set; }

        [XmlIgnore]
        public decimal NumericTargetPackageVersion => decimal.TryParse( this.TargetPackageVersion.Value, out decimal targetPackageVersion ) ? targetPackageVersion : 0m;

        // Unit/Cable-dependent Features

        // AutopilotIsEnabled - Part of SystemLayout in LayoutMap

        [XmlElement( "DynamicPositioningInput" )]
        public EnumDataValue<DPICount> DynamicPositioningInput { get; set; }

        [XmlElement( "IntegratedBridgeSystem" )]
        public EnumDataValue<IBSType> IntegratedBridgeSystem { get; set; }

        [XmlElement( "JetAnchorIsFitted" )]
        public BooleanDataValue JetAnchorIsFitted { get; set; }

        [XmlElement( "JetLinkIsFitted" )]
        public BooleanDataValue JetLinkIsFitted { get; set; }

        [XmlElement( "HeadingAndSpeedIsFitted" )]
        public BooleanDataValue HeadingAndSpeedIsFitted { get; set; }

        [XmlElement( "LocalControlIsFitted" )]
        public BooleanDataValue LocalControlIsFitted { get; set; }

        [XmlElement( "VoyageDataRecorderInterfaceIsFitted" )]
        public BooleanDataValue VoyageDataRecorderInterfaceIsFitted { get; set; }

        // Software-Only Features

        // AdjustmentMenuIsEnabled - Part of HMIParameters in Parameters (not chargeable)

        [XmlElement( "BackupGearboxInputsAreShared" )]
        public BooleanDataValue BackupGearboxInputsAreShared { get; set; }

        // LockingIsEnabled - Part of SystemLayout in LayoutMap (not chargeable)

        // Global Options
        [XmlElement( "UseCombinedControl" )]
        public BooleanDataValue UseCombinedControl { get; set; }

        [XmlElement( "LeverType" )]
        public EnumDataValue<LeverType> LeverType { get; set; }

        // Descriptions
        [XmlElement( "AutopilotDescription" )]
        public AutopilotDescription AutopilotDescription { get; set; }

        [XmlArray( "AHReferenceDescriptions" )]
        [XmlArrayItem( "AHReferenceDescription" )]
        public Collection<AHReferenceDescription> AHReferenceDescriptions { get; set; }

        [XmlElement( "LayoutIsNonStandard" )]
        public BooleanDataValue LayoutIsNonStandard { get; set; }

        [XmlElement( "NonStandardLayoutRequests" )]
        public TextDataValue NonStandardLayoutRequests { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.TargetPackageVersion.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.DynamicPositioningInput.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.IntegratedBridgeSystem.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.JetAnchorIsFitted.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.JetLinkIsFitted.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.LocalControlIsFitted.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.VoyageDataRecorderInterfaceIsFitted.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.BackupGearboxInputsAreShared.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.UseCombinedControl.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.LeverType.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.AutopilotDescription.SetOwnership( isOwnedByPLSRepo );
            foreach ( var description in this.AHReferenceDescriptions )
            {
                description.SetOwnership( isOwnedByPLSRepo );
            }
            this.LayoutIsNonStandard.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.NonStandardLayoutRequests.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}