using System;
using System.Threading;
using System.Collections.Generic;
using System.Collections.Concurrent;
using System.Diagnostics;
using System.Linq;
using System.ComponentModel;

using HamJet.Drivers;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.ISO11783Protocol;
using Address = HamJet.Protocols.ISO11783Protocol.Address;
using HamJet.Protocols.NMEA2000Protocol;
using HamJet.RTE.Blocking;
using HamJet.RTE.Timing;
using HamJet.Diagnostics.App;
using HamJet.Comms.ISO11783;
using HamJet.Comms.Network;
using HamJet.Comms.DataLink;
using HamJet.Types.ISO11783Types;
using HamJet.Models.Support;
using HamJet.SystemAccess.AVX3.PGRequestHandling;
using HamJet.Data.Utilities;
using HamJet.Services.IPC;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class PDUEventArgs : EventArgs
    {
        public PDUEventArgs( PDU _pdu ) { pdu = _pdu; }
        public PDU pdu;
    }

    // Only the "Application Level" Protocols that may clash are filterable here.
    // NMEA2000, ISO11783, and HJProtocol are always supported.
    [Flags]
    public enum DecoderFlags
    {
        // Note: Powers of 2 to allow for using | to select multiple

        None = 0,
        AVX3Protocol = 1,
        XCProtocol = 2,
        PLEProtocol = 4
    }

    public static class NetworkAccessService
    {
        private static DecoderFlags _decoderFlags;
        private static NetworkPort[] _networkPorts;
        private static AddressClaimSTM[] _addressClaimSTMs;
        private static Win32MulticastSocketDriver[] _socketDrivers;
        private static CANDriver[] _canDrivers;
        private static BusPort[] _busPorts;
        private static EventGroup _eventGroup = null;
        private static uint _networkPortCount;
        private static bool _processPDUs;
        private static Thread _networkEventHandlerThread;
        private static Event _tickEvent;
        private static Event[] _framesWaitingEvent;

        private static ConcurrentDictionary<string, INodeDataProcessor<IParameterGroup>> _addressLockedPGProcessors;
        private static List<INodeDataProcessor<IParameterGroup>> _globalPGProcessors;
        private static List<PersistentRetriever> _persistentRetrievers;

        // As the persistent retrievers list Add/Remove will be accessed from two threads, we need to have a lock
        private static readonly Object _persistentRetrieverLock = new Object();
        // This Dictionary must also be concurrent as we may be checking if a conflict exists when a new claim comes in
        private static ConcurrentDictionary<IdentityNumber, (byte, Address)> _addressClaims;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public static DateTime LastAddressClaimedReceivedTime { get; private set; }
        public static bool AddressClaimConflictExists => _addressClaims.GroupBy( ( x ) => x.Value ).Where( x => x.Count() > 1 ).Any();

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        // Default to AVX3Protocol as the primary user of this NetworkAccessService is AVX Field Support.
        public static void Initialise( DecoderFlags decoderFlags = DecoderFlags.AVX3Protocol )
        {
            int taskId = Record.TaskStart( "Initialising Network Access Service", "Startup" );

            // Ensure we have a brand new Event Group every time we get initialised
            _eventGroup?.Dispose();
            _eventGroup = EventGroup.Create();
            // Re-initialise the underlying Comms Stack and its Buffer Pools
            PoolInterop.Reset();

            // An Address Claimed could have been received just before we were initialised
            // so be pessimistic and say one was received just now
            LastAddressClaimedReceivedTime = DateTime.Now;
            _addressClaims = new ConcurrentDictionary<IdentityNumber, (byte, Address)>();

            _decoderFlags = decoderFlags;

            string[] udpNames = { "CANA", "CANB" };
            _networkPortCount = (uint)udpNames.Length;

            _networkPorts = new NetworkPort[_networkPortCount];
            _addressClaimSTMs = new AddressClaimSTM[_networkPortCount];
            _busPorts = new BusPort[_networkPortCount];
            _socketDrivers = new Win32MulticastSocketDriver[_networkPortCount];
            _canDrivers = new CANDriver[_networkPortCount];
            _framesWaitingEvent = new Event[_networkPortCount];

            _tickEvent = _eventGroup.MakeEvent();
            SystemTick.Init( 1, _tickEvent );

            // PENDING - what should these be??
            uint idCode = 0x1FFFFFFF;
            byte ecuInstance = 0;
            byte function = 0;
            byte device = (byte)DeviceClass.SystemTools;
            HamJet.Comms.ISO11783.AddressClaimNameData nameData = AddressClaimInterop.MakeAddressClaimNameData( idCode, ecuInstance, function, device );
            nameData.Mode = AddressClaimSTM.Mode.SelfConfigurable;

            for ( uint i = 0; i < _networkPortCount; i++ )
            {
                _framesWaitingEvent[i] = _eventGroup.MakeEvent();

                // Make driver
                ushort port = IPCDirectory.GetUDPPort( udpNames[i] );
                _socketDrivers[i] = new Win32MulticastSocketDriver( port );
                _canDrivers[i] = new CANOverSocketDriver( _socketDrivers[i] );

                // Make Bus Port
                _busPorts[i] = new BusPort( _canDrivers[i] );

                // Make new network port
                _addressClaimSTMs[i] = new AddressClaimSTM( nameData, Address.AddressGlobal );
                _networkPorts[i] = new NetworkOverCANPort( _addressClaimSTMs[i], _busPorts[i], _framesWaitingEvent[i],
                                                           PoolInterop.TXCANFramePoolCapacity );
                _networkPorts[i].SetNetworkReference( (byte)( 1 << (int)i ) );

                // Add the port to the native NetworkService as some things in native land
                // use NetworkService directly
                NetworkService.AddNetworkPort( _networkPorts[i] );
            }

            _addressLockedPGProcessors = new ConcurrentDictionary<string, INodeDataProcessor<IParameterGroup>>();
            _globalPGProcessors = new List<INodeDataProcessor<IParameterGroup>>();

            _persistentRetrievers = new List<PersistentRetriever>();

            _processPDUs = false;

            _networkEventHandlerThread = new Thread( new ThreadStart( ProcessNetworkEvents ) )
            {
                Name = "NETWORK_EVENT_HANDLER",
                IsBackground = true,
                //PENDING: Review if Highest is the most appropriate choice here
                Priority = ThreadPriority.Highest
            };

            Record.TaskEnd( taskId );
        }

        public static void Start( int operationPeriod )
        {
            int taskId = Record.TaskStart( "Starting Network Access Service", "Startup" );

            NetworkOperationService.Start( operationPeriod );

            if ( ( _networkEventHandlerThread != null ) &&
                 ( !_networkEventHandlerThread.IsAlive ) )
            {
                // Start a thread to wait for CAN protocol events.
                _processPDUs = true;

                _networkEventHandlerThread.Start();
            }

            Record.TaskEnd( taskId );
        }

        /// Stop the NetworkAccessService
        /// Note that once you've Stopped, you can't Start again unless you call Initialise again
        public static void Stop()
        {
            _processPDUs = false;

            NetworkOperationService.Stop();

            if ( ( _networkEventHandlerThread != null ) &&
                 ( _networkEventHandlerThread.IsAlive ) )
            {
                if ( !_networkEventHandlerThread.Join( 2000 ) )
                {
                    Record.Detail( "_networkEventHandlerThread did not stop within timeout", "ThreadControl" );
                }
            }
        }

        public static bool Send( NetworkIdentifier network, IParameterGroup parameterGroup, Address destinationAddress = Address.AddressGlobal )
        {
            // If connected mode is required and one is already in progress.
            // Do not even try! See ISO11783Comms::PDUForge.
            if ( ( parameterGroup.EncodedSize() > HamJet.Comms.ISO11783.PDU.MaxFastPacketPDULength ) &&
                ( _networkPorts[NetworkAccessService.NetworkIdentifierToIndex( network )].ConnectedModeInProgress() ) )
            {
                Record.Error( $"Failed to send PGN {ToPGName( parameterGroup.PGN() )} ({parameterGroup.PGN()}) -" +
                             $"Connected Mode is in progress on network {network}.", "NetworkSend" );
                return false;
            }

            bool sent = false;
            PDUBuffer pduBuffer = PoolInterop.ClaimPDUBuffer();

            if ( pduBuffer != null && parameterGroup != null )
            {
                int networkIndex = NetworkAccessService.NetworkIdentifierToIndex( network );
                Blob blob = new Blob();
                DestinationAddressableSingleFrame destinationAddressableSingleFrame = new DestinationAddressableSingleFrame( 0, blob );
                DestinationAddressableFastPacket destinationAddressableFastPacket = new DestinationAddressableFastPacket( 0, blob );

                // PENDING: This should come from NetworkService::InitialisePDU() or this whole function should be swigged.
                if ( InitialisePDU( ref pduBuffer, ref parameterGroup, destinationAddress,
                                    ref destinationAddressableSingleFrame, ref destinationAddressableFastPacket ) )
                {
                    if ( networkIndex >= _networkPortCount )
                    {
                        Record.Error( $"Failed to send PGN {ToPGName( parameterGroup.PGN() )} ({parameterGroup.PGN()}) - invalid network reference ({network}).", "NetworkSend" );
                    }
                    else if ( _networkPorts[networkIndex].LocalAddress() == Address.AddressNull )
                    {
                        Record.Error( $"Failed to send PGN {ToPGName( parameterGroup.PGN() )} ({parameterGroup.PGN()}) - local address is AddressNull.", "NetworkSend" );
                    }
                    else
                    {
                        // The referenced network port does exist AND has an address so the PDU buffer can be sent
                        if ( _networkPorts[networkIndex].Send( pduBuffer ) )
                        {
                            sent = true;
                        }
                        else
                        {
                            Record.Error( $"Failed to send PGN {ToPGName( parameterGroup.PGN() )} ({parameterGroup.PGN()}) - NetworkPort::Send failed.", "NetworkSend" );
                        }
                    }
                }
                else
                {
                    Record.Error( $"Failed to send PGN {ToPGName( parameterGroup.PGN() )} ({parameterGroup.PGN()}) - Could not initialise PDU.", "NetworkSend" );
                }

                pduBuffer.ReleaseClaim();
            }
            else
            {
                Record.Error( $"Failed to send PGN {ToPGName( parameterGroup.PGN() )} ({parameterGroup.PGN()}) - Could not claim PDU buffer.", "NetworkSend" );
            }
            return sent;
        }

        public static IPDUBufferPort NetworkPort( NetworkIdentifier identifier )
        {
            int networkIndex = NetworkAccessService.NetworkIdentifierToIndex( identifier );
            if ( networkIndex < _networkPortCount )
            {
                return _networkPorts[networkIndex];
            }
            else
            {
                return null;
            }
        }

        public static PGNBasedOperationResult Retrieve( PGNBasedDataItem dataItem,
                                                        NodeAddress retrievalAddress,
                                                        PGFieldList fields,
                                                        bool blockCaller = false,
                                                        bool blockQueue = false,
                                                        int priority = NetworkOperationQueue.HighestPriority,
                                                        uint maxRetryCount = 0 )
        {
            PGNBasedOperationResult status = PGNBasedOperationResult.NotStarted;

            if ( ( dataItem.PGN != (uint)Protocols.HJProtocol.PGNumber.PGNumberInvalid ) &&
                 ( dataItem.Parent != null ) && ( retrievalAddress != null ) )
            {
                if ( maxRetryCount != 0 )
                {
                    // We need to add the PersistentRetriever on this dataItem before calling Retrieve so that it still gets handled correctly if it
                    // blocks the caller.
                    var retriever = new PersistentRetriever( dataItem, fields, priority, blockCaller, blockQueue, maxRetryCount );
                    retriever.RetrievalCompleteHandler += OnPersistentRetrievalComplete;
                    lock ( _persistentRetrieverLock )
                    {
                        _persistentRetrievers.Add( retriever );
                    }
                }
                status = NetworkOperationService.Retrieve( dataItem, retrievalAddress, fields, priority, blockCaller, blockQueue );
            }
            else
            {
                Record.Error( "Either PGN is invalid or ParentNode is null or retrievalAddress is null", "PGNRetrieval" );
            }

            return status;
        }

        // PENDING - line up the argument order with Retrieve and down to NetworkOperationService
        // PENDING: This should have a non-blocking option with a callback that triggers on delivery completion.
        //          Usually this is run in a worker thread that is managed by the thread pool. Blocking worker
        //          threads may trigger long delay on tasks being run if the thread pool decides to prevent
        //          thread explosion.
        // default 3 second timeout
        public static PGNBasedOperationResult Deliver( uint PGN,
                                                       PGFieldList payloadFields,
                                                       NodeAddress deliveryAddress,
                                                       ushort retryTimeout = 3000,
                                                       bool blockQueue = false )
        {
            return NetworkOperationService.Deliver( PGN, payloadFields, deliveryAddress, retryTimeout, blockQueue );
        }

        public static bool RegisterPGProcessor( INodeDataProcessor<IParameterGroup> pgProcessor )
        {
            if ( !_globalPGProcessors.Contains( pgProcessor ) )
            {
                Record.Detail( $"Registering Global PG processor {pgProcessor.GetType().Name}",
                               "SystemAccess" );

                _globalPGProcessors.Add( pgProcessor );
                return true;
            }
            else
            {
                Record.Detail( $"Unable to register Global PG processor {pgProcessor.GetType().Name} - already registered",
                               "SystemAccess" );
                return false;
            }
        }

        public static bool RegisterPGProcessor( INodeDataProcessor<IParameterGroup> pgProcessor, NodeAddress nodeAddress )
        {
            // If the address is "Global" register as a global PG processor
            if ( nodeAddress.Address == (byte)HamJet.Protocols.ISO11783Protocol.Address.AddressGlobal )
            {
                Record.Detail( $"Registering Global PG processor for CAN address {nodeAddress.Network}.{(byte)nodeAddress.Address} [{nodeAddress}]",
                               "SystemAccess",
                               $"{nodeAddress.Network}" );
                return RegisterPGProcessor( pgProcessor );
            }

            // Otherwise attempt to register for this address, if the address has not already been registered
            if ( !_addressLockedPGProcessors?.ContainsKey( nodeAddress.ToString() ) == true )
            {
                Record.Detail( $"Registering PG processor for CAN address {nodeAddress.Network}.{(byte)nodeAddress.Address} [{nodeAddress}]",
                               "SystemAccess",
                               $"{nodeAddress.Network}");
                _addressLockedPGProcessors[nodeAddress.ToString()] = pgProcessor;
                return true;
            }
            else
            {
                Record.Detail( $"Unable to register PG processor for CAN address {nodeAddress.Network}.{(byte)nodeAddress.Address} [{nodeAddress}] - already registered",
                               "SystemAccess",
                               $"{nodeAddress.Network}" );
                return false;
            }
        }

        public static void DeregisterPGProcessor( INodeDataProcessor<IParameterGroup> pgProcessor )
        {
            _globalPGProcessors.Remove( pgProcessor );
        }

        public static void DeregisterPGProcessor( NodeAddress nodeAddress )
        {
            if ( _addressLockedPGProcessors != null )
            {
                if ( _addressLockedPGProcessors.ContainsKey( nodeAddress.ToString() ) )
                {
                    Record.Detail( String.Format( "Deregistering PG processor for CAN address {0}.{1} [{2}]", nodeAddress.Network, (byte)nodeAddress.Address, nodeAddress.ToString() ),
                                 "SystemAccess",
                                 String.Format( "{0}", nodeAddress.Network ) );
                    if ( !_addressLockedPGProcessors.TryRemove( nodeAddress.ToString(), out _ ) )
                    {
                        Record.Error( "UNABLE TO REMOVE PGPROCESSOR", "Other" );
                    }
                }
            }
        }

        public static INodeDataProcessor<IParameterGroup> GetPGProcessor( NodeAddress address )
        {
            INodeDataProcessor<IParameterGroup> pgProcessor = null;

            if ( _addressLockedPGProcessors != null )
            {
                if ( _addressLockedPGProcessors.ContainsKey( address.ToString() ) )
                {
                    pgProcessor = _addressLockedPGProcessors[address.ToString()];
                }
            }

            return pgProcessor;
        }

        public static void DumpPGProcessors()
        {
            foreach ( KeyValuePair<string, INodeDataProcessor<IParameterGroup>> entry in _addressLockedPGProcessors )
            {
                Record.Detail( String.Format( "PGProcessor {0} {1}", entry.Key, entry.Value.GetType() ), "Other" );
            }
        }

        public static int NetworkIdentifierToIndex( NetworkIdentifier networkIdentifier )
        {
            int networkIDInt = (int)networkIdentifier;
            // Make sure that networkIdentifier is a power of 2
            Trace.Assert( ( networkIDInt & ( networkIDInt - 1 ) ) == 0 );

            int networkIndex = 0;

            while ( networkIDInt % 2 == 0 )
            {
                networkIDInt >>= 1;
                networkIndex++;
            }

            return networkIndex;
        }

        public static bool IsLocalAddress( NetworkIdentifier network, UInt64 addressValue )
        {
            var address = Address.AddressNull;

            try
            {
                address = (Address)addressValue;
            }
            catch ( InvalidCastException )
            {
                Record.Detail( String.Format( "Unable to cast address {0}", addressValue ), "Other" );
            }

            return ( _networkPorts[NetworkIdentifierToIndex( network )].LocalAddress() == address );
        }

        public static uint ReceivedFrameCount( NetworkIdentifier network )
        {
            int networkIndex = NetworkAccessService.NetworkIdentifierToIndex( network );
            return _canDrivers[networkIndex].ReceivedAndQueued;
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        static void OnPersistentRetrievalComplete( object sender, EventArgs e )
        {
            if (sender is PersistentRetriever retriever)
            {
                retriever.RetrievalCompleteHandler -= OnPersistentRetrievalComplete;
                lock (_persistentRetrieverLock)
                {
                    _persistentRetrievers.Remove( retriever );
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private static void ProcessNetworkEvents()
        {

            // Start the address claim now that the port has
            // been added to the service as network port is
            // now available to handle any triggered events
            // or state changes.
            foreach ( var networkPort in _networkPorts )
            {
                networkPort.StartAddressClaim();
            }

            while ( _processPDUs )
            {
                try
                {
                    // Wait for any event, or 1 ms
                    _eventGroup.WaitForAny( 1 );

                    SendFrames();

                    // Tick the Interop library. This is responsible for ticking the timers
                    // needed for GroupFunctions.
                    PeriodicTriggerInterop.MainTick( SystemTick.GetTickCount() );
                    PeriodicTriggerInterop.CommandTick( SystemTick.GetTickCount() );

                    // Fetch and process PDUs
                    if ( _processPDUs )
                    {
                        ProcessPDUs();
                    }
                }
                catch ( Exception exception )
                {
                    Record.Exception( exception );
                }
            }

            Record.Detail( "ProcessNetworkEvents STOPPED", "ThreadControl" );
        }

        private static void SendFrames()
        {
            // Send frames
            bool moreToSend = true;
            while ( moreToSend )
            {
                moreToSend = false;
                foreach ( var networkPort in _networkPorts )
                {
                    if ( networkPort.RequiresFlush() )
                    {
                        moreToSend |= networkPort.Flush();
                    }
                }
            }
        }

        /// <summary>
        /// Processes and dispatches any received packets.
        /// </summary>
        private static void ProcessPDUs()
        {
            bool moreToFetch = true;
            while ( moreToFetch )
            {
                moreToFetch = false;
                foreach ( var networkPort in _networkPorts )
                {
                    if ( networkPort?.HasDataToFetch() == true )
                    {
                        PDUBuffer rxBuffer = networkPort.Fetch();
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
                                    DistributePDU( pdu );
                                }
                            }
                            catch ( Exception e )
                            {
                                Record.Exception( e, (Column)rxBuffer.PDUContent.SourceNetwork() );
                                throw;
                            }
                            finally
                            {
                                rxBuffer.ReleaseClaim();
                            }
                        }

                        moreToFetch |= networkPort.HasDataToFetch();
                    }
                }
            }
        }

        private static IParameterGroup DecodePDU( PDU pdu, out Type pgnType )
        {
            // Attempt to decode the PDU
            // We don't know which protocol it belongs to, so try each in turn
            uint pgn = pdu.PGN();
            if ( _decoderFlags.HasFlag( DecoderFlags.AVX3Protocol ) )
            {
                IParameterGroup pg = Protocols.AVX3Protocol.PDUDecoder.Decode( pdu );
                if ( pg != null )
                {
                    pgnType = typeof( Protocols.AVX3Protocol.PGNumber );
                    return pg;
                }
            }
            if ( _decoderFlags.HasFlag( DecoderFlags.XCProtocol ) )
            {
                IParameterGroup pg = Protocols.XCProtocol.PDUDecoder.Decode( pdu );
                if ( pg != null )
                {
                    pgnType = typeof( Protocols.XCProtocol.PGNumber );
                    return pg;
                }
            }
            if ( _decoderFlags.HasFlag( DecoderFlags.PLEProtocol ) )
            {
                IParameterGroup pg = Protocols.PLEProtocol.PDUDecoder.Decode( pdu );
                if ( pg != null )
                {
                    pgnType = typeof( Protocols.PLEProtocol.PGNumber );
                    return pg;
                }
            }
            // Always decode HJ Protocol
            {
                IParameterGroup pg = Protocols.HJProtocol.PDUDecoder.Decode( pdu );
                if ( pg != null )
                {
                    pgnType = typeof( Protocols.HJProtocol.PGNumber );
                    return pg;
                }
            }
            // Always decode NMEA2000 Protocol
            {
                IParameterGroup pg = Protocols.NMEA2000Protocol.PDUDecoder.Decode( pdu );
                if ( pg != null )
                {
                    pgnType = typeof( Protocols.NMEA2000Protocol.PGNumber );
                    return pg;
                }
            }
            // Always decode ISO11783 Protocol
            {
                IParameterGroup pg = Protocols.ISO11783Protocol.PDUDecoder.Decode( pdu );
                if ( pg != null )
                {
                    pgnType = typeof( Protocols.ISO11783Protocol.PGNumber );
                    return pg;
                }
            }
            // Couldn't decode using any known protocol
            pgnType = null;
            Record.Error( $"Recieved an unknown PGN {pgn}", "NetworkAccess", pdu.SourceNetwork().ToString() );
            return null;
        }

        private static void DistributePDU( PDU pdu )
        {
            IParameterGroup pg = DecodePDU( pdu, out Type pgnType );
            if ( pg == null )
            {
                return;
            }

            if ( pg is HamJet.Protocols.ISO11783Protocol.AddressClaimed addressClaimed )
            {
                // Filter out re-claims of the same address from the same Identity.
                // These are usually bugs but shouldn't stop us from proceeding with discovery.
                var claim = ( pdu.SourceNetwork(), pdu.SourceAddress() );
                if ( !_addressClaims.TryGetValue( addressClaimed.IdentityNumber, out var currentClaim ) ||
                     ( currentClaim != claim ) )
                {
                    // New or changed claim
                    _addressClaims[addressClaimed.IdentityNumber] = claim;
                    LastAddressClaimedReceivedTime = DateTime.Now;

                    Record.Detail( $"AddressClaimed received from {pdu.SourceNetwork()}.{pdu.SourceAddress()} identity={addressClaimed.IdentityNumber}",
                                     "NetworkAccess", $"Network{pdu.SourceNetwork()}" );
                }
            }

            var sourceNodeAddress = new NodeAddress( (NetworkIdentifier)pdu.SourceNetwork(), (Byte)pdu.SourceAddress() );

            var pgn = pdu.PGN();

            if ( NetworkOperationService.ProcessRetrievalResponse( pg, sourceNodeAddress ) )
            {
                // Nothing more to do
            }
            else if ( PGRequestManager.HandleRequest( pg, sourceNodeAddress ) )
            {
                // Nothing more to do
            }
            else if ( _addressLockedPGProcessors.ContainsKey( sourceNodeAddress.ToString() ) )
            {
                _addressLockedPGProcessors[sourceNodeAddress.ToString()].Process( sourceNodeAddress, pg );
            }
            else
            {
                var lookupAddress = new NodeAddress( sourceNodeAddress.Network, (Byte)Address.AddressGlobal );

                if ( _addressLockedPGProcessors.ContainsKey( lookupAddress.ToString() ) )
                {
                    _addressLockedPGProcessors[lookupAddress.ToString()].Process( sourceNodeAddress, pg );
                }
            }

            // Always trigger all of the global processors
            _globalPGProcessors.ForEach( ( handler ) => handler.Process( sourceNodeAddress, pg ) );
        }

        // PENDING: This should come from C++ NetworkService::InitialisePDU()
        private static bool InitialisePDU( ref PDUBuffer pduBuffer,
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
                                                                   swigPacker.Data.cast(), encodedSize,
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

        private static string ToPGName( uint pgn )
        {
            string pgName = Enum.GetName( typeof( Protocols.AVX3Protocol.PGNumber ), pgn ) ??
                            Enum.GetName( typeof( Protocols.HJProtocol.PGNumber ), pgn ) ??
                            Enum.GetName( typeof( Protocols.NMEA2000Protocol.PGNumber ), pgn ) ??
                            Enum.GetName( typeof( Protocols.ISO11783Protocol.PGNumber ), pgn ) ??
                            Enum.GetName( typeof( Protocols.XCProtocol.PGNumber ), pgn ) ??
                            Enum.GetName( typeof( Protocols.PLEProtocol.PGNumber ), pgn ) ??
                            $"{pgn}";

            return pgName;
        }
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
}
