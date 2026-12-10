using System;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;

namespace Launcher.ViewModel
{
    public abstract class EditorViewModel : BaseViewModel
    {
        private bool _isOpen;

        protected TreeItemViewModel _itemToEdit;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public EditorViewModel()
        {
            this.IsOpen = false;

            this.RelaunchCommand = new CommandViewModel( "Relaunch", new RelayCommand( param => this.HandleRelaunchCommand() ) );
            this.ResetCommand = new CommandViewModel( "Reset", new RelayCommand( param => this.HandleResetCommand() ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel RelaunchCommand { get; private set; }

        private void HandleRelaunchCommand()
        {
            var relaunchTask = new Task( this.DoRelaunch );

            relaunchTask.Start();
        }

        protected abstract void DoRelaunch();

        public CommandViewModel ResetCommand { get; private set; }

        private void HandleResetCommand()
        {
            var resetTask = new Task( this.DoReset );

            resetTask.Start();
        }

        protected abstract void DoReset();


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool IsOpen
        {
            get { return _isOpen; }
            set
            {
                _isOpen = value;

                base.SignalPropertyChanged( "IsOpen" );
            }
        }

        public string Name
        {
            get
            {
                string name = String.Empty;

                if ( _itemToEdit != null )
                {
                    name = _itemToEdit.Name;
                }

                return name;
            }

            set
            {
                if ( _itemToEdit != null )
                {
                    _itemToEdit.Name = value;

                    base.SignalPropertyChanged( "Name" );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void Open( TreeItemViewModel itemToEdit )
        {
            _itemToEdit = itemToEdit;

            this.IsOpen = true;

            base.SignalPropertyChanged( "Name" );

            this.SetCommandState();
        }

        public virtual void Close()
        {
            _itemToEdit = null;

            this.IsOpen = false;

            base.SignalPropertyChanged( "Name" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected and Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual void SetCommandState()
        {
            this.RelaunchCommand.IsEnabled = false;
            this.ResetCommand.IsEnabled = false;
        }
    }
}
