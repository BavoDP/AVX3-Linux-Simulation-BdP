using System;
using System.Collections.Generic;
using System.Linq;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class OptionSelectorViewModel : SelectorViewModel
    {
        private bool _ignoreDeselection;
        private bool _internalReselection;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public EventHandler OptionSelectedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public OptionSelectorViewModel( IEnumerable<string> options = null )
            : base()
        {
            _ignoreDeselection = false;
            _internalReselection = false;

            this.OptionCollection = new OptionCollectionViewModel();

            if ( options != null )
            {
                foreach ( string option in options )
                {
                    this.OptionCollection.Add( new OptionViewModel( option ) );
                }
            }

            this.OptionCollection.ItemSelectedHandler += this.OnOptionSelected;
            this.OptionCollection.ItemDeselectedHandler += this.OnOptionDeselected;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string Name => "OptionSelector";

        public OptionCollectionViewModel OptionCollection { get; }

        public OptionViewModel SelectedOption => this.OptionIsSelected ? _selectedItem as OptionViewModel: null;

        public bool OptionIsSelected => this.ItemIsSelected<OptionViewModel>();

        public OptionViewModel PreviousOption => this.OptionWasSelected ? _previousItem as OptionViewModel : null;

        public bool OptionWasSelected => base.ItemWasSelected<OptionViewModel>();

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        // Add an option, but only if it is not already in the collection.
        public void AddOption( string optionLabel )
        {
            if ( !this.OptionCollection.Items.Any( option => option.Text == optionLabel ) )
            {
                this.OptionCollection.Add( new OptionViewModel( optionLabel ) );
            }
        }

        public void RemoveOption( string optionLabel )
        {
            foreach ( OptionViewModel option in this.OptionCollection.Items )
            {
                if ( option.Text == optionLabel )
                {
                    this.OptionCollection.Remove( option );
                    break;
                }
            }
        }

        public void SelectFirst()
        {
            if ( this.OptionCollection.Count > 0 )
            {
                this.OptionCollection.Items.ElementAt( 0 ).IsSelected = true;
            }
        }

        public void Select( string optionToSelect )
        {
            foreach ( OptionViewModel option in this.OptionCollection.Items )
            {
                if ( option.Text == optionToSelect )
                {
                    if ( option.IsSelected )
                    {
                        this.OptionSelectedHandler?.Invoke( this, EventArgs.Empty );
                    }
                    else
                    {
                        option.IsSelected = true;
                    }
                    break;
                }
            }
        }

        public void Enable()
        {
            foreach ( OptionViewModel option in this.OptionCollection.Items )
            {
                option.IsEnabled = true;
            }
        }

        public void Disable()
        {
            foreach ( OptionViewModel option in this.OptionCollection.Items )
            {
                option.IsEnabled = false;
            }
        }

        public void Enable( string optionToEnable )
        {
            foreach ( OptionViewModel option in this.OptionCollection.Items )
            {
                if ( option.Text == optionToEnable )
                {
                    option.IsEnabled = true;
                    break;
                }
            }
        }

        public void Disable( string optionToDisable )
        {
            foreach ( OptionViewModel option in this.OptionCollection.Items )
            {
                if ( option.Text == optionToDisable )
                {
                    option.IsEnabled = false;
                    break;
                }
            }
        }

        public void Show( string optionToShow )
        {
            this.OptionCollection.ShowOptions( new string[] { optionToShow }  );
        }

        public void Hide( string optionToHide )
        {
            this.OptionCollection.HideOptions( new string[] { optionToHide } );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool IgnoreSelectItem( ItemViewModel item )
        {
            bool ignore = false;

            var option = item as OptionViewModel;

            if ( option != null )
            {
                if ( !option.IsEnabled )
                {
                    ignore = true;
                }
            }

            return ignore;
        }

        protected override void DoSelectionAction( ItemViewModel item )
        {
            this.OptionSelectedHandler?.Invoke( this, EventArgs.Empty );
        }

        //////////////////////////////////////////////////////////////////////////////////////
        // Event Handlers
        //////////////////////////////////////////////////////////////////////////////////////
        private void OnOptionSelected( object sender, ItemEventArgs itemSelectedArgs )
        {
            ItemViewModel item = itemSelectedArgs.Item;

            if ( item != null )
            {
                if ( this.TraceOn )
                {
                    Record.Detail( "ITEM selected", "Selection" );
                }

                if ( _internalReselection )
                {
                    if ( this.TraceOn )
                    {
                        Record.Detail( "INTERNAL RESELECTION", "Selection" );
                    }

                    _internalReselection = false;
                }
                else
                {
                    if ( this.IgnoreSelectItem( item ) )
                    {
                        // An item that is to be ignored has been selected and had its IsSelected flag set to true.
                        //
                        // The WPF code will automatically set the IsSelected flag of the currently selected item
                        // to false to deselect it. The _ignoreDeselection flag needs to be set to false so that
                        // the OnOptionDeselected routine does not do anything.
                        //
                        // Also because the call to OnOptionDeselected, triggered by assigning IsSelected to false,
                        // is run off a background task thread it is necessary to synchronise by waiting for
                        // the call to OnOptionDeselected to complete before continuing.
                        //
                        // It is then necessary to clear the IsSelected flag of the ignored item and wait for
                        // the call to OnOptionDeselected to complete again.
                        //
                        // Finally the IsSelected flag of the currently selected item must be set back to true
                        // to reflect the fact that the select of the ignored item has been rejected. The
                        // _internalReselection flag is set so that the only change is to the IsSelected flag
                        // and the rest of OnOptionSelected routine is not run.

                        // Ignore deselection events.
                        _ignoreDeselection = true;

                        if ( _selectedItem != null )
                        {
                            // Wait for automatic deselection to complete.
                            _deselectComplete.WaitOne( 1000 );
                        }

                        // Need to clear the IsSelected flag of the ignored item and wait for the
                        // deselection to complete.
                        item.IsSelected = false;

                        _deselectComplete.WaitOne( 1000 );

                        if ( _selectedItem != null )
                        {
                            // Need to set the IsSelected flag back to true for the currently selected item.
                            _internalReselection = true;

                            _selectedItem.IsSelected = true;
                        }

                        // Allow deselection events to be handled again.
                        _ignoreDeselection = false;
                    }
                    else
                    {
                        if ( item != _selectedItem )
                        {
                            // Selecting a new item
                            _previousItem = _selectedItem;
                            _selectedItem = item;

                            if ( _previousItem != null )
                            {
                                _previousItem.IsSelected = false;

                                // Make sure that the deselection of the previous item completes before
                                // continuing with the selection of the new item. This is necessary because
                                // the OnItemDeselected event triggered by assigning IsSelected to false
                                // is run off a BackgroundWorker thread.

                                _deselectComplete.WaitOne( 1000 );
                            }

                            this.DoSelectionAction( item );

                            if ( _previousItem != null )
                            {
                                base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( _previousItem ) ) );
                                base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( _previousItem ) ) );
                            }

                            if ( _selectedItem != null )
                            {
                                base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( _selectedItem ) ) );
                                base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( _selectedItem ) ) );
                            }
                        }
                    }
                }
            }
        }

        private void OnOptionDeselected( object sender, ItemEventArgs itemSelectedArgs )
        {
            ItemViewModel item = itemSelectedArgs.Item;

            if ( this.TraceOn )
            {
                Record.Detail( "ITEM deselected", "Selection" );
            }

            if ( !_ignoreDeselection )
            {
                if ( this.TraceOn )
                {
                    Record.Detail( "ALLOWED", "Selection" );
                }

                if ( this.SelectParent() )
                {
                    // If item is the currently selected item then we are deselecting the selected item so
                    // we need to select the parent item so that something is selected, otherwise we are
                    // deselecting a previously selected item and a new item has already been selected so
                    // we don't have to select the parent
                    if ( item == _selectedItem )
                    {
                        if ( this.SkipParent( item ) )
                        {
                            // select the parent of the parent instead
                            _selectedItem = item.Parent.Parent;
                        }
                        else
                        {
                            _selectedItem = item.Parent;
                        }

                        if ( _selectedItem != null )
                        {
                            _selectedItem.IsSelected = true;
                        }
                    }
                }

                if ( item != null )
                {
                    this.DoDeselectionAction( item );

                    base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( item ) ) );
                    base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( item ) ) );
                }

                if ( _selectedItem != null )
                {
                    base.SignalPropertyChanged( String.Format( "{0}IsSelected", this.ItemTypeName( _selectedItem ) ) );
                    base.SignalPropertyChanged( String.Format( "Selected{0}", this.ItemTypeName( _selectedItem ) ) );
                }
            }

            _deselectComplete.Set();
        }
    }
}

