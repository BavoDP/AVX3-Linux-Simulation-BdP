using System;
using System.Collections.Concurrent;

namespace HamJet.MVVM.ViewModel
{
    public class TextCollectionViewModel : CollectionViewModel<TextItemViewModel>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public TextCollectionViewModel()
            : base()
        {
            base.InternalItems = new BlockingCollection<TextItemViewModel>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddText( string text )
        {
            base.Add( new TextItemViewModel( text ) );
        }

        public void Append( string prefix, TextCollectionViewModel textCollectionToAppend )
        {
            foreach ( TextItemViewModel item in textCollectionToAppend.Items )
            {
                base.Add( new TextItemViewModel( $"{prefix}{item.Text}" ) );
            }
        }
    }
}

