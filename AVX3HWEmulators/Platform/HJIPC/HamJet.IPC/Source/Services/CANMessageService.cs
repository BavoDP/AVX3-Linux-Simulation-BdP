using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Diagnostics;
using System.Threading;
using HamJet.Data.Utilities;
using HamJet.IPC;
using HamJet.IPC.NamedPipes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.IPCProtocol;
using HamJet.Protocols.ISO11783Protocol;


namespace HamJet.Services.IPC
{
    public interface IPGProcessor
    {
        void ProcessPG( IParameterGroup pg, Address sourceAddress );
    }

    // Message Handler class to make it easy to get notified when a particular Parameter Group arrives.
    // If you want a generic Handler to do the sorting yourself, you can make one as `PGHandler<IParameterGroup>`.
    //
    public class PGHandler<ParameterGroup> : IPGProcessor
         where ParameterGroup : IParameterGroup
    {
        private readonly Action<ParameterGroup> _handler;

        public PGHandler( Action<ParameterGroup> handler )
        {
            _handler = handler;
        }

        public void ProcessPG( IParameterGroup pg, Address sourceAddress )
        {
            if ( pg is ParameterGroup relevantPG )
            {
                _handler.Invoke( relevantPG );
            }
        }
    }


    public interface IPeriodicPGSender
    {
        bool SendIsDue();

        IParameterGroup GeneratePG();

        void RegisterSent();

        Address? SourceAddress { get; }
        Address? DestinationAddress { get; }
    }

    // Helper class to make it easy to set-up the Service to send messages periodically
    //
    public class PeriodicPGSender : IPeriodicPGSender
    {
        // Holding on to an Enumerator means we can do just a single iteration of the foreach, on each call to GeneratePG().
        // We can create an infinite Enumerator by repeating forever an IEnumerable or a single item.
        // This way, the implementation is always the same regardless of which constructor is used,
        // and avoids needing to implement wrapping counts etc manually.
        private readonly IEnumerator<Func<IParameterGroup>> _pgGenerators;
        private TimeSpan _period;
        private Stopwatch _lastSent;

        // Constructor for a single PG
        public PeriodicPGSender( Func<IParameterGroup> pgGenerator, TimeSpan period, Address? sourceAddress = null )
        {
            _pgGenerators = RepeatForever( pgGenerator ).GetEnumerator();
            _period = period;
            _lastSent = Stopwatch.StartNew();

            this.SourceAddress = sourceAddress;
        }

        // Constructor for an IEnumerable collection of PGs. Each call to GeneratePG() will pull a single PG from this collection,
        // and over the course of several calls will loop through all of them, before returning back to the first one at the end.
        // Useful to send a multiplexed PG where each variant needs to be sent in a round-robin fashion, not in a burst.
        public PeriodicPGSender( IEnumerable<Func<IParameterGroup>> pgGenerators, TimeSpan period, Address? sourceAddress = null )
        {
            _pgGenerators = RepeatForever( pgGenerators ).GetEnumerator();
            _period = period;
            _lastSent = Stopwatch.StartNew();

            this.SourceAddress = sourceAddress;
        }

        public bool SendIsDue()
        {
            return _lastSent.Elapsed >= _period;
        }

        public IParameterGroup GeneratePG()
        {
            _pgGenerators.MoveNext();
            return _pgGenerators.Current();
        }

        public void RegisterSent()
        {
            _lastSent = Stopwatch.StartNew();
        }

        public Address? SourceAddress { get; init; }
        public Address? DestinationAddress => null;

        // IEnumerable adapter to repeat a sequence forever.
        // RepeatForever( [a, b, c] ) => [a, b, c, a, b, c, a, b, c,...]
        private static IEnumerable<T> RepeatForever<T>( IEnumerable<T> source )
        {
            while ( true )
            {
                foreach ( T item in source )
                {
                    yield return item;
                }
            }
        }

        // IEnumerable adapter to repeat a single value forever.
        // RepeatForever( a ) => [a, a, a, a, a, ...]
        private static IEnumerable<T> RepeatForever<T>( T source )
        {
            while ( true )
            {
                yield return source;
            }
        }
    }

    // Providing the generic type was previously required because C# lacks generic type deduction,
    // but it wasn't actually required for the functionality to work, because everything is IParameterGroup based.
    // Maintain support for existing code:
    public class PeriodicPGSender<ParameterGroup> : PeriodicPGSender
        where ParameterGroup : IParameterGroup
    {
        // Only the constructor for a single PG.
        // Unsure if C# will optimise the extra call to convert a Func<ParameterGroup> to a Func<IParameterGroup>
        public PeriodicPGSender( Func<ParameterGroup> pgGenerator, TimeSpan period, Address? sourceAddress = null )
            : base( () => pgGenerator.Invoke(), period, sourceAddress )
        {
        }
    }

    // Struct to define the Channel to open
    //
    public struct MessageChannel
    {
        public string Name;
        // Specify *either* Name or Port
        // Will prefer Name if it is set, and will use Port otherwise
        public ushort Port;
        public bool IsUDP;
    }


    // PENDING: This is specifically designed as a simple send/receive service for single-frame messages ONLY!
    // If you want to do anything more complex (such as ISO11783 Address Claim, ISO11783 Connected-Mode, NMEA2000 Fast-Packet, etc.)
    // it would be better to bite the bullet and use the full HJCANComms Framework stack rather than re-implementing everything here.
    // Although that does come with a LOT of baggage...
    public class CANMessageService
    {
        private ConcurrentBag<Func<CANMessage, IParameterGroup>> _decoders = null;
        private ConcurrentBag<IPGProcessor> _processors = null;
        private ConcurrentBag<IPeriodicPGSender> _senders = null;
        private UDPFormattedMessageSocket<CANMessage> _udpClient;
        private PipeClient _pipeClient;

        private readonly FormattedMessageDecoder _pipeDecoder;
        private readonly Timer _sendTick;
        private int _sendTickInProgress = 0;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public CANMessageService( int sendTickPeriod = 10 )
        {
            this._pipeDecoder = new FormattedMessageDecoder();
            this._pipeDecoder.CANEvent += this.OnCANSourceMessageReceived;

            this.Decoders = new List<Func<CANMessage, IParameterGroup>>();
            // Default the encoder to ISO11783:
            this.Encoder = ( pg ) => EncodeISO11783CANMessage( pg, this.Address, Address.AddressGlobal );
            this.AddressedEncoder = ( pg, address ) => EncodeISO11783CANMessage( pg, address.source, address.destination );

            _sendTick = new Timer( this.SendTick, null, 0, sendTickPeriod);
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MessageChannel Channel
        {
            set
            {
                Console.WriteLine( $"Channel being set" );
                // Out with the old
                _udpClient?.Dispose();
                _udpClient = null;

                _pipeClient?.Stop();
                _pipeClient = null;

                if ( !string.IsNullOrEmpty( value.Name ) || ( value.Port != 0 ))
                {
                    // And in with the new
                    if ( value.IsUDP )
                    {
                        ushort port = 0;
                        if ( !string.IsNullOrEmpty( value.Name ) )
                        {
                            port = IPCDirectory.GetUDPPort( value.Name );
                        }
                        else
                        {
                            port = value.Port;
                        }
                        Debug.WriteLine( $"Opening UDP port {port}" );
                        Console.WriteLine( $"[CAN] Channel '{value.Name}' -> UDP port {port}" );
                        _udpClient = new UDPFormattedMessageSocket<CANMessage>( port );
                        _udpClient.MessageReceivedHandler += this.OnCANSourceMessageReceived;
                    }
                    else
                    {
                        // CAN Pipes are almost always in the form "\\.\pipe\HJ.CAN<something>".
                        // Ensure the "HJ." gets put on the front if it's not there, but the "CAN<something>" bit is purely
                        // up to the caller to get right...
                        string pipeName = value.Name.StartsWith( "HJ." ) ? value.Name
                                                                         : "HJ." + value.Name;
                        Debug.WriteLine( $"Opening CAN Pipe {pipeName}" );
                        Console.WriteLine( $"[CAN] Channel '{value.Name}' -> CAN Pipe {pipeName}" );
                        _pipeClient = new PipeClient( pipeName, Pipe.RequiredBufferSize<CANMessage>() );
                        _pipeClient.MessageReceivedEvent += _pipeDecoder.OnMessageReceived;
                    }
                }
            }
        }

        public Address Address { get; set; } = Address.AddressInvalid;

        public bool IsConnected => ( ( _udpClient != null ) || ( ( _pipeClient != null ) && _pipeClient.IsConnected ) );

        public IEnumerable<Func<CANMessage, IParameterGroup>> Decoders
        {
            get => _decoders;
            set => _decoders = new ConcurrentBag<Func<CANMessage, IParameterGroup>>(value);
        }

        public void AddDecoder(Func<CANMessage, IParameterGroup> decoder) => _decoders.Add(decoder);

        public Func<IParameterGroup, CANMessage> Encoder { get; set; }

        public Func<IParameterGroup, (Address source, Address destination), CANMessage> AddressedEncoder { get; set; }

        public IEnumerable<IPGProcessor> PGProcessors
        {
            get => _processors;
            set => _processors = new ConcurrentBag<IPGProcessor>(value);
        }

        public void AddPGProcessor(IPGProcessor processor) => _processors.Add(processor);

        public IEnumerable<IPeriodicPGSender> PeriodicPGSenders
        {
            get => _senders;
            set => _senders = new ConcurrentBag<IPeriodicPGSender>(value);
        }

        public void AddPeriodicPGSender(IPeriodicPGSender sender) => _senders.Add(sender);

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static CANMessage EncodeISO11783CANMessage( IParameterGroup parameterGroup, Address fromAddress, Address destinationAddress )
        {
            var frame = new CANFrame((Priority)parameterGroup.Priority(), parameterGroup.PGN(), fromAddress, parameterGroup.ToBytes())
            {
                // PDU2 is automatically set to AddressGlobal, and this set will be discarded,
                // but for PDU1 this is what's required to actually set the destination address.
                Destination = destinationAddress
            };

            // A CANMessage must always have 8 bytes of internal storage. It does not check the DLC when Packing.
            // The constructor enforces this, but the object initialiser style does not.
            return new CANMessage( frame.Identifier, frame.DLC, frame.Data, (uint)frame.Data.Length, frame.TimeStamp );
        }

        public static CANMessage Encode11BitCANMessage( IParameterGroup parameterGroup )
        {
            var frame = new CANFrame( (uint)parameterGroup.PGN(), new byte[8], 8, 0 );
            frame.SetStandardIdentifier( parameterGroup.PGN() );

            var data = parameterGroup.ToBytes();
            // A CANMessage must always have 8 bytes of internal storage. It does not check the DLC when Packing.
            // The constructor enforces this, but the object initialiser style does not.
            return new CANMessage( frame.Identifier, (uint)data.Length, data, (uint)data.Length, 0 );
        }

        public static CANMessage EncodeRawCANMessage( IParameterGroup parameterGroup )
        {
            var data = parameterGroup.ToBytes();

            // A CANMessage must always have 8 bytes of internal storage. It does not check the DLC when Packing.
            // The constructor enforces this, but the object initialiser style does not.
            return new CANMessage( parameterGroup.PGN(), (uint)data.Length, data, (uint)data.Length, 0 );
        }

        public bool Send( IParameterGroup pg )
        {
            var message = this.Encoder?.Invoke( pg );
            return Send( message );
        }

        public bool SendFrom( IParameterGroup pg, Address sourceAddress, Address destinationAddress = Address.AddressGlobal )
        {
            var message = this.AddressedEncoder?.Invoke( pg, (sourceAddress, destinationAddress) );
            return Send( message );
        }

        private bool Send( CANMessage message )
        {
            if ( this.IsConnected )
            {
                if ( message == null )
                {
                    return false;
                }

                if ( _udpClient != null )
                {
                    return _udpClient.Send( message );
                }
                if ( _pipeClient != null )
                {
                    try
                    {
                        _pipeClient.Write( message.ToBytes() );
                    }
                    catch ( System.IO.IOException )
                    {
                        return false;
                    }
                    return true;
                }
                return false;
            }
            else
            {
                return false;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void OnCANSourceMessageReceived( object sender, MessageReceivedArgs<CANMessage> eventArgs )
        {
            if ( eventArgs.FormattedMessage is CANMessage formattedCANMessage )
            {
                this.ProcessCANFrame( formattedCANMessage );
            }
        }

        private void ProcessCANFrame( CANMessage frame )
        {
            if ( Decoders != null && PGProcessors != null )
            {
                foreach ( Func<CANMessage, IParameterGroup> decoder in Decoders )
                {
                    IParameterGroup pg = decoder( frame );
                    if ( pg != null )
                    {
                        var address = (Address)( frame.Arbitrator & 0xFF );
                        foreach ( IPGProcessor processor in PGProcessors )
                        {
                            processor.ProcessPG( pg, address );
                        }
                    }
                }
            }
        }

        private void SendTick( object stateInfo )
        {
            if ( Interlocked.CompareExchange( ref _sendTickInProgress, 1, 0 ) != 0 )
            {
                return;
            }

            try
            {
                if ( this.PeriodicPGSenders != null )
                {
                    // Send all Due senders that we can each time, this is required for high-rate PGs
                    foreach ( IPeriodicPGSender sender in this.PeriodicPGSenders )
                    {
                        try
                        {
                            if ( sender.SendIsDue() )
                            {
                                bool success = sender.SourceAddress == null ? this.Send( sender.GeneratePG() )
                                                                            : this.SendFrom( sender.GeneratePG(), (Address)sender.SourceAddress, sender.DestinationAddress ?? Address.AddressGlobal );

                                if ( success )
                                {
                                    sender.RegisterSent();
                                }
                                else
                                {
                                    // Send only fails if we're not connected so don't go try the next one...
                                    break;
                                }
                            }
                        }
                        catch ( Exception ex )
                        {
                            Diagnostics.App.Record.Exception( ex );
                            // continue with the next sender
                        }
                    }
                }
            }
            catch ( Exception ex)
            {
                // moving through the enumeration failed, try again next time
                Diagnostics.App.Record.Exception( ex );
            }
            finally
            {
                Interlocked.Exchange( ref _sendTickInProgress, 0 );
            }
        }
    }
}
