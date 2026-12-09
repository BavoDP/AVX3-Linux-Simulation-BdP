using HamJet.Types.HJTypes;
using System;
using System.Net;
using System.Xml.Serialization;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.Support
{
    public class IPv4AddressDataValue : BaseDataValue
    {
        private HJTypes.IPv4Address _value;
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public IPv4AddressDataValue()
            : base()
        {
        }

        public IPv4AddressDataValue( HJTypes.IPv4Address initialValue )
        {
            _value = initialValue;
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public IPv4AddressDataValue( IPv4AddressDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.Value = source.Value;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "Value" )]
        public string SerialisedValue
        {
            get => this.ToString();

            set => this.AssignSerialisedValue( value );
        }

        [XmlIgnore()]
        public HJTypes.IPv4Address Value
        {
            get => _value;

            set
            {
                if (!_value.Equals(value))
                {
                    AssignValue( value );
                    this.IsDefault = false;
                }

            }
        }

        [XmlIgnore()]
        public bool IsIPv4AddressDefault => this.IsDefault &&
                                            this.Value.Address0 == 0 && this.Value.Address1 == 0 &&
                                            this.Value.Address2 == 0 && this.Value.Address3 == 0;


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AssignSerialisedValue( string serialisedValue )
        {
            IPAddress ipAddress = null;
            IPAddress.TryParse( serialisedValue, out ipAddress );

            if ( ipAddress != null )
            {
                byte[] ipAddressBytes = ipAddress.GetAddressBytes();
                IPv4Address ipTemp = new IPv4Address
                {
                    Address0 = ipAddressBytes[0],
                    Address1 = ipAddressBytes[1],
                    Address2 = ipAddressBytes[2],
                    Address3 = ipAddressBytes[3],
                };

                this.Value = ipTemp;

                this.AssignValue( Value );
            }
        }

        public virtual void AssignDefaultValue( HJTypes.IPv4Address defaultValue )
        {
            this.AssignValue( defaultValue );
            this.IsDefault = true;
        }

        public virtual void AssignRetrievedValue( HJTypes.IPv4Address retrievedValue )
        {
            this.AssignValue( retrievedValue );
            this.IsRetrieved = true;
            this.SignalPropertyChanged( nameof( this.IsRetrieved ) );
        }

        public override string ToString() => $"{Value.Address0}.{Value.Address1}.{Value.Address2}.{Value.Address3}";

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void AssignValue( IPv4Address value )
        {
            _value = value;
            this.SignalPropertyChanged( nameof( this.Value ) );
            this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
            this.SignalPropertyChanged( nameof( this.IsIPv4AddressDefault ) );
        }

    }
}
