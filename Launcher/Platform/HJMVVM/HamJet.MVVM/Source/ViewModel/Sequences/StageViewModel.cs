using System;

namespace HamJet.MVVM.ViewModel
{
    public abstract class StageViewModel : ItemViewModel
    {
        private bool _isInProgress;

        protected bool _isActive;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> StageStartedHandler;
        public event EventHandler<EventArgs> StageStoppedHandler;
        public event EventHandler<EventArgs> StageIsCompletedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public StageViewModel( string label )
            : base( label )
        {
            this.Label = label;
            this.IsInProgress = false;
            this.IsEnabled = true;

            // By default the stage has no work to do so is considered complete
            this.IsComplete = true;

            this.ToolTip = this.LabelOneLine;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Label { get; private set; }

        public string ToolTip { get; private set; }

        public string LabelOneLine => this.Label.Replace( "\n", " " ).Replace( "\r\n", " " );
        public bool IsInProgress
        {
            get => _isInProgress;

            private set
            {
                _isInProgress = value;
                this.SignalPropertyChanged();
            }
        }

        public bool IsEnabled { get; protected set; }

        public virtual bool IsComplete { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public abstract void Select();

        public abstract void Deselect();

        public abstract void CancelProcedures();

        public abstract void Enable();

        public abstract void Disable();

        public abstract void Reset();

        public virtual void Activate()
        {
            _isActive = true;
        }

        public virtual void Deactivate()
        {
            _isActive = false;
        }

        //////////////////////////////////////////////////////////////////////////////////////
        // Event Handlers
        //////////////////////////////////////////////////////////////////////////////////////
        protected void SignalStageStarted()
        {
            this.IsInProgress = true;
            this.StageStartedHandler?.Invoke( this, EventArgs.Empty );
        }

        protected void SignalStageStopped()
        {
            this.IsInProgress = false;
            this.StageStoppedHandler?.Invoke( this, EventArgs.Empty );
        }

        protected void SignalStageCompleted()
        {
            this.StageIsCompletedHandler?.Invoke( this, EventArgs.Empty );
        }
    }
}
