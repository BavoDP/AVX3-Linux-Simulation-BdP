using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ThreeAxisControlSwayMeasurements : PGNBasedDataItem
    {
        private const AngleDegrees.Values _DefaultSwayHeadingCompensation = AngleDegrees.Values.Error;
        private const PercentageShort.Values _DefaultSwaySurgeCompensation = PercentageShort.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ThreeAxisControlSwayMeasurements()
            : base()
        {
            this.InitialiseProperties();
        }

        public ThreeAxisControlSwayMeasurements( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.SwayHeadingCompensation = new NumericDataValue<AngleDegrees, AngleDegrees.Values>( _DefaultSwayHeadingCompensation );
            this.SwaySurgeCompensation = new NumericDataValue<PercentageShort, PercentageShort.Values>( _DefaultSwaySurgeCompensation );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "SwayHeadingCompensation" )]
        public NumericDataValue<AngleDegrees, AngleDegrees.Values> SwayHeadingCompensation { get; set; }

        [XmlElement( "SwaySurgeCompensation" )]
        public NumericDataValue<PercentageShort, PercentageShort.Values> SwaySurgeCompensation { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when ThreeAxisControlSwayMeasurements PG arrives tagged with this object
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.ThreeAxisControlSwayMeasurements swayMeasurements )
            {
                this.SwayHeadingCompensation.AssignRetrievedValue( swayMeasurements.SwayHeadingCompensation );
                this.SwaySurgeCompensation.AssignRetrievedValue( swayMeasurements.SwaySurgeCompensation );

                if ( base.Parent is DiscoveredNode node )
                {
                    node.OnPGNRetrieved( base.PGN );
                }

                return true;
            }
            else
            {
                return false;
            }
        }

    }
}
