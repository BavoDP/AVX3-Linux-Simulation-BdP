using System.Collections.ObjectModel;
using System.Drawing;

namespace HamJet.MVVM.ViewModel
{
    public abstract class BaseGraphViewModel : BaseViewModel, ISupressable
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BaseGraphViewModel( string displayName, Color? backgroundColour )
            : base( displayName )
        {
            this.IsVisible = true;
            this.BackgroundColour = backgroundColour;
        }


        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public bool IsVisible
        {
            get => ( field && !this.IsSupressed );
            set => base.SetProperty( ref field, value );
        }

        public bool IsSupressed
        {
            get => field;

            set
            {
                if ( base.SetProperty( ref field, value ) )
                {
                    this.SignalPropertyChanged( nameof( this.IsVisible ) );
                }
            }
        }

        public XAxisViewModel XAxis { get; protected set; }

        public YAxisViewModel YAxis { get; protected set; }

        public ReadOnlyObservableCollection<AxisViewModel> AdditionalYAxes { get; private set; }
        public Color? BackgroundColour { get; set; }

    }

}
