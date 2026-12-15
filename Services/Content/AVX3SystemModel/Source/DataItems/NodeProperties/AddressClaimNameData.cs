using System;
using System.Xml.Serialization;

using HamJet.Types.ISO11783Types;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AddressClaimNameData : PGNBasedDataItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AddressClaimNameData()
            : base()
        {
            this.InitialiseProperties();
        }

        public AddressClaimNameData( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.ManufacturerCode = new EnumDataValue<HamJet.Types.ISO11783Types.ManufacturerCode>();
            this.IdentityNumber = new NumericDataValue<IdentityNumber, IdentityNumber.Values>();
            this.ECUInstance = new NumericDataValue<ECUInstance, ECUInstance.Values>();
            this.FunctionInstance = new NumericDataValue<FunctionInstance, FunctionInstance.Values>();
            this.Function = new EnumDataValue<HamJet.Types.ISO11783Types.Function>();
            this.DeviceClass = new EnumDataValue<HamJet.Types.ISO11783Types.DeviceClass>();
            this.DeviceClassInstance = new NumericDataValue<DeviceClassInstance, DeviceClassInstance.Values>();
            this.IndustryGroup = new EnumDataValue<HamJet.Types.ISO11783Types.IndustryGroup>();
            this.ArbitraryAddressCapable = new BooleanDataValue();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ManufacturerCode" )]
        public EnumDataValue<ManufacturerCode> ManufacturerCode { get; set; }

        [XmlElement( "IdentityNumber" )]
        public NumericDataValue<IdentityNumber, IdentityNumber.Values> IdentityNumber { get; set; }

        [XmlElement( "ECUInstance" )]
        public NumericDataValue<ECUInstance, ECUInstance.Values> ECUInstance { get; set; }

        [XmlElement( "FunctionInstance" )]
        public NumericDataValue<FunctionInstance, FunctionInstance.Values> FunctionInstance { get; set; }

        [XmlElement( "Function" )]
        public EnumDataValue<Function> Function { get; set; }

        [XmlElement( "DeviceClass" )]
        public EnumDataValue<DeviceClass> DeviceClass { get; set; }

        [XmlElement( "DeviceClassInstance" )]
        public NumericDataValue<DeviceClassInstance, DeviceClassInstance.Values> DeviceClassInstance { get; set; }

        [XmlElement( "IndustryGroup" )]
        public EnumDataValue<IndustryGroup> IndustryGroup { get; set; }

        [XmlElement( "ArbitraryAddressCapable" )]
        public BooleanDataValue ArbitraryAddressCapable { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when AddressClaimed PG arrives tagged with these readings
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var addressClaimedNameData = parameterGroup as HamJet.Protocols.ISO11783Protocol.AddressClaimed;

            if ( addressClaimedNameData != null )
            {
                this.ManufacturerCode.AssignRetrievedValue( addressClaimedNameData.ManufacturerCode );
                this.IdentityNumber.AssignRetrievedValue( addressClaimedNameData.IdentityNumber );
                this.ECUInstance.AssignRetrievedValue( addressClaimedNameData.ECUInstance );
                this.FunctionInstance.AssignRetrievedValue( addressClaimedNameData.FunctionInstance );
                this.Function.AssignRetrievedValue( addressClaimedNameData.Function );
                this.DeviceClass.AssignRetrievedValue( addressClaimedNameData.DeviceClass );
                this.DeviceClassInstance.AssignRetrievedValue( addressClaimedNameData.DeviceClassInstance );
                this.IndustryGroup.AssignRetrievedValue( addressClaimedNameData.IndustryGroup );
                this.ArbitraryAddressCapable.AssignRetrievedValue( addressClaimedNameData.ArbitraryAddressCapable );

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
