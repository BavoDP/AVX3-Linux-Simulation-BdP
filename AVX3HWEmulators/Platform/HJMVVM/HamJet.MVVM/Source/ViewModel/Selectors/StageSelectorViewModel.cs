using System.Linq;
using System.Threading.Tasks;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class StageSelectorViewModel : SelectorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public StageSelectorViewModel( StageCollectionViewModel stageCollection )
        {
            this.StageCollection = stageCollection;

            this.AddSelectionHandlers();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public StageCollectionViewModel StageCollection { get; set; }

        public StageViewModel SelectedStage => this.StageIsSelected ? ( _selectedItem as StageViewModel ) : null;

        public bool StageIsSelected => this.ItemIsSelected<StageViewModel>();

        public bool VisibleStageIsSelected
        {
            get
            {
                Record.Detail( $"StageSelected = {this.SelectedStage?.Label.Replace( "\n", "" )} IsVisible={this.SelectedStage?.IsVisible}", "VisibleStageIsSelected" );
                return ( this.ItemIsSelected<StageViewModel>() && this.SelectedStage.IsVisible );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddSelectionHandlers()
        {
            this.StageCollection.ItemSelectedHandler -= this.OnItemSelected;
            this.StageCollection.ItemSelectedHandler += this.OnItemSelected;
            this.StageCollection.ItemDeselectedHandler -= this.OnItemDeselected;
            this.StageCollection.ItemDeselectedHandler += this.OnItemDeselected;
        }

        public override void ClearSelectionHandlers()
        {
            this.StageCollection.ItemSelectedHandler -= this.OnItemSelected;
            this.StageCollection.ItemDeselectedHandler -= this.OnItemDeselected;
        }

        public void Select( StageViewModel stageToSelect )
        {
            // Find the stage we want in our collection if it's there ( and we're not asking to find a null stage )
            var selectingStage = this.StageCollection?.AllItems?.FirstOrDefault( stage => ( ( stageToSelect != null ) &&
                                                                                            ( stage == stageToSelect ) ) );

            if ( selectingStage != null )
            {
                selectingStage.IsSelected = true;
            }
            else
            {
                // YOU GET NOTHING! Good day sir!
                Record.Error( $"Unable to Select a null Stage", this.GetType().Name, outputToDebug: true );
            }
        }

        public void SelectFirst()
        {
            if ( this.StageCollection.Count > 0 )
            {
                this.StageCollection.AllItems.ElementAt( 0 ).IsSelected = true;
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool IgnoreSelectItem( ItemViewModel item )
        {
            // Ignore disabled stages
            return ( item is StageViewModel stage ) && ( stage.IsEnabled == false );
        }

        protected override bool SelectParent()
        {
            return false;
        }

        protected override string ItemTypeName( ItemViewModel item )
        {
            if ( item is StageViewModel )
            {
                // This Selector doesn't distinguish between different types of StageViewModel
                return "Stage";
            }
            else
            {
                // Should never be called for this Selector
                return item?.GetType().Name ?? string.Empty;
            }

        }

        protected override bool ClearSelectedItemIfNotSelectingParent()
        {
            return true;
        }

        protected override void DoSelectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                if ( item is StageViewModel stage && stage.AllowSelectionAction )
                {
                    stage.Select();
                    stage.Activate();

                    this.SignalItemSelected( item );
                }
            }
        }

        protected override void DoDeselectionAction( ItemViewModel item )
        {
            if ( item is StageViewModel stage && stage.AllowSelectionAction )
            {
                stage.Deselect();
                this.SignalItemDeselected( item );
            }
        }

        private void DoConfirmCancelProcedure( object sender, StageViewModel candidateForSelection, StageViewModel candidateForDeselection )
        {
            // Revert selection until we're sure we want to Select a new Stage, and don't signal Selection/Deselection yet
            candidateForSelection.AllowSelectionAction = false;
            candidateForDeselection.AllowSelectionAction = false;
            candidateForSelection.IsSelected = false;
            candidateForDeselection.IsSelected = true;
            candidateForSelection.AllowSelectionAction = true;
            candidateForDeselection.AllowSelectionAction = true;

            // We allow SelectionActions again, if the Dialogue response is positive, we need to trigger the events on IsSelected

            UserResponse<UserAnswer> response = QuestionDialogue.Ask( "Leaving this screen will cancel the current procedure.\n" +
                                                                      "\n" +
                                                                      "Do you wish to continue?\n" );
            if ( response.Value == UserAnswer.Yes )
            {
                candidateForDeselection.IsSelected = false;
                candidateForSelection.IsSelected = true;
                _selectedItem = candidateForSelection;

                // Involve base class handlers to complete the deselection and selection
                base.OnItemDeselected( sender, new ItemEventArgs( candidateForDeselection ) );
                base.OnItemSelected( sender, new ItemEventArgs( candidateForSelection ) );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public override void OnItemSelected( object sender, ItemEventArgs itemSelectedArgs )
        {
            StageViewModel candidateForSelection = itemSelectedArgs.Item as StageViewModel;
            StageViewModel candidateForDeselection = _selectedItem as StageViewModel;

            if ( candidateForSelection != null && ( candidateForSelection != candidateForDeselection ) )
            {
                if ( ( candidateForDeselection != null ) && ( candidateForDeselection.IsInProgress ) && ( candidateForSelection.IsEnabled ) )
                {
                    // Ask user to confirm that they want to switch stages and cancel the in-progress stage/procedure
                    Task.Run( () => this.DoConfirmCancelProcedure( sender, candidateForSelection, candidateForDeselection ) );
                }
                else
                {
                    base.OnItemSelected( sender, itemSelectedArgs );
                }
                this.SignalPropertyChanged( nameof( StageIsSelected ) );
                this.SignalPropertyChanged( nameof( VisibleStageIsSelected ) );
            }
        }

        public override void OnItemDeselected( object sender, ItemEventArgs itemSelectedArgs )
        {
            base.OnItemDeselected( sender, itemSelectedArgs );
            this.SignalPropertyChanged( nameof( StageIsSelected ) );
            this.SignalPropertyChanged( nameof( VisibleStageIsSelected ) );
        }

    }
}