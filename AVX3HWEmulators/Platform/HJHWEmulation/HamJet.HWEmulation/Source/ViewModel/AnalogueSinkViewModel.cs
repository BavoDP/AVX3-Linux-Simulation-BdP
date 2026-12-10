using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class AnalogueSinkViewModel : BaseViewModel
    {

        private DACChannel _dacChannel;

        private AACChannel _aacChannel;

        private PWMChannel _dacSwitchChannel;
        private PWMChannel _openDrainSwitchChannel;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AnalogueSinkViewModel( string name,
                                      DACChannel dacChannel,
                                      AACChannel aacChannel,
                                      PWMChannel dacSwitchChannel,
                                      PWMChannel openDrainSwitchChannel )
        {
            _dacChannel = dacChannel;
            if ( dacChannel != null )
            {
                _dacChannel.PropertyChanged += OnDACPropertyChanged;
            }

            _aacChannel = aacChannel;
            if ( aacChannel != null )
            {
                _aacChannel.PropertyChanged += OnAACPropertyChanged;
            }


            _dacSwitchChannel = dacSwitchChannel;
            if ( dacSwitchChannel != null )
            {
                _dacSwitchChannel.PropertyChanged += OnDACSwitchPropertyChanged;
            }

            _openDrainSwitchChannel = openDrainSwitchChannel;
            if ( openDrainSwitchChannel != null )
            {
                _openDrainSwitchChannel.PropertyChanged += OnOpenDrainSwitchPropertyChanged;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public double VoltageOutput
        {
            get
            {
                double output = 0.0;

                if ( _aacChannel.Enabled )
                {
                    switch ( _aacChannel.Mode )
                    {
                        case AACMode.Output0to5V:
                            {
                                output = ( this.DACValue * 5.0 ) / 0xFFFF;
                                break;
                            }
                        case AACMode.OutputPlusMinus5V:
                            {
                                int signedDACValue = (int)this.DACValue - ( 0xFFFF / 2 );
                                output = ( signedDACValue * 5.0 ) / ( 0xFFFF / 2 );
                                break;
                            }
                        default:
                            {
                                break;
                            }
                    }
                }
                else
                {
                }
                return output;
            }
        }

        public double CurrentOutputInMilliAmps
        {
            get
            {
                double output = 0.0;

                if ( _aacChannel.Enabled )
                {
                    switch ( _aacChannel.Mode )
                    {
                        case AACMode.Output4to20mA:
                            {
                                output = 4.0 + ( ( double)this.DACValue / 0xFFFF ) * ( 20.0 - 4.0 );
                                break;
                            }
                        case AACMode.Output0to20mA:
                            {
                                output = ( (double)this.DACValue / 0xFFFF ) * 20.0;
                                break;
                            }
                        default:
                            {
                                break;
                            }
                    }
                }
                else
                {
                }
                return output;
            }
        }

        public string OutputLabel
        {
            get
            {
                string outputLabel = String.Empty;

                if ( _aacChannel.Enabled )
                {
                    switch ( _aacChannel.Mode )
                    {
                        case AACMode.Output0to5V:
                        case AACMode.OutputPlusMinus5V:
                            {
                                outputLabel = String.Format( "{0:0.00} V", this.VoltageOutput );
                                break;
                            }
                        case AACMode.Output0to20mA:
                        case AACMode.Output4to20mA:
                            {
                                outputLabel = String.Format( "{0:0.00} mA", this.CurrentOutputInMilliAmps );
                                break;
                            }
                        default:
                            {
                                outputLabel = "Invalid AAC mode";
                                break;
                            }
                    }
                }
                else
                {
                    outputLabel = "AAC Disabled";
                }
                return outputLabel;
            }
        }

        public UInt32 DACValue { get; private set; }

        public bool DACSwitchEnabled => _dacSwitchChannel.Enabled;

        public double DACSwitchPWMDuty
        {
            get
            {
                ushort dutyCycle = _dacSwitchChannel.DutyCycle;
                // Scale to centi-percent (100.00%)
                return (double)dutyCycle * 100.0 / 65535;
            }
        }

        public UInt32 DACSwitchFrequency => _dacSwitchChannel.Frequency;

        public bool OpenDrainSwitchEnabled => _openDrainSwitchChannel.Enabled;

        public double OpenDrainSwitchPWMDuty
        {
            get
            {
                ushort dutyCycle = _openDrainSwitchChannel.DutyCycle;
                // Scale to centi-percent (100.00%)
                return (double)dutyCycle * 100.0 / 65535;
            }
        }

        public UInt32 OpenDrainSwitchFrequency => _openDrainSwitchChannel.Frequency;


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnDACPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Value" )
            {
                this.DACValue = _dacChannel.Value;
                base.SignalPropertyChanged( nameof( this.DACValue ) );
                base.SignalPropertyChanged( nameof( this.VoltageOutput ) );
                base.SignalPropertyChanged( nameof( this.OutputLabel ) );
            }
        }

        private void OnAACPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( ( arguments.PropertyName == "Mode" ) || ( arguments.PropertyName == "Enabled" ) )
            {
                base.SignalPropertyChanged( nameof( this.VoltageOutput ) );
                base.SignalPropertyChanged( nameof( this.OutputLabel ) );
            }
        }

        private void OnDACSwitchPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Frequency" )
            {
                base.SignalPropertyChanged( nameof( this.DACSwitchFrequency ) );
            }
            else if ( arguments.PropertyName == "Enabled" )
            {
                base.SignalPropertyChanged( nameof( this.DACSwitchEnabled ) );
            }
            else if ( arguments.PropertyName == "DutyCycle" )
            {
                base.SignalPropertyChanged( nameof( this.DACSwitchPWMDuty ) );
            }
            else
            {
            }
        }

        private void OnOpenDrainSwitchPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Frequency" )
            {
                base.SignalPropertyChanged( nameof( this.OpenDrainSwitchFrequency ) );
            }
            else if ( arguments.PropertyName == "Enabled" )
            {
                base.SignalPropertyChanged( nameof( this.OpenDrainSwitchEnabled ) );
            }
            else if ( arguments.PropertyName == "DutyCycle" )
            {
                base.SignalPropertyChanged( nameof( this.OpenDrainSwitchPWMDuty ) );
            }
            else
            {
            }
        }

    }
}
