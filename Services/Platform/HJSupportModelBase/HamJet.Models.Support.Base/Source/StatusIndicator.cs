using System.Collections.ObjectModel;

namespace HamJet.Models.Support
{
    public class StatusIndicator : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public StatusIndicator()
        {
            this.Label = "Unknown";

            this.Status = AspectStatus.Unknown;

            this.MessageList = new Collection<string>();
        }

        public StatusIndicator( string label )
        {
            this.Label = label;

            this.Status = AspectStatus.Unknown;

            this.MessageList = new Collection<string>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Label { get; set; }

        public AspectStatus Status { get; set; }

        public Collection<string> MessageList { get; set; }
    }
}
