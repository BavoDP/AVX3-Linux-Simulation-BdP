using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class ItemSelectorViewModel<ItemT> : SelectorViewModel where ItemT : ItemViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ItemSelectorViewModel( IEnumerable<ItemT> options = null )
            : base()
        {
            this.Items = new ItemCollectionViewModel<ItemT>();

            if ( options != null )
            {
                foreach ( var option in options )
                {
                    this.Items.Add( option );
                }
            }

            this.Items.ItemSelectedHandler += this.OnItemSelected;
            this.Items.ItemDeselectedHandler += this.OnItemDeselected;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string Name => "ItemSelector";

        public ItemCollectionViewModel<ItemT> Items { get; }

        public ItemT SelectedItem => _selectedItem as ItemT;
        public ItemT PreviousItem => _previousItem as ItemT;

        public bool ItemIsSelected => this.ItemIsSelected<ItemT>();

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddOption( ItemT item )
        {
            this.Items.Add( item );
        }

        public void RemoveOption( ItemT toRemove )
        {
            foreach ( var option in this.Items.Items )
            {
                if ( option == toRemove )
                {
                    // Removing from an ItemCollectionViewModel while iterating
                    // over its Items is safe, as safe returns a new List every time
                    this.Items.Remove( option );
                    break;
                }
            }
        }

        public void SelectFirst()
        {
            if ( this.Items.Count > 0 )
            {
                this.Items.Items.ElementAt( 0 ).IsSelected = true;
            }
        }

        public void Select( ItemT toSelect )
        {
            foreach ( var item in this.Items.Items )
            {
                if ( item == toSelect )
                {
                    item.IsSelected = true;
                    break;
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool IgnoreSelectItem( ItemViewModel item ) => item == null;

        // This has to line up with the "ItemIsSelected" and "SelectedItem" properties we define above
        protected override string ItemTypeName( ItemViewModel item ) => "Item";

        protected override bool SelectParent() => false;

        protected override void DoSelectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                this.SignalItemSelected( item );
            }
        }

        protected override void DoDeselectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                this.SignalItemDeselected( item );
            }
        }
    }
}
