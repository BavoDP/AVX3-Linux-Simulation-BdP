using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class HMIParameters
    {
        private const bool _Trace = true;

        private static LanguageCode _defaultLanguage;
        private static Boolean _defaultIlluminationOffIsAllowed;
        private static Boolean _defaultSoundersAreDisabled;
        private static Boolean _defaultAdjustmentsMenuIsEnabled;
        private static Boolean _defaultRPMDisplayIsEnabled;
        private static Boolean _defaultNightVisionModeIsAllowed;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HMIParameters()
        {
            SetDefaultValues();
            this.Language = new EnumDataValue<LanguageCode>( _defaultLanguage );
            this.IlluminationOffIsAllowed = new BooleanDataValue( _defaultIlluminationOffIsAllowed );
            this.SoundersAreDisabled = new BooleanDataValue( _defaultSoundersAreDisabled );
            this.AdjustmentsMenuIsEnabled = new BooleanDataValue( _defaultAdjustmentsMenuIsEnabled );
            this.RPMDisplayIsEnabled = new BooleanDataValue( _defaultRPMDisplayIsEnabled );
            this.NightVisionModeIsAllowed = new BooleanDataValue( _defaultNightVisionModeIsAllowed );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Language" )]
        public EnumDataValue<LanguageCode> Language { get; set; }

        [XmlElement( "IlluminationOffIsAllowed" )]
        public BooleanDataValue IlluminationOffIsAllowed { get; set; }

        [XmlElement( "SoundersAreDisabled" )]
        public BooleanDataValue SoundersAreDisabled { get; set; }

        // Adjustments Menu Is Enabled
        [XmlElement("AdjustmentsMenuIsEnabled")]
        public BooleanDataValue AdjustmentsMenuIsEnabled { get; set; }

        [XmlElement( "RPMDisplayIsEnabled" )]
        public BooleanDataValue RPMDisplayIsEnabled { get; set; }

        [XmlElement( "NightVisionModeIsAllowed" )]
        public BooleanDataValue NightVisionModeIsAllowed { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.Language.IsEnumDefault )
            {
                this.Language.AssignDefaultValue( _defaultLanguage );
            }

            if ( this.IlluminationOffIsAllowed.IsBooleanDefault )
            {
                this.IlluminationOffIsAllowed.AssignDefaultValue( _defaultIlluminationOffIsAllowed );
            }

            if ( this.SoundersAreDisabled.IsBooleanDefault )
            {
                this.SoundersAreDisabled.AssignDefaultValue( _defaultSoundersAreDisabled );
            }

            if ( this.AdjustmentsMenuIsEnabled.IsBooleanDefault )
            {
                this.AdjustmentsMenuIsEnabled.AssignDefaultValue( _defaultAdjustmentsMenuIsEnabled );
            }

            if ( this.RPMDisplayIsEnabled.IsBooleanDefault )
            {
                this.RPMDisplayIsEnabled.AssignDefaultValue( _defaultRPMDisplayIsEnabled );
            }

            if ( this.NightVisionModeIsAllowed.IsBooleanDefault )
            {
                this.NightVisionModeIsAllowed.AssignDefaultValue( _defaultNightVisionModeIsAllowed );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultLanguage = ParameterDefaults.EnumDefault<LanguageCode>( "DisplayHMI", "Language" );

            _defaultIlluminationOffIsAllowed = ParameterDefaults.BooleanDefault( "VesselControl", "IlluminationOffIsAllowed" );

            _defaultSoundersAreDisabled = ParameterDefaults.BooleanDefault( "Sounder", "SounderIsDisabled" );

            _defaultAdjustmentsMenuIsEnabled = ParameterDefaults.BooleanDefault( "DisplayHMI", "AdjustmentsMenuIsEnabled" );

            _defaultRPMDisplayIsEnabled = ParameterDefaults.BooleanDefault( "DisplayHMI", "RPMDisplayIsEnabled" );

            _defaultNightVisionModeIsAllowed = ParameterDefaults.BooleanDefault( "VesselControl", "NightVisionModeIsAllowed" );
        }
    }
}