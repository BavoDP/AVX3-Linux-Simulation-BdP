using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

using HamJet.Data.Utilities;

using HamJet.Diagnostics.System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{

    public class NumericSourceDiagnostic : NumericDiagnostic, IRetrievableSourceDiagnostic
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericSourceDiagnostic()
            : base()
        {
            this.Instance = 0;

        }

        public NumericSourceDiagnostic( UInt16 diagnosticCode = (UInt16) HamJet.Types.HJTypes.DiagnosticCode.Invalid,
                                        UInt16 instanceCode = 0, string label="", string collection = "", Double? expectedValue = null )
            : base(diagnosticCode, label, collection, expectedValue)
        {
            this.Instance = instanceCode;
        }

        protected override void Initialise()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("Instance")]
        // Has to be a UInt16 not InstanceCode to allow serialization
        public UInt16 Instance { get; set; }

        [XmlIgnore()]
        public override UInt32 PGN
        {
            get { return (UInt32)HamJet.Protocols.AVX3Protocol.PGNumber.PGNSourceDiagnostic; }
        }

        [XmlIgnore()]
        public override AspectStatus Status
        {
            get
            {
                return SourceDiagnosticHelper.SourceStatus( this.Failure.Value, base.Status );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG(IParameterGroup parameterGroup)
        {
            var sourceDiagnostic = parameterGroup as HamJet.Protocols.AVX3Protocol.SourceDiagnostic;

            if (sourceDiagnostic != null)
            {
                if (this.Code != (ushort)sourceDiagnostic.Diagnostic)
                {
                    // Retrieved Diagnostic code doesn't match ours.
                    // This is OK if we;re requesting a redundancy / functionality failure

                    if ( ( sourceDiagnostic.Failure == FailureCode.NeverRedundantFailure ) ||
                         ( sourceDiagnostic.Failure == FailureCode.LostRedundancyFailure ) ||
                         ( sourceDiagnostic.Failure == FailureCode.NeverFunctionalFailure ) ||
                         ( sourceDiagnostic.Failure == FailureCode.LostFunctionalityFailure ) )
                    {
                        this.Code = (ushort)sourceDiagnostic.Diagnostic;
                        base.SignalPropertyChanged( "Code" );
                    }
                    else
                    {
                        Record.Error( "Retrieved DiagnosticCode different to expected and NOT a request by failure!", "DiagnosticRerieval" );
                    }
                }

                if ( _Trace )
                {
                    Record.Detail( String.Format( "Raw value={0}", sourceDiagnostic.Reading ), "DiagnosticRetrieval" );
                }

                // PENDING - If we are requesting a NumericSourceDiagnostic by FailureCode, the Reading property
                // will be null, because we didn't know what type of NumericDataValue to instantiate before we
                // retrieved the Diagnostic. We currently don't use the Value anywhere in this case. In the future
                // we may want to initialise the Reading property dynamically here, based on the DiagnosticCode
                // in the response PGN.
                if (this.Reading != null)
                {
                    // The PGN field is unsigned, but the type of the Reading may be signed.
                    // Use DataHelpers to convert. This will figure out how to interpret the uint16 PGN fields
                    // and convert to a signed as appropriate

                    Int64 signedReading = DataHelpers.ConvertToInt64( sourceDiagnostic.Reading, this.Reading.IsSigned, this.Reading.BaseWidth );

                    this.Reading.BaseValue = signedReading;

                    if ( _Trace )
                    {
                        Record.Detail( String.Format( "Scaled value={0}", this.Reading.Value ), "DiagnosticRetrieval" );
                    }
                }

                if ( this.Failure != null )
                {
                    this.Failure.AssignRetrievedValue( sourceDiagnostic.Failure );

                    if ( _Trace )
                    {
                        Record.Detail( String.Format( "Failure value={0}", this.Failure.Value ), "DiagnosticRetrieval" );
                    }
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
    }

    public class NumericSourceDiagnostic<T, StateEnumT> : NumericSourceDiagnostic
        where T : BaseNumericType, new()
        where StateEnumT : struct, IConvertible, IFormattable
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericSourceDiagnostic()
            : base()
        {
        }

        public NumericSourceDiagnostic( UInt16 diagnosticCode = (UInt16) HamJet.Types.HJTypes.DiagnosticCode.Invalid,
                                        UInt16 instanceCode = 0, string label="", string collection = "", Double? expectedValue = null )
            : base(diagnosticCode, instanceCode, label, collection, expectedValue)
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void Initialise()
        {
            this.Reading = new NumericDataValue<T, StateEnumT>();
            this.Failure = new EnumDataValue<FailureCode>();
        }
    }
}
