using System;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class Notification : EventArgs
    {
    }

    public class ServiceNotification : Notification
    {
        public ServiceNotification( AdminEvent eventType )
        {
            this.EventType = eventType;
        }

        public AdminEvent EventType { get; set; }
    }

    public class WifiNotification : Notification
    {
        public WifiNotification( WifiEvent eventType )
        {
            this.EventType = eventType;
        }

        public WifiEvent EventType { get; set; }
    }

    public class ConnectionNotification : Notification
    {
        public ConnectionNotification( ConnectionEvent eventType,
                                       AccessPointConnection connection )
        {
            this.EventType = eventType;
            this.Connection = connection;
        }

        public ConnectionEvent EventType { get; set; }

        public AccessPointConnection Connection { get; set; }
    }

    public class TunnelNotification : Notification
    {
        public TunnelNotification( TunnelEvent eventType,
                                   AccessPointConnection connection )
        {
            this.EventType = eventType;
            this.Connection = connection;
        }

        public TunnelEvent EventType { get; set; }

        public AccessPointConnection Connection { get; set; }
    }
}
