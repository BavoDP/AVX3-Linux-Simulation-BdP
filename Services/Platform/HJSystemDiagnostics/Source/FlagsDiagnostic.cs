using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public abstract class FlagsDiagnostic : Diagnostic<UInt64?>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FlagsDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public FlagsDiagnostic( UInt16 diagnosticCode, string label = "", string collection = "", UInt64? expectedValue = null,
                                bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1, DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority, instance )
        {
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Reading" )]
        public FlagsDataValue Reading { get; set; }

        [XmlElement( "FailureCount" )]
        public UnsignedIntegerDataValue FailureCount { get; set; }

        [XmlElement( "Text" )]
        public TextDataValue Text { get; set; }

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
                        if ( !this.Text.Value.Equals( _expectedValue ) )
                        {
                            status = AspectStatus.Problem;
                        }
                    }
                }
                else
                {
                    if ( ( this.RetrievalStatus == DiagnosticRetrievalStatus.Retrieved ) ||
                         ( this.RetrievalStatus == DiagnosticRetrievalStatus.Stale ) )
                    {
                        // PENDING IPA: This assumes that if a flag is set that there is a problem.
                        // This is a problem for the Danfoss ECS "Status" flags where there are
                        // flags for "Running" and "Local Control" which don't indicate a problem
                        // One solution would be to implement a "flags" code-gen type which could
                        // have properties to describe which flags are expected. This would also remove the
                        // hidden magic from diagnosticts gen (where a type has to have a name ending with "Flag ID"
                        // to be counted as a flags diagnostic
                        if ( this.Reading.FlagList.Count > 0 )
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
            get { return (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNValueDiagnostic; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Data
        ///////////////////////////////////////////////////////////////////////
        protected virtual void Initialise()
        {
            this.Text = new TextDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }


    public class FlagsDiagnostic<T> : FlagsDiagnostic
        where T : struct
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FlagsDiagnostic()
            : base()
        {
        }

        public FlagsDiagnostic( UInt16 diagnosticCode = (UInt16)DiagnosticCode.Invalid, string label = "", string collection = "", UInt64? expectedValue = null,
                                bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority, instance )
        {
            _expectedValue = expectedValue;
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
                    Record.Detail( $"Enum value={valueDiagnostic.Reading}", "DiagnosticRetrieval" );
                }

                this.Reading.AssignRetrievedValue( (UInt64)valueDiagnostic.Reading );
                this.Text.Value = "NO TEXT VALUE SET YET";
                this.Failure.AssignRetrievedValue( valueDiagnostic.Failure );

                base.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                base.SignalPropertyChanged( nameof( this.Reading ) );
                base.SignalPropertyChanged( nameof( this.Failure ) );
                base.SignalPropertyChanged( nameof( this.RetrievalStatus ) );
                base.SignalPropertyChanged( nameof( this.Text ) );

                return true;
            }
            else
            {
                return false;
            }
        }

        public void SetReading( UInt64 reading )
        {
            this.Reading.Value = reading;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void Initialise()
        {
            base.Initialise();
            this.Reading = new FlagsDataValue<T>();
        }
    }
}
