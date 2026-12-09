using System;
using System.Threading;
using System.Diagnostics;
using System.ComponentModel;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.SystemAccess.AVX3.NetworkAccess;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3
{
    public class SupportNode
    {
        private readonly bool _Trace = false;

        // 50ms
        private const int _FastMessagePeriodInMilliseconds = 50;
        // 1s
        private const int _SlowMessagePeriodInMilliseconds = 1000;

        private Thread _sendMessageThread;
        private CancellationTokenSource _cancellationTokenSource;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////

        public SupportNode()
        {
            this.IsOverridden = false;
            this.IsStopped = false;
            this.SystemKey = (uint)Key32.Values.None;

            // Default to using SystemCredentials PG for case where the SystemPackageLookup is
            // not available in SupportAppResources Static Data repo.
            this.SystemCredentialsPGToUse = PGNumber.PGNSystemCredentials;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public bool IsOverridden { get; set; }

        public bool IsStopped { get; set; }

        public Key32 SystemKey { get; set; }

        public bool IsActive => _sendMessageThread != null;

        public PGNumber SystemCredentialsPGToUse { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void Start()
        {
            void SendMessageThread()
            {
                int cycles = 0;
                int sleepTimeDelta = 0;
                DateTime lastSlowSend = DateTime.Now;

                while ( !_cancellationTokenSource.IsCancellationRequested)
                {
                    SendFastMessages();

                    if ( ++cycles > ( _SlowMessagePeriodInMilliseconds / _FastMessagePeriodInMilliseconds ) )
                    {
                        SendSlowMessages();

                        // Calculate time since we last sent Slow Messages
                        DateTime now = DateTime.Now;
                        int lastInterval = (int)( ( now - lastSlowSend ).TotalMilliseconds );
                        lastSlowSend = now;

                        // Adjust our sleep time up or down to try and maintain the SlowMessagePeriod
                        // Note that sleepTimeDelta is slow moving so that temporary CPU spikes don't
                        // cause any instability. Our goal is to find the sleepTimeDelta that yeilds
                        // an accurate Slow and Fast Message rate over the long term. On my machine,
                        // sleepTimeDelta settles around -3 to -4ms
                        if ( lastInterval > _SlowMessagePeriodInMilliseconds )
                        {
                            // We previously slept for too long, so reduce our sleep time
                            // but ensure sleepTimeDelta remains within +/-50% of _FastMessagePeriodInMilliseconds
                            sleepTimeDelta = Math.Max( sleepTimeDelta - 1, - _FastMessagePeriodInMilliseconds / 2 );
                        }
                        else if ( lastInterval < _SlowMessagePeriodInMilliseconds )
                        {
                            // We previously slept for too short of a time, so increase our sleep time
                            // but ensure sleepTimeDelta remains within +/-50% of _FastMessagePeriodInMilliseconds
                            sleepTimeDelta = Math.Min( sleepTimeDelta + 1, _FastMessagePeriodInMilliseconds / 2 );
                        }
                        Debug.WriteLineIf( _Trace, $"SupportNode sleepTimeDelta={sleepTimeDelta}" );

                        cycles = 0;
                    }

                    Thread.Sleep( _FastMessagePeriodInMilliseconds + sleepTimeDelta );
                }
            }

            if ( !this.IsActive )
            {
                _cancellationTokenSource = new CancellationTokenSource();

                _sendMessageThread = new Thread( SendMessageThread )
                {
                    IsBackground = true,
                    Priority = ThreadPriority.Highest
                };

                _sendMessageThread.Start();
            }
        }

        public void Stop()
        {
            // Cancel the thread ...
            _cancellationTokenSource?.Cancel();
            // ... and wait for it to finish
            _sendMessageThread?.Join();

            _sendMessageThread = null;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

        private void SendSlowMessages()
        {
            var heartbeat = new Heartbeat( (GUID28)0x07FFFFFF, 0, NodeType.Support,
                                           OperatingCondition.FullyOperational, this.IsOverridden, this.IsStopped, true,
                                           LeadershipState.Active, Discrete.NotFitted,
                                           new DesignReference( DesignReference.Values.None ) );

            NetworkAccessService.Send( NetworkIdentifier.Network0, heartbeat );
            NetworkAccessService.Send( NetworkIdentifier.Network1, heartbeat );

            // Use 0 as the Design Reference number for the Support Tool.
            // The Design Reference numbers in the LayoutMap start at 1.
            IParameterGroup credentials = null;

            if ( this.SystemCredentialsPGToUse == PGNumber.PGNSystemCredentials )
            {
                credentials = new SystemCredentials( this.SystemKey, (GUID28)0x07FFFFFF, 0 );
            }

            else if ( this.SystemCredentialsPGToUse == PGNumber.PGNDEPRECATEDSystemCredentials )
            {
                credentials = new DEPRECATEDSystemCredentials( this.SystemKey, new DesignReference( DesignReference.Values.None ),
                                                               MeasurementsFunction.None, 0, 0, (byte)ValidatedUInt8.Values.NotFitted );
            }

            if ( credentials != null )
            {
                NetworkAccessService.Send( NetworkIdentifier.Network0, credentials );
                NetworkAccessService.Send( NetworkIdentifier.Network1, credentials );
            }
        }

        private void SendFastMessages()
        {
            // This allows VCUs with the full leadership implementation (Release 1.1 onwards) to follow this Support Node.
            // This change is backwards compatible, Release 1 VCUs will still follow the Heartbeats.

            var leadershipStatus = new LeadershipStatus( Group.Support, (GUID28)0x07FFFFFF, 0, LeadershipState.Active, 0, 0, true, 0 );
            NetworkAccessService.Send( NetworkIdentifier.Network0, leadershipStatus );
            NetworkAccessService.Send( NetworkIdentifier.Network1, leadershipStatus );
        }
    }
}
