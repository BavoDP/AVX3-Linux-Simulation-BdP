using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Threading;
using HamJet.IPC.ProgramControl;
using HamJet.Models.Simulation;

namespace Launcher.ViewModel
{
    public class ProgramViewModel : TreeItemViewModel
    {
        private ProgramModel _programModel;
        private ProgramRunner _programRunner;
        private bool _restart;
        private bool _useIndirectRunner;
        private RunnerMode _runnerMode;
        private string _fullProgramName;
        private Environment _environment;
        private UserEnvironment _userEnvironment;
        private bool _environmentChanged = false;
        private readonly object _environmentLock = new object();

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProgramViewModel( ProgramModel programModel, ProgramGroupViewModel parentGroup,
                                 RunnerMode runnerMode, UserEnvironment userEnvironment )
            : base( parentGroup )
        {
            _programModel = programModel;
            _runnerMode = runnerMode;
            _useIndirectRunner = ( runnerMode == RunnerMode.Indirect );

            OriginalCommandLine = programModel.CommandLine;
            LastRunCommandLine = OriginalCommandLine;
            _restart = false;

            _isProgram = true;

            string parentName = String.Empty;
            string grandParentName = String.Empty;

            if ( this.Parent != null )
            {
                parentName = this.Parent.Name;

                if ( this.Parent.Parent != null )
                {
                    grandParentName = this.Parent.Parent.Name;
                }
            }


            _fullProgramName = $"{grandParentName}-{parentName}-{programModel.Name}";

            if ( ( _programModel.Type == ProgramType.NodeApp ) ||
                 ( _programModel.Type == ProgramType.BusEmulator ) )
            {
                this.OptionalFlagIsVisible = ( runnerMode == RunnerMode.UserSelectable );
            }

            _userEnvironment = userEnvironment;
            _userEnvironment.HandleEnvironmentChanged += this.OnUserEnvironmentChanged;

            _environment = new Environment();

            this.UpdateEnvironment();
            this.CreateProgramRunner();

            parentGroup.PropertyChanged += this.OnParentGroupPropertyChanged;

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string Name
        {
            get => _programModel.Name;

            set => _programModel.Name = value;
        }

        public ProgramType Type => _programModel.Type;

        public bool IsHidden => _programRunner.IsHidden;

        public bool RunnerIsIndirect => _programRunner is IndirectProgramRunner;

        public string CommandLine
        {
            get => _programModel.CommandLine;
            set
            {
                _programModel.CommandLine = value;
                _programRunner.CommandLine = value;
            }
        }

        public string OriginalCommandLine { get; private set; }

        public string LastRunCommandLine { get; private set; }

        public void SetNewOriginal()
        {
            // call when saving to get rid of the "reset" flag
            OriginalCommandLine = this.CommandLine;
            //this.DiffersFromOriginal = false;
        }

        public string Tags
        {
            get => _programModel.Tags;
            set => _programModel.Tags = value;
        }

        public ProgramState ProgramState => _programRunner.ProgramState;

        // Defines start order as DevTools, then BusEmulator, HWEmulator and finally NodeApps
        public int StartOrder => ProgramType.DevTool - _programModel.Type;

        public bool UseIndirectRunner
        {
            get => _useIndirectRunner;
            set
            {
                if ( _useIndirectRunner != value )
                {
                    _useIndirectRunner = value;

                    base.SignalPropertyChanged( nameof( this.UseIndirectRunner ) );
                }
            }
        }

        public string ComputedCommandLine => _environment.ReplaceVariables( this.CommandLine );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Run()
        {
            if ( _programRunner.ProgramState != ProgramState.Running )
            {
                if ( ( ( _programRunner is DirectProgramRunner ) && ( _useIndirectRunner ) ) ||
                     ( ( _programRunner is IndirectProgramRunner ) && ( !_useIndirectRunner ) ) ||
                     ( _environmentChanged ) )
                {
                    this.CreateProgramRunner();
                }

                _programRunner.Run();
            }
        }

        public void Halt()
        {
            _programRunner.Halt();
        }

        public void Show()
        {
            _programRunner.Show();
        }

        public void Hide()
        {
            _programRunner.Hide();
        }

        public void Restart()
        {
            _restart = true;
            _programRunner.Halt();

        }

        ///////////////////////////////////////////////////////////////////////
        // Protected and Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void OnOptionalFlagIsUpdated()
        {
            _useIndirectRunner = this.OptionalFlagIsChecked;
        }

        private void CreateProgramRunner()
        {
            lock ( _environmentLock )
            {
                if ( ( _programModel.Type == ProgramType.NodeApp ) ||
                     ( _programModel.Type == ProgramType.BusEmulator ) )
                {
                    // NOTE: "Indirect" Runner mode is not used any more unless you specifically allow it on the command line.
                    // Everything currently defaults to 'Direct'.
                    if ( _useIndirectRunner )
                    {
                        _programRunner = new IndirectProgramRunner( _programModel.Name, _fullProgramName,
                                                                    this.ComputedCommandLine, "" );
                    }
                    else
                    {

                        _programRunner = new DirectProgramRunner( this.ComputedCommandLine );
                    }

                    Thread.Sleep( 50 );

                    _programRunner.Hide();
                }
                else
                {
                    _programRunner = new DirectProgramRunner( this.ComputedCommandLine );
                }
                _programRunner.ProgramStateChanged += this.OnProgramStateChanged;
                _environmentChanged = false;
            }
        }

        private void UpdateEnvironment()
        {
            lock( _environmentLock )
            {
                var parent = this.Parent as ProgramGroupViewModel;
                _environment = new Environment();
                // Walk up the tree, adding all the parents environment variables
                // If the parents environment contains variables defined in a child
                // give precedence to the parent
                while ( parent != null )
                {
                    _environment.AddEnvironmentString( parent.Environment );
                    parent = parent.Parent as ProgramGroupViewModel;
                }
                // User environment overrides everything
                _environment.AddEnvironmentString( _userEnvironment.Environment );
                // PENDING - Would be better to have a top level Global Environment that this came from
                _environment.Set( "WORKING_DIRECTORY", System.IO.Directory.GetCurrentDirectory() );
                _environmentChanged = true;
                this.SignalPropertyChanged( nameof( ComputedCommandLine ) );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnProgramStateChanged( object sender, EventArgs eventArgs )
        {
            if ( sender is ProgramRunner program )
            {
                if ( program.ProgramState == ProgramState.Running )
                {
                    LastRunCommandLine = this.CommandLine;
                }
                else
                {
                    if ( _restart )
                    {
                        this.Run();

                        _restart = false;
                    }
                }

                base.SignalPropertyChanged( nameof( ProgramState ) );
            }
        }

        private void OnParentGroupPropertyChanged( object sender, PropertyChangedEventArgs args )
        {
            if ( args.PropertyName == nameof(ProgramGroupViewModel.Environment))
            {
                this.UpdateEnvironment();
            }
        }

        private void OnUserEnvironmentChanged( object sender, EventArgs args )
        {
            this.UpdateEnvironment();
        }
    }
}