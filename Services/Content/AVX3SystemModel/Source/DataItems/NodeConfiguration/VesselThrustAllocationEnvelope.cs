using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselThrustAllocationEnvelope : PGNBasedDataItem
    {
        private const ThrustTremendouslyHighLonger.Values _DefaultAxisThrust = ThrustTremendouslyHighLonger.Values.Error;
        private const TorqueTremendouslyHighLonger.Values _DefaultAxisTorque = TorqueTremendouslyHighLonger.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VesselThrustAllocationEnvelope() : base()
        {
            this.InitialiseProperties();
        }

        public VesselThrustAllocationEnvelope( DiscoveredNode parent, bool swayAllocationIsRelevant ) :
            base( parent, (uint)HamJet.Protocols.AVX3Protocol.PGNumber.PGNVesselThrustAllocationEnvelope )
        {
            this.InitialiseProperties();
            this.SwayAllocationMethodIsRelevant = swayAllocationIsRelevant;
        }

        private void InitialiseProperties()
        {
            this.ControlAllocationMethod = ControlAllocationMethod.Invalid;
            this.SwayAllocationMethod = SwayAllocationMethod.Invalid;
            this.MaximumSurge = new NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values>( _DefaultAxisThrust );
            this.MaximumSurgeAhead = new NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values>( _DefaultAxisThrust );
            this.MaximumSurgeAstern = new NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values>( _DefaultAxisThrust );
            this.MaximumSway = new NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values>( _DefaultAxisThrust );
            this.MaximumYaw = new NumericDataValue<TorqueTremendouslyHighLonger, TorqueTremendouslyHighLonger.Values>( _DefaultAxisTorque );

            this.SwayAllocationMethodIsRelevant = false;
        }

        private static ThrustTremendouslyHighLonger ValueWithFallback( ThrustTremendouslyHighLonger extendedValue, ThrustLong deprecatedValue )
        {
            if ( ThrustTremendouslyHighLonger.IsInRange( extendedValue ) )
            {
                return extendedValue;
            }
            else
            {
                return Convert.ToThrustTremendouslyHighLonger( deprecatedValue );
            }
        }

        private static TorqueTremendouslyHighLonger ValueWithFallback( TorqueTremendouslyHighLonger extendedValue, ThrustLong deprecatedValue )
        {
            if ( TorqueTremendouslyHighLonger.IsInRange( extendedValue ) )
            {
                return extendedValue;
            }
            else
            {
                return Convert.ToTorqueTremendouslyHighLonger( deprecatedValue );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ControlAllocationMethod" )]
        public ControlAllocationMethod ControlAllocationMethod { get; set; }

        [XmlElement( "SwayAllocationMethod" )]
        public SwayAllocationMethod SwayAllocationMethod { get; set; }

        [XmlElement( "MaximumSurge" )]
        public NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values> MaximumSurge { get; set; }

        [XmlElement( "MaximumSurgeAhead" )]
        public NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values> MaximumSurgeAhead { get; set; }

        [XmlElement( "MaximumSurgeAstern" )]
        public NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values> MaximumSurgeAstern { get; set; }

        [XmlElement( "MaximumSway" )]
        public NumericDataValue<ThrustTremendouslyHighLonger, ThrustTremendouslyHighLonger.Values> MaximumSway { get; set; }

        [XmlElement( "MaximumYaw" )]
        public NumericDataValue<TorqueTremendouslyHighLonger, TorqueTremendouslyHighLonger.Values> MaximumYaw { get; set; }

        [XmlIgnore]
        public bool SwayAllocationMethodIsRelevant { get; set; }

        [XmlIgnore()]
        public bool IsInRange => this.MaximumSurgeAhead.IsInRange &&
                                 this.MaximumSurgeAstern.IsInRange &&
                                 this.MaximumSway.IsInRange &&
                                 this.MaximumYaw.IsInRange;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.AVX3Protocol.VesselThrustAllocationEnvelope vesselThrustEnvelope )
            {
                this.ControlAllocationMethod = vesselThrustEnvelope.ControlAllocationMethod;

                if ( this.SwayAllocationMethodIsRelevant )
                {
                    this.SwayAllocationMethod = vesselThrustEnvelope.SwayAllocationMethod;
                }

                this.MaximumSurgeAhead.AssignRetrievedValue( ValueWithFallback( vesselThrustEnvelope.SurgeAheadMax, vesselThrustEnvelope.DEPRECATEDSurgeAheadMax ) );
                this.MaximumSurgeAstern.AssignRetrievedValue( ValueWithFallback( vesselThrustEnvelope.SurgeAsternMax, vesselThrustEnvelope.DEPRECATEDSurgeAsternMax ) );
                this.MaximumSway.AssignRetrievedValue( ValueWithFallback( vesselThrustEnvelope.SwayMax, vesselThrustEnvelope.DEPRECATEDSwayMax ) );
                this.MaximumYaw.AssignRetrievedValue( ValueWithFallback( vesselThrustEnvelope.YawMax, vesselThrustEnvelope.DEPRECATEDYawMax ) );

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