using System;
using System.Windows;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using HamJet.IPC.ProgramControl;
using HamJet.MVVM.ViewModel;

using HamJet.Models.Simulation;

namespace Launcher.ViewModel
{
    public class ProgramEditorViewModel : EditorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProgramEditorViewModel()
            : base()
        {
            this.CopyCommandLineCommand = new CommandViewModel( "Copy", new RelayCommand( param => this.HandleCopyCommandLineCommand() ) );
            this.CopyCommandArgumentsCommand = new CommandViewModel( "Copy Args", new RelayCommand( param => this.HandleCopyCommandArgumentsCommand() ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel CopyCommandLineCommand { get; }

        private void HandleCopyCommandLineCommand()
        {
            if ( this.Program != null )
            {
                var programGroup = this.Program.Parent as ProgramGroupViewModel;

                if ( programGroup != null )
                {
                    string commandLine = this.Program.ComputedCommandLine;

                    Clipboard.SetDataObject( commandLine );
                }
            }
        }

        public CommandViewModel CopyCommandArgumentsCommand { get; }

        private void HandleCopyCommandArgumentsCommand()
        {
            if ( this.Program?.Parent is ProgramGroupViewModel )
            {
                char[] whitespaceDelimiter = null;
                string commandArguments = this.Program.ComputedCommandLine
                                          .Split( whitespaceDelimiter, 2, StringSplitOptions.RemoveEmptyEntries )[1];

                Clipboard.SetDataObject( commandArguments );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string CommandLine
        {
            get
            {
                string commandLine = String.Empty;

                if ( this.Program != null )
                {
                    commandLine = this.Program.CommandLine;
                }

                return commandLine;
            }

            set
            {
                if ( this.Program != null )
                {
                    if ( this.Program.CommandLine != value )
                    {
                        //if ( value == this.Program.OriginalCommandLine )
                        //{
                        //    // either we or the user put it back how it was
                        //    this.DiffersFromOriginal = false;
                        //}
                        //else
                        //{
                        //    this.DiffersFromOriginal = true;
                        //}

                        //if ( ( this.Program.ProgramState == ProgramState.Running ) &&
                        //     ( value != this.Program.LastRunCommandLine ) )
                        //{
                        //    // need to relaunch for command lines to match
                        //    this.NeedsRelaunch = true;
                        //}
                        //else
                        //{
                        //    this.NeedsRelaunch = false;
                        //}

                        this.Program.CommandLine = value;

                        this.SignalPropertyChanged( nameof(CommandLine) );
                        this.SignalPropertyChanged( nameof( this.ComputedCommandLine ) );
                    }

                }
            }
        }

        public string ComputedCommandLine => this.Program?.ComputedCommandLine ?? "";

        public bool DiffersFromOriginal => false;

        //public bool DiffersFromOriginal
        //{
        //    get
        //    {
        //        bool differsFromOriginal = false;

        //        if ( this.Program != null )
        //        {
        //            differsFromOriginal = this.Program.DiffersFromOriginal;
        //        }

        //        return differsFromOriginal;
        //    }
        //    set
        //    {
        //        if ( this.Program != null )
        //        {
        //            this.Program.DiffersFromOriginal = value;
        //        }

        //        base.SignalPropertyChanged( "DiffersFromOriginal" );
        //    }
        //}

        //public bool NeedsRelaunch
        //{
        //    get
        //    {
        //        bool needsRelaunch = false;

        //        if (this.Program != null)
        //        {
        //            needsRelaunch = this.Program.NeedsRelaunch;
        //        }

        //        return needsRelaunch;
        //    }
        //    set
        //    {
        //        if (this.Program != null)
        //        {
        //            this.Program.NeedsRelaunch = value;
        //        }

        //        base.SignalPropertyChanged( "NeedsRelaunch" );
        //    }
        //}

        public string Tags
        {
            get
            {
                string tags = String.Empty;

                if ( this.Program != null )
                {
                    tags = this.Program.Tags;
                }

                return tags;
            }

            set
            {
                if ( this.Program != null )
                {
                    this.Program.Tags = value;

                    base.SignalPropertyChanged( nameof(Tags) );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private ProgramViewModel Program => _itemToEdit as ProgramViewModel;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void Open( TreeItemViewModel itemToEdit )
        {
            if (_itemToEdit != null )
            {
                _itemToEdit.PropertyChanged -= OnProgramPropertyChanged;
            }
            base.Open( itemToEdit );

            this.SignalPropertyChanged( nameof(CommandLine) );
            this.SignalPropertyChanged( nameof(Tags) );
            //base.SignalPropertyChanged( "DiffersFromOriginal" );
            //base.SignalPropertyChanged( "NeedsRelaunch" );

            _itemToEdit = itemToEdit;
            _itemToEdit.PropertyChanged += OnProgramPropertyChanged;

            this.SignalPropertyChanged( nameof( this.ComputedCommandLine ) );

        }

        private void OnProgramPropertyChanged( object sender, System.ComponentModel.PropertyChangedEventArgs e )
        {
            if (e.PropertyName == nameof(ProgramViewModel.ComputedCommandLine))
            {
                this.SignalPropertyChanged( nameof( this.ComputedCommandLine ) );
            }
        }

        public void RefreshDiffersFromOriginal()
        {
            //base.SignalPropertyChanged("DiffersFromOriginal");
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected and Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void DoRelaunch()
        {
            this.SetCommandState();
        }

        protected override void DoReset()
        {
            this.SetCommandState();
        }

        protected override void SetCommandState()
        {
            base.SetCommandState();
        }
    }
}
