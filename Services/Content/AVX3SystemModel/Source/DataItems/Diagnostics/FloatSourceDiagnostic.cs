using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

using HamJet.Data.Utilities;

using HamJet.Services.Diagnostics.System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Services.Diagnostics.App;
using HamJet.Services.Models.Support;


namespace HamJet.Services.Models.SystemModels.AVX3
{

    public class NumericSourceDiagnostic : NumericDiagnostic, IRetrievableSourceDiagnostic
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericSourceDiagnostic()
            : base()
        {
            this.Instance = 0;

        }

        public NumericSourceDiagnostic(UInt16 diagnosticCode = (UInt16) HamJet.Types.HJTypes.DiagnosticCode.Invalid,
                                     InstanceCode instanceCode = 0, string label="", string collection = "", Double? expectedValue = null)
            : base(diagnosticCode, label, collection, expectedValue)
        {
            this.Instance = (UInt16) instanceCode;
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
                Record.Detail(String.Format("Raw value={0}", sourceDiagnostic.Reading), "DiagnosticRetrieval");

                // The PGN field is unsigned, but the type of the Reading may be signed.
                // Use DataHelpers to convert. This will figure out how to interpret the uint16 PGN fields
                // and convert to a signed as appropriate
                Int64 signedReading = DataHelpers.ConvertToInt64( sourceDiagnostic.Reading, TypeInfoAttribute.Lookup( "ushort" ) );

                this.Reading.AssignRetrievedValue( signedReading );
                this.Failure.AssignRetrievedValue( sourceDiagnostic.Failure );

                Record.Detail(String.Format("Scaled value={0}", this.Reading.Value), "DiagnosticRetrieval");
                Record.Detail(String.Format("Failure value={0}", this.Failure.Value), "DiagnosticRetrieval");

                base.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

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
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericSourceDiagnostic()
            : base()
        {
        }

        public NumericSourceDiagnostic(UInt16 diagnosticCode = (UInt16) HamJet.Types.HJTypes.DiagnosticCode.Invalid,
                                     InstanceCode instanceCode = 0, string label="", string collection = "", Double? expectedValue = null)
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
            this.Reading = new NumericNodeDataValue<T, StateEnumT>();
            this.Failure = new EnumNodeDataValue<FailureCode>();
        }
    }
}
