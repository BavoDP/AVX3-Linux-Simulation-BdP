using System.ComponentModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

using HamJet.Types.HJTypes;


namespace AVX3.HWEmulators.ViewModel
{
    public class V1GearboxActuatorViewModel : BaseGearboxActuatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public V1GearboxActuatorViewModel( SinkMultiplexerViewModel sinkMultiplexer,
                                           GPIOChannel selectXA,
                                           GPIOChannel selectYA,
                                           GPIOChannel selectXB,
                                           GPIOChannel selectYB )
        {
            // Sink Control
            this.SelectX = new DualGPIOSinkViewModel( "SelectX", sinkMultiplexer, selectXA, selectXB );
            this.SelectY = new DualGPIOSinkViewModel( "SelectY", sinkMultiplexer, selectYA, selectYB );

            if ( this.SelectX != null )
            {
                this.SelectX.PropertyChanged += this.OnSelectPropertyChanged;
            }
            if ( this.SelectY != null )
            {
                this.SelectY.PropertyChanged += this.OnSelectPropertyChanged;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DualGPIOSinkViewModel SelectX { get; private set; }
        public DualGPIOSinkViewModel SelectY { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void UpdateGearboxActuation()
        {
            // X    Y   Gearbox Selected
            // -------------------------
            // 0    0   Drive
            // 0    1   Neutral
            // 1    0   Backflush
            // 1    1   None (default)

            if ( ( this.SelectX != null ) &&
                 ( this.SelectY != null ) )
            {
                if ( ( this.SelectX.Level == GPIOPinLevel.Lo ) &&
                     ( this.SelectY.Level == GPIOPinLevel.Lo ) )
                {
                    this.GearboxActuationState = GearboxState.Drive;
                }
                else if ( ( this.SelectX.Level == GPIOPinLevel.Hi ) &&
                          ( this.SelectY.Level == GPIOPinLevel.Lo ) )
                {
                    this.GearboxActuationState = GearboxState.Backflush;
                }
                else if ( ( this.SelectX.Level == GPIOPinLevel.Lo ) &&
                          ( this.SelectY.Level == GPIOPinLevel.Hi ) )
                {
                    this.GearboxActuationState = GearboxState.Neutral;
                }
                else
                {
                    this.GearboxActuationState = GearboxState.Unknown;
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnSelectPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Level" )
            {
                this.UpdateGearboxActuation();

                base.SignalPropertyChanged( "GearboxActuationState" );
            }
        }
    }
}
