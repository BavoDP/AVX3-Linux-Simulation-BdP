using System;
using System.Xml.Serialization;

using HamJet.Protocols.BaseProtocol;

using HamJet.Diagnostics.App;
using HamJet.Diagnostics.System;
using HamJet.Models.Support;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{

    public class UnsignedIntegerSourceDiagnostic : UnsignedIntegerDiagnostic, IRetrievableSourceDiagnostic
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public UnsignedIntegerSourceDiagnostic()
            : base()
        {
            Instance = 0;
        }

        public UnsignedIntegerSourceDiagnostic( UInt16 diagnosticCode, UInt16 sourceCode, string label = "", string collection = "", UInt16? expectedValue = null )
            : base( diagnosticCode, label, collection, expectedValue )
        {
            Instance = (UInt16) sourceCode;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("Instance")]
        // Has to be a UInt16 not InstanceCode to allow serialization
        public UInt16 Instance { get; set; }

        [XmlIgnore()]
        public override UInt32 PGN => (UInt32)HamJet.Protocols.AVX3Protocol.PGNumber.PGNSourceDiagnostic;

        [XmlIgnore()]
        public override AspectStatus Status => SourceDiagnosticHelper.SourceStatus(this.Failure.Value, base.Status);

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public override bool AssignFromPG(IParameterGroup parameterGroup)
        {
            var sourceDiagnostic = parameterGroup as HamJet.Protocols.AVX3Protocol.SourceDiagnostic;

            if ( sourceDiagnostic != null )
            {
                if(_Trace)
                {
                    Record.Detail( String.Format( "Raw value={0}", sourceDiagnostic.Reading ), "DiagnosticRetrieval" );
                }

                this.Reading.AssignRetrievedValue( sourceDiagnostic.Reading );

                if(_Trace)
                {
                    Record.Detail( String.Format( "Scaled value={0}", this.Reading.Value ), "DiagnosticRetrieval" );
                }

                this.Failure.AssignRetrievedValue( sourceDiagnostic.Failure );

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
}
