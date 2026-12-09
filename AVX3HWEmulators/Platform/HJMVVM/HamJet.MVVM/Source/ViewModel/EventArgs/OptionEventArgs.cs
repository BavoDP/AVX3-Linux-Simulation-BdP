using System;

namespace HamJet.MVVM.ViewModel
{
    public class OptionEventArgs : EventArgs
    {
        public OptionEventArgs( string option )
        {
            this.Option = option;
        }

        public string Option { get; set; }
    }
}
