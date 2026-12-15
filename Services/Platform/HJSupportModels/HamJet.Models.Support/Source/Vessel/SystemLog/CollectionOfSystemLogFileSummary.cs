using System;
using System.Collections.Generic;

namespace HamJet.Models.Support.Vessels
{
    public class CollectionOfSystemLogFileSummary : Dictionary<string, SystemLogFileSummary>
    {
        ////////////////////////////////////////////////////////////////////////
        //
        // Key format is <FileName>_<Index>
        //
        // - LastModifiedDate format is YYYYMMDD_HHMMSS
        //
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler SystemLogFileSummaryAddedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CollectionOfSystemLogFileSummary()
            : base()
        {
        }

        public void AddLogFile( SystemLogFileSummary systemLogFileSummary )
        {
            if ( !base.ContainsKey( systemLogFileSummary.Key ) )
            {
                base.Add( systemLogFileSummary.Key, systemLogFileSummary );

                if ( this.SystemLogFileSummaryAddedHandler != null )
                {
                    this.SystemLogFileSummaryAddedHandler( systemLogFileSummary, EventArgs.Empty );
                }
            }
        }
    }
}
