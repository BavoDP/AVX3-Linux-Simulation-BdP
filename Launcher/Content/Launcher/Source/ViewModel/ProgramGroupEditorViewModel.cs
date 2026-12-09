using System;
using System.Collections.ObjectModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.IPC.ProgramControl;

using HamJet.Models.Simulation;

namespace Launcher.ViewModel
{
    public class ProgramGroupEditorViewModel : EditorViewModel
    {
        ProgramViewModelList _chosenPrograms;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProgramGroupEditorViewModel( ProgramViewModelList chosenPrograms )
            : base()
        {
            _chosenPrograms = chosenPrograms;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Environment
        {
            get
            {
                string environment = String.Empty;

                if ( this.Group != null )
                {
                    environment = this.Group.Environment;
                }

                return environment;
            }

            set
            {
                if ( this.Group != null )
                {
                    if ( this.Group.Environment != value )
                    {
                        this.Group.Environment = value;

                        this.SetCommandState();

                        base.SignalPropertyChanged( nameof(Environment) );
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private ProgramGroupViewModel Group
        {
            get { return _itemToEdit as ProgramGroupViewModel; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void Open( TreeItemViewModel itemToEdit )
        {
            base.Open( itemToEdit );

            base.SignalPropertyChanged( nameof(Environment) );

            _itemToEdit = itemToEdit;
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected and Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void DoRelaunch()
        {
            _chosenPrograms.Halt();
            _chosenPrograms.Run();

            this.Group.SnapshotEnvironment();

            this.SetCommandState();
        }

        protected override void DoReset()
        {
            this.SetCommandState();
        }

        protected override void SetCommandState()
        {
            this.RelaunchCommand.IsEnabled = this.Group.NeedsRelaunch;
            this.ResetCommand.IsEnabled = false;
        }
    }
}
