using System;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;
using System.Net;
using System.Xml;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class IPAddressParameterValue : ObservableModelItem, IParameterValue, ISingleFieldParameterValue
    {
        private const string _NotFitted = "0.0.0.0";

        private readonly bool _allowNotFitted;
        private string _intendedValue;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public IPAddressParameterValue( XmlElement definition )
        {
            // The Schema only allows "NotFitted" as an AllowEnums value.
            // In reality, "Not Fitted" corresponds to the intended value of 0.0.0.0.
            // We could make the UI a bit nicer here, but this works well enough.
            _allowNotFitted = definition?.GetAttribute( "AllowEnums" )?.Contains( _NotFitted ) ?? false;
            _intendedValue = _allowNotFitted ? _NotFitted : string.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue
        {
            get => _intendedValue;
            set
            {
                if ( value is null )
                {
                    throw new ArgumentNullException( nameof( this.SerialisedValue ) );
                }

                if ( _intendedValue != value )
                {
                    _intendedValue = value;
                    this.SignalPropertyChanged();
                }

                Debug.WriteLineIf( BaseParameter.Trace, $"IPAddressParameter set IntendedValue='{_intendedValue}'" );
            }
        }

        public IEnumerable<InputChoice> InputChoices => _allowNotFitted ? Enumerable.Repeat( new InputChoice( _NotFitted, string.Empty ), 1 )
                                                                        : Enumerable.Empty<InputChoice>();

        public bool ValueIsValid
        {
            get
            {
                // Must be validly parsed to an IPv4 Address (and not even an IPv6 Address that is mappable to v4, however
                // we could support that if needed, and not all zeros (which we use as a NotFitted value) unless explicitly allowed.
                if ( ( IPAddress.TryParse( _intendedValue, out IPAddress address ) ) &&
                     ( ( _intendedValue != _NotFitted ) || _allowNotFitted ) )
                {
                    return ( address.AddressFamily == System.Net.Sockets.AddressFamily.InterNetwork );
                }
                return false;
            }
        }

        public string Units => null;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public byte AddressByte( int index )
        {
            // Must be validly parsed to an IPv4 Address (and not even an IPv6 Address that is mappable to v4, however
            // we could support that if needed).
            if ( IPAddress.TryParse( _intendedValue, out IPAddress address ) )
            {
                return address.GetAddressBytes().ElementAtOrDefault( index );
            }
            else
            {
                return default;
            }
        }

        public object IntendedPGFieldValue()
        {
            if ( IPAddress.TryParse( _intendedValue, out IPAddress address ) )
            {
                var addressBytes = address.GetAddressBytes();
                return new IPv4Address()
                {
                    Address0 = addressBytes[0],
                    Address1 = addressBytes[1],
                    Address2 = addressBytes[2],
                    Address3 = addressBytes[3],
                };
            }
            else
            {
                return new IPv4Address()
                {
                    Address0 = 0,
                    Address1 = 0,
                    Address2 = 0,
                    Address3 = 0
                };
            }
        }

        public bool FreeFormInputIsSupported => true;

        public bool EqualsRetrievedValue( string retrievedValue ) => retrievedValue == _intendedValue;
    }
}
