using System;
using System.Text;
using System.Xml.Serialization;

using HamJet.RTE.Collections;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Protocols.BaseProtocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public class GPSCharacteristicsMeasurements : PGNBasedDataItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GPSCharacteristicsMeasurements()
            : base()
        {
            this.InitialiseProperties();
        }

        public GPSCharacteristicsMeasurements( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.PGN = (UInt32)HamJet.Protocols.AVX3Protocol.PGNumber.PGNGPSCharacteristics;
            this.SoftwareVersion = new TextDataValue("Unknown");
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Software Version" )]
        public TextDataValue SoftwareVersion { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when GPSCharacteristics PDU arrives
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var gpsCharacteristics = parameterGroup as HamJet.Protocols.AVX3Protocol.GPSCharacteristics;

            if ( gpsCharacteristics != null )
            {
                this.SoftwareVersion.AssignRetrievedValue( gpsCharacteristics.SoftwareVersion );
                return true;
            }
            else
            {
                return false;
            }
        }
    }
}
