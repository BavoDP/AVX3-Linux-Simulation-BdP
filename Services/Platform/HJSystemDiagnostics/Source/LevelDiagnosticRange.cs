using System;
using System.Xml.Serialization;

using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;
using HamJet.Types.HJTypes;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Diagnostics.System
{
    public abstract class LevelDiagnosticRange : NumericDiagnostic
    {
        private readonly bool _Trace = false;
        private const string _RecordCategory = "LevelDiagnosticRangeRetrieval";

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LevelDiagnosticRange()
            : base()
        {
        }

        public LevelDiagnosticRange( UInt16 diagnosticCode = (UInt16) DiagnosticCode.Invalid, string label="",
                                     string collection = "", Double? expectedValue = null,
                                     bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1 )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority )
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

        [XmlElement( "MaximumReading" )]
        public NumericDataValue MaximumReading { get; set; }

        [XmlElement( "MinimumReading" )]
        public NumericDataValue MinimumReading { get; set; }

        [XmlElement( "StandardDeviation" )]
        public NumericDataValue StandardDeviation { get; set; }

        [XmlElement( "ReadingCount" )]
        public UnsignedIntegerDataValue ReadingCount { get; set; }

        [XmlElement( "FailureCount" )]
        public UnsignedIntegerDataValue FailureCount { get; set; }


        [XmlIgnore()]
        public override UInt32 PGN { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.HJProtocol.LevelDiagnosticRange receivedRange )
            {
                if ( _Trace )
                {
                    Record.Detail( String.Format( "{1}: Raw Reading={0}", receivedRange.Reading, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw Average={0}", receivedRange.Average, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw Maximum={0}", receivedRange.Maximum, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw Minimum={0}", receivedRange.Minimum, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw StdDev={0}", receivedRange.StandardDeviation, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw Count={0}", receivedRange.Count, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw Failure Count={0}", receivedRange.FailureCount, this.Code ), _RecordCategory );
                }

                // The PGN field is unsigned, but the type of the Average/Max/Min may be signed.
                // Use DataHelpers to convert. This will figure out how to interpret the uint16 PGN fields
                // and convert to a signed as appropriate
                this.Reading.BaseValue = DataHelpers.ConvertToInt64( receivedRange.Reading, this.Reading.IsSigned, this.Reading.BaseWidth );
                this.Average.BaseValue = DataHelpers.ConvertToInt64( receivedRange.Average, this.Reading.IsSigned, this.Reading.BaseWidth );
                this.MaximumReading.BaseValue = DataHelpers.ConvertToInt64( receivedRange.Maximum, this.Reading.IsSigned, this.Reading.BaseWidth );
                this.MinimumReading.BaseValue = DataHelpers.ConvertToInt64( receivedRange.Minimum, this.Reading.IsSigned, this.Reading.BaseWidth ); ;
                this.StandardDeviation.BaseValue = DataHelpers.ConvertToInt64( receivedRange.StandardDeviation, this.Reading.IsSigned, this.Reading.BaseWidth ); ;
                this.ReadingCount.AssignRetrievedValue( receivedRange.Count );
                this.FailureCount.AssignRetrievedValue( receivedRange.FailureCount );

                if ( _Trace )
                {
                    Record.Detail( String.Format( "{1}: Scaled Reading={0}", this.Reading.Value, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Scaled Average={0}", this.Average.Value, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Scaled Maximum={0}", this.MaximumReading.Value, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Scaled Minimum={0}", this.MinimumReading.Value, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Scaled StdDev={0}", this.StandardDeviation.Value, this.Code ), _RecordCategory );
                }

                this.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                base.SignalPropertyChanged( nameof( this.Reading ) );
                base.SignalPropertyChanged( nameof( this.Average ) );
                base.SignalPropertyChanged( nameof( this.Failure ) );
                base.SignalPropertyChanged( nameof( this.MaximumReading ) );
                base.SignalPropertyChanged( nameof( this.MinimumReading ) );
                base.SignalPropertyChanged( nameof( this.StandardDeviation ) );
                base.SignalPropertyChanged( nameof( this.ReadingCount ) );
                base.SignalPropertyChanged( nameof( this.FailureCount ) );
                base.SignalPropertyChanged( nameof( this.RetrievalStatus ) );

                return true;
            }
            else if ( parameterGroup is HamJet.Protocols.HJProtocol.LevelDiagnostic received )
            {
                if ( _Trace )
                {
                    Record.Detail( String.Format( "{1}: Raw Reading={0}", received.Reading, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Raw Average={0}", received.Average, this.Code ), _RecordCategory );
                }

                // The PGN field is unsigned, but the type of the Reading and Avergae may be signed.
                // USe DataHelpers to convert. This will figure out how to interpret the uint16 PGN fields
                // and convert to a signed as appropriate
                Int64 signedReading = DataHelpers.ConvertToInt64( received.Reading, this.Reading.IsSigned, this.Reading.BaseWidth );
                Int64 signedAverage = DataHelpers.ConvertToInt64( received.Average, this.Reading.IsSigned, this.Reading.BaseWidth );

                this.Reading.BaseValue = signedReading;
                this.Average.BaseValue = signedAverage;

                if ( _Trace )
                {
                    Record.Detail( String.Format( "{1}: Scaled Reading={0}", this.Reading.Value, this.Code ), _RecordCategory );
                    Record.Detail( String.Format( "{1}: Scaled Average={0}", this.Average.Value, this.Code ), _RecordCategory );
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
                if ( this.PGN == (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNLevelDiagnosticRange )
                {
                    // Diagnostic Range not supported - fall-back to simple Level Diagnostic
                    this.PGN = (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNLevelDiagnostic;
                }
                else
                {
                    // Diagnostic not supported - stop requesting it!
                    this.PGN = (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNumberInvalid;
                }
            }

            base.HandleFailure( failureReason );
        }


        public override string ToString() { return String.Format( "LevelDiagnosticRange({0})", this.Code ); }

        public void SetMinimumReading( double value )
        {
            this.MinimumReading.Value = value;
        }

        public void SetMaximumReading( double value )
        {
            this.MaximumReading.Value = value;
        }

        public void SetReadingCount( UInt16 value )
        {
            this.ReadingCount.Value = value;
        }

        public void SetFailureCount( UInt16 value )
        {
            this.FailureCount.Value = value;
        }
    }


    public class LevelDiagnosticRange<T, StateEnumT> : LevelDiagnosticRange
        where T : BaseNumericType, new()
        where StateEnumT : struct, IConvertible, IFormattable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LevelDiagnosticRange()
            : base()
        {
            // Don't call initialise - base will take care of that
        }

        public LevelDiagnosticRange( UInt16 diagnosticCode = (UInt16)DiagnosticCode.Invalid,
                                    string label = "", string collection = "", Double? expectedValue = null,
                                    bool doBackgroundRetrieval = false, int backgroundRetrievalPriority = -1 )
            : base( diagnosticCode, label, collection, expectedValue, doBackgroundRetrieval, backgroundRetrievalPriority )
        {
            // Don't call initialise - base will take care of that
        }

        protected override void Initialise()
        {
            this.PGN = (UInt32)HamJet.Protocols.HJProtocol.PGNumber.PGNLevelDiagnosticRange;

            this.Reading = new NumericDataValue<T, StateEnumT>();
            this.Average = new NumericDataValue<T, StateEnumT>();
            this.MaximumReading = new NumericDataValue<T, StateEnumT>();
            this.MinimumReading = new NumericDataValue<T, StateEnumT>();
            this.StandardDeviation = new NumericDataValue<T, StateEnumT>();
            this.ReadingCount = new UnsignedIntegerDataValue();
            this.FailureCount = new UnsignedIntegerDataValue();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }
}
