using System;
using System.ComponentModel;
using HamJet.Services.MVVM.ViewModel;

using HamJet.Services.IPC;
using HamJet.Services.IPC.Server;
using HamJet.Services.IPC.PipeMessages;

using AVX3.HWEmulators.Model;

namespace AVX3.CIUEmulator.ViewModel
{
    public class CIUmainViewModel : BaseViewModel
    {
        private UInt32 _unitInstance;
        private string _nodeInstance;

        private HAL _hardwareModel;

        private PipeServer _GPIOCPipeServer;
        private PipeServer _ADC2PipeServer;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CIUmainViewModel( UInt32 unitInstance, string nodeInstance )
        {
            _unitInstance = unitInstance;
            _nodeInstance = nodeInstance;

            _hardwareModel = HAL.LoadFromFile( "../../Content/AVX3.CIUEmulator.ViewModel/Source/HAL.xml" );
            if (_hardwareModel == null)
            {
                throw new Exception("CIU HAL.xml not found");
            }
            string rootPipeName = String.Format( "HJ.CIU{0}main{1}.", _unitInstance, _nodeInstance );

            _GPIOCPipeServer = new PipeServer( String.Format( "{0}GPIO_C", rootPipeName ) );
            _GPIOCPipeServer.MessageReceivedEvent += OnGPIOCMessageReceived;
            _GPIOCPipeServer.ClientConnectedEvent += OnGPIOCClientConnected;
            _GPIOCPipeServer.Start();

            _ADC2PipeServer = new PipeServer( String.Format( "{0}ADC_2", rootPipeName ) );
            _ADC2PipeServer.MessageReceivedEvent += OnADC2MessageReceived;
            _ADC2PipeServer.ClientConnectedEvent += OnADC2ClientConnected;
            _ADC2PipeServer.Start();

            foreach ( ADC ADC in _hardwareModel.ADCs )
            {
                foreach ( ADCChannel ADCChannel in ADC.Channels )
                {
                    ADCChannel.PropertyChanged += OnADCChannelPropertyChanged;
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public ADCChannel ADCChannel( string port, string channelName )
        {
            if ( _hardwareModel != null )
            {
                return _hardwareModel.ADCChannel( port, channelName );
            }
            else
            {
                return null;
            }
        }

        public GPIOChannel IOPin( string port, string channelName )
        {
            if ( _hardwareModel != null )
            {
                return _hardwareModel.IOPin( port, channelName );
            }
            else
            {
                return null;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void SendADCChannelPipeMessage( ADCChannel ADCChannel )
        {
            // Construct pipe message
            var pipeMessage = new ADCPipeMessage();
            pipeMessage.Length = 12;
            pipeMessage.Type = Convert.ToUInt32( PipeMessageType.ADC );
            pipeMessage.Channel = Convert.ToUInt16( ADCChannel.Identifier );
            pipeMessage.Value = Convert.ToUInt16( ADCChannel.Value );

            byte[] encodedPipeMessage = BinaryStructConverter.ToByteArray<ADCPipeMessage>( pipeMessage );

            // Send message
            _ADC2PipeServer.Write( encodedPipeMessage );
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private void OnGPIOCMessageReceived( object sender, MessageReceivedEventArgs arguments )
        {
            // Decode GPIO message to get port, identifier and state
            GPIOPipeMessage ioPinMessage = BinaryStructConverter.FromByteArray<GPIOPipeMessage>( arguments.Bytes );

            if ( _hardwareModel != null )
            {
                GPIOChannel ioPin = _hardwareModel.IOPin( ioPinMessage.Port, ioPinMessage.Pin ); // ioPinMessage.Port

                if ( ioPin != null )
                {
                    if ( ioPinMessage.IsSet == 1 )
                    {
                        ioPin.State = GPIOPinState.Active;
                    }
                    else
                    {
                        ioPin.State = GPIOPinState.Inactive;
                    }
                }
            }
        }

        private void OnGPIOCClientConnected( object sender, PipeClientEventArgs arguments )
        {
        }

        private void OnADC2MessageReceived( object sender, MessageReceivedEventArgs arguments )
        {
        }

        private void OnADC2ClientConnected( object sender, PipeClientEventArgs arguments )
        {
            foreach ( ADC ADC in _hardwareModel.ADCs )
            {
                foreach ( ADCChannel ADCChannel in ADC.Channels )
                {
                    this.SendADCChannelPipeMessage( ADCChannel );
                }
            }
        }

        private void OnADCChannelPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            var ADCChannel = sender as ADCChannel;

            if ( ( ADCChannel != null ) &&
                 ( _ADC2PipeServer.IsConnected ) )
            {
                this.SendADCChannelPipeMessage( ADCChannel );
            }
        }
    }
}