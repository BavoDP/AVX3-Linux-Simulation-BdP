using System;
using System.ComponentModel;
using HamJet.IPC;
using HamJet.IPC.NamedPipes;
using HamJet.MVVM.ViewModel;
using HamJet.Protocols.IPCProtocol;
using HamJet.Data.Utilities;

using System.Collections.Generic;
using System.Linq;
using System.Threading;

namespace HamJet.HWEmulation.ViewModel
{
    // A LoomViewModel connects a set of Source and Sink Wires together across multiple applications.
    // Note that the IPipe implementation must be provided by the host. This allows a LoomViewModel
    // to be implemented on either a PipeClient or a PipeServer, which it must be to form a pair of
    // LoomViewModels. Each pair of LoomViewModels should have complementary setup of Source and Sink
    // Wires, on each Identifier.
    //
    public class LoomViewModel : BaseViewModel
    {
        private FormattedMessageDecoder _decoder;
        private IPipe _pipe;
        private List<LoomWire> _wires;
        // Disable Remove unread private members
#pragma warning disable IDE0052
        // NOTE that we have to hold a reference to the Timer, even though we don't use it again,
        // otherwise it will get garbage collected and never Tick.
        // So we ignore VS telling us to remove it as it is never read!
        private Timer _updateTimer;
        // Enable Remove unread private members
#pragma warning restore IDE0052

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public LoomViewModel( IPipe pipe, List<LoomWire> wires )
        {
            _decoder = new FormattedMessageDecoder();
            _decoder.LevelWireEvent += this.OnLevelWireEvent;
            _decoder.VoltageWireEvent += this.OnVoltageWireEvent;
            _decoder.CurrentWireEvent += this.OnCurrentWireEvent;
            _decoder.PulseWireEvent += this.OnPulseWireEvent;

            _pipe = pipe;
            _pipe.MessageReceivedEvent += _decoder.OnMessageReceived;

            _wires = wires;
            _wires?.ForEach( wire =>
            {
                if ( wire is ISourceWire sourceWire )
                {
                    sourceWire.PropertyChanged += this.SourceWireValueUpdatedEvent;
                }
            } );

            // Update the SourceWires every 1s (they're also sent on source property change).
            // If this gets too CPU-hungry we could switch to sending everything when we detect the first incoming message on the pipe.
            // And use the Timer to reset that flag after a period of no messages..
            _updateTimer = new Timer( this.OnTick, null, TimeSpan.FromSeconds( 1 ), TimeSpan.FromSeconds( 1 ) );
        }


        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////

        private void OnTick( object arg )
        {
            _wires?.ForEach( wire => ( wire as ISourceWire )?.SignalUpdate() );
        }

        private void OnLevelWireEvent( object sender, MessageReceivedArgs<LevelWireMessage> e )
        {
            var message = e.FormattedMessage;
            var wire = _wires?.FirstOrDefault( x => x.Matches( message.Identifier ) );
            ( wire as LevelSinkWire )?.Update( message.IsHigh );
        }

        private void OnVoltageWireEvent( object sender, MessageReceivedArgs<VoltageWireMessage> e )
        {
            var message = e.FormattedMessage;
            var wire = _wires?.FirstOrDefault( x => x.Matches( message.Identifier ) );
            // mV to V:
            ( wire as VoltageSinkWire )?.Update( message.MilliVolts / 1000.0 );
        }

        private void OnCurrentWireEvent( object sender, MessageReceivedArgs<CurrentWireMessage> e )
        {
            var message = e.FormattedMessage;
            var wire = _wires?.FirstOrDefault( x => x.Matches( message.Identifier ) );
            // uA to A:
            ( wire as CurrentSinkWire )?.Update( message.MicroAmps / ( 1000.0 * 1000.0 ) );
        }

        private void OnPulseWireEvent( object sender, MessageReceivedArgs<PulseWireMessage> e )
        {
            var message = e.FormattedMessage;
            var wire = _wires?.FirstOrDefault( x => x.Matches( message.Identifier ) );
            // Hz to mHz:
            ( wire as PulseSinkWire )?.Update( message.MilliHertz / 1000.0 );
        }

        private void SourceWireValueUpdatedEvent( object sender, PropertyChangedEventArgs e )
        {
            if ( sender is LevelSourceWire levelWire )
            {
                _pipe.TryWrite( new LevelWireMessage
                {
                    Identifier = (ushort)levelWire.Identifier,
                    IsHigh = levelWire.Value
                }.ToBytes() );
            }
            else if ( sender is VoltageSourceWire voltageWire )
            {
                _pipe.TryWrite( new VoltageWireMessage
                {
                    Identifier = (ushort)voltageWire.Identifier,
                    // V to mV:
                    MilliVolts = (ushort)( voltageWire.Value * 1000.0 )
                }.ToBytes() );
            }
            else if ( sender is CurrentSourceWire currentWire )
            {
                _pipe.TryWrite( new CurrentWireMessage
                {
                    Identifier = (ushort)currentWire.Identifier,
                    // A to uA:
                    MicroAmps = (uint)( currentWire.Value * 1000.0 * 1000.0 )
                }.ToBytes() );
                ;
            }
            else if ( sender is PulseSourceWire pulseWire )
            {
                _pipe.TryWrite( new PulseWireMessage
                {
                    Identifier = (ushort)pulseWire.Identifier,
                    // Hz to mHz:
                    MilliHertz = (int)( pulseWire.Value * 1000.0 ),
                }.ToBytes() );
            }
            else
            {
                throw new NotImplementedException( "Unhandled SourceWire type" );
            }
        }
    }
}
