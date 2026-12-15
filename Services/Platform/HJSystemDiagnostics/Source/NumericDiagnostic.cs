using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

using HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;

using HamJet.Diagnostics.App;

using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public abstract class NumericDiagnostic : Diagnostic<Double?>
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericDiagnostic()
            : base()
        {
            this.Initialise();
        }

        public NumericDiagnostic( UInt16 diagnosticCode, string label="", string collection = "", Double? expectedValue = null,
                                bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority,
                  instance )
        {
            this.Initialise();
        }

        protected abstract void Initialise();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Reading" )]
        public NumericDataValue Reading { get; set; }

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
                        else if ( DataHelpers.Round( this.Reading.Value, this.Reading.Resolution ) != DataHelpers.Round( (double)_expectedValue, this.Reading.Resolution ) )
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
                        else if ( ( DataHelpers.Round( this.Reading.Minimum, this.Reading.Resolution ) > DataHelpers.Round( this.Reading.Value, this.Reading.Resolution ) ) ||
                             ( DataHelpers.Round( this.Reading.Value, this.Reading.Resolution ) > DataHelpers.Round( this.Reading.Maximum, this.Reading.Resolution ) ) )
                        {
                            status = AspectStatus.Problem;
                        }
                    }
                }
                return status;
            }
        }

        [XmlIgnore()]
        public override UInt32 PGN => (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNValueDiagnostic;

        [XmlIgnore()]
        public string Units => ( this.Reading == null ? String.Empty : this.Reading.Units );

        [XmlIgnore()]
        public Double Minimum => ( this.Reading == null ? Double.MinValue : this.Reading.Minimum );

        [XmlIgnore()]
        public Double Maximum => ( this.Reading == null ? Double.MaxValue : this.Reading.Maximum );

        [XmlIgnore()]
        public Double Resolution => ( this.Reading == null ? 1.0 : this.Reading.Resolution );


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var valueDiagnostic = parameterGroup as HamJet.Protocols.HJProtocol.ValueDiagnostic;

            if ( valueDiagnostic != null )
            {
                Record.Detail( String.Format( "Numeric base value={0}", valueDiagnostic.Reading ), "DiagnosticRetrieval" );

                if (this.Reading != null)
                {
                    // The PGN field is unsigned, but the type of the Reading may be signed.
                    // Use DataHelpers to convert. This will figure out how to interpret the uint16 PGN fields
                    // and convert to a signed as appropriate
                    Int64 readingSigned = HamJet.Data.Utilities.DataHelpers.ConvertToInt64( valueDiagnostic.Reading, this.Reading.IsSigned, this.Reading.BaseWidth );

                    this.Reading.BaseValue = readingSigned;
                    Record.Detail( String.Format( "Value={0}", this.Reading.Value ), "DiagnosticRetrieval" );
                }

                if (this.Failure != null)
                {
                    this.Failure.AssignRetrievedValue( valueDiagnostic.Failure );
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

        public void SetReading( double value )
        {
            this.Reading.Value = value;

            base.SignalPropertyChanged( "Reading" );
        }
    }


    public class NumericDiagnostic<T, StateEnumT> : NumericDiagnostic
        where T : BaseNumericType, new()
        where StateEnumT : struct, IConvertible, IFormattable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericDiagnostic()
            : base( (UInt16)DiagnosticCode.Invalid, String.Empty, null )
        {
            // Don't call Initialise - the base class will do that
        }

        public NumericDiagnostic( UInt16 diagnosticCode = (UInt16) DiagnosticCode.Invalid, string label="",
                                  string collection = "", Double? expectedValue = null,
                                  bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                  DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority, instance )
        {
            // Don't call Initialise - the base class will do that
        }

        protected override void Initialise()
        {
            this.Reading = new NumericDataValue<T, StateEnumT>();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }
}
