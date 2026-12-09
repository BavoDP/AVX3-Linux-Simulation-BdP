using System.ComponentModel;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

using HamJet.Types.HJTypes;


namespace AVX3.HWEmulators.ViewModel
{
    public class V2GearboxActuatorViewModel : BaseGearboxActuatorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public V2GearboxActuatorViewModel( SinkMultiplexerViewModel sinkMultiplexer,
                                           GPIOChannel selectNEUTA,
                                           GPIOChannel selectDRVA,
                                           GPIOChannel selectBACKA,
                                           GPIOChannel selectNEUTB,
                                           GPIOChannel selectDRVB,
                                           GPIOChannel selectBACKB )
        {
            // Sink Control
            this.SelectNEUT = new DualGPIOSinkViewModel( "Neutral", sinkMultiplexer, selectNEUTA, selectNEUTB );
            this.SelectDRV = new DualGPIOSinkViewModel( "Drive", sinkMultiplexer, selectDRVA, selectDRVB );
            this.SelectBACK = new DualGPIOSinkViewModel( "Backflush", sinkMultiplexer, selectBACKA, selectBACKB );

            if ( this.SelectNEUT != null )
            {
                this.SelectNEUT.PropertyChanged += this.OnSelectPropertyChanged;
            }
            if ( this.SelectDRV != null )
            {
                this.SelectDRV.PropertyChanged += this.OnSelectPropertyChanged;
            }
            if ( this.SelectBACK != null )
            {
                this.SelectBACK.PropertyChanged += this.OnSelectPropertyChanged;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DualGPIOSinkViewModel SelectNEUT { get; private set; }
        public DualGPIOSinkViewModel SelectDRV { get; private set; }
        public DualGPIOSinkViewModel SelectBACK { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void UpdateGearboxActuation()
        {
            if ( ( this.SelectNEUT != null ) &&
                 ( this.SelectDRV != null ) &&
                 ( this.SelectBACK != null ) )
            {
                // See Ticket #4852 (http://hamctl/trac/ticket/4852#comment:18)
                //  > Logic has also been implemented to ensure that only one interface can be enabled at a time with a priority of:
                //  > Neutral->Drive->Backflush
                //  > I.E.If Neutral is enabled neither of the the other channels can be and if Drive is enabled, Backflush can't be enabled.

                if ( this.SelectNEUT.Level == GPIOPinLevel.Hi )
                {
                    this.GearboxActuationState = GearboxState.Neutral;
                }
                else if ( this.SelectDRV.Level == GPIOPinLevel.Lo )
                {
                    this.GearboxActuationState = GearboxState.Drive;
                }
                else if ( this.SelectBACK.Level == GPIOPinLevel.Lo )
                {
                    this.GearboxActuationState = GearboxState.Backflush;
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
