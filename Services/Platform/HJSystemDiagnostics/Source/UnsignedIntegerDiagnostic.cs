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
    public class UnsignedIntegerDiagnostic : Diagnostic<UInt16?>
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public UnsignedIntegerDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public UnsignedIntegerDiagnostic( UInt16 diagnosticCode, string label="", string collection = "", UInt16? expectedValue = null,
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
        public UnsignedIntegerDataValue Reading { get; set; }

        [XmlIgnore()]
        public override AspectStatus Status
        {
            get
            {
                var status = AspectStatus.Ok;
                if ( _expectedValue != null )
                {
                    if ( ( this.RetrievalStatus == DiagnosticRetrievalStatus.Retrieved ) ||
                         ( this.RetrievalStatus == DiagnosticRetrievalStatus.Stale ) )
                    {
                        if (this.Reading.Value != _expectedValue)
                        {
                            status = AspectStatus.Problem;
                        }
                    }
                }
                return status;
            }
        }

        [XmlIgnore()]
        public override UInt32 PGN
        {
            get { return (UInt32) HamJet.Protocols.HJProtocol.PGNumber.PGNValueDiagnostic; }
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var valueDiagnostic = parameterGroup as HamJet.Protocols.HJProtocol.ValueDiagnostic;

            if ( valueDiagnostic != null )
            {
                if( _Trace )
                {
                    Record.Detail( String.Format( "Base value={0}", valueDiagnostic.Reading ), "DiagnosticRetrieval" );
                }

                this.Reading.AssignRetrievedValue( valueDiagnostic.Reading );

                if ( _Trace )
                {
                    Record.Detail( String.Format( "Value={0}", this.Reading.Value ), "DiagnosticRetrieval" );
                }

                this.Failure.AssignRetrievedValue( valueDiagnostic.Failure );

                this.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                base.SignalPropertyChanged( "Reading" );
                base.SignalPropertyChanged( "Failure" );
                base.SignalPropertyChanged( "RetrievalStatus" );

                return true;
            }
            else
            {
                return false;
            }
        }

        public void SetReading( UInt16 value )
        {
            this.Reading.Value = value;

            base.SignalPropertyChanged( "Reading" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual void Initialise()
        {
            this.Reading = new UnsignedIntegerDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }
}
