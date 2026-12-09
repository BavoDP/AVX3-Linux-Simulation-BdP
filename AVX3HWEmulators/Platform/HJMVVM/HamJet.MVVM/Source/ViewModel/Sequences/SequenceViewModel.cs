
using System;
using System.Linq;

namespace HamJet.MVVM.ViewModel
{
    public abstract class SequenceViewModel : ItemViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> SequenceStartedHandler;
        public event EventHandler<EventArgs> SequenceStoppedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SequenceViewModel( string label )
            : base( label )
        {
            this.Label = label;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Label { get; private set; }

        public string LabelOneLine => this.Label.Replace( "\n", " " ).Replace( "\r\n", " " );

        public StageSelectorViewModel StageSelector { get; protected set; }

        public bool IsInProgress => this.StageSelector.SelectedStage?.IsInProgress == true;

        public bool IsCompleted => this.StageSelector.StageCollection.AllItems.All( stage => stage.IsComplete );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public abstract void Select();

        public abstract void Deselect();

        /// Optional overrides for automated Sequences
        ///
        public virtual void Start() { }

        public virtual void Cancel() { }

        //////////////////////////////////////////////////////////////////////////////////////
        // Event Handlers
        //////////////////////////////////////////////////////////////////////////////////////
        protected void SignalSequenceStarted()
        {
            this.SequenceStartedHandler?.Invoke( this, EventArgs.Empty );
        }

        protected void SignalSequenceStopped()
        {
            this.SequenceStoppedHandler?.Invoke( this, EventArgs.Empty );
        }
    }
}
