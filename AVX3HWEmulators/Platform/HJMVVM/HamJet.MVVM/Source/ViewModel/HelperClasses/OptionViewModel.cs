using System;
using System.Collections.Concurrent;

namespace HamJet.MVVM.ViewModel
{
    public class OptionViewModel : ItemViewModel
    {
        private bool _isEnabled;
        private bool _isRestricted;
        private bool _isValid;
        private string _toolTip;
        private string _alternateText;

        private string _imagePath;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public OptionViewModel()
            : base( null, null )
        {
            this.IsEnabled = true;
            this.IsRestricted = false;
            this.IsValid = true;
            this.ToolTip = string.Empty;
            this.AlternateText = this.Text;
        }

        public OptionViewModel( string option )
            : base( option )
        {
            this.IsEnabled = true;
            this.IsRestricted = false;
            this.IsValid = true;
            this.ToolTip = string.Empty;
            this.AlternateText = this.Text;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool IsEnabled
        {
            get => _isEnabled;
            set
            {
                _isEnabled = value;
                base.SignalPropertyChanged();
            }
        }

        public bool IsRestricted
        {
            get => _isRestricted;
            set
            {
                _isRestricted = value;
                base.SignalPropertyChanged();
            }
        }


        public bool IsValid
        {
            get => _isValid;
            set
            {
                _isValid = value;
                base.SignalPropertyChanged();
            }
        }


        public string Text => (string)this.ModelItem;

        public string AlternateText
        {
            get => _alternateText;
            set
            {
                _alternateText = value;
                base.SignalPropertyChanged();
            }
        }


        public string ToolTip
        {
            get => _toolTip;
            set
            {
                _toolTip = value;
                base.SignalPropertyChanged();
            }
        }


        public string ImagePath
        {
            get => _imagePath;
            set
            {
                _imagePath = value;

                base.SignalPropertyChanged();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
