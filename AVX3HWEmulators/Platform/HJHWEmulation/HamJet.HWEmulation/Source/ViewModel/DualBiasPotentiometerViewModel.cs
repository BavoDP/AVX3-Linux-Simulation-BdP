using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class DualBiasPotentiometerViewModel : BaseViewModel
    {
        private SinkMultiplexerViewModel _sinkMultiplexer;

        private PotentiometerChannel[,] _potChannels;

        const uint _Node0Index = 0;
        const uint _Node1Index = 1;
        const uint _PrimaryThrottleIndex = 0;
        const uint _SecondaryThrottleIndex = 1;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualBiasPotentiometerViewModel( string name,
                                      SinkMultiplexerViewModel sinkMultiplexer,
                                      PotentiometerChannel primaryThrottleBiasA,
                                      PotentiometerChannel secondaryThrottleBiasA,
                                      PotentiometerChannel primaryThrottleBiasB,
                                      PotentiometerChannel secondaryThrottleBiasB )
        {
            _sinkMultiplexer = sinkMultiplexer;

            _potChannels = new PotentiometerChannel[2,2];
            _potChannels[_Node0Index, _PrimaryThrottleIndex] = primaryThrottleBiasA;
            _potChannels[_Node0Index, _SecondaryThrottleIndex] = secondaryThrottleBiasA;
            _potChannels[_Node1Index, _PrimaryThrottleIndex] = primaryThrottleBiasB;
            _potChannels[_Node1Index, _SecondaryThrottleIndex] = secondaryThrottleBiasB;

            if ( primaryThrottleBiasA != null )
            {
                primaryThrottleBiasA.PropertyChanged += this.OnPrimaryBiasPotPropertyChanged;
            }
            if ( secondaryThrottleBiasA != null )
            {
                secondaryThrottleBiasA.PropertyChanged += this.OnSecondaryBiasPotPropertyChanged;
            }

            if ( primaryThrottleBiasB != null )
            {
                primaryThrottleBiasB.PropertyChanged += this.OnPrimaryBiasPotPropertyChanged;
            }
            if ( secondaryThrottleBiasB != null )
            {
                secondaryThrottleBiasB.PropertyChanged += this.OnSecondaryBiasPotPropertyChanged;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
 

        public UInt32 PrimaryBiasValue { get; private set; } = 0;
        public UInt32 SecondaryBiasValue { get; private set; } = 0;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnPrimaryBiasPotPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Value" )
            {
                this.PrimaryBiasValue = _potChannels[_sinkMultiplexer.NodeInControl, _PrimaryThrottleIndex].Value;
                base.SignalPropertyChanged( nameof( this.PrimaryBiasValue ) );
            }
        }

        private void OnSecondaryBiasPotPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Value" )
            {
                this.SecondaryBiasValue = _potChannels[_sinkMultiplexer.NodeInControl, _SecondaryThrottleIndex].Value;
                base.SignalPropertyChanged( nameof( this.SecondaryBiasValue ) );
            }
        }

    }
}
