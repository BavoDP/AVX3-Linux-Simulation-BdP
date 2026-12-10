using HamJet.Protocols.BaseProtocol;
using System.Collections.Concurrent;

using HamJet.Protocols.NMEA2000Protocol;
using HamJet.Protocols.ISO11783Protocol;
using HamJet.Diagnostics.App;
using HamJet.SystemAccess.AVX3.NetworkAccess;

using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.PGRequestHandling
{
    public interface IPGRequestHandler
    {
        /// return an Ack Type to request the caller send an Ack with the given code.
        /// return null to request the caller to not send an Ack at all.
        ///
        Types.ISO11783Types.AcknowledgementType? HandleRequest( NodeAddress sourceAddress );
    }

    public interface IPGComplexRequestHandler
    {
        /// return an Error Code to request the caller send an Ack with the given code.
        /// return null to request the caller to not send an Ack at all.
        ///
        Types.NMEA2000Types.ErrorCodesAcknowledgement? HandleRequest( RequestGroupFunction pg, NodeAddress sourceAddress );
    }

    public static class PGRequestManager
    {
        private static readonly ConcurrentDictionary<uint, IPGRequestHandler> _simplePGRequestHandlers
                                                                                       = new ConcurrentDictionary<uint, IPGRequestHandler>();
        private static readonly ConcurrentDictionary<uint, IPGComplexRequestHandler> _complexPGRequestHandlers
                                                                                       = new ConcurrentDictionary<uint, IPGComplexRequestHandler>();


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static void RegisterRequestHandler( uint pgn, IPGRequestHandler pgRequestHandler )
        {
            if ( _simplePGRequestHandlers.TryAdd( pgn, pgRequestHandler ) )
            {
                Record.Detail( $"Registering RequestHandler for PGN {pgn}", "RequestHandlers", "Both" );
            }
            else
            {
                Record.Detail( $"Unable to register RequestHandler for PGN {pgn} - a RequestHandler for this PGN is already registered",
                               "RequestHandlers", "Both" );
            }
        }

        public static void RegisterRequestHandler( uint pgn, IPGComplexRequestHandler pgRequestHandler )
        {
            if ( _complexPGRequestHandlers.TryAdd( pgn, pgRequestHandler ) )
            {
                Record.Detail( $"Registering RequestHandler for PGN {pgn}", "RequestHandlers", "Both" );
            }
            else
            {
                Record.Detail( $"Unable to register RequestHandler for PGN {pgn} - a RequestHandler for this PGN is already registered",
                               "RequestHandlers", "Both" );
            }
        }

        public static bool HandleRequest( IParameterGroup pg, NodeAddress sourceAddress )
        {
            bool handled = false;
            if ( pg is Request simpleRequest )
            {
                handled = HandleSimpleRequest( simpleRequest, sourceAddress );
            }
            else if ( pg is RequestGroupFunction complexRequest )
            {
                if ( _complexPGRequestHandlers.TryGetValue( complexRequest.RequestedPGN, out IPGComplexRequestHandler handler ) )
                {
                    var errorCode = handler.HandleRequest( complexRequest, sourceAddress );

                    Record.Detail( $"Handling complex request for PGN {complexRequest.RequestedPGN}, responded with PGNErrorCode={errorCode}",
                                   "SystemAccess", sourceAddress.Network.ToString() );

                    // 'CurrentlyUnavailable' indicates that the response could not be sent, so we just ignore this request and wait
                    // for the AVX system to retry later ... we shouldn't NACK in this situation, because that will cause an immediate
                    // retry from the AVX node, which provides no relief from the congestion that is occurring.
                    // One possible reason for not being able to send the response is that it is a connected mode transfer and one
                    // is already in progress.
                    if ( errorCode.HasValue )
                    {
                        if ( errorCode == Types.NMEA2000Types.ErrorCodesAcknowledgement.CurrentlyUnavailable )
                        {
                            Record.Detail( $"Unable to send response for PGN {complexRequest.RequestedPGN}, Waiting for retry.", "SystemAccess", sourceAddress.Network.ToString() );
                        }
                        else
                        {
                            var ack = new AcknowledgeGroupFunction
                            {
                                AcknowledgmentGroupFunctionCode = HamJet.Types.NMEA2000Types.GroupFunction.AcknowledgeMessage,
                                CommandedPGN = complexRequest.RequestedPGN,
                                PGNErrorCode = errorCode.Value
                            };
                            // Send ACK
                            NetworkAccessService.Send( sourceAddress.Network, ack, (Address) sourceAddress.Address );
                        }
                    }

                    handled = true;
                }
                else
                {
                    Record.Detail( $"Unable to handle request for PGN {complexRequest.RequestedPGN} from CAN address {sourceAddress} - no registered handler",
                                    "SystemAccess", sourceAddress.Network.ToString() );
                }
            }

            return handled;

        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool HandleSimpleRequest( Request request, NodeAddress sourceAddress )
        {
            bool handled = false;
            if ( _simplePGRequestHandlers.ContainsKey( request.RequestedPGN ) )
            {
                Record.Detail( $"Handling simple request for PGN {request.RequestedPGN} from CAN address {sourceAddress}", "SystemAccess",
                               sourceAddress.Network.ToString() );


                var controlByte = _simplePGRequestHandlers[request.RequestedPGN].HandleRequest( sourceAddress );
                if ( controlByte.HasValue )
                {
                    var ack = new AcknowledgementMessage
                    {
                        RequestedPGN = request.RequestedPGN,
                        AddressAcknowledged = (byte)sourceAddress.Address,
                        ControlByte = controlByte.Value
                    };
                    // Send ACK
                    NetworkAccessService.Send( sourceAddress.Network, ack );

                    Record.Detail( $"Handling simple request for PGN {request.RequestedPGN}, responded with ControlByte={ack.ControlByte}",
                                   "SystemAccess", sourceAddress.Network.ToString() );
                }

                // Set handled true even if the handler didn't succeed - this just signals that nothing
                // else needs to try to process this PGN
                handled = true;
            }
            else
            {
                Record.Detail( $"Unable to handle request for PGN {request.RequestedPGN} from CAN address {sourceAddress} - no registered handler",
                               "SystemAccess", sourceAddress.Network.ToString() );
            }
            return handled;
        }
    }
}
