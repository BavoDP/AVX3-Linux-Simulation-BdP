using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public abstract class EnumDiagnostic : Diagnostic<string>
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnumDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public EnumDiagnostic( UInt16 diagnosticCode, string label = "", string collection = "", string expectedValue = null,
                               bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1, DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority, instance )
        {
            this.Initialise();
        }

        protected virtual void Initialise()
        {
            this.Text = new TextDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "FailureCount" )]
        public UnsignedIntegerDataValue FailureCount { get; set; }

        [XmlIgnore()]
        public TextDataValue Text { get; set; }

        [XmlIgnore()]
        public override UInt32 PGN
        {
            get { return (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNValueDiagnostic; }
        }
    }

    public class EnumDiagnostic<T> : EnumDiagnostic
        where T : struct
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnumDiagnostic()
        {
            this.Initialise();
        }

        public EnumDiagnostic( UInt16 diagnosticCode = (UInt16)DiagnosticCode.Invalid,
                               string label = "", string collection = "", string expectedValue = null,
                               bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                               DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority )
        {
            _expectedValue = expectedValue;

            this.Initialise();
        }

        protected override void Initialise()
        {
            base.Initialise();

            this.Reading = new EnumDataValue<T>();
            base.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Reading" )]
        public EnumDataValue<T> Reading { get; set; }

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
                return status;
            }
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

                string enumValueName = Enum.GetName( typeof( T ), valueDiagnostic.Reading );

                if ( enumValueName == null )
                {
                    return false;
                }

                this.Reading.AssignRetrievedValue( (T)Enum.ToObject( typeof( T ), valueDiagnostic.Reading ) );
                this.Text.AssignRetrievedValue( enumValueName );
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

        public void SetReading( T value )
        {
            this.Reading.Value = value;
        }
    }
}
