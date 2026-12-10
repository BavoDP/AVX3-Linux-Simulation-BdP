using System;
using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;

namespace HamJet.SystemAccess.AVX3
{
    public class LogCaptureRequest
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LogCaptureRequest( string SDUIdentifier, string systemLogRecorderFolderPath, SystemLogFileSummary systemLogFileSummary )
        {
            this.SDUIdentifier = SDUIdentifier;

            this.SystemLogRecorderFolderPath = systemLogRecorderFolderPath;

            this.SystemLogFileSummary = systemLogFileSummary;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SDUIdentifier { get; private set; }

        public string SystemLogRecorderFolderPath { get; private set; }

        public SystemLogFileSummary SystemLogFileSummary { get; private set; }

        public override bool Equals( object obj )
        {
            var that = obj as LogCaptureRequest;
            if ( that != null )
            {
                // Compare only by the SystemLogFileSummary as a FileSummary.
                // Everything else is just incidental and won't help when attempting to remove a LogCaptureRequest from
                // the Queue. That is, a LogCaptureRequest is Equal (qualitatively) when the SDU, the folder and the file name
                // are the same, even if the state of the Request is different.
                var thisFileSummary = this.SystemLogFileSummary as FileSummary;
                var thatFileSummary = that.SystemLogFileSummary as FileSummary;
                return ( ( this.SDUIdentifier == that.SDUIdentifier ) &&
                        ( this.SystemLogRecorderFolderPath == that.SystemLogRecorderFolderPath ) &&
                        ( thisFileSummary == thatFileSummary ) );
            }
            else
            {
                return false;
            }
        }

        public override int GetHashCode()
        {
            // As per Equals, compare only by the SystemLogFileSummary as a FileSummary.
            var thisFileSummary = this.SystemLogFileSummary as FileSummary;
            return new { this.SDUIdentifier, this.SystemLogRecorderFolderPath, thisFileSummary }.GetHashCode();
        }

    }
}
