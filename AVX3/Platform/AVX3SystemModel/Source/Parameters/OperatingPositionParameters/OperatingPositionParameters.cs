using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Models.Support;
using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class OperatingPositionParameters
    {
        private const bool _Trace = true;

        private static LeverOrdering _defaultLeverLayout;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public OperatingPositionParameters()
        {
            SetDefaultValues();
            this.AreaIndex = UInt32.MaxValue;
            this.ControlStationIndex = UInt32.MaxValue;
            this.OperatingPositionIndex = UInt32.MaxValue;
            this.LeverLayout = new EnumDataValue<LeverOrdering>( _defaultLeverLayout );
            this.SounderParameters = new SounderParameters();
            this.StandardControlSetParametersCollection = new Collection<StandardControlSetParameters>();
            this.AnalogOutputParameters = new AnalogOutputParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "AreaIndex" )]
        public UInt32 AreaIndex { get; set; }

        [XmlElement( "ControlStationIndex" )]
        public UInt32 ControlStationIndex { get; set; }

        [XmlElement( "OperatingPositionIndex" )]
        public UInt32 OperatingPositionIndex { get; set; }

        // PENDING CAP delete - has been migrated to a property
        [XmlElement( "LeverLayout" )]
        public EnumDataValue<LeverOrdering> LeverLayout { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "SounderParameters" )]
        public SounderParameters SounderParameters { get; set; }

        [XmlArray( "StandardControlSetParametersCollection" )]
        [XmlArrayItem( "StandardControlSetParameters" )]
        public Collection<StandardControlSetParameters> StandardControlSetParametersCollection { get; set; }

        // PENDING CAP delete - now a PG parameter
        [XmlElement( "AnalogOutputParameters" )]
        public AnalogOutputParameters AnalogOutputParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.LeverLayout.IsEnumDefault )
            {
                this.LeverLayout.AssignDefaultValue( _defaultLeverLayout );
            }

            this.SounderParameters.UpdateDefaultedParameters();

            foreach ( StandardControlSetParameters standardControlSetParameters in this.StandardControlSetParametersCollection )
            {
                standardControlSetParameters.UpdateDefaultedParameters();
            }

            this.AnalogOutputParameters.UpdateDefaultedParameters();
        }

        private static void SetDefaultValues( )
        {
            _defaultLeverLayout = ParameterDefaults.EnumPropertyDefault<LeverOrdering>( "LeverLayout" );
        }
    }
}