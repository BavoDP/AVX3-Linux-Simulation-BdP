using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class UnitSystemContext : PGNBasedDataItem
    {
        private const Velocity.Values _DefaultSwayVelocity = Velocity.Values.Error;
        private const AngularVelocity.Values _DefaultYawVelocity = AngularVelocity.Values.Error;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public UnitSystemContext()
            : base()
        {
            this.InitialiseProperties();
        }

        public UnitSystemContext( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.SystemContext = new EnumDataValue<AVX3Types.SystemContext>( AVX3Types.SystemContext.Error );
            this.PropulsionLineLocation = new EnumDataValue<HJTypes.PropulsionLineLocation>( HJTypes.PropulsionLineLocation.Unknown );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public EnumDataValue<HJTypes.PropulsionLineLocation> PropulsionLineLocation { get; set; }

        public EnumDataValue<AVX3Types.SystemContext> SystemContext { get; set; }

        public int TimeStamp { get; set; } = 0;


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when UnitContext PG arrives tagged with this object
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var unitContext = parameterGroup as HamJet.Protocols.AVX3Protocol.UnitContext;

            if ( unitContext != null )
            {
                this.TimeStamp = (int)parameterGroup.TimeStamp;

                this.SystemContext.AssignRetrievedValue( unitContext.SystemContext );

                var propulsionLineLocation = SystemContextToPropulsionLineLocationConverter.Convert( unitContext.SystemContext );
                this.PropulsionLineLocation.AssignRetrievedValue( propulsionLineLocation );

                var node = base.Parent as DiscoveredNode;

                if ( node != null )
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
