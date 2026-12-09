using System.ComponentModel;

namespace HamJet.MVVM.ViewModel
{
    public class ObservableBoolean : INotifyPropertyChanged
    {
        public event PropertyChangedEventHandler PropertyChanged;

        private bool _state;

        public ObservableBoolean( bool initialState, string identifier = "", string displayName = "" )
        {
            this.State = initialState;
            this.Identifier = identifier;
            this.DisplayName = displayName;
        }

        public bool State
        {
            get => _state;
            set
            {
                if ( _state != value )
                {
                    _state = value;
                    this.PropertyChanged?.Invoke( this, new PropertyChangedEventArgs( nameof( this.State ) ) );
                }
            }
        }

        public string Identifier { get; }

        public string DisplayName { get; }
    }
}
