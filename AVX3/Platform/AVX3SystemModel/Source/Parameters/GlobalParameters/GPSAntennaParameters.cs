using System;
using System.Xml.Serialization;
using System.Collections.Generic;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class GPSAntennaParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GPSAntennaParameters()
        {
            this.GPSInterfaceIndex = UInt32.MaxValue;
            this.GPSAntennaType = new EnumDataValue<GPSType>( HamJet.Types.HJTypes.GPSType.VectorV200 );
            this.GPSAntennaLocationParameters = new GPSAntennaLocationParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "GPSInterfaceIndex" )]
        public UInt32 GPSInterfaceIndex { get; set; }

        [XmlElement( "GPSAntennaType" )]
        public EnumDataValue<GPSType> GPSAntennaType { get; set; }

        [XmlElement( "GPSAntennaLocationParameters" )]
        public GPSAntennaLocationParameters GPSAntennaLocationParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            this.GPSAntennaLocationParameters.UpdateDefaultedParameters();
        }

        public List<SystemParameterPair> PairWith( GPSAntennaParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.AddRange( this.GPSAntennaLocationParameters.PairWith( parameters.GPSAntennaLocationParameters ) );

            parameterPairs.Add( new SystemParameterPair( "GPS Antenna Type", this.GPSAntennaType, parameters.GPSAntennaType ) );

            return parameterPairs;
        }
    }
}

