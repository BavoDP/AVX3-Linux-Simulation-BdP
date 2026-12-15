using System;
using System.Xml.Serialization;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class StandardControlSetParameters
    {
        private const bool _Trace = true;

        private static bool _defaultHelmMountingIsInverted;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public StandardControlSetParameters()
        {
            SetDefaultValues();
            this.StandardControlSetIndex = UInt32.MaxValue;
            this.HelmMountingIsInverted = new BooleanDataValue( _defaultHelmMountingIsInverted );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "StandardControlSetIndex" )]
        public UInt32 StandardControlSetIndex { get; set; }

        // PENDING CAP delete - has been migrated to a property
        [XmlElement( "HelmMountingIsInverted" )]
        public BooleanDataValue HelmMountingIsInverted { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.HelmMountingIsInverted.IsBooleanDefault )
            {
                this.HelmMountingIsInverted.AssignDefaultValue( _defaultHelmMountingIsInverted );
            }
        }

        private static void SetDefaultValues( )
        {
            _defaultHelmMountingIsInverted = ParameterDefaults.BooleanPropertyDefault( "HelmMountingIsInverted" );
        }
    }
}