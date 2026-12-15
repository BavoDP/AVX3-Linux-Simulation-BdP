using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Threading;

using HamJet.RTE.Blocking;
using HamJet.RTE.Timing;
using HamJet.Drivers;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;
using Address = HamJet.Protocols.ISO11783Protocol.Address;
using HamJet.Protocols.NMEA2000Protocol;
using HamJet.Types.ISO11783Types;
using HamJet.Comms.ISO11783;
using HamJet.Comms.Network;
using HamJet.Comms.DataLink;
using HamJet.Comms.NMEA2000;

using System.Runtime.InteropServices;
using HamJet.Data.Utilities;

namespace HamJet.Protocols
{
    public enum NetworkIdentifier
    {
        // All Networks must be a power of 2
        Network0 = ( 1 << 0 ),
        Network1 = ( 1 << 1 ),
        NetworkAll = 0xFF
    }


    ////////////////////////////////////////////////////////////////////////
    // Event Argument Classes
    ////////////////////////////////////////////////////////////////////////
    public class ExceptionEventArgs : EventArgs
    {
        public ExceptionEventArgs( Exception exception )
        {
            this.Exception = exception;
        }

        public Exception Exception { get; set; }
    }

    public class MessageReceivedArgs : EventArgs
    {
        public MessageReceivedArgs( Address sourceAddress, IParameterGroup parameterGroup )
        {
            this.SourceAddress = sourceAddress;
            this.ParameterGroup = parameterGroup;
        }

        public Address SourceAddress { get; private set; }

        public IParameterGroup ParameterGroup { get; private set; }
    }


    ////////////////////////////////////////////////////////////////////////
    // Delegates
    ////////////////////////////////////////////////////////////////////////
    public delegate IParameterGroup DecoderFunc( PDU rxedPDU );
    public delegate void PGHandlerFunc( byte networkReference, Address sourceAddress, IParameterGroup rxedPG );


    ////////////////////////////////////////////////////////////////////////
    // Supporting Classes
    ////////////////////////////////////////////////////////////////////////
    public class NetworkPortData
    {
        private static ushort GetUDPPort( string channelName )
        {
            ushort port = DllGetUDPPort( channelName );
            if ( port == 0 )
            {
                throw new InsufficientMemoryException( $"Unable to allocate UDP port for {channelName}" );
            }
            return port;
        }

        ///////////////////////////////////////////////////////////////////////
        // Marshalled calls to the IPC Directory DLL
        ///////////////////////////////////////////////////////////////////////
        [DllImport( @"HamJet.IPC.Directory.v1.dll",
                    CallingConvention = CallingConvention.Cdecl,
                    CharSet = CharSet.Ansi, EntryPoint = "GetUDPPort" )]
        private static extern ushort DllGetUDPPort( [MarshalAs( UnmanagedType.LPStr )] string channelName );


        ///////////////////////////////////////////////////////////////////////
        // Class Implementation
        ///////////////////////////////////////////////////////////////////////
        public NetworkPortData( string canName, bool isUDP, AddressClaimNameData nameData, EventGroup events, Address address = Address.AddressGlobal )
        {
            this.CANRxEvent = events.MakeEvent();
            this.CANTxEvent = events.MakeEvent();
            this.CANUpEvent = events.MakeEvent();
            this.FramesWaitingEvent = events.MakeEvent();

            // Make CAN Driver - connected to either a Pipe or a UDP Port
            if ( isUDP )
            {
                ushort port = GetUDPPort( canName );
                _socket = new Win32MulticastSocketDriver( port );
                this.CANDriver = new CANOverSocketDriver( _socket );
            }
            else
            {
                this.CANDriver = new CANOverPipeDriver( "\\\\.\\pipe\\HJ." + canName, this.CANRxEvent, this.CANTxEvent, this.CANUpEvent );
            }
            // Make Bus Port
            this.BusPort = new BusPort( this.CANDriver );
            if ( nameData != null )
            {
                // Make Address Claim
                this.AddressClaim = new AddressClaimSTM( nameData, address );
            }
        }

        private readonly SocketDriver _socket = null;

        public AddressClaimSTM AddressClaim { get; }
        public CANDriver CANDriver { get; }
        public BusPort BusPort { get; }
        public Event CANRxEvent { get; }
        public Event CANTxEvent { get; }
        public Event CANUpEvent { get; }
        public Event FramesWaitingEvent { get; }
    }


    ////////////////////////////////////////////////////////////////////////
    // CANAccessService Class
    ////////////////////////////////////////////////////////////////////////

    /// <summary>
    /// This class provides a system-agnostic send/receive interface into a single-network or a dual-network HJ CAN-based System.
    /// Several instances may be created, however they are limited by the maximum number of Networks that the HamJet.Comms.Network.NetworkService
    /// can support - which at the time of writing is *4*.
    /// This means that you can create 4 single-network CANAccessService's or 2 dual-network ones, or some combination of that.
    ///
    /// Once created, support for the desired Protocols can be added to a CANAccessService, and then Handlers for received PG messages of
    /// the supported Protocols.
    ///
    /// Dual-network support is provided so that you can then send the same message (e.g a Heartbeat) to each Network at the same time, and it
    /// will get transmitted with the Claimed Address for each individual Network.
    ///
    /// Address Claim, Connected-Mode, and Fast-Packet are all supported by magic underneath - but you will need to write your own
    /// Request and Command handling.
    ///
    /// </summary>
    public class CANAccessService
    {
        public event EventHandler<ExceptionEventArgs> ExceptionHandler;

        private readonly NetworkPort[] _ports;
        private readonly NetworkPortData[] _portData;
        private readonly EventGroup _eventGroup = EventGroup.Create();
        private readonly Thread _networkEventHandlerThread;
        private readonly Event _tickEvent;
        private bool _running = false;

        private readonly Dictionary<Type, DecoderFunc> _decoders;
        private readonly Dictionary<Type, PGHandlerFunc> _handlers;

        public CANAccessService( string canNameA, string canNameB = "", bool useUDP = false, FastPacketFormat fastPacketFormat = FastPacketFormat.HJ,
                                 bool useAddressClaim = true, Address canAddressA = Address.AddressGlobal, Address canAddressB = Address.AddressGlobal )
        {
            Debug.Assert( !_running );

            string[] canNames = new string[2];
            Address[] canAddresses = new Address[2];
            uint nports = 0;

            if ( !string.IsNullOrEmpty( canNameA ) )
            {
                canNames[nports] = canNameA;
                canAddresses[nports++] = canAddressA;
            }
            if ( !string.IsNullOrEmpty( canNameB ) )
            {
                canNames[nports] = canNameB;
                canAddresses[nports++] = canAddressB;
            }
            Debug.Assert( nports > 0 );

            _ports = new NetworkPort[nports];
            _portData = new NetworkPortData[nports];

            _decoders = new Dictionary<Type, DecoderFunc>();
            _handlers = new Dictionary<Type, PGHandlerFunc>();

            _tickEvent = _eventGroup.MakeEvent();
            SystemTick.Init( 1, _tickEvent );

            uint id = (uint)Process.GetCurrentProcess().Id;
            byte ecuInstance = 0;
            byte function = (byte)HamJet.Types.HJTypes.AppType.Experiment;
            byte device = (byte)DeviceClass.SystemTools;
            AddressClaimNameData nameData = AddressClaimInterop.MakeAddressClaimNameData( id, ecuInstance, function, device );

            for ( uint i = 0; i < nports; i++ )
            {
                nameData.Mode = useAddressClaim && ( canAddresses[i] != Address.AddressGlobal ) ? AddressClaimSTM.Mode.Switching
                                                                                                : AddressClaimSTM.Mode.SelfConfigurable;

                _portData[i] = new NetworkPortData( canNames[i], useUDP, useAddressClaim ? nameData : null, _eventGroup, canAddresses[i] );
                _ports[i] = new NetworkOverCANPort( _portData[i].AddressClaim, _portData[i].BusPort, _portData[i].FramesWaitingEvent,
                                                    PoolInterop.TXCANFramePoolCapacity, fastPacketFormat );

                // Add the port to the native NetworkService as some things in native land use NetworkService directly
                var portReference = NetworkService.AddNetworkPort( _ports[i] );
                Debug.Assert( portReference != 0, "Ran out of Ports! Can't add " + canNames[i] );
                _ports[i].SetNetworkReference( portReference );
            }

            _networkEventHandlerThread = new Thread( new ThreadStart( this.ProcessNetworkEvents ) )
            {
                Name = "NETWORK_EVENT_HANDLER" + "_" + canNameA + "_" + canNameB
            };

        }

        public Address LocalAddress( uint index = 0 )
        {
            if ( ( _ports == null ) || ( index >= _ports.Length  ) )
            {
                throw new ArgumentOutOfRangeException( $"Index out of bounds - {StringHelpers.MethodName()}" );
            }

            return _ports[index].LocalAddress();
        }

        public void AddProtocol( Type pgnType, DecoderFunc decoder )
        {
            Debug.Assert( !_running );

            if ( _decoders.ContainsKey( pgnType ) )
            {
                _decoders[pgnType] = decoder;
            }
            else
            {
                _decoders.Add( pgnType, decoder );
            }
        }

        public void AddPGHandler( Type pgnType, PGHandlerFunc handler )
        {
            Debug.Assert( !_running );

            if ( _handlers.ContainsKey( pgnType ) )
            {
                _handlers[pgnType] += handler;
            }
            else
            {
                _handlers.Add( pgnType, handler );
            }
        }

        public void Start()
        {
            if ( ( _networkEventHandlerThread != null ) && !_networkEventHandlerThread.IsAlive )
            {
                // Start the thread to wait for CAN message events
                _running = true;
                _networkEventHandlerThread.Start();
            }
        }

        public void Stop()
        {
            SystemTick.Kill();
            _running = false;
            if ( ( _networkEventHandlerThread != null ) && _networkEventHandlerThread.IsAlive )
            {
                // we don't need the Abort at this point, and we may be better off re-implementing with a CancellationToken at some point
                //_networkEventHandlerThread.Abort();
                _networkEventHandlerThread.Join();
            }
        }

        public Commander StartCommander( NetworkIdentifier network, uint pgn, EncodedFields fields, Address destinationAddress = Address.AddressGlobal, ushort retryTimeout = 1000 )
        {
            NetworkPort networkPort = this.Port( network );
            var commander = new Commander();

            commander.Start( pgn, networkPort, (uint)network, destinationAddress, fields, retryTimeout );

            return commander;
        }

        public Commander StartCommander( NetworkIdentifier network, IParameterGroup pg, List<uint> requiredFields, Address destinationAddress = Address.AddressGlobal, ushort retryTimeout = 1000 )
        {
            return this.StartCommander( network, pg.PGN(), this.EncodePayloadFields( pg, requiredFields ), destinationAddress, retryTimeout );
        }

        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // PENDING: Currently, the Requestor only handles ACK/NACK responses.
        // Other requests should be handled by the using class which must call Done() after the requested message is received.
        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        public Requestor StartRequestor( NetworkIdentifier network, IParameterGroup pg, List<uint> requiredFields, Address destinationAddress = Address.AddressGlobal, ushort retryTimeout = 3000 )
        {
            NetworkPort networkPort = this.Port( network );
            var requestor = new Requestor();

            requestor.Start( pg.PGN(), networkPort, (uint)network, destinationAddress, this.EncodePayloadFields( pg, requiredFields ), retryTimeout );

            return requestor;
        }

        public Requestor StartRequestor( NetworkIdentifier network, uint pgn, Address destinationAddress = Address.AddressGlobal, ushort retryTimeout = 3000 )
        {
            NetworkPort networkPort = this.Port( network );
            var requestor = new Requestor();

            requestor.Start( pgn, networkPort, (uint)network, destinationAddress, null, retryTimeout );

            return requestor;
        }


        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // PENDING: The function EncodePayloadFields has only been tested when sending NVEraseDirectory PGNs
        // This function can pack fields containing object values which can be unboxed to an (int)
        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        private EncodedFields EncodePayloadFields( IParameterGroup parameterGroup, List<uint> requiredFields )
        {
            var payload = new EncodedFields();

            var parameterGroupPayloadFields = parameterGroup.ParameterGroupFieldMetadata;

            foreach ( var field in parameterGroupPayloadFields )
            {
                if ( requiredFields.Contains( field.FieldNo ) )
                {
                    var width = field.Width;
                    uint count = ( ( (uint)width + 7 ) / 8 );
                    byte[] fieldByteArray = new byte[width];

                    uint8_tArray swigBytes = new uint8_tArray( width );
                    int value = System.Convert.ToInt32( parameterGroup.FieldValue( field.Name ) );

                    SerialisationExtensions.PackInto( value, width, new Packer( fieldByteArray ) );

                    HamJet.RTE.Utilities.ByteArrayConverter.ToSwig( swigBytes, fieldByteArray, count );

                    // Add the field number and the data
                    payload.Add( (byte)field.FieldNo, swigBytes.cast(), width, false );
                }
            }

            return payload;
        }

        public bool Send( NetworkIdentifier network, IParameterGroup pg, Address destinationAddress = Address.AddressGlobal )
        {
            bool sent = false;
            PDUBuffer pduBuffer = PoolInterop.ClaimPDUBuffer();

            if ( pduBuffer != null && pg != null )
            {
                Blob blob = new Blob();
                DestinationAddressableSingleFrame destinationAddressableSingleFrame = new DestinationAddressableSingleFrame( 0, blob );
                DestinationAddressableFastPacket destinationAddressableFastPacket = new DestinationAddressableFastPacket( 0, blob );

                // PENDING: This should come from NetworkService::InitialisePDU() or this whole function should be swigged.
                if ( this.InitialisePDU( ref pduBuffer, ref pg, destinationAddress,
                                         ref destinationAddressableSingleFrame, ref destinationAddressableFastPacket ) )
                {
                    var port = this.Port( network );
                    if ( port != null )
                    {
                        // The referenced Network Port DOES exist. The send will fail if the local address claim is pending
                        if ( port.Send( pduBuffer ) )
                        {
                            sent = true;
                        }
                    }
                }
                pduBuffer.ReleaseClaim();
            }
            return sent;
        }

        public bool SendFrom( NetworkIdentifier network, IParameterGroup pg, Address sourceAddress, Address destinationAddress = Address.AddressGlobal )
        {
            bool sent = false;
            PDUBuffer pduBuffer = PoolInterop.ClaimPDUBuffer();

            if ( pduBuffer != null && pg != null )
            {
                Blob blob = new Blob();
                DestinationAddressableSingleFrame destinationAddressableSingleFrame = new DestinationAddressableSingleFrame( 0, blob );
                DestinationAddressableFastPacket destinationAddressableFastPacket = new DestinationAddressableFastPacket( 0, blob );

                // PENDING: This should come from NetworkService::InitialisePDU() or this whole function should be swigged.
                if ( InitialisePDU( ref pduBuffer, ref pg, destinationAddress,
                                    ref destinationAddressableSingleFrame, ref destinationAddressableFastPacket ) )
                {
                    var port = Port( network );
                    if ( port != null )
                    {
                        // The referenced Network Port DOES exist...
                        if ( sourceAddress == Address.AddressGlobal )
                        {
                            // ...send from it's claimed address (if there is one)
                            sent = port.Send( pduBuffer );
                        }
                        else
                        {
                            // ...send from the specified sourceAddress
                            sent = port.SendFrom( pduBuffer, sourceAddress );
                        }
                    }
                }
                pduBuffer.ReleaseClaim();
            }
            return sent;
        }


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void ProcessNetworkEvents()
        {
            // NetworkService::AddNetworkPort() should already have started the Address Claim(s) for the Port(s).

            while ( _running )
            {
                try
                {
                    // Wait for any event, or 1 ms
                    _eventGroup.WaitForAny( 1 );

                    // Tick the Interop library - This is responsible for ticking the timers needed for GroupFunctions
                    PeriodicTriggerInterop.MainTick( SystemTick.GetTickCount() );
                    PeriodicTriggerInterop.CommandTick( SystemTick.GetTickCount() );

                    this.SendFrames();
                    // Fetch and process PDUs
                    if ( _running )
                    {
                        this.ProcessPDUs();
                    }
                }
                catch ( Exception exception )
                {
                    this.SignalException( exception );
                }
            }
        }

        private void SendFrames()
        {
            // Send frames
            bool moreToSend = true;
            while ( moreToSend )
            {
                moreToSend = false;
                foreach ( var port in _ports )
                {
                    if ( port.RequiresFlush() )
                    {
                        moreToSend |= port.Flush();
                    }
                }
            }
        }

        /// <summary>
        /// Processes and dispatches any received packets.
        /// </summary>
        private void ProcessPDUs()
        {
            bool moreToFetch = true;
            while ( moreToFetch )
            {
                moreToFetch = false;
                foreach ( var port in _ports )
                {
                    if ( port.HasDataToFetch() )
                    {
                        PDUBuffer rxBuffer = port.Fetch();
                        if ( rxBuffer != null )
                        {
                            try
                            {
                                // Get the PDU and distribute it
                                PDU pdu = rxBuffer.PDUContent;

                                if ( pdu != null )
                                {
                                    // Pass down to any comms stack stuff that need to see the PDU
                                    PGTriggerInterop.MainPGTrigger( pdu );
                                    PGTriggerInterop.CommandPGTrigger( pdu );
                                    // Now see if the Application is interested in this PDU
                                    this.DecodeAndDistributePDU( pdu );
                                }
                            }
                            finally
                            {
                                rxBuffer.ReleaseClaim();
                            }
                        }
                        moreToFetch |= port.HasDataToFetch();
                    }
                }
            }
        }

        private IParameterGroup AttemptToDecode( PDU pdu, out Type pgnType )
        {
            // Attempt to decode the PDU
            // We don't know which Protocol it belongs to, so try each in turn
            // NOTE that if you have Protocols that have overlapping PG Numbers, this will stop at the first match it finds.
            // There is absolutely no way for this code to distinguish ABCProtocol PGN '65169' from DEFProtocol PGN '65169'.
            // It is up to the User to ensure all Protocols being used at one time have non-overlapping PGN definitions.
            uint pgn = pdu.PGN();

            foreach ( KeyValuePair<Type, DecoderFunc> decoder in _decoders )
            {
                IParameterGroup pg = null;
                pg = decoder.Value( pdu );
                if ( pg != null )
                {
                    pgnType = decoder.Key;
                    return pg;
                }
            }
            // Couldn't decode using any known protocol
            pgnType = null;
            return null;
        }

        private void DecodeAndDistributePDU( PDU pdu )
        {
            IParameterGroup pg = this.AttemptToDecode( pdu, out Type pgnType );
            if ( pg == null )
            {
                return;
            }

            if ( _handlers.TryGetValue( pgnType, out PGHandlerFunc handlerFunc ) )
            {
                handlerFunc.Invoke( pdu.SourceNetwork(), pdu.SourceAddress(), pg );
            }
        }


        private void SignalException( Exception exception )
        {
            this.ExceptionHandler?.Invoke( null, new ExceptionEventArgs( exception ) );
        }


        private NetworkPort Port( NetworkIdentifier network )
        {
            int index = NetworkIDToIndex( network );
            if ( index < _ports.Length )
            {
                return _ports[index];
            }
            else
            {
                return null;
            }
        }

        private static int NetworkIDToIndex( NetworkIdentifier network )
        {
            int networkReference = (int)network;
            // Make sure that the Network Reference is a power of 2
            Trace.Assert( ( networkReference & ( networkReference - 1 ) ) == 0 );

            int networkIndex = 0;
            while ( networkReference % 2 == 0 )
            {
                networkReference >>= 1;
                networkIndex++;
            }
            return networkIndex;
        }


        // PENDING: This should come from C++ NetworkService::InitialisePDU()
        private bool InitialisePDU( ref PDUBuffer pduBuffer,
                                    ref IParameterGroup parameterGroup,
                                    Address destinationAddress,
                                    ref DestinationAddressableSingleFrame destinationAddressableSingleFrame,
                                    ref DestinationAddressableFastPacket destinationAddressableFastPacket )
        {
            const int PFOffset = 16;
            const int PFMask = ( 0x000000FF << PFOffset );
            const int PSOffset = 8;
            const int PGNOffset = PSOffset;
            const int PFLastPDU1 = 0xEF;

            bool initialised = false;

            bool isPDU2 = ( ( ( parameterGroup.PGN() << PGNOffset ) & PFMask ) >> PFOffset ) > PFLastPDU1;

            if ( isPDU2 &&
                destinationAddress <= Address.AddressLast &&
                parameterGroup.EncodedSize() < HamJet.Comms.ISO11783.PDU.MaxFastPacketPDULength )
            {
                uint size = parameterGroup.EncodedSize();
                if ( !parameterGroup.IsFastPacket() )
                {
                    // If we are sending frames that aren't a fast packet to a specific address they can only be 7 bytes
                    // or less as the first byte is reserved for the PGN LSByte
                    Trace.Assert( size <= 7 );

                    // Create the DestinationAddressableSingleFrame PG from the given PG
                    destinationAddressableSingleFrame.Data.Allocate( parameterGroup.EncodedSize() );
                    parameterGroup.Pack( new Packer( destinationAddressableSingleFrame.Data.Data() ) );
                    destinationAddressableSingleFrame.PGNLSByte = (byte)( parameterGroup.PGN() & 0xFF );

                    // Initialise the PDU with the new PG
                    var swigPacker = new HamJet.Comms.SwigPacker( destinationAddressableSingleFrame.EncodedSize() );
                    var encodedSize = destinationAddressableSingleFrame.Pack( swigPacker );

                    initialised = pduBuffer.PDUContent.Initialise( destinationAddressableSingleFrame.PGN(),
                                                                   destinationAddressableSingleFrame.Priority(),
                                                                   swigPacker.Data.cast(),
                                                                   encodedSize,
                                                                   destinationAddressableSingleFrame.IsFastPacket(), destinationAddress );
                }
                else
                {
                    // Create the DestinationAddressableFastPacket PG from the given PG
                    destinationAddressableFastPacket.Data.Allocate( parameterGroup.EncodedSize() );
                    parameterGroup.Pack( new Packer( destinationAddressableFastPacket.Data.Data() ) );
                    destinationAddressableFastPacket.PGNLSByte = (byte)( parameterGroup.PGN() & 0xFF );

                    // Initialise the PDU with the new PG
                    var swigPacker = new HamJet.Comms.SwigPacker( destinationAddressableFastPacket.EncodedSize() );
                    var encodedSize = destinationAddressableFastPacket.Pack( swigPacker );
                    initialised = pduBuffer.PDUContent.Initialise( destinationAddressableFastPacket.PGN(),
                                                                   destinationAddressableFastPacket.Priority(),
                                                                   swigPacker.Data.cast(),
                                                                   encodedSize,
                                                                   destinationAddressableFastPacket.IsFastPacket(), destinationAddress );
                }
            }
            else
            {
                var swigPacker = new HamJet.Comms.SwigPacker( parameterGroup.EncodedSize() );
                // Parameter group is a PDU1 or a broadcast PDU2 or will be sent using ISO11783 connected mode - initialise as usual
                var encodedSize = parameterGroup.Pack( swigPacker );
                initialised = pduBuffer.PDUContent.Initialise( parameterGroup.PGN(), parameterGroup.Priority(),
                                                               swigPacker.Data.cast(), encodedSize,
                                                               parameterGroup.IsFastPacket(), destinationAddress );
            }
            return initialised;
        }

    }
}
