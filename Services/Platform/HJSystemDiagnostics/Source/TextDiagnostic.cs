using System;
using System.Xml.Serialization;
using System.Text;
using System.Diagnostics;

using HamJet.Data.Utilities;

using HamJet.Types.HJTypes;

using HamJet.RTE.Utilities;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.HJProtocol;

using HamJet.Diagnostics.App;

using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public class TextDiagnostic : Diagnostic<String>
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TextDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public TextDiagnostic( UInt16 diagnosticCode, string label="", string collection = "", String expectedValue = null,
                                bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority,
                  instance )
        {
            this.Initialise();
        }

        private void Initialise()
        {
            this.Reading = new TextDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Reading" )]
        public TextDataValue Reading { get; set; }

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
                        if (this.Reading == null)
                        {
                            // No reading initialised therefore this is a diagnostic request by failure code
                            if (this.Failure.Value != FailureCode.NoFailure)
                            {
                                status = AspectStatus.Problem;
                            }
                        }
                        else if ( !this.Reading.Value.Equals( _expectedValue ) )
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
                        if (this.Reading == null)
                        {
                            // No reading initialised therefore this is a diagnostic request by failure code
                            if (this.Failure.Value != FailureCode.NoFailure)
                            {
                                status = AspectStatus.Problem;
                            }
                        }
                    }
                }
                return status;
            }
        }

        [XmlIgnore()]
        public override UInt32 PGN
        {
            get { return (UInt32) HamJet.Protocols.HJProtocol.PGNumber.PGNTextDiagnostic; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var textDiagnostic = parameterGroup as HamJet.Protocols.HJProtocol.TextDiagnostic;

            if ( textDiagnostic != null )
            {
                // Convert byte array to a string and strip the null terminator
                string text = Encoding.UTF8.GetString( textDiagnostic.Text.Data() ).TrimEnd( '\0' );

                if ( this.Reading != null )
                {
                    this.Reading.AssignRetrievedValue( text );
                    Record.Detail( String.Format( "Text base value={0}", textDiagnostic.Text ), "DiagnosticRetrieval" );
                }

                if ( this.Failure != null )
                {
                    this.Failure.AssignRetrievedValue( textDiagnostic.Failure );
                }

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
        public override string ToString() { return String.Format("TextDiagnostic({0})", this.Code); }

        public void SetReading( String value )
        {
            this.Reading.Value = value;

            base.SignalPropertyChanged( "Reading" );
        }
    }
}
