using System;
using System.Threading.Tasks;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support.Vessels;
using HamJet.Diagnostics.System;
using HamJet.Models.Support;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CaptureCompleteEventArgs : EventArgs
    {
        public CaptureCompleteEventArgs() { }

        public string CaptureFolderPath { get; set; }

        public string CapturedLogFileKey { get; set; }
    }

    public interface ISystemAccessAgent
    {
        event EventHandler VesselIdentityRetrievedHandler;

        event EventHandler ConnectedSDUChangedHandler;

        event EventHandler<CaptureCompleteEventArgs> SystemLogFileCaptureCompleteHandler;

        event EventHandler AutoSystemLogCaptureBlockedHandler;

        event EventHandler AutoSystemLogCaptureUnblockedHandler;

        string ConnectedSDUIdentifier { get; }

        VesselIdentifierState StoredVesselIdentifierState { get; }

        Guid? StoredVesselIdentifier { get; }

        Key32 SystemKey { get; set; }

        bool AutoSystemLogCaptureIsBlocked { get; }

        PGNBasedOperationResult RetrieveDiagnostic( Diagnostic diagnostic, NodeAddress retrievalAddress );

        PGNBasedOperationResult RetrieveDiagnosticByFailureCode( NumericSourceDiagnostic diagnostic, NodeAddress retrievalAddress );

        Task<IEnumerable<SystemLogFileSummary>> RetrieveSystemLogFileSummaryList( string sduIdentifier );

        void StartSystemLogCapture( string sduIdentifier, string systemLogRecorderPath, SystemLogFileSummary systemLogFileSummary, bool isHighPriority );

        void CancelSystemLogFileCapture( string sduIdentifier, string systemLogRecorderPath, SystemLogFileSummary systemLogFileSummary );

        Task<bool> SetTime();

        Task<string> GetTime();

        void OnInitialDataRetrievalStopped();

        void OnBindingStarted();

        void OnBindingStopped();

    }
}
