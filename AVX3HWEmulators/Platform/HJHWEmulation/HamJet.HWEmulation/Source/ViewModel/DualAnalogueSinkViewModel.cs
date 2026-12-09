using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class DualAnalogueSinkViewModel : BaseViewModel
    {
        private SinkMultiplexerViewModel _sinkMultiplexer;

        private DACChannel[] _dac1Channels;
        private DACChannel[] _dac2Channels;

        private AACChannel[] _aacChannels;

        private PWMChannel[] _dacSwitchChannels;
        private PWMChannel[] _openDrainChannels;

        private GPIOChannel[] _outputEnableChannels;

        private GPIOChannel[] _powerEnableChannels;

        protected event EventHandler AnalogueOutputChangedHandler;
        protected event EventHandler PWMDutyCycleOutputChangedHandler;
        protected event EventHandler PWMFrequencyOutputChangedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualAnalogueSinkViewModel( string name,
                                          SinkMultiplexerViewModel sinkMultiplexer,
                                          DACChannel dac1AChannel,
                                          DACChannel dac1BChannel,
                                          DACChannel dac2AChannel,
                                          DACChannel dac2BChannel,
                                          AACChannel aacAChannel,
                                          AACChannel aacBChannel,
                                          PWMChannel dacSwitchAChannel,
                                          PWMChannel dacSwitchBChannel,
                                          PWMChannel openDrainAChannel,
                                          PWMChannel openDrainBChannel,
                                          GPIOChannel outputEnableAChannel,
                                          GPIOChannel outputEnableBChannel,
                                          GPIOChannel powerEnableAChannel,
                                          GPIOChannel powerEnableBChannel )
        {
            this.DisplayName = name;

            _sinkMultiplexer = sinkMultiplexer;

            _dac1Channels = new DACChannel[2];
            _dac1Channels[0] = dac1AChannel;
            _dac1Channels[1] = dac1BChannel;

            _dac2Channels = new DACChannel[2];
            _dac2Channels[0] = dac2AChannel;
            _dac2Channels[1] = dac2BChannel;

            if ( dac1AChannel != null )
            {
                dac1AChannel.PropertyChanged += this.OnDAC1PropertyChanged;
            }
            if ( dac1BChannel != null )
            {
                dac1BChannel.PropertyChanged += this.OnDAC1PropertyChanged;
            }

            if ( dac2AChannel != null )
            {
                dac2AChannel.PropertyChanged += this.OnDAC2PropertyChanged;
            }
            if ( dac2BChannel != null )
            {
                dac2BChannel.PropertyChanged += this.OnDAC2PropertyChanged;
            }


            _aacChannels = new AACChannel[2];
            _aacChannels[0] = aacAChannel;
            _aacChannels[1] = aacBChannel;

            _dacSwitchChannels = new PWMChannel[2];
            _dacSwitchChannels[0] = dacSwitchAChannel;
            _dacSwitchChannels[1] = dacSwitchBChannel;

            _openDrainChannels = new PWMChannel[2];
            _openDrainChannels[0] = openDrainAChannel;
            _openDrainChannels[1] = openDrainBChannel;

            if ( dacSwitchAChannel != null )
            {
                dacSwitchAChannel.PropertyChanged += this.OnDACSwitchPropertyChanged;
            }
            if ( dacSwitchBChannel != null )
            {
                dacSwitchBChannel.PropertyChanged += this.OnDACSwitchPropertyChanged;
            }

            if ( openDrainAChannel != null )
            {
                openDrainAChannel.PropertyChanged += this.OnOpenDrainPropertyChanged;
            }
            if ( openDrainBChannel != null )
            {
                openDrainBChannel.PropertyChanged += this.OnOpenDrainPropertyChanged;
            }

            _outputEnableChannels = new GPIOChannel[2];
            _outputEnableChannels[0] = outputEnableAChannel;
            _outputEnableChannels[1] = outputEnableBChannel;

            if ( outputEnableAChannel != null )
            {
                outputEnableAChannel.PropertyChanged += this.OnOutputEnablePropertyChanged;
            }
            if ( outputEnableBChannel != null )
            {
                outputEnableBChannel.PropertyChanged += this.OnOutputEnablePropertyChanged;
            }

            _powerEnableChannels = new GPIOChannel[2];
            _powerEnableChannels[0] = powerEnableAChannel;
            _powerEnableChannels[1] = powerEnableBChannel;

            if ( powerEnableAChannel != null )
            {
                powerEnableAChannel.PropertyChanged += this.OnPowerEnablePropertyChanged;
            }
            if ( powerEnableBChannel != null )
            {
                powerEnableBChannel.PropertyChanged += this.OnPowerEnablePropertyChanged;
            }

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string AnalogueOutputLabel
        {
            get
            {
                string analogueOutputLabel = String.Empty;

                if ( _powerEnableChannels[_sinkMultiplexer.NodeInControl]?.State == GPIOPinState.Inactive )
                {
                    analogueOutputLabel = "No Power";
                }
                else if ( !this.OutputEnabled )
                {
                    analogueOutputLabel = "Output not enabled";
                }
                else if ( !this.AACEnabled )
                {
                    // PENDING:(WLF:) This is a valid state for Open-Drain Outputs!!!
                    analogueOutputLabel = "AAC not enabled";
                }
                else
                {
                    switch ( this.AACMode )
                    {
                        case AACMode.Output0to5V:
                        case AACMode.Output0to10V:
                            {
                                analogueOutputLabel = $"{this.VoltageOutput:F2} V";
                                break;
                            }
                        case AACMode.Output4to20mA:
                        case AACMode.Output0to20mA:
                        case AACMode.Output0to24mA:
                            {
                                analogueOutputLabel = $"{this.CurrentOutput*1000:F2} mA";
                                break;
                            }
                        default:
                            {
                                analogueOutputLabel = "Invalid AAC mode" + this.AACMode.ToString();
                                break;
                            }
                    }
                }

                return analogueOutputLabel;
            }
        }

        public double AnalogueVoltageOutput => this.OutputEnabled ? this.VoltageOutput : 0;

        // Current output in A
        public double AnalogueCurrentOutput => this.OutputEnabled ? this.CurrentOutput : 0;

        // Always supply the DAC value, even if the Output isn't enabled.
        public UInt32 DAC1Value => _dac1Channels[_sinkMultiplexer.NodeInControl].Value;
        public UInt32 DAC2Value => _dac2Channels[_sinkMultiplexer.NodeInControl].Value;

        public UInt32 DACSwitchPWMDuty
        {
            get
            {
                ushort dutyCycle = _dacSwitchChannels[_sinkMultiplexer.NodeInControl].DutyCycle;
                // Scale to centi-percent (100.00%)
                return dutyCycle * 10000u / 65535u;
            }
        }

        public AACMode AACMode
        {
            get
            {
                // No AAC? - must be under H/W Control (like in the CCU)
                // This should be able to switch between Modes with H/W - but for now just do 0-10V
                return _aacChannels[_sinkMultiplexer.NodeInControl] == null
                       ? AACMode.Output0to10V
                       : _aacChannels[_sinkMultiplexer.NodeInControl].Mode;
            }
        }

        public bool AACEnabled
        {
            get
            {
                // If there is no AAC, then it's ALWAYS enabled...
                return _aacChannels[_sinkMultiplexer.NodeInControl] == null ? true : _aacChannels[_sinkMultiplexer.NodeInControl].Enabled;
            }
        }

        public UInt32 DACSwitchFrequency => _dacSwitchChannels[_sinkMultiplexer.NodeInControl].Frequency;

        public UInt32 OpenDrainPWMDuty
        {
            get
            {
                ushort dutyCycle = _openDrainChannels[_sinkMultiplexer.NodeInControl].DutyCycle;
                // Scale to centi-percent (100.00%)
                return dutyCycle * 10000u / 65535u;
            }
        }

        public UInt32 OpenDrainFrequency => _openDrainChannels[_sinkMultiplexer.NodeInControl].Frequency;

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        /// The Output before considering whether the Output is actually enabled,
        /// but still considering whether the power is turned on.
        /// This is what the Throttle Monitor sees (at least for Voltage Throttles...).
        /// PENDING - Do we need to set the VoltageOutput for current throttles too, for the Throttle Monitor?
        protected double VoltageOutput
        {
            get
            {
                double voltageOutput = 0;

                if ( _powerEnableChannels[_sinkMultiplexer.NodeInControl]?.Level == GPIOPinLevel.Hi )
                {
                    voltageOutput = 0;
                }
                else if ( _aacChannels[_sinkMultiplexer.NodeInControl] == null )
                {
                    // No AAC - must be under H/W Control (like in the CCU)
                    // This should be able to switch between Modes with H/W - but for now just do 0-10V
                    voltageOutput = ( ( this.DAC1Value * 10.0 ) / 0xFFFF );
                }
                else
                {
                    switch ( this.AACMode )
                    {
                        case AACMode.Output0to5V:
                            {
                                voltageOutput = ( ( this.DAC1Value * 5.0 ) / 0xFFFF );
                                break;
                            }
                        case AACMode.Output0to10V:
                            {
                                voltageOutput = ( ( this.DAC1Value * 10.0 ) / 0xFFFF );
                                break;
                            }

                        default:
                            {
                                voltageOutput = 0;
                                break;
                            }
                    }
                }

                return voltageOutput;
            }
        }

        /// The Current Output in A before considering whether the Output is actually enabled,
        /// but still considering whether the power is turned on.
        protected double CurrentOutput
        {
            get
            {
                double currentOutput = 0;

                if ( _powerEnableChannels[_sinkMultiplexer.NodeInControl]?.Level == GPIOPinLevel.Hi )
                {
                    currentOutput = 0;
                }
                else if ( _aacChannels[_sinkMultiplexer.NodeInControl] == null )
                {
                    // No AAC - must be under H/W Control (like in the CCU)
                    // This should be able to switch between Modes with H/W - but for now just say 2-20 mA
                    currentOutput = ( this.DAC1Value * 0.016 / 0xFFFF ) + 0.004;
                }
                else
                {
                    switch ( this.AACMode )
                    {
                        case AACMode.Output4to20mA:
                            {
                                currentOutput = ( this.DAC1Value * 0.016 / 0xFFFF ) + 0.004;
                                break;
                            }
                        case AACMode.Output0to20mA:
                            {
                                currentOutput = this.DAC1Value * 0.020 / 0xFFFF;
                                break;
                            }
                        case AACMode.Output0to24mA:
                            {
                                currentOutput = this.DAC1Value * 0.024 / 0xFFFF;
                                break;
                            }
                        default:
                            {
                                currentOutput = 0;
                                break;
                            }
                    }
                }

                return currentOutput;
            }
        }

        private bool OutputEnabled => ( _outputEnableChannels[_sinkMultiplexer.NodeInControl].State == GPIOPinState.Active );

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnDAC1PropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Value" )
            {
                base.SignalPropertyChanged( nameof( this.DAC1Value ) );
                this.SignalOutputUpdated();
            }
        }

        private void OnDAC2PropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Value" )
            {
                base.SignalPropertyChanged( nameof( this.DAC2Value ) );
                this.SignalOutputUpdated();
            }
        }

        private void OnDACSwitchPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "DutyCycle" )
            {
                base.SignalPropertyChanged( nameof( this.DACSwitchPWMDuty ) );
                this.PWMDutyCycleOutputChangedHandler?.Invoke( this, new EventArgs() );
            }

            if ( arguments.PropertyName == "Frequency" )
            {
                base.SignalPropertyChanged( nameof( this.DACSwitchFrequency ) );
                this.PWMFrequencyOutputChangedHandler?.Invoke( this, new EventArgs() );
            }
        }

        private void OnOpenDrainPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "DutyCycle" )
            {
                base.SignalPropertyChanged( nameof( this.OpenDrainPWMDuty ) );
            }

            if ( arguments.PropertyName == "Frequency" )
            {
                base.SignalPropertyChanged( nameof( this.OpenDrainFrequency ) );
            }
        }


        private void OnOutputEnablePropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Level" )
            {
                this.SignalOutputUpdated();
            }
        }

        private void OnPowerEnablePropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Level" )
            {
                this.SignalOutputUpdated();
            }
        }

        private void SignalOutputUpdated()
        {
            base.SignalPropertyChanged( nameof( this.AnalogueVoltageOutput ) );
            base.SignalPropertyChanged( nameof( this.AnalogueCurrentOutput ) );
            base.SignalPropertyChanged( nameof( this.AnalogueOutputLabel ) );
            this.AnalogueOutputChangedHandler?.Invoke( this, new EventArgs() );
        }
    }
}
