using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.HJProtocol;

using HamJet.Diagnostics.App;

using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public class IPv4AddressDiagnostic : Diagnostic<UInt16?>
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public IPv4AddressDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public IPv4AddressDiagnostic( UInt16 diagnosticCode, string label="", string collection = "", UInt16? expectedValue = null,
                                          bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                          DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority,
                  instance )
        {
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Reading" )]
        public IPv4AddressDataValue Reading { get; set; }

        [XmlIgnore()]
        public override AspectStatus Status
        {
            get
            {
                var status = AspectStatus.Ok;
                if ( ( this.RetrievalStatus == DiagnosticRetrievalStatus.Retrieved ) ||
                     ( this.RetrievalStatus == DiagnosticRetrievalStatus.Stale ) )
                {
                    if (this.Reading.IsIPv4AddressDefault)
                    {
                        status = AspectStatus.Problem;
                    }
                }
                return status;
            }
        }

        [XmlIgnore()]
        public override UInt32 PGN => (UInt32) PGNumber.PGNValueDiagnostic;


        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var valueDiagnostic = parameterGroup as ValueDiagnostic;

            if ( valueDiagnostic != null )
            {
                if( _Trace )
                {
                    Record.Detail( String.Format( "Base value={0}", valueDiagnostic.Reading ), "DiagnosticRetrieval" );
                }
                IPv4Address retrievedAddress = new IPv4Address
                {
                    Address0 = (byte) ( valueDiagnostic.Reading & 0xFF ),
                    Address1 = (byte) ( ( valueDiagnostic.Reading >> 8 ) & 0xFF ),
                    Address2 = (byte) ( ( valueDiagnostic.Reading >> 16 ) & 0xFF ),
                    Address3 = (byte) ( ( valueDiagnostic.Reading >> 24 ) & 0xFF ),
                };

                this.Reading.AssignRetrievedValue( retrievedAddress );

                if ( _Trace )
                {
                    Record.Detail( String.Format( "Value={0}", this.Reading.Value ), "DiagnosticRetrieval" );
                }

                this.Failure.AssignRetrievedValue( valueDiagnostic.Failure );

                this.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                base.SignalPropertyChanged( nameof(this.Reading) );
                base.SignalPropertyChanged( nameof(this.Failure) );
                base.SignalPropertyChanged( nameof(this.RetrievalStatus) );

                return true;
            }
            else
            {
                return false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual void Initialise()
        {
            this.Reading = new IPv4AddressDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }
}
