using System;
using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Linq;

using HamJet.IPC.ProgramControl;

using HamJet.Models.Simulation;

namespace Launcher.ViewModel
{
    public class ProgramGroupViewModel : TreeItemViewModel
    {
        Collection<ProgramViewModel> _childPrograms;
        Collection<ProgramGroupViewModel> _childGroups;
        ProgramGroupModel _programGroup;
        private string _originalEnvironment;
        private string _lastRunEnvironment;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ProgramGroupViewModel( ProgramGroupModel programGroup, RunnerMode runnerMode, UserEnvironment userEnvironment )
            : this( programGroup, null, runnerMode, userEnvironment )
        {
        }

        private ProgramGroupViewModel( ProgramGroupModel programGroup, ProgramGroupViewModel parentGroup,
                                       RunnerMode runnerMode, UserEnvironment userEnvironment )
            : base( parentGroup )
        {
            _programGroup = programGroup;

            _childPrograms = new ObservableCollection<ProgramViewModel>(
                ( from program in _programGroup.ChildPrograms
                  select new ProgramViewModel( program, this, runnerMode, userEnvironment ) )
                 .ToList<ProgramViewModel>() );

            _childGroups = new Collection<ProgramGroupViewModel>(
                ( from childGroup in _programGroup.ChildGroups
                  select new ProgramGroupViewModel( childGroup, this, runnerMode, userEnvironment ) )
                 .ToList<ProgramGroupViewModel>() );

            foreach ( var program in _childPrograms )
            {
                _children.Add( program );

                program.PropertyChanged += this.OnChildPropertyChanged;
            }

            foreach ( var group in _childGroups )
            {
                _children.Add( group );

                group.PropertyChanged += this.OnChildPropertyChanged;
            }

            if ( parentGroup != null )
            {
                parentGroup.PropertyChanged += this.OnParentPropertyChanged;
            }

            _originalEnvironment = _programGroup.Environment;
            _lastRunEnvironment = _programGroup.Environment;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string Name
        {
            get => _programGroup.Name;

            set
            {
                _programGroup.Name = value;

                base.SignalPropertyChanged();
            }
        }

        public string Environment
        {
            get => _programGroup.Environment;

            set
            {
                _programGroup.Environment = value;

                base.SignalPropertyChanged();
            }
        }

        public override bool NeedsRelaunch => ( this.Environment != _lastRunEnvironment );

        public override bool DiffersFromOriginal => ( this.Environment != _originalEnvironment );

        public UInt32 NotRunningCount => this.CountStateInstances( ProgramState.NotRunning );

        public bool NotRunningCountIsVisible => ( this.NotRunningCount > 0 );

        public UInt32 RunningCount => this.CountStateInstances( ProgramState.Running );

        public bool RunningCountIsVisible => ( this.RunningCount > 0 );

        public UInt32 StoppedCount => this.CountStateInstances( ProgramState.Stopped );

        public bool StoppedCountIsVisible => ( this.StoppedCount > 0 );

        public UInt32 FailedToRunCount => this.CountStateInstances( ProgramState.FailedToRun );

        public bool FailedToRunCountIsVisible => ( this.FailedToRunCount > 0 );

        public UInt32 CrashedCount => this.CountStateInstances( ProgramState.Crashed );

        public bool CrashedCountIsVisible => ( this.CrashedCount > 0 );

        public UInt32 ForciblyKilledCount => this.CountStateInstances( ProgramState.ForciblyKilled );

        public bool ForciblyKilledCountIsVisible => ( this.ForciblyKilledCount > 0 );

        //////////////////////////////////////////////////////////////////////
        // Public Routines
        //////////////////////////////////////////////////////////////////////
        public ProgramGroupModel DeriveModel()
        {
            return _programGroup;
        }

        public void SnapshotEnvironment()
        {
            _lastRunEnvironment = _programGroup.Environment;
        }

        // Expand this node if it is the parent of further groups (i.e. a grandparent)
        // This has the effect of expanding the tree until all but the last parent(s) in the hierarchy are expanded
        public void ExpandIfGrandparent()
        {
            if (_childGroups.Count > 0)
            {
                this.IsExpanded = true;

                foreach (ProgramGroupViewModel programGroup in _childGroups)
                {
                    programGroup.ExpandIfGrandparent();
                }
            }
        }

        //////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private UInt32 CountStateInstances( ProgramState stateToCount )
        {
            UInt32 count = 0;

            foreach ( ProgramViewModel program in _childPrograms )
            {
                if ( program.ProgramState == stateToCount )
                {
                    count += 1;
                }
            }

            foreach ( ProgramGroupViewModel programGroup in _childGroups )
            {
                count += ( ( stateToCount == ProgramState.Running ) ? programGroup.RunningCount : 0 );
                count += ( ( stateToCount == ProgramState.NotRunning ) ? programGroup.NotRunningCount : 0 );
                count += ( ( stateToCount == ProgramState.FailedToRun ) ? programGroup.FailedToRunCount : 0 );
                count += ( ( stateToCount == ProgramState.Stopped ) ? programGroup.StoppedCount : 0 );
                count += ( ( stateToCount == ProgramState.Crashed ) ? programGroup.CrashedCount : 0 );
                count += ( ( stateToCount == ProgramState.ForciblyKilled ) ? programGroup.ForciblyKilledCount : 0 );
            }

            return count;
        }

        //////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnChildPropertyChanged( object sender, PropertyChangedEventArgs eventArgs )
        {
            if ( eventArgs.PropertyName == nameof(ProgramViewModel.ProgramState) )
            {
                this.SignalPropertyChanged( nameof(this.NotRunningCount) );
                this.SignalPropertyChanged( nameof(this.NotRunningCountIsVisible) );
                this.SignalPropertyChanged( nameof(this.RunningCount) );
                this.SignalPropertyChanged( nameof(this.RunningCountIsVisible) );
                this.SignalPropertyChanged( nameof(this.StoppedCount) );
                this.SignalPropertyChanged( nameof(this.StoppedCountIsVisible) );
                this.SignalPropertyChanged( nameof(this.FailedToRunCount) );
                this.SignalPropertyChanged( nameof(this.FailedToRunCountIsVisible) );
                this.SignalPropertyChanged( nameof(this.CrashedCount) );
                this.SignalPropertyChanged( nameof(this.CrashedCountIsVisible) );
                this.SignalPropertyChanged( nameof( this.ForciblyKilledCount ) );
                this.SignalPropertyChanged( nameof( this.ForciblyKilledCountIsVisible ) );
            }
            else if ( eventArgs.PropertyName == nameof(ProgramGroupViewModel.NotRunningCount) )
            {
                this.SignalPropertyChanged( nameof(this.NotRunningCount) );
                this.SignalPropertyChanged( nameof(this.NotRunningCountIsVisible) );
            }
            else if ( eventArgs.PropertyName == nameof(ProgramGroupViewModel.RunningCount) )
            {
                this.SignalPropertyChanged( nameof(this.RunningCount) );
                this.SignalPropertyChanged( nameof(this.RunningCountIsVisible) );
            }
            else if ( eventArgs.PropertyName == nameof(ProgramGroupViewModel.StoppedCount) )
            {
                this.SignalPropertyChanged( nameof(this.StoppedCount) );
                this.SignalPropertyChanged( nameof(this.StoppedCountIsVisible) );
            }
            else if ( eventArgs.PropertyName == nameof(ProgramGroupViewModel.FailedToRunCount) )
            {
                this.SignalPropertyChanged( nameof(this.FailedToRunCount) );
                this.SignalPropertyChanged( nameof(this.FailedToRunCountIsVisible) );
            }
            else if ( eventArgs.PropertyName == nameof(ProgramGroupViewModel.CrashedCount) )
            {
                this.SignalPropertyChanged( nameof(this.CrashedCount) );
                this.SignalPropertyChanged( nameof(this.CrashedCountIsVisible) );
            }
            else if ( eventArgs.PropertyName == nameof( ProgramGroupViewModel.ForciblyKilledCount ) )
            {
                this.SignalPropertyChanged( nameof( this.ForciblyKilledCount ) );
                this.SignalPropertyChanged( nameof( this.ForciblyKilledCountIsVisible ) );
            }
            else
            {
            }
        }
        private void OnParentPropertyChanged( object sender, PropertyChangedEventArgs eventArgs )
        {
            if ( eventArgs.PropertyName == nameof( Environment ) )
            {
                this.SignalPropertyChanged( nameof( Environment ) );
            }
        }
    }
}
