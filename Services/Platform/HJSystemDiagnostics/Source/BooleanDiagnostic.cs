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
    public class BooleanDiagnostic : Diagnostic<bool?>
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BooleanDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public BooleanDiagnostic( UInt16 diagnosticCode = (UInt16) DiagnosticCode.Invalid, string label="",
                                  string collection = "", bool? expectedValue = null,
                                  bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                  DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority,
                  instance )
        {
            this.Initialise();
        }

        protected virtual void Initialise()
        {
            this.Reading = new BooleanDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
            this.ErrorCount = new UnsignedIntegerDataValue();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Reading" )]
        public BooleanDataValue Reading { get; set; }

        [XmlElement( "ErrorCount" )]
        public UnsignedIntegerDataValue ErrorCount { get; set; }

        [XmlIgnore()]
        public override AspectStatus Status
        {
            get
            {
                if ( _expectedValue != null )
                {
                    if ( ( this.RetrievalStatus == DiagnosticRetrievalStatus.Retrieved ) ||
                         ( this.RetrievalStatus == DiagnosticRetrievalStatus.Stale ) )
                    {
                        return ( this.Reading.Value.Equals(_expectedValue) ? AspectStatus.Ok : AspectStatus.Problem );
                    }
                    else
                    {
                        return AspectStatus.Ok;
                    }
                }
                else
                {
                    return AspectStatus.Ok;
                }
            }
        }

        [XmlIgnore()]
        public override UInt32 PGN
        {
            get { return (UInt32) HamJet.Protocols.HJProtocol.PGNumber.PGNValueDiagnostic; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var valueDiagnostic = parameterGroup as HamJet.Protocols.HJProtocol.ValueDiagnostic;

            if ( valueDiagnostic != null )
            {
                if ( _Trace )
                {
                    Record.Detail( String.Format( "Enum value={0}", valueDiagnostic.Reading ), "DiagnosticRetrieval" );
                }

                this.Reading.AssignRetrievedValue( valueDiagnostic.Reading != 0 );
                this.Failure.AssignRetrievedValue( valueDiagnostic.Failure );

                base.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                this.SignalPropertyChanged( "Reading" );
                this.SignalPropertyChanged( "Failure" );
                base.SignalPropertyChanged( "RetrievalStatus" );

                return true;
            }
            else
            {
                return false;
            }
        }

        public void SetReading( bool value )
        {
            this.Reading.Value = value;
        }
    }
}
