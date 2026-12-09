using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Collections.Specialized;
using System.Linq;
using System.Windows;

namespace HamJet.MVVM.ViewModel
{
    public class PaginatorVM<T> : BaseViewModel
    {
        public EventHandler CurrentPageChanged;

        private int _lastPage = 1;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public PaginatorVM( int maxItemsPerPage )
        {
            this.MaxItemsPerPage = maxItemsPerPage;

            this.PreviousPageCommand = new CommandViewModel( "Previous", new RelayCommand( param => this.HandlePreviousPageCommand() ) );
            this.NextPageCommand = new CommandViewModel( "Next", new RelayCommand( param => this.HandleNextPageCommand() ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////


        public CommandViewModel PreviousPageCommand { get; }

        private void HandlePreviousPageCommand()
        {
            this.HandlePageChange( doNext: false );
        }

        public CommandViewModel NextPageCommand { get; }

        private void HandleNextPageCommand()
        {
            this.HandlePageChange( doNext: true );
        }


        // If doNext is false, we shall assume we are doing Previous
        private void HandlePageChange( bool doNext )
        {
            var nextValue = doNext ? ( this.CurrentPage + 1 ) : ( this.CurrentPage - 1 );

            // Safety check - don't drop off the end of the available pages
            if ( ( nextValue < 1 ) || ( nextValue > _lastPage ) )
            {
                return;
            }

            this.CurrentPage = nextValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Properties
        ///////////////////////////////////////////////////////////////////////

        public int MaxItemsPerPage { get; }

        public int CurrentPage
        {
            get;
            set
            {
                if ( base.SetProperty( ref field, value ) )
                {
                    this.CurrentPageChanged?.Invoke( this, EventArgs.Empty );
                }
            }
        } = 1;

        public bool IsVisible
        {
            get;
            private set => base.SetProperty( ref field, value );
        } = false;

        public string CurrentPageText => $"/ {_lastPage}";

        public int CurrentPageItemCount => this.CurrentPageItems.Count();

        public ObservableCollection<int> SelectablePageNumbers { get; } = new ObservableCollection<int>();

        public ObservableCollection<T> CurrentPageItems { get; } = new ObservableCollection<T>();


        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////

        public void UpdateVisibility( int allSourceItemCount )
        {
            this.IsVisible = ( allSourceItemCount > this.MaxItemsPerPage );
        }

        public void Refresh( IEnumerable<T> sourceItems )
        {
            this.UpdateLastPage( sourceItems.Count() );
            this.RefreshSelectablePageNumbers();
            this.RefreshCurrentPage( sourceItems );

            // Set the current page to the last page
            // if the number of available pages has shrunk lower than the current page
            if ( this.CurrentPage > _lastPage )
            {
                this.CurrentPage = _lastPage;
            }
        }

        public void RefreshCurrentPage( IEnumerable<T> sourceItems )
        {
            Application.Current.Dispatcher.Invoke( () =>
            {
                this.CurrentPageItems.Clear();

                var indexableSourceItems = sourceItems.ToArray();
                var sourceItemCount = indexableSourceItems.Length;

                if ( sourceItemCount == 0 )
                {
                    // No visible items - nothing else to do
                    return;
                }

                // Else we have visible items
                if ( sourceItemCount <= this.MaxItemsPerPage )
                {
                    // Only have one page worth of items - easy
                    foreach ( var item in sourceItems )
                    {
                        this.CurrentPageItems.Add( item );
                    }
                }
                else
                {
                    // Find the items for this page based on the current index
                    // ie, page 1, 20 max : 1 - 1 = 0, 0 * 20 = 0; First index is 0
                    // ie, page 2, 20 max : 2 - 1 = 1, 1 * 20 = 20; First index is 20
                    // and so it goes
                    int firstIndex = ( ( this.CurrentPage - 1 ) * this.MaxItemsPerPage );
                    // ie, page 1, 20 max : 1 * 20 = 20; Last index is 20
                    // ie, page 2, 20 max : 2 * 20 = 40; Last index is 40
                    // and so it goes
                    // The actual last index could either be the Max or the end of the source items
                    int lastPossibleIndex = ( this.CurrentPage * this.MaxItemsPerPage );

                    // Now add the items for the current page
                    for ( int i = 0; i < sourceItemCount; i++ )
                    {
                        if ( ( i >= firstIndex ) && ( i < lastPossibleIndex ) )
                        {
                            this.CurrentPageItems.Add( indexableSourceItems[i] );
                        }
                    }
                }
            } );

            // Reset the current page if we're on the first page
            if ( _lastPage < 2 )
            {
                this.CurrentPage = 1;
            }


            this.SignalPropertyChanged( nameof( this.CurrentPageItems ) );
            this.SignalPropertyChanged( nameof( this.CurrentPageText ) );
            this.SignalPropertyChanged( nameof( this.CurrentPageItemCount ) );
            this.SetCommandState();
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////

        private void UpdateLastPage( int sourceItemCount )
        {
            _lastPage = (int)Math.Ceiling( ( sourceItemCount / (double)this.MaxItemsPerPage ) );
        }

        private void RefreshSelectablePageNumbers()
        {
            Application.Current.Dispatcher.Invoke( () =>
            {
                this.SelectablePageNumbers.Clear();

                for ( int i = 1; i <= _lastPage; i++ )
                {
                    this.SelectablePageNumbers.Add( i );
                }
            } );

            // This makes sure the selected item is updated in the view's combobox
            this.SignalPropertyChanged( nameof( this.CurrentPage ) );
            this.SignalPropertyChanged( nameof( this.SelectablePageNumbers ) );
        }

        private void SetCommandState()
        {
            bool multiplePages = ( _lastPage > 1 );
            // Enabled if there is more than one page and we are not on the first page
            this.PreviousPageCommand.IsEnabled = ( multiplePages && ( this.CurrentPage != 1 ) );

            // Enabled if there is more than one page and we are not on the last page
            this.NextPageCommand.IsEnabled = ( multiplePages && ( this.CurrentPage != _lastPage ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
