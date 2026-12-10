using System;
using System.Collections.ObjectModel;

namespace HamJet.Models.Support
{
    public abstract class CollectionOfModelItem<T> : Collection<T>   
        where T : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> ItemAddedHandler;
        public event EventHandler<EventArgs> ItemRemovedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void AddItem( T modelItem )
        {
            this.Add( modelItem );

            this.SignalModelItemAdded( modelItem );
        }

        public virtual void RemoveItem( T modelItem )
        {
            this.Remove( modelItem );

            this.SignalModelItemRemoved( modelItem );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected void SignalModelItemAdded( T modelItem )
        {
            if ( ItemAddedHandler != null )
            {
                var emptyArguments = EventArgs.Empty;

                ItemAddedHandler( modelItem, emptyArguments );
            }
        }

        protected void SignalModelItemRemoved( T modelItem )
        {
            if ( ItemRemovedHandler != null )
            {
                var emptyArguments = EventArgs.Empty;

                ItemRemovedHandler( modelItem, emptyArguments );
            }
        }
    }
}