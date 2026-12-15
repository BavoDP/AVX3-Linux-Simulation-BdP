using System;
using System.Collections.Concurrent;
using System.Collections.Generic;

using System.Xml.Serialization;
using HamJet.Diagnostics.System;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3.Diagnostics
{
    public abstract class NodeDiagnostics
    {

        private DiscoveredNode _parentNode = null;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NodeDiagnostics()
        {
            _diagnosticMap = new ConcurrentDictionary<UInt16, Diagnostic>();
            _instanceDiagnosticMap = new ConcurrentDictionary<(UInt16, UInt16), Diagnostic>();
            _sourceDiagnosticMap = new ConcurrentDictionary<Int32, Diagnostic>();

            Initialise();

            this.AllDiagnositcs = new List<Diagnostic>( _diagnosticMap.Values );

            // These diagnostics are "special" diagnostics that every node has,
            // but that don't have a diagnostic code. They are to be retrieved by FailureCode
            //
            this.LostRedundancyDiagnostic = new NumericSourceDiagnostic();
            this.LostRedundancyDiagnostic.Failure = new EnumDataValue<FailureCode>( FailureCode.LostRedundancyFailure) ;
            AllDiagnositcs.Add( this.LostRedundancyDiagnostic );

            this.NeverRedundantDiagnostic = new NumericSourceDiagnostic();
            this.NeverRedundantDiagnostic.Failure = new EnumDataValue<FailureCode>( FailureCode.NeverRedundantFailure) ;
            AllDiagnositcs.Add( this.NeverRedundantDiagnostic );

            this.LostFunctionalityDiagnostic = new NumericSourceDiagnostic();
            this.LostFunctionalityDiagnostic.Failure = new EnumDataValue<FailureCode>( FailureCode.LostFunctionalityFailure) ;
            AllDiagnositcs.Add( this.LostFunctionalityDiagnostic );

            this.NeverFunctionalDiagnostic = new NumericSourceDiagnostic();
            this.NeverFunctionalDiagnostic.Failure = new EnumDataValue<FailureCode>( FailureCode.NeverFunctionalFailure) ;
            AllDiagnositcs.Add( this.NeverFunctionalDiagnostic );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlArray( "Diagnostics" )]
        [XmlArrayItem( "Diagnostic" )]
        public List<Diagnostic> AllDiagnositcs { get; set; }

        // Next four diagnostics are XmlIgnored because
        // they get serialized as part of the AllDiagnostics collection
        [XmlIgnore()]
        public NumericSourceDiagnostic LostRedundancyDiagnostic { get; set; }

        [XmlIgnore()]
        public NumericSourceDiagnostic NeverRedundantDiagnostic { get; set; }

        [XmlIgnore()]
        public NumericSourceDiagnostic LostFunctionalityDiagnostic { get; set; }

        [XmlIgnore()]
        public NumericSourceDiagnostic NeverFunctionalDiagnostic { get; set; }

        [XmlIgnore()]
        public DiscoveredNode ParentNode
        {
            set
            {
                _parentNode = value;
                foreach (var diagnostic in AllDiagnositcs)
                {
                    diagnostic.Parent = value;
                }
            }

            get
            {
                return _parentNode;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private & Protected Data
        ///////////////////////////////////////////////////////////////////////
        protected ConcurrentDictionary<UInt16, Diagnostic> _diagnosticMap;
        protected ConcurrentDictionary<(UInt16, UInt16), Diagnostic> _instanceDiagnosticMap;
        protected ConcurrentDictionary<Int32, Diagnostic> _sourceDiagnosticMap;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public Diagnostic Diagnostic( UInt16 diagnosticCode )
        {
            if (_diagnosticMap.ContainsKey( diagnosticCode ))
            {
                return _diagnosticMap[diagnosticCode];
            }
            else
            {
                // PENDING - Log failure
                return null;
            }
        }

        public Diagnostic InstanceDiagnostic( AVX3Types.DiagnosticCode code, HJTypes.DiagnosticInstance instance )
        {
            var key = InstanceDiagnosticKey( code, instance );
            if ( !_instanceDiagnosticMap.ContainsKey( key ) )
            {
                Diagnostic diagnostic = MakeInstanceDiagnostic( code, instance );
                if ( diagnostic != null )
                {
                    diagnostic.Parent = _parentNode;
                    AllDiagnositcs.Add( diagnostic );
                }
                _instanceDiagnosticMap[key] = diagnostic;
            }
            return _instanceDiagnosticMap[key];
        }

        public Diagnostic SourceDiagnostic( AVX3Types.DiagnosticCode diagnosticCode, AVX3Types.InstanceCode instanceCode )
        {
            var key = SourceDiagnosticKey( diagnosticCode, instanceCode );
            if (!_sourceDiagnosticMap.ContainsKey( key ))
            {
                Diagnostic diagnostic = MakeSourceDiagnostic( diagnosticCode, instanceCode );
                if (diagnostic != null)
                {
                    diagnostic.Parent = _parentNode;
                    AllDiagnositcs.Add( diagnostic );
                }
                // diagnostic may be null if we asked for a type of source
                // that the collection doesn't have. Put it in our map anyway so that we don't keep trying to create it.
                // But not in the AllDiagnostics map otherwise we geta  bunch of nulls in the Snapshot
                _sourceDiagnosticMap[key] = diagnostic;
            }
            return _sourceDiagnosticMap[key];
        }

        public void UpdateStatus(uint timeout)
        {
            foreach(var diagnostic in AllDiagnositcs)
            {
                diagnostic.UpdateStatus( timeout );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private & Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected abstract void Initialise();

        protected abstract Diagnostic MakeInstanceDiagnostic( AVX3Types.DiagnosticCode diagnosticCode, HJTypes.DiagnosticInstance instance );

        protected abstract Diagnostic MakeSourceDiagnostic( AVX3Types.DiagnosticCode diagnosticCode, AVX3Types.InstanceCode sourceID );

        protected (UInt16, UInt16) InstanceDiagnosticKey( AVX3Types.DiagnosticCode diagnosticCode, HJTypes.DiagnosticInstance instance )
        {
            return ((UInt16)diagnosticCode, (UInt16)instance.BaseValue);
        }

        protected Int32 SourceDiagnosticKey( AVX3Types.DiagnosticCode diagnosticCode, AVX3Types.InstanceCode instanceCode )
        {
            return (((Int32)diagnosticCode) << 16 | (Int32) instanceCode);
        }

    }
}
