using System;

namespace HamJet.Models.Support
{
    public class ProgressUpdateArgs : EventArgs
    {
        public ProgressUpdateArgs( int percentageComplete )
        {
            this.PercentageComplete = percentageComplete;
        }

        public int PercentageComplete { get; }
    }
}
