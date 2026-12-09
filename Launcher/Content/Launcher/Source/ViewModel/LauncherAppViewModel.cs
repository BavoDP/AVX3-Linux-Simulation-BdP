using System;
using System.Collections.ObjectModel;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Input;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.Diagnostics.App;
using HamJet.MVVM;

namespace Launcher.ViewModel
{
    public enum RunnerMode
    {
        Direct = 0,
        Indirect = 1,
        UserSelectable = 2
    }

    public class SimGroupsGeneratorInfo
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SimGroupsGeneratorInfo( string executablePath, string outputPath )
        {
            this.ExecutablePath = executablePath;
            this.OutputPath = outputPath;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string ExecutablePath { get; private set; }

        public string OutputPath { get; private set; }
    }

    public class LauncherAppViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Data
        ///////////////////////////////////////////////////////////////////////
        private ProgramTreeViewModel _programTree;

        private ProgramViewModelList _chosenPrograms;
        private ProgramViewModelList _allPrograms;

        private SimGroupsLoader _simGroupsLoader;

        private RunnerMode _runnerMode;

        private bool _runningPrograms;

        public event EventHandler HandleOpenSettings;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LauncherAppViewModel( RunnerMode runnerMode,
                                     SimGroupsGeneratorInfo generatorInfo,
                                     string nodeAppPath = @".",
                                     string hwEmulatorPath = @".",
                                     string busEmulatorPath = @"." )
        {
            Record.Info( "Creating AppViewModel", "LauncherAppViewModel" );

            _runnerMode = runnerMode;

            this.UserEnvironment = new UserEnvironment();

            _simGroupsLoader = new SimGroupsLoader( generatorInfo );

            _runningPrograms = false;

            // Create the program collections
            _allPrograms = new ProgramViewModelList();
            _chosenPrograms = new ProgramViewModelList();

            // Create Group/Program Editor View Models
            this.GroupEditor = new ProgramGroupEditorViewModel( _chosenPrograms );
            this.ProgramEditor = new ProgramEditorViewModel();

            this.ProgramEditor.PropertyChanged += OnProgramEditorPropertyChanged;

            this.LoadSimGroupsCommand = new CommandViewModel( "Load", new RelayCommand( param => this.HandleLoadSimGroupsCommand() ) );
            this.RunProgramCommand = new CommandViewModel( "Run", new RelayCommand( param => this.HandleRunProgramCommand() ) );
            this.HaltProgramCommand = new CommandViewModel( "Halt", new RelayCommand( param => this.HandleHaltProgramCommand() ) );
            this.ShowProgramCommand = new CommandViewModel( "Show", new RelayCommand( param => this.HandleShowProgramCommand() ) );
            this.HideProgramCommand = new CommandViewModel( "Hide", new RelayCommand( param => this.HandleHideProgramCommand() ) );
            this.SettingsCommand = new CommandViewModel( "Settings", new RelayCommand( param => this.HandleSettingsCommand() ) );
            this.SaveChangesCommand = new CommandViewModel("Save", new RelayCommand(param => this.HandleSaveChangesCommand()));

            this.SetCommandState();

            this.Open( runnerMode );

            Thread.Sleep( 800 );

            this.HideAllConsoles();
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel LoadSimGroupsCommand { get; private set; }

        private void HandleLoadSimGroupsCommand()
        {
            // First close all previous programs from the current tree
            this.Close();

            this.RootGroupIsVisible = false;
            base.SignalPropertyChanged( nameof( this.RootGroupIsVisible ) );

            var handleLoadSimGroupsTask = new Task( (Action)OnHandleLoadSimGroups );

            handleLoadSimGroupsTask.Start();
        }

        private void OnHandleLoadSimGroups()
        {
            if ( _simGroupsLoader.Load() )
            {
                // Reopen
                this.Open( _runnerMode );

                this.HideAllConsoles();
            }
            else
            {
                // Unable to load SimGroups - inform user
                this.RootGroupIsVisible = true;

                base.SignalPropertyChanged( nameof( this.RootGroupIsVisible ) );
            }

            this.SetCommandState();
        }

        public CommandViewModel RunProgramCommand { get; private set; }

        private void HandleRunProgramCommand()
        {
            var handleRunProgramTask = new Task( (Action)OnHandleRunProgram );

            handleRunProgramTask.Start();
        }

        private void OnHandleRunProgram()
        {
            _runningPrograms = true;

            _chosenPrograms.Run();

            if ( _chosenPrograms.Count > 1 )
            {
                Thread.Sleep( 1500 );

                this.HideAllConsoles();
            }

            this.SetCommandState();

            _runningPrograms = false;
        }

        public CommandViewModel HaltProgramCommand { get; private set; }

        private void HandleHaltProgramCommand()
        {
            var handleHaltProgramTask = new Task( (Action)OnHandleHaltProgram );

            handleHaltProgramTask.Start();
        }

        private void OnHandleHaltProgram()
        {
            _chosenPrograms.Halt();

            this.SetCommandState();
        }

        public CommandViewModel ShowProgramCommand { get; private set; }

        private void HandleShowProgramCommand()
        {
            _chosenPrograms.Show();

            this.SetCommandState();
        }

        public CommandViewModel HideProgramCommand { get; private set; }

        private void HandleHideProgramCommand()
        {
            _chosenPrograms.HideConsoles();

            this.SetCommandState();
        }

        public CommandViewModel SettingsCommand { get; private set; }

        private void HandleSettingsCommand()
        {
            this.HandleOpenSettings?.Invoke(this, new EventArgs() );
        }

        public CommandViewModel SaveChangesCommand { get; private set; }

        private void HandleSaveChangesCommand()
        {
            //FileManager.SaveToFile(_programTree.DeriveModel(), _configXMLFileAndPath);

            this.ProgramEditor.RefreshDiffersFromOriginal();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        // Make the RootGroup available to the view to bind to
        public ObservableCollection<ProgramGroupViewModel> RootGroup
        {
            get { return _programTree?.FirstChildGroups; }
        }

        public bool RootGroupIsVisible { get; private set; }

        // Group/Program Editors
        public ProgramGroupEditorViewModel GroupEditor { get; private set; }

        public ProgramEditorViewModel ProgramEditor { get; private set; }

        public bool ChangesToSave
        {
            get { return _allPrograms.ChangesToSave; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private bool CtrlPressed
        {
            get { return System.Windows.Input.Keyboard.IsKeyDown( Key.LeftCtrl ); }
        }

        public UserEnvironment UserEnvironment { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Close()
        {
            // Halt anything that might be running...
            _allPrograms.Halt();

            _allPrograms.Clear();
            _chosenPrograms.Clear();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Open( RunnerMode runnerMode )
        {
            // Create a program tree using the data model
            _programTree = new ProgramTreeViewModel( _simGroupsLoader.RootProgramGroup, runnerMode, this.UserEnvironment );

            // Expand first level of the tree
            foreach ( ProgramGroupViewModel programGroup in _programTree.FirstChildGroups )
            {
                programGroup.IsExpanded = true;
            }

            _allPrograms.AddItem( this.RootGroup[0] );

            this.AddHandlers( _programTree.FirstChildGroups[0] );

            this.RootGroupIsVisible = true;

            // Expand Grandparents
            foreach (ProgramGroupViewModel group in this.RootGroup)
            {
                group.ExpandIfGrandparent();
            }

            // Notify the view that a new group has been loaded
            base.SignalPropertyChanged( nameof( this.RootGroup ) );
            base.SignalPropertyChanged( nameof( this.RootGroupIsVisible ) );
        }

        private void SetCommandState()
        {
            this.LoadSimGroupsCommand.IsEnabled = true;

            this.RunProgramCommand.IsEnabled = ( _chosenPrograms.NonRunningCount > 0 );
            this.HaltProgramCommand.IsEnabled = ( _chosenPrograms.RunningCount > 0 );

            this.ShowProgramCommand.IsEnabled = ( ( _chosenPrograms.HiddenCount > 0 ) &&
                                                  ( ( _chosenPrograms.RunningCount > 0 ) || ( _chosenPrograms.IndirectRunnerCount > 0 ) ) );

            this.HideProgramCommand.IsEnabled = ( ( _chosenPrograms.NotHiddenCount > 0 ) &&
                                                  ( ( _chosenPrograms.RunningCount > 0 ) || ( _chosenPrograms.IndirectRunnerCount > 0 ) ) );

            this.SaveChangesCommand.IsEnabled = false;
        }

        private void HideAllConsoles()
        {
            _chosenPrograms.HideConsoles();
        }

        private void AddHandlers( ProgramGroupViewModel group )
        {
            // Process current group
            group.ItemChosenHandler += this.OnGroupChosen;
            group.ItemUnchosenHandler += this.OnGroupUnchosen;

            // Process children recursively
            foreach ( var child in group.Children )
            {
                if ( child is ProgramGroupViewModel )
                {
                    this.AddHandlers( ( child as ProgramGroupViewModel ) );
                }
                else if ( child is ProgramViewModel )
                {
                    child.ItemChosenHandler += this.OnProgramChosen;
                    child.ItemUnchosenHandler += this.OnProgramUnchosen;
                    child.PropertyChanged += this.OnProgramPropertyChanged;
                }
            }
        }

        private void UpdateTreeView( TreeItemViewModel item, bool isChosen )
        {
            if ( this.CtrlPressed )
            {
                if ( isChosen )
                {
                    // Toggle the item and set its children to this value
                    this.ChooseItemAndChildren( item, !item.IsChosen );
                }
                else
                {
                    // We don't care about the unselected treeview event
                }
            }
            else
            {
                // Unchoose previous items
                this.ChooseItemAndChildren( RootGroup[0], false );

                // Choose/unchoose item and its children
                this.ChooseItemAndChildren( item, isChosen );
            }
        }

        private void ChooseItemAndChildren( TreeItemViewModel item, bool isChosen )
        {
            item.IsChosen = isChosen;

            foreach ( var child in item.Children )
            {
                this.ChooseItemAndChildren( child, isChosen );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnProgramEditorPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof(ProgramEditorViewModel.DiffersFromOriginal) )
            {
                base.SignalPropertyChanged( nameof(ChangesToSave) );
            }
        }

        private void OnProgramChosen( object sender, EventArgs eventArgs )
        {
            if ( !_runningPrograms )
            {
                var program = sender as ProgramViewModel;

                bool ok = true;

                if ( this.CtrlPressed )
                {
                    // Add programs to existing list
                    if ( program.IsChosen )
                    {
                        ok &= _chosenPrograms.RemoveItem( program );
                    }
                    else
                    {
                        ok &= _chosenPrograms.AddItem( program );
                    }
                }
                else
                {
                    // Remove all previous programs as we are selecting something new
                    ok &= _chosenPrograms.RemoveItem( this.RootGroup[0] );
                    ok &= _chosenPrograms.AddItem( program );

                    this.ProgramEditor.Open( program );
                }

                if ( ok )
                {
                    this.UpdateTreeView( program, true );
                }

                this.SetCommandState();
            }
        }

        private void OnProgramUnchosen( object sender, EventArgs eventArgs )
        {
            var program = sender as ProgramViewModel;

            this.ProgramEditor.Close();

            this.UpdateTreeView( program, false ); // Causing unchoosing twice

            this.SetCommandState();
        }

        private void OnGroupChosen( object sender, EventArgs eventArgs )
        {
            if ( !_runningPrograms )
            {
                var group = sender as ProgramGroupViewModel;

                bool ok = true;

                // Update the Program List
                if ( this.CtrlPressed )
                {
                    if ( group.IsChosen )
                    {
                        ok &= _chosenPrograms.RemoveItem( group );
                    }
                    else
                    {
                        ok &= _chosenPrograms.AddItem( group );
                    }
                }
                else
                {
                    // Remove all previous commands as we are selecting something new
                    ok &= _chosenPrograms.RemoveItem( this.RootGroup[0] );
                    ok &= _chosenPrograms.AddItem( group );

                    this.GroupEditor.Open( group );
                }

                if ( ok )
                {
                    // Update the treeview
                    this.UpdateTreeView( group, true );
                }

                this.SetCommandState();
            }
        }

        private void OnGroupUnchosen( object sender, EventArgs eventArgs )
        {
            var group = sender as ProgramGroupViewModel;

            this.GroupEditor.Close();

            // Update the treeview
            // Causes unchoosing twice
            this.UpdateTreeView( group, false );

            this.SetCommandState();
        }

        private void OnProgramPropertyChanged( object sender, PropertyChangedEventArgs eventArgs )
        {
            if ( eventArgs.PropertyName == nameof(ProgramViewModel.ProgramState) )
            {
                SetCommandState();
            }
        }
    }
}
