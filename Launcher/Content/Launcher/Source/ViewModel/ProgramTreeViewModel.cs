using System.Collections.ObjectModel;

using HamJet.MVVM.ViewModel;

using HamJet.Models.Simulation;

namespace Launcher.ViewModel
{
    public class ProgramTreeViewModel : BaseViewModel
    {
        ProgramGroupViewModel _rootProgramGroup;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProgramTreeViewModel( ProgramGroupModel rootProgramGroup, RunnerMode runnerMode, UserEnvironment userEnvironment )
        {
            _rootProgramGroup = new ProgramGroupViewModel( rootProgramGroup, runnerMode, userEnvironment );

            FirstChildGroups = new ObservableCollection<ProgramGroupViewModel>( new ProgramGroupViewModel[] { _rootProgramGroup } );

            base.SignalPropertyChanged( nameof( this.FirstChildGroups ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        // Return a collection containing the first program group
        // in the tree, to which the TreeView can bind.
        public ObservableCollection<ProgramGroupViewModel> FirstChildGroups { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public ProgramGroupModel DeriveModel()
        {
            return _rootProgramGroup.DeriveModel();
        }
    }
}
