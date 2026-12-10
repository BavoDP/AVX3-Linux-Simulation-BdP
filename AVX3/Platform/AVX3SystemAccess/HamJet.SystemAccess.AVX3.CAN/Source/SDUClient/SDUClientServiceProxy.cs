using System;
using System.Linq;
using System.Timers;
using System.Collections.ObjectModel;
using System.ServiceModel;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.SDUClient.ServiceProxy
{
    public abstract class ServiceProxyBase
    {
        protected static bool _serviceAppRunning = true;

        public static event EventHandler ServiceCommunicationLostHandler;

        public static void Stop()
        {
            _serviceAppRunning = false;
        }

        protected static void SignalServiceAppDown()
        {
            if ( ServiceCommunicationLostHandler != null )
            {
                ServiceCommunicationLostHandler( null, EventArgs.Empty );
            }
        }
    }

    public sealed class SDUClientSessionCallback : Reference.ISDUClientServiceCallback
    {
        void Reference.ISDUClientServiceCallback.UpdateProgress( double percentageComplete )
        {
            Record.Detail( String.Format( "Received UpdateProgress callback: {0}", percentageComplete ), "SystemAccess" );

            SDUClientServiceProxy.SignalProgressUpdate( percentageComplete );
        }
    }

    public class SDUClientServiceProxy : ServiceProxyBase
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public static event EventHandler<ProgressUpdateArgs> SDUProgressUpdateHandler;

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public static bool SystemLogFileCaptureIsEnabled { get; set; } = true;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static void SignalProgressUpdate( double percentageComplete )
        {
            if ( SDUProgressUpdateHandler != null )
            {
                SDUProgressUpdateHandler( null, new ProgressUpdateArgs( percentageComplete ) );
            }
        }

        public static string[] GetConnectedSDUIdentifiers()
        {
            var result = new Collection<string>();

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.GetConnectedSDUIdentifiers();
                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result.ToArray<string>();
        }

        public static bool AllowCANForwarding( string SDUIdentifier )
        {
            bool result = false;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.AllowCANForwarding( SDUIdentifier );

                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static bool PreventCANForwarding( string SDUIdentifier )
        {
            bool result = false;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.PreventCANForwarding( SDUIdentifier );

                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static bool Disconnect( string SDUIdentifier )
        {
            bool result = false;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.Disconnect( SDUIdentifier );

                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static bool DeliverPackage( string SDUIdentifier, string softwarePath, string softwareVersion, string packageName )
        {
            bool result = false;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.DeliverPackage( SDUIdentifier, softwarePath, softwareVersion, packageName );

                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static bool StartSystemUpdate( string SDUIdentifier )
        {
            bool result = false;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.StartSystemUpdate( SDUIdentifier );
                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static Collection<Reference.SDULogFileSummary> RetrieveSystemLogFileSummaryList( string SDUIdentifier, bool retrieveFromSDCard )
        {
            var result = new Collection<Reference.SDULogFileSummary>();

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.RetrieveSDULogFileSummaryList( SDUIdentifier, retrieveFromSDCard );
                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static bool CaptureSystemLogFile( string SDUIdentifier, string systemLogArchivePath, string logFileName )
        {
            bool result = false;

            if ( SystemLogFileCaptureIsEnabled )
            {
                var context = new InstanceContext( new SDUClientSessionCallback() );
                var serviceClient = new Reference.SDUClientServiceClient( context );

                try
                {
                    if ( _serviceAppRunning )
                    {
                        result = serviceClient.CaptureSDULogFile( SDUIdentifier, systemLogArchivePath, logFileName, false );
                        serviceClient.Close();
                    }
                }
                catch ( TimeoutException timeoutException )
                {
                    // Handle the timeout exception.
                    _HandleServiceClientException( serviceClient, timeoutException.ToString() );
                }
                catch ( EndpointNotFoundException endpointException )
                {
                    // Handle the endpoint not found exception.
                    _HandleServiceClientException( serviceClient, endpointException.ToString() );
                }
                catch ( CommunicationException commException )
                {
                    // Handle the communication exception.
                    _HandleServiceClientException( serviceClient, commException.ToString() );
                }
                catch ( Exception exception )
                {
                    // Handle a generic exception.
                    _HandleServiceClientException( serviceClient, exception.ToString() );
                }
            }

            return result;
        }

        public static void CancelSystemLogFileCapture( string SDUIdentifier, string logFileName )
        {
            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    serviceClient.CancelSDULogFileCapture( SDUIdentifier, logFileName );
                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }
        }

        public static bool SetTime( string SDUIdentifier )
        {
            bool result = false;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.SetTime( SDUIdentifier );
                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        public static string GetTime( string SDUIdentifier )
        {
            string result = String.Empty;

            var context = new InstanceContext( new SDUClientSessionCallback() );
            var serviceClient = new Reference.SDUClientServiceClient( context );

            try
            {
                if ( _serviceAppRunning )
                {
                    result = serviceClient.GetTime( SDUIdentifier );
                    serviceClient.Close();
                }
            }
            catch ( TimeoutException timeoutException )
            {
                // Handle the timeout exception.
                _HandleServiceClientException( serviceClient, timeoutException.ToString() );
            }
            catch ( EndpointNotFoundException endpointException )
            {
                // Handle the endpoint not found exception.
                _HandleServiceClientException( serviceClient, endpointException.ToString() );
            }
            catch ( CommunicationException commException )
            {
                // Handle the communication exception.
                _HandleServiceClientException( serviceClient, commException.ToString() );
            }
            catch ( Exception exception )
            {
                // Handle a generic exception.
                _HandleServiceClientException( serviceClient, exception.ToString() );
            }

            return result;
        }

        private static void _HandleServiceClientException( Reference.SDUClientServiceClient serviceClient, string exceptionText )
        {
            Record.Error( "Service application is down", "ServiceControl" );
            Record.Error( exceptionText, "ServiceControl" );

            serviceClient.Abort();

            //_serviceAppRunning = false;

            SignalServiceAppDown();
        }
    }
}


