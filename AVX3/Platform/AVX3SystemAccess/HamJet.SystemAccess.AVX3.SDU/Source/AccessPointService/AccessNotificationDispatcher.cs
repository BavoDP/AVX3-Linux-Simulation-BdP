using System;
using System.Text;
using System.Threading;
using System.Runtime.InteropServices;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class AccessNotificationDispatcher
    {
        private const int SerialisedDataCapacity = 1000;

        private Thread _notificationThread;
        private bool _keepReceivingNotifications;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<ServiceNotification> ServiceNotificationHandler;
        public event EventHandler<WifiNotification> WifiNotificationHandler;
        public event EventHandler<ConnectionNotification> ConnectionNotificationHandler;
        public event EventHandler<TunnelNotification> TunnelNotificationHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AccessNotificationDispatcher()
        {
            _keepReceivingNotifications = false;

            _notificationThread = new Thread( new ThreadStart( this.ReceiveNotifications ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void StartNotificationThread()
        {
            _notificationThread.Start();
        }

        public void StopNotificationThread()
        {
            _keepReceivingNotifications = false;

            _notificationThread.Abort( "Notification thread stopped: Access Point service has been stopped." );
            
            // Wait for the thread to terminate.
            _notificationThread.Join();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void ReceiveNotifications()
        {
            try
            {
                Record.Detail( String.Format( "Notification thread running." ), "SystemAccess" );

                _keepReceivingNotifications = true;

                while ( _keepReceivingNotifications )
                {
                    var serialisedData = new StringBuilder( SerialisedDataCapacity );

                    NotificationType notificationType = NotificationServiceInterop.AwaitNotification( serialisedData, SerialisedDataCapacity );

                    switch ( notificationType )
                    {
                        case NotificationType.CANTunnelEstablished:
                        case NotificationType.CANTunnelLost:
                        case NotificationType.CANTunnelFailed:
                        case NotificationType.CANTunnelReRouted:
                            {
                                Record.Detail( String.Format( "CAN tunnel event: {0}", notificationType.ToString() ), "SystemAccess" );

                                this.SignalNotification( notificationType, serialisedData.ToString() );

                                break;
                            }

                        case NotificationType.NotificationsTerminated:
                            {
                                _keepReceivingNotifications = false;

                                Record.Detail( String.Format( "Service event: {0}", notificationType.ToString() ), "SystemAccess" );

                                this.SignalNotification( notificationType, serialisedData.ToString() );

                                break;
                            }

                        case NotificationType.SDUConnectionFailed:
                        case NotificationType.SDUConnectionEstablished:
                        case NotificationType.SDUConnectionLost:
                            {
                                Record.Detail( String.Format( "SDU connection event: {0}", notificationType.ToString() ), "SystemAccess" );

                                this.SignalNotification( notificationType, serialisedData.ToString() );

                                break;
                            }

                        case NotificationType.SDUScanComplete:
                            {
                                this.SignalNotification( notificationType, "" );

                                break;
                            }

                        case NotificationType.NoNotification:
                        default:
                            {
                                break;
                            }
                    }
                }
            }
            catch ( ThreadAbortException abortException )
            {
                Record.Exception( abortException );
            }
        }

        private void SignalNotification( NotificationType notificationType, string serialisedDataString )
        {
            Notification notification = DeserialiseNotification( notificationType, serialisedDataString );

            if ( notification != null )
            {
                if ( notification is ServiceNotification )
                {
                    Record.Detail( "Received Vessel Access notification", "SystemAccess" );

                    if ( this.ServiceNotificationHandler != null )
                    {
                        this.ServiceNotificationHandler( this, (ServiceNotification)notification );
                    }
                }
                else if ( notification is WifiNotification )
                {
                    Record.Detail( "Received Wifi notification", "SystemAccess" );

                    if ( this.WifiNotificationHandler != null )
                    {
                        this.WifiNotificationHandler( this, (WifiNotification)notification );
                    }
                }
                else if ( notification is ConnectionNotification )
                {
                    Record.Detail( "Received Connection notification", "SystemAccess" );

                    if ( this.ConnectionNotificationHandler != null )
                    {
                        this.ConnectionNotificationHandler( this, (ConnectionNotification)notification );
                    }
                }
                else if ( notification is TunnelNotification )
                {
                    Record.Detail( "Received Tunnel notification", "SystemAccess" );

                    if ( this.TunnelNotificationHandler != null )
                    {
                        this.TunnelNotificationHandler( this, (TunnelNotification)notification );
                    }
                }
            }
            else
            {
                // Unknown notification type
                Record.Error( String.Format( "Notification is unknown: {0}-{1}", notificationType, serialisedDataString ), "SystemAccess" );
            }
        }

        private static Notification DeserialiseNotification( NotificationType notificationType, string serialisedData )
        {
            Notification notification = null;

            switch ( notificationType )
            {
                case NotificationType.NotificationsTerminated:
                    {
                        notification = new ServiceNotification( AdminEvent.ServiceStopped );

                        break;
                    }

                case NotificationType.SDUConnectionFailed:
                    {
                        notification = new ConnectionNotification( ConnectionEvent.ConnectionFailed,
                                                                   AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.SDUConnectionEstablished:
                    {
                        notification = new ConnectionNotification( ConnectionEvent.ConnectionEstablished,
                                                                   AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.SDUConnectionLost:
                    {
                        notification = new ConnectionNotification( ConnectionEvent.ConnectionLost,
                                                                   AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.CANTunnelFailed:
                    {
                        notification = new TunnelNotification( TunnelEvent.TunnelFailed,
                                                               AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.CANTunnelEstablished:
                    {
                        notification = new TunnelNotification( TunnelEvent.TunnelEstablished,
                                                               AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.CANTunnelLost:
                    {
                        notification = new TunnelNotification( TunnelEvent.TunnelLost,
                                                               AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.CANTunnelReRouted:
                    {
                        notification = new TunnelNotification( TunnelEvent.TunnelReRouted,
                                                               AccessPointConnection.Deserialise( serialisedData ) );
                        break;
                    }

                case NotificationType.SDUScanComplete:
                    {
                        notification = new WifiNotification( WifiEvent.SDUScanComplete );

                        break;
                    }

                default:
                    {
                        break;
                    }
            }

            return notification;
        }

        ///////////////////////////////////////////////////////////////////////
        // Unmanaged Library Wrapper
        ///////////////////////////////////////////////////////////////////////
        private enum NotificationType
        {
            NoNotification = 0,
            NotificationsTerminated = 1,
            SDUConnectionFailed = 2,
            SDUConnectionEstablished = 3,
            SDUConnectionLost = 4,
            CANTunnelFailed = 5,
            CANTunnelEstablished = 6,
            CANTunnelLost = 7,
            CANTunnelReRouted = 8,
            SDUScanComplete = 9
        }

        private class NotificationServiceInterop
        {
            [DllImport( "HamJet.SystemAccess.AVX3.Interop.v1.dll", EntryPoint = "AwaitSystemAccessNotificationWrapper", CallingConvention = CallingConvention.Cdecl )]
            public static extern NotificationType AwaitNotification( StringBuilder serialisedDataString, int stringCapacity );
        }
    }
}
