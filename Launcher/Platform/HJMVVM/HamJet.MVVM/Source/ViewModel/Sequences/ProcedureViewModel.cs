using System;

namespace HamJet.MVVM.ViewModel
{
    public abstract class ProcedureViewModel : ItemViewModel
    {
        private bool _isEnabled;
        private bool _hasStartCancelCommands = true;
        private bool _procedureIsAllowed;
        private bool _isInProgress;
        private bool _isCompleted;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> ProcedureStartedHandler;
        public event EventHandler<EventArgs> ProcedureStoppedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ProcedureViewModel( string startLabel, string cancelLabel, string procedureLabel )
            : base( procedureLabel )
        {
            this.Label = procedureLabel;

            this.StartCommand = new CommandViewModel( startLabel, new RelayCommandViaTask( param => this.Start() ) );
            this.CancelCommand = new CommandViewModel( cancelLabel, new RelayCommandViaTask( param => this.Cancel() ) );
            this.StartCommand.IsEnabled = false;
            this.CancelCommand.IsEnabled = false;
            _procedureIsAllowed = false;
            _isEnabled = true;
            _isInProgress = false;
            _isCompleted = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Label { get; private set; }

        public string Title { get; protected set; }

        public string Description { get; protected set; }

        public string IconPath { get; protected set; }

        public bool IsInProgress
        {
            get => _isInProgress;

            private set
            {
                if ( _isInProgress != value )
                {
                    _isInProgress = value;
                    this.SignalPropertyChanged();
                    this.SetCommandState();
                }
            }
        }

        public bool IsCompleted
        {
            get => _isCompleted;

            protected set
            {
                bool changed = ( value != _isCompleted );
                _isCompleted = value;

                if ( changed )
                {
                    this.SetCommandState();
                    this.SignalPropertyChanged();
                }
            }
        }

        public bool HasStartCancelCommands
        {
            get => _hasStartCancelCommands;
            set
            {
                _hasStartCancelCommands = value;
                this.SignalPropertyChanged();
            }
        }

        public bool IsEnabled
        {
            get => _isEnabled;
            set
            {
                _isEnabled = value;
                if ( _isEnabled == false )
                {
                    this.StartCommand.IsEnabled = false;
                    this.CancelCommand.IsEnabled = false;
                }

                this.SetCommandState();
                this.SignalPropertyChanged();
            }
        }

        public bool ProcedureIsAllowed
        {
            get => _procedureIsAllowed;
            set
            {
                bool changed = ( value != _procedureIsAllowed );

                _procedureIsAllowed = value;
                if ( !_procedureIsAllowed )
                {
                    if ( _isInProgress )
                    {
                        this.Cancel();
                    }
                }
                this.SetCommandState();
                if ( changed )
                {
                    this.SignalPropertyChanged();
                }
            }
        }

        protected bool NotCancelled { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public abstract void UpdateProcedureState();

        public abstract void Start();

        public abstract void Cancel();

        public abstract void Reset();


        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel StartCommand { get; protected set; }

        public CommandViewModel CancelCommand { get; private set; }

        //////////////////////////////////////////////////////////////////////////////////////
        // Private Routines
        //////////////////////////////////////////////////////////////////////////////////////
        protected void SignalProcedureStarted()
        {
            this.IsInProgress = true;
            ProcedureStartedHandler?.Invoke( this, EventArgs.Empty );
        }

        protected void SignalProcedureStopped()
        {
            this.IsInProgress = false;
            ProcedureStoppedHandler?.Invoke( this, EventArgs.Empty );
        }

        protected virtual void SetCommandState()
        {
            this.StartCommand.IsEnabled = ( this.IsEnabled ) &&
                                          ( !this.IsInProgress ) &&
                                          ( this.ProcedureIsAllowed );

            this.CancelCommand.IsEnabled = this.IsInProgress;
        }

        //////////////////////////////////////////////////////////////////////////////////////
        // Event Handlers
        //////////////////////////////////////////////////////////////////////////////////////


    }
}


