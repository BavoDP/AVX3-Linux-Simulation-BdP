using System;
using System.Linq;

namespace HamJet.MVVM.ViewModel
{
    public class SequenceSelectorViewModel : SelectorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SequenceSelectorViewModel( SequenceCollectionViewModel sequenceCollection )
        {
            this.SequenceCollection = sequenceCollection;

            this.AddSelectionHandlers();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public SequenceCollectionViewModel SequenceCollection { get; set; }

        public SequenceViewModel SelectedSequence
        {
            get
            {
                if ( this.SequenceIsSelected )
                {
                    return _selectedItem as SequenceViewModel;
                }
                else
                {
                    return null;
                }
            }
        }

        public bool SequenceIsSelected
        {
            get => this.ItemIsSelected<SequenceViewModel>();
        }

        public ItemViewModel PreviousSelectedItem
        {
            get => _previousItem;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddSelectionHandlers()
        {
            this.SequenceCollection.ItemSelectedHandler -= this.OnItemSelected;
            this.SequenceCollection.ItemSelectedHandler += this.OnItemSelected;
            this.SequenceCollection.ItemDeselectedHandler -= this.OnItemDeselected;
            this.SequenceCollection.ItemDeselectedHandler += this.OnItemDeselected;
        }

        public override void ClearSelectionHandlers()
        {
            this.SequenceCollection.ItemSelectedHandler -= this.OnItemSelected;
            this.SequenceCollection.ItemDeselectedHandler -= this.OnItemDeselected;
        }

        public void SelectFirst()
        {
            if ( this.SequenceCollection.Count > 0 )
            {
                this.SequenceCollection.Items.ElementAt( 0 ).IsSelected = true;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool IgnoreSelectItem( ItemViewModel item )
        {
            return false;
        }

        protected override bool SelectParent()
        {
            return false;
        }
        protected override string ItemTypeName( ItemViewModel item )
        {
            string typeName = item.GetType().BaseType.Name;

            return typeName.Replace( "ViewModel", String.Empty );

        } // ItemTypeName

        protected override bool ClearSelectedItemIfNotSelectingParent()
        {
            return true;
        }

        protected override void DoSelectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                if ( item is SequenceViewModel )
                {
                    var sequence = item as SequenceViewModel;

                    sequence.Select();

                    this.SignalItemSelected( item );
                }
            }
        }

        protected override void DoDeselectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                if ( item is SequenceViewModel )
                {
                    var sequence = item as SequenceViewModel;

                    sequence.Deselect();

                    this.SignalItemDeselected( item );
                }
            }
        }
    }
}