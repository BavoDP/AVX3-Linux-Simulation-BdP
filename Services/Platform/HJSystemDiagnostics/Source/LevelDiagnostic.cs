using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;

using HamJet.Protocols.BaseProtocol;
using HamJet.Types.HJTypes;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public abstract class LevelDiagnostic : NumericDiagnostic
    {
        private readonly bool _Trace = false;
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LevelDiagnostic()
            : base()
        {
        }

        public LevelDiagnostic( UInt16 diagnosticCode = (UInt16) DiagnosticCode.Invalid, string label="",
                                string collection = "", Double? expectedValue = null,
                                bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority,
                  instance )
        {
        }

        protected override void Initialise()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Average" )]
        public NumericDataValue Average { get; set; }

        [XmlIgnore()]
        public override UInt32 PGN { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var levelDiagnostic = parameterGroup as HamJet.Protocols.HJProtocol.LevelDiagnostic;

            if (levelDiagnostic != null)
            {
                if(_Trace)
                {
                    Record.Detail(String.Format("{1}: Raw Reading={0}", levelDiagnostic.Reading, this.Code ), "LevelDiagnosticRetrieval");
                    Record.Detail(String.Format("{1}: Raw Average={0}", levelDiagnostic.Average, this.Code ), "LevelDiagnosticRetrieval");
                }

                // The PGN field is unsigned, but the type of the Reading and Avergae may be signed.
                // USe DataHelpers to convert. This will figure out how to interpret the uint16 PGN fields
                // and convert to a signed as appropriate
                Int64 signedReading = DataHelpers.ConvertToInt64( levelDiagnostic.Reading, this.Reading.IsSigned, this.Reading.BaseWidth );
                Int64 signedAverage = DataHelpers.ConvertToInt64( levelDiagnostic.Average, this.Reading.IsSigned, this.Reading.BaseWidth );

                this.Reading.BaseValue = signedReading;
                this.Average.BaseValue = signedAverage;

                if ( _Trace )
                {
                    Record.Detail( String.Format( "{1}: Scaled Reading={0}", this.Reading.Value, this.Code ), "LevelDiagnosticRetrieval" );
                    Record.Detail( String.Format( "{1}: Scaled Average={0}", this.Average.Value, this.Code ), "LevelDiagnosticRetrieval" );
                }

                this.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                base.SignalPropertyChanged( nameof( this.Reading ) );
                base.SignalPropertyChanged( nameof( this.Failure ) );
                base.SignalPropertyChanged( nameof( this.Average ) );
                base.SignalPropertyChanged( nameof( this.RetrievalStatus ) );

                return true;
            }
            return false;
        }

        public override void HandleFailure( PGNBasedOperationResult failureReason )
        {
            if ( failureReason == PGNBasedOperationResult.FailedNotSupported )
            {
                // Diagnostic not supported - stop requesting it!
                this.PGN = (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNumberInvalid;
            }

            base.HandleFailure( failureReason );
        }

        public override string ToString() { return String.Format("LevelDiagnostic({0})", this.Code );  }

        public void SetAverage( double value )
        {
            this.Average.Value = value;
        }
    }

    public class LevelDiagnostic<T, StateEnumT> : LevelDiagnostic
        where T : BaseNumericType, new()
        where StateEnumT : struct, IConvertible, IFormattable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LevelDiagnostic()
            : base()
        {
            // Don't call initialise - base will take care of that
        }

        public LevelDiagnostic( UInt16 diagnosticCode = (UInt16) DiagnosticCode.Invalid,
                                string label="", string collection = "", Double? expectedValue = null,
                                bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1,
                                DiagnosticInstance instance = null )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority,
                  instance )
        {
            // Don't call initialise - base will take care of that
        }

        protected override void Initialise()
        {
            this.PGN = (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNLevelDiagnostic;

            this.Reading = new NumericDataValue<T, StateEnumT>();
            this.Average = new NumericDataValue<T, StateEnumT>();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }
}
