using System;
using System.Timers;
using System.Text;
using System.ServiceModel;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.AccessStatus.ServiceProxy
{
    public class AccessStatusServiceProxy
    {
        public static event EventHandler AccessServiceAppDownHandler;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static Reference.AccessState GetAccessState()
        {
            var result = Reference.AccessState.VesselOffline;

            var serviceClient = new Reference.AccessStatusServiceClient();

            try
            {
                //Notify.Info( "GetAccessState", NotificationCategory.ServiceControl );
                result = serviceClient.GetAccessState();
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception );
            }

            serviceClient.Close();

            return result;
        }

        public static Reference.TunnelFrameRates[] GetTunnelFrameRates()
        {
            var result = new Reference.TunnelFrameRates[2];

            var serviceClient = new Reference.AccessStatusServiceClient();

            try
            {
                //Notify.Info( "GetTunnelFrameRates", NotificationCategory.ServiceControl );
                result = serviceClient.GetTunnelFrameRates();
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception );
            }

            serviceClient.Close();

            return result;
        }

        public static void NameAccessPoint( string accessPointIdentifier, string accessPointName )
        {
            var serviceClient = new Reference.AccessStatusServiceClient();

            try
            {
                serviceClient.NameAccessPoint( accessPointIdentifier, accessPointName );
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception );
            }

            serviceClient.Close();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static void _HandleServiceClientException( Reference.AccessStatusServiceClient serviceClient, Exception exception )
        {
            Record.Error( exception.Message, "ServiceControl" );

            serviceClient.Abort();

            _SignalServiceAppDown();
        }

        private static void _SignalServiceAppDown()
        {
            if ( AccessServiceAppDownHandler != null )
            {
                AccessServiceAppDownHandler( null, EventArgs.Empty );
            }
        }
    }
}


