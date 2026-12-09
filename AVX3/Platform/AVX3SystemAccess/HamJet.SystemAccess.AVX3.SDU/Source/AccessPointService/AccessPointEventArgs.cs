using System;

namespace HamJet.SystemAccess.AVX3.SDU.AccessPoint
{
    public class AccessPointEventArgs : EventArgs
    {
        public AccessPointEventArgs( string accessPointIdentifier )
        {
            this.AccessPointIdentifier = accessPointIdentifier;
            this.AccessPointName = String.Empty;
        }

        public AccessPointEventArgs( string accessPointIdentifier, string accessPointName )
        {
            this.AccessPointIdentifier = accessPointIdentifier;
            this.AccessPointName = accessPointName;
        }

        public string AccessPointIdentifier { get; set; }
        public string AccessPointName { get; set; }
    }
}
