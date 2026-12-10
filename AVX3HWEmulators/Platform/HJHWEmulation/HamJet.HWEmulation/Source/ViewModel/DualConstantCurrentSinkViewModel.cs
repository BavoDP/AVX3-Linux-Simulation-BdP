using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class DualConstantCurrentSinkViewModel : BaseViewModel
    {
        SinkMultiplexerViewModel _sinkMultiplexer;

        ConstantCurrentChannel[] _constantCurrentChannels;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualConstantCurrentSinkViewModel( string name,
                                                 SinkMultiplexerViewModel sinkMultiplexer,
                                                 ConstantCurrentChannel currentChannelA,
                                                 ConstantCurrentChannel currentChannelB )
            : base( name )
        {
            _sinkMultiplexer = sinkMultiplexer;

            _constantCurrentChannels = new ConstantCurrentChannel[2];
            _constantCurrentChannels[0] = currentChannelA;
            _constantCurrentChannels[1] = currentChannelB;

            if ( currentChannelA != null )
            {
                currentChannelA.PropertyChanged += this.OnChannelAUpdated;
            }
            if ( currentChannelB != null )
            {
                currentChannelB.PropertyChanged += this.OnChannelBUpdated;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public UInt16 CurrentA => _constantCurrentChannels[0].Current;

        public UInt16 CurrentB => _constantCurrentChannels[1].Current;

        public double Current
        {
            // Constant Current Channels are in mA. Convert to A for the ViewModel value.
            get => _constantCurrentChannels[_sinkMultiplexer.NodeInControl].Current / 1000.0;
            set
            {
                _constantCurrentChannels[0].Current = (ushort)( value * 1000.0 );
                _constantCurrentChannels[1].Current = (ushort)( value * 1000.0 );

                base.SignalPropertyChanged();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnChannelAUpdated( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == "Current" )
            {
                if ( _sinkMultiplexer.NodeInControl == 0 )
                {
                    base.SignalPropertyChanged( "Current" );
                }
            }
        }

        private void OnChannelBUpdated( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == "Current" )
            {
                if ( _sinkMultiplexer.NodeInControl == 1 )
                {
                    base.SignalPropertyChanged( "Current" );
                }
            }
        }
    }
}
