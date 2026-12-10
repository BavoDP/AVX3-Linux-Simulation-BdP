using System;
using System.IO;
using System.Collections.Concurrent;
using System.Linq;

namespace HamJet.MVVM.ViewModel
{
    public class OptionCollectionViewModel : CollectionViewModel<OptionViewModel>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public OptionCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<OptionViewModel>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void RestrictOptions( string[] options )
        {
            foreach ( OptionViewModel option in base.InternalItems )
            {
                if ( options.Contains( option.Text ) )
                {
                    option.IsRestricted = true;
                }
            }
        }

        public void ShowOptions( string[] options )
        {
            foreach ( OptionViewModel option in base.InternalItems )
            {
                if ( options.Contains( option.Text ) )
                {
                    option.IsVisible = true;
                }
            }

            base.SignalPropertyChanged( "Items" );
        }

        public void HideOptions( string[] options )
        {
            foreach ( OptionViewModel option in base.InternalItems )
            {
                if ( options.Contains( option.Text ) )
                {
                    option.IsVisible = false;
                }
            }

            base.SignalPropertyChanged( "Items" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool ItemsMatch( OptionViewModel item1, OptionViewModel item2 )
        {
            return ( item1.Text == item2.Text );
        }
    }
}
