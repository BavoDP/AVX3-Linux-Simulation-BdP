using System;
using System.ComponentModel;
using System.Collections.Generic;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using HamJet.MVVM.ViewModel;


namespace AVX3.HWEmulators.ViewModel
{
    public class BatteryInputViewModel : BaseViewModel
    {
        private List<VoltageInputViewModel> _batteryAVoltage;
        private List<VoltageInputViewModel> _batteryBVoltage;

        private bool _batteryATriggered;
        private bool _batteryBTriggered;

        private SinkMultiplexerViewModel _sinkMultiplexer;

        private const double _BatteyVoltageThreshold = 18.0;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public BatteryInputViewModel( String name, SinkMultiplexerViewModel sinkMultiplexer, List<VoltageInputViewModel> MicroAVoltage, List<VoltageInputViewModel> MicroBVoltage, SharedGPIOInputViewModel BatteryAInterrupt,
                    SharedGPIOInputViewModel BatteryBInterrupt, DualGPIOSinkViewModel BatteryOveride, DualGPIOSinkViewModel BatteryOverideSelect,
                    SharedGPIOInputViewModel BatterySelected ) :
                    base( name )
        {
            this.BatteryAInterrupt = BatteryAInterrupt;
            this.BatteryBInterrupt = BatteryBInterrupt;
            this.BatteryOveride = BatteryOveride;
            this.BatteryOverideSelect = BatteryOverideSelect;
            this.BatterySelected = BatterySelected;

            this._sinkMultiplexer = sinkMultiplexer;
            this._batteryAVoltage = new List<VoltageInputViewModel>();
            this._batteryBVoltage = new List<VoltageInputViewModel>();
            this._batteryATriggered = false;
            this._batteryBTriggered = false;

            this.BatteryAInterrupt.PinState = GPIOPinState.Inactive;
            this.BatteryBInterrupt.PinState = GPIOPinState.Inactive;

            this.BatteryOveride.PropertyChanged += this.OnBatteryoverriveChanged;
            this.BatteryOverideSelect.PropertyChanged += this.OnBatteryoverriveSelectChanged;

            foreach ( VoltageInputViewModel battery in MicroAVoltage )
            {
                if ( battery.DisplayName == "PWR_IN_A_24V" )
                {
                    this._batteryAVoltage.Add( battery );
                    battery.PropertyChanged += this.onVoltageSupplyAChange;
                }
                else if ( battery.DisplayName == "PWR_IN_B_24V" )
                {
                    this._batteryBVoltage.Add( battery );
                    battery.PropertyChanged += this.onVoltageSupplyBChange;
                }
                else
                {
                    // Do nothing, this isn't a power line we know about
                }
            }

            foreach ( VoltageInputViewModel battery in MicroBVoltage )
            {
                if ( battery.DisplayName == "PWR_IN_A_24V" )
                {
                    this._batteryAVoltage.Add( battery );
                    battery.PropertyChanged += this.onVoltageSupplyAChange;
                }
                else if ( battery.DisplayName == "PWR_IN_B_24V" )
                {
                    this._batteryBVoltage.Add( battery );
                    battery.PropertyChanged += this.onVoltageSupplyBChange;
                }
                else
                {
                    // Do nothing, this isn't a power line we know about
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public SharedGPIOInputViewModel BatteryAInterrupt { get; set; }
        public SharedGPIOInputViewModel BatteryBInterrupt { get; set; }
        public DualGPIOSinkViewModel BatteryOveride { get; set; }
        public DualGPIOSinkViewModel BatteryOverideSelect { get; set; }
        public SharedGPIOInputViewModel BatterySelected { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void onVoltageSupplyAChange( object sender, PropertyChangedEventArgs arguments )
        {
            double batteryVoltage = this._batteryAVoltage[ (int)this._sinkMultiplexer.NodeInControl ].Voltage;

            if ( batteryVoltage <= _BatteyVoltageThreshold && !this._batteryATriggered )
            {
                this._batteryATriggered = true;
                this.BatteryAInterrupt.PinState = GPIOPinState.Active;

            }
            else if ( batteryVoltage > _BatteyVoltageThreshold )
            {
                this._batteryATriggered = false;
                this.BatteryAInterrupt.PinState = GPIOPinState.Inactive;
            }
            else
            {
                // Do nothing
            }
        }

        private void onVoltageSupplyBChange( object sender, PropertyChangedEventArgs arguments )
        {
            double batteryVoltage = this._batteryBVoltage[ (int)this._sinkMultiplexer.NodeInControl ].Voltage;

            if ( batteryVoltage <= _BatteyVoltageThreshold && !this._batteryBTriggered )
            {
                this._batteryBTriggered = true;
                this.BatteryBInterrupt.PinState = GPIOPinState.Active;

            }
            else if ( batteryVoltage > _BatteyVoltageThreshold )
            {
                this._batteryBTriggered = false;
                this.BatteryBInterrupt.PinState = GPIOPinState.Inactive;
            }
            else
            {
                // Do nothing
            }
        }

        private void OnBatteryoverriveChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( this.BatteryOveride.Level == GPIOPinLevel.Hi )
            {
                if ( this.BatteryOverideSelect.Level == GPIOPinLevel.Hi )
                {
                    this.BatterySelected.PinState = GPIOPinState.Active;
                }
                else
                {
                    this.BatterySelected.PinState = GPIOPinState.Inactive;
                }
            }
        }

        private void OnBatteryoverriveSelectChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( this.BatteryOveride.Level == GPIOPinLevel.Hi )
            {
                if ( this.BatteryOverideSelect.Level == GPIOPinLevel.Hi )
                {
                    this.BatterySelected.PinState = GPIOPinState.Active;
                }
                else
                {
                    this.BatterySelected.PinState = GPIOPinState.Inactive;
                }
            }
        }
    }
}
