using System;
using System.Threading;
using System.Collections.Concurrent;

using HamJet.IPC;
using HamJet.Data.Utilities;
using HamJet.Services.IPC;
using HamJet.Protocols.IPCProtocol;
using HamJet.Protocols.BaseProtocol;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{

    // This class provides UDP endpoints for the packed UDP messages to/from the SDU over the SDU Wifi connection
    // packed CAN messages are sent/received in NIL frames over the Wifi link and routed from/to simulation-grade
    // UDP (i.e. one CAN frame per UDP message)
    //
    public class SDUCANTunnelsEndpoint : IDisposable
    {
        private const int _SDUTunnel0LocalUDPPort = 47658;
        private const int _SDUTunnel1LocalUDPPort = 47659;

        // _sduUDPSockets is the 2 UDP endpoints that communicate with the SDU.
        // We exchange UDP payloads consisting of NIL wrapped CAN frames over these endpoints.
        private UDPSocket[] _sduUDPSockets;

        // _localUDPSockets is the 2 UDP endpoints that communicate with the local simulation/Interact.
        // We exchange UDP payloads consisting of individual CAN frames over these endpoints. These are
        // 'simulation grade' UDP ports, typically CANA and CANB
        private UDPFormattedMessageSocket<CANMessage>[] _localUDPSockets;

        // _sduMessages is the 2 queues for outbound (to the SDU) messages. (i.e. messages that have been
        // received from the local simulation/Interact)
        // We accumulate messages in the outbound queue and then bundle them for transmission to the SDU.
        // Transmission to the SDU occurs periodically (see BundleInterval)
        private ConcurrentQueue<CANMessage>[] _sduMessages;

        // BundleInterval, in milliseconds, is the interval over which outbound (to the SDU) messages are
        // accumulated over before they are transmitted to the SDU
        const int BundleInterval = 50;

        private Thread _senderThread;
        private CancellationTokenSource _senderTaskCancellationSource;
        private bool _isDisposed = false;

        public SDUCANTunnelsEndpoint()
        {
            // Setup our 2 (outbound) SDU queues
            _sduMessages =
            [
                new ConcurrentQueue<CANMessage>(),
                new ConcurrentQueue<CANMessage>(),
            ];

            // Setup our 2 SDU UDP Endpoints
            _sduUDPSockets =
            [
                new UDPSocket( port: _SDUTunnel0LocalUDPPort,
                               useSenderAsEndPoint: true,
                               prependHeaderOnSend: false ),
                new UDPSocket( port: _SDUTunnel1LocalUDPPort,
                               useSenderAsEndPoint: true,
                               prependHeaderOnSend: false )
            ];

            // Setup our 2 Local (simulation grade) UDP Endpoints
            // IMPORTANT: we use secondSocket: true here, as these are sockets are Interact's second
            // set of CANA/B sockets (The main Interact comms stack uses the first set). Both sets
            // of sockets are running within the same (Interact) processId, which is what is normally
            // used to filter our sent messages out of our received messages.
            // The isSecondSocket: true ensures messages sent on these sockets are received by the Interact
            // comms stack (and vice versa).
            ushort portA = IPCDirectory.GetUDPPort( "CANA" );
            ushort portB = IPCDirectory.GetUDPPort( "CANB" );
            _localUDPSockets =
            [
                new UDPFormattedMessageSocket<CANMessage>( portA, isSecondSocket: true ),
                new UDPFormattedMessageSocket<CANMessage>( portB, isSecondSocket: true )
            ];

            _sduUDPSockets[0].MessageReceivedHandler += this.SDUMessageReceivedHandler;
            _sduUDPSockets[1].MessageReceivedHandler += this.SDUMessageReceivedHandler;

            _localUDPSockets[0].MessageReceivedHandler += this.LocalMessageReceivedHandler;
            _localUDPSockets[1].MessageReceivedHandler += this.LocalMessageReceivedHandler;

            _senderTaskCancellationSource = new CancellationTokenSource();

            this.RunSenderTask();
        }

        public bool ForwardingIsEnabled { get; set; }

        public void Dispose()
        {
            // Ignore multiple Dispose() calls
            if ( Interlocked.Exchange( ref _isDisposed, true ) != false )
            {
                return;
            }

            // Clean shutdown order:
            //  1) Kill the workloads
            this.ForwardingIsEnabled = false;
            _sduUDPSockets[0].MessageReceivedHandler -= this.SDUMessageReceivedHandler;
            _sduUDPSockets[1].MessageReceivedHandler -= this.SDUMessageReceivedHandler;

            _localUDPSockets[0].MessageReceivedHandler -= this.LocalMessageReceivedHandler;
            _localUDPSockets[1].MessageReceivedHandler -= this.LocalMessageReceivedHandler;
            //  2) Signal the sender thread to stop
            _senderTaskCancellationSource.Cancel();
            //  3) Wait for the sender thread to stop
            _senderThread?.Join();
            _senderThread = null;

            //  4) clean up/close _sduUDPSockets (closes the sockets and frees the ports - they will need to be reopened if/when we reconnect)
            _sduUDPSockets.ForEach( socket => socket.Dispose() );
            _sduUDPSockets = [];

            //  5) clean up/close _localUDPSockets (4 ensures any hanging SDUMessageReceivedHandler calls have completed and therefore _localUDPSockets is no longer used)
            _localUDPSockets.ForEach( socket => socket.Dispose() );
            _localUDPSockets = [];

            //  6) Finally, we're done with the cancellation source, so dispose it
            _senderTaskCancellationSource.Dispose();
            _senderTaskCancellationSource = null;

            //  7) Clear the outbound queues to free the memory
            //     (this step is not entirely necessary, but it may help the GC as the CANMessages are short-lived
            //      whilst SDUCANTunnelsEndpoint and _sduMessages have likely been promoted to G2)
            _sduMessages.ForEach( q => q.Clear() );
            _sduMessages = [];

            GC.SuppressFinalize( this );
        }

        private void SDUMessageReceivedHandler( object sender, MessageReceivedEventArgs payload )
        {
            // Each received SDU payload may contain a number of CANFrames, formatted up as NILMessage(s).
            // Here, we break each NIL frame out and send it, immediately, to the relevant local UDP socket
            int network = ( sender == _sduUDPSockets[0] ) ? 0 :
                          ( sender == _sduUDPSockets[1] ) ? 1 :
                           throw new InvalidOperationException();

            // This lock is a cheap way of preserving received message order on each port/socket
            lock ( sender )
            {
                // Unpack NIL messages and forward to local UDP sockets
                byte[] receivedData = payload.Bytes;
                int index = 0;
                NILMessage receivedFrame = NILMessage.Decode( receivedData, ref index );
                while ( receivedFrame != null )
                {
                    // Bridge each received SDU NIL frame to our local UDP (simulation) ports
                    //PENDING: Introduce CANMessage constructor that uses Span<> instead of array and dlc
                    CANMessage transmitFrame = new( receivedFrame.Arbitrator, (uint)receivedFrame.Data.Length, receivedFrame.Data.ToArray(), (uint)receivedFrame.Data.Length, receivedFrame.TimeStamp );
                    _localUDPSockets[network].Send( transmitFrame );

                    receivedFrame = NILMessage.Decode( receivedData, ref index );
                }
            }
        }

        private void LocalMessageReceivedHandler( object sender, MessageReceivedArgs<CANMessage> payload )
        {
            int network = ( sender == _localUDPSockets[0] ) ? 0 :
                          ( sender == _localUDPSockets[1] ) ? 1 :
                          throw new InvalidOperationException();

            if ( this.ForwardingIsEnabled )
            {
                _sduMessages[network].Enqueue( payload.FormattedMessage );
            }
        }

        private void RunSenderTask()
        {
            void SenderThread()
            {
                // UDP Frames sent to SDU are limited to 100 bytes (see LinuxUtils/Common/Source/udp_interface.c)
                byte[] sduBuffer = new byte[100];
                short[] sequenceNumber = [0, 0];

                while ( !_senderTaskCancellationSource.IsCancellationRequested )
                {
                    for ( int network = 0; network < 2; ++network )
                    {
                        if ( this.ForwardingIsEnabled )
                        {
                            // Reset to buffer start
                            int index = 0;

                            while ( index + NILMessage.MaxFrameSize < sduBuffer.Length &&
                                    _sduMessages[network].TryDequeue( out CANMessage canFrame ) )
                            {
                                NILMessage nilFrame = new()
                                {
                                    Arbitrator = canFrame.Arbitrator,
                                    SequenceNumber = sequenceNumber[network]++,
                                    TimeStamp = canFrame.TimeStamp,
                                    Data = new Memory<byte>( canFrame.Data, 0, (int)canFrame.DLC )
                                };
                                nilFrame.Encode( sduBuffer, ref index );
                            }

                            // Send only what we've packed (i.e. 0..index)
                            if ( index > 0 )
                            {
                                _ = _sduUDPSockets[network].Send( sduBuffer.AsSpan( 0, index ) );
                            }
                        }
                        else
                        {
                            // Empty our SDU-bound queue
                            while ( _sduMessages[network].TryDequeue( out CANMessage _ ) )
                            {
                                ;
                            }
                        }
                    }

                    Thread.Sleep( BundleInterval );
                }
            };

            _senderThread = new Thread( () => SenderThread() )
            {
                // Use a background thread, so the thread terminates on app exit
                // (and doesn't block the app exit waiting for the thread to terminate, which is the foreground behaviour)
                IsBackground = true,
                Priority = ThreadPriority.Highest
            };
            _senderThread.Start();
        }


    }

}
