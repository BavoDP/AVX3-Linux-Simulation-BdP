using System;

namespace HamJet.MVVM.ViewModel
{
    public class ItemEventArgs : EventArgs
    {
        public ItemEventArgs( ItemViewModel item )
        {
            this.Item = item;
        }

        public ItemViewModel Item { get; set; }
    }
}
