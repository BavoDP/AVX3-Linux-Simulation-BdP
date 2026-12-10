using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace HamJet.MVVM.ViewModel
{
    public class SignalEventParameters
    {
        public SignalEventParameters( EventHandler<ItemEventArgs> eventHandler, ItemEventArgs eventArguments )
        {
            this.EventHandler = eventHandler;
            this.EventArguments = eventArguments;
        }

        public EventHandler<ItemEventArgs> EventHandler { get; set; }
        public ItemEventArgs EventArguments { get; set; }
    }
}
