using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

using HamJet.Diagnostics.System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{

    // The T : struct generic constraint forces T to be non-nullable so that we can have T?
    public class EnumSourceDiagnostic<T> : EnumDiagnostic<T>, IRetrievableSourceDiagnostic
        where T : struct
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnumSourceDiagnostic()
            : base()
        {
            Initialise(0);
        }

        // Instance code is now a UInt16 to reflect changes to the protocol and the
        // fact that different instance code types can be used for different diagnostics
        // (e.g. InstanceCode for AVX3 Sources, DanfossECSInstanceCode for ECS Sources
        public EnumSourceDiagnostic(UInt16 diagnosticCode, UInt16 instanceCode = 0,
            string label="", string expectedValue = null)
            : base(diagnosticCode, label, expectedValue: expectedValue)
        {
            Initialise(instanceCode);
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
            get { return (UInt32) HamJet.Protocols.AVX3Protocol.PGNumber.PGNSourceDiagnostic; }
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
        private void Initialise(UInt16 instanceCode)
        {
            this.Instance = (UInt16) instanceCode;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool AssignFromPG(IParameterGroup parameterGroup)
        {
            var sourceDiagnostic = parameterGroup as HamJet.Protocols.AVX3Protocol.SourceDiagnostic;

            if ( sourceDiagnostic != null )
            {
                if (_Trace)
                {
                    Record.Detail( String.Format( "Enum value={0}", sourceDiagnostic.Reading ), "DiagnosticRetrieval" );
                }

                string enumValueName = Enum.GetName( typeof( T ), sourceDiagnostic.Reading );

                if ( enumValueName == null )
                {
                    return false;
                }

                this.Reading.AssignRetrievedValue( (T)Enum.ToObject( typeof( T ), sourceDiagnostic.Reading ) );
                this.Text.AssignRetrievedValue( enumValueName );
                this.Failure.AssignRetrievedValue( sourceDiagnostic.Failure );

                base.RetrievalStatus = DiagnosticRetrievalStatus.Retrieved;

                base.SignalPropertyChanged( nameof( this.Reading ) );
                base.SignalPropertyChanged( nameof( this.Failure )  );
                base.SignalPropertyChanged( nameof( this.RetrievalStatus ) );
                base.SignalPropertyChanged( nameof( this.Text ) );

                return true;
            }
            else
            {
                return false;
            }
        }
    }
}
