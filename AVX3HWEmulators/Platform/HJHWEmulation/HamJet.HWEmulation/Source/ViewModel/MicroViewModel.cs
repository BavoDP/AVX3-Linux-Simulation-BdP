using System;
using System.Linq;
using System.ComponentModel;
using System.IO;
using System.Threading;

using HamJet.IPC;
using HamJet.IPC.NamedPipes;
using HamJet.MVVM.ViewModel;
using HamJet.Protocols.IPCProtocol;
using HamJet.HWEmulation.Model;
using HamJet.Data.Utilities;

namespace HamJet.HWEmulation.ViewModel
{
    public class MicroViewModel : BaseViewModel
    {
        private UInt32 _unitInstance;
        private UInt32 _microInstance;

        private HAL _hardwareModel;

        private FormattedMessageDecoder _ioMessageDecoder;
        private PipeServer _ioPipeServer;

        private PipeServer _usartPipeServer;
        private PipeServer _vruPipeServer;
        private Timer _vruMessageTimer;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public MicroViewModel( string HALFilePath, UInt32 unitInstance, UInt32 microInstance, bool excludeUSARTs=false, string halOverridePath = "" )
        {
            _unitInstance = unitInstance;
            _microInstance = microInstance;

            _hardwareModel = HAL.LoadFromFile( HALFilePath, excludeUSARTs, halOverridePath );

            if ( _hardwareModel == null )
            {
                throw new Exception( $"Error parsing {HALFilePath}" );
            }

            string rootPipeName = this.RootPipeName;

            _ioMessageDecoder = new FormattedMessageDecoder();
            _ioMessageDecoder.IOPinEvent += this.OnIOPinMessageReceived;
            _ioMessageDecoder.AACEvent += this.OnAACMessageReceived;
            _ioMessageDecoder.ConstantCurrentEvent += this.OnConstantCurrentMessageReceived;
            _ioMessageDecoder.DACEvent += this.OnDACMessageReceived;
            _ioMessageDecoder.PotentiometerEvent += this.OnPotentiometerMessageReceived;
            _ioMessageDecoder.PWMEvent += this.OnPWMMessageReceived;
            _ioMessageDecoder.SPIEvent += this.OnSPIMessageReceived;
            _ioMessageDecoder.PulseOutEvent += this.OnPulseOutMessageReceived;

            _ioPipeServer = new PipeServer( $"{rootPipeName}IO" );
            _ioPipeServer.MessageReceivedEvent += _ioMessageDecoder.OnMessageReceived;
            _ioPipeServer.ClientConnectedEvent += this.OnClientConnected;
            _ioPipeServer.ClientDisconnectedEvent += this.OnClientDisconnected;

            foreach ( GPIO GPIO in _hardwareModel.GPIOs )
            {
                foreach ( GPIOChannel channel in GPIO.Channels )
                {
                    if ( channel.Type == GPIOPinType.Input )
                    {
                        channel.PropertyChanged += this.OnGPIOChannelPropertyChanged;
                    }
                }
            }

            foreach ( ADC ADC in _hardwareModel.ADCs )
            {
                foreach ( ADCChannel ADCChannel in ADC.Channels )
                {
                    ADCChannel.PropertyChanged += this.OnADCChannelPropertyChanged;
                }
            }

            if ( _hardwareModel.USARTs.Count > 0 )
            {
                _usartPipeServer = new PipeServer( $"{rootPipeName}USART" );
                _usartPipeServer.MessageReceivedEvent += this.OnUSARTMessageReceived;
                _usartPipeServer.Start();

                foreach ( USART USART in _hardwareModel.USARTs )
                {
                    USART.PropertyChanged += this.OnUSARTPropertyChanged;
                }
            }

            foreach ( SPI SPI in _hardwareModel.SPIs )
            {
                SPI.PropertyChanged += this.OnSPIPropertyChanged;
            }

            foreach ( PulseIn pulseIn in _hardwareModel.PulseIns )
            {
                foreach ( PulseInChannel PulseInChannel in pulseIn.Channels )
                {
                    PulseInChannel.PropertyChanged += this.OnPulseInChannelPropertyChanged;
                }
            }

            foreach ( PWM PWM in _hardwareModel.PWMs )
            {
                foreach ( PWMChannel PWMChannel in PWM.Channels )
                {
                    PWMChannel.PropertyChanged += this.OnPWMChannelPropertyChanged;
                }
            }

            foreach ( Capture capture in _hardwareModel.Captures )
            {
                foreach ( CaptureChannel captureChannel in capture.Channels )
                {
                    captureChannel.PropertyChanged += this.OnCaptureChannelPropertyChanged;
                }
            }

            _ioPipeServer.Start();

            if ( _hardwareModel.VRUs.Where( vru => vru.Type == VRUType.XsensMTi2 ).Count() > 0 )
            {
                _vruPipeServer = new PipeServer( $"{rootPipeName}VRU" );
                _vruPipeServer.ClientConnectedEvent += this.OnVRUClientConnected;
                _vruPipeServer.Start();
            }

        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public string InstanceName => ( _hardwareModel != null ) ? $"{_hardwareModel.Unit}{_unitInstance}{_hardwareModel.Micro}{_microInstance}" : null;

        public string RootPipeName => ( _hardwareModel != null ) ? $"HJ.{_hardwareModel.Unit}{_unitInstance}{_hardwareModel.Micro}{_microInstance}." : null;


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public ADCChannel ADCChannel( string port, string channelName )
        {
            return _hardwareModel?.ADCChannel( port, channelName );
        }

        public ADCChannel ADCChannel( string channelName )
        {
            return _hardwareModel?.ADCChannel( null, channelName );
        }

        public DACChannel DACChannel( string port, string channelName )
        {
            return _hardwareModel?.DACChannel( port, channelName );
        }

        public DACChannel DACChannel( string channelName )
        {
            return _hardwareModel?.DACChannel( null, channelName );
        }

        public AACChannel AACChannel( string port, string channelName )
        {
            return _hardwareModel?.AACChannel( port, channelName );
        }

        public AACChannel AACChannel( string channelName )
        {
            return _hardwareModel?.AACChannel( null, channelName );
        }

        public GPIOChannel IOPin( string port, string channelName )
        {
            return _hardwareModel?.IOPin( port, channelName );
        }
        public GPIOChannel IOPin( string channelName )
        {
            return _hardwareModel?.IOPin( null, channelName );
        }

        public USART USART( string port )
        {
            return _hardwareModel?.USARTPort( port );
        }

        public SPI SPI( string port )
        {
            return _hardwareModel?.SPIPort( port );
        }

        public PulseInChannel PulseInChannel( string port, string channelName )
        {
            return _hardwareModel?.PulseInChannel( port, channelName );
        }

        public PulseInChannel PulseInChannel( string channelName )
        {
            return _hardwareModel?.PulseInChannel( null, channelName );
        }

        public PulseOut PulseOut( string port )
        {
            return _hardwareModel?.PulseOutPort( port );
        }

        public PWMChannel PWMChannel( string port, string channelName )
        {
            return _hardwareModel?.PWMChannel( port, channelName );
        }

        public PWMChannel PWMChannel( string channelName )
        {
            return _hardwareModel?.PWMChannel( null, channelName );
        }

        public ConstantCurrentChannel ConstantCurrentChannel( string port, string channelName )
        {
            return _hardwareModel?.ConstantCurrentChannel( port, channelName );
        }

        public ConstantCurrentChannel ConstantCurrentChannel( string channelName )
        {
            return _hardwareModel?.ConstantCurrentChannel( null, channelName );
        }

        public CaptureChannel CaptureChannel( string port, string channelName )
        {
            return _hardwareModel?.CaptureChannel( port, channelName );
        }

        public VRU VRU( string port )
        {
            return _hardwareModel?.VRUPort( port );
        }

        public PotentiometerChannel PotentiometerChannel( string port, string channelName )
        {
            return _hardwareModel?.PotentiometerChannel( port, channelName );
        }

        public PotentiometerChannel PotentiometerChannel( string channelName )
        {
            return _hardwareModel?.PotentiometerChannel( null, channelName );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void SendGPIOChannelPipeMessage( UInt16 port, GPIOChannel GPIOChannel )
        {
            var message = new IOPinMessage
            {
                Port = port,
                Channel = Convert.ToUInt16( GPIOChannel.Identifier ),
                IsSet = ( GPIOChannel.Level == GPIOPinLevel.Hi )
            };
            _ioPipeServer.TryWrite( message.ToBytes() );
        }

        private void SendADCChannelPipeMessage( UInt16 port, ADCChannel ADCChannel )
        {
            var message = new ADCMessage
            {
                Port = port,
                Channel = Convert.ToUInt16( ADCChannel.Identifier ),
                Value = Convert.ToUInt16( ADCChannel.Value )
            };
            _ioPipeServer.TryWrite( message.ToBytes() );
        }

        private void SendUSARTPipeMessages( USART usart )
        {
            // Construct pipe message
            var pipeMessage = new UARTMessage
            {
                Port = usart.PortNumber
            };

            int dataIndex = 0;
            for ( int i = 0; i < usart.TXBuffer.Count; i++ )
            {
                pipeMessage.Data[dataIndex] = usart.TXBuffer[i];
                dataIndex++;
                if ( dataIndex >= pipeMessage.Data.Length )
                {
                    pipeMessage.DataLength = Convert.ToByte( dataIndex );
                    // Send message
                    _usartPipeServer.TryWrite( pipeMessage.ToBytes() );
                    dataIndex = 0;
                }
            }
            // Send the last message if required
            if ( dataIndex > 0 )
            {
                pipeMessage.DataLength = Convert.ToByte( dataIndex );
                // Send message
                _usartPipeServer.TryWrite( pipeMessage.ToBytes() );
            }

            usart.TXBuffer.Clear();
        }

        private void SendSPIPipeMessages( SPI spi )
        {
            // Send the last message if required
            if ( spi.TXBuffer.Count > 0 )
            {
                // PENDING: Assumes there are less than 128 bytes in the TXBuffer
                var message = new SPIMessage( spi.PortNumber, (ushort)spi.TXBuffer.Count, spi.TXBuffer.ToArray(), (uint)spi.TXBuffer.Count );
                _ioPipeServer.TryWrite( message.ToBytes() );
            }

            spi.TXBuffer.Clear();
        }


        private void SendPulseInChannelPipeMessage( UInt16 port, PulseInChannel pulseInChannel )
        {
            var message = new PulseInMessage
            {
                Port = port,
                Channel = Convert.ToUInt16( pulseInChannel.Identifier ),
                Frequency = pulseInChannel.Frequency,
                DutyCycle = pulseInChannel.DutyCycle
            };
            _ioPipeServer.TryWrite( message.ToBytes() );

        }

        private void SendPWMChannelPipeMessage( UInt16 port, PWMChannel pwmChannel )
        {
            var message = new PWMMessage
            {
                Port = port,
                Channel = Convert.ToUInt16( pwmChannel.Identifier ),
                Enabled = pwmChannel.Enabled,
                Frequency = pwmChannel.Frequency,
                Duty = pwmChannel.DutyCycle
            };
            _ioPipeServer.TryWrite( message.ToBytes() );
        }

        private void SendCaptureChannelPipeMessage( UInt16 port, CaptureChannel channel )
        {
            var message = new CaptureMessage( port, Convert.ToUInt16( channel.Identifier ),
                                              (ushort)channel.Counts.Length, channel.Counts, (uint)channel.Counts.Length );
            _ioPipeServer.TryWrite( message.ToBytes() );
        }

        private void SendVRUPipeMessage( VRU vru )
        {
            var message = new VRUMessage
            {
                Port = vru.PortNumber,
                AccelerationX = (short)vru.AccelerationX.BaseValue,
                AccelerationY = (short)vru.AccelerationY.BaseValue,
                AccelerationZ = (short)vru.AccelerationZ.BaseValue,
                OrientationRoll = (short)vru.OrientationRoll.BaseValue,
                OrientationPitch = (short)vru.OrientationPitch.BaseValue,
                OrientationYaw = (short)vru.OrientationYaw.BaseValue,
                VelocityRoll = (short)vru.VelocityRoll.BaseValue,
                VelocityPitch = (short)vru.VelocityPitch.BaseValue,
                VelocityYaw = (short)vru.VelocityYaw.BaseValue
            };
            _vruPipeServer.TryWrite( message.ToBytes() );

        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
        private void OnClientConnected( object sender, EventArgs arguments )
        {
            foreach ( GPIO gpio in _hardwareModel.GPIOs )
            {
                foreach ( GPIOChannel gpioChannel in gpio.Channels )
                {
                    if ( ( gpioChannel.Scope == HALScope.Public ) && ( gpioChannel.Type == GPIOPinType.Input ) )
                    {
                        this.SendGPIOChannelPipeMessage( gpio.PortNumber, gpioChannel );
                    }
                }
            }

            foreach ( ADC ADC in _hardwareModel.ADCs )
            {
                foreach ( ADCChannel ADCChannel in ADC.Channels )
                {
                    this.SendADCChannelPipeMessage( ADC.PortNumber, ADCChannel );
                }
            }
        }

        private void OnVRUClientConnected( object sender, EventArgs arguments )
        {
            foreach ( var vru in _hardwareModel.VRUs )
            {
                if ( ( vru.Type == VRUType.XsensMTi2 ) && ( _vruMessageTimer == null ) )
                {
                    _vruMessageTimer = new Timer( this.OnVRUMessageTimerElapsed, vru, TimeSpan.Zero, TimeSpan.FromMilliseconds( 50 ) );
                    // Probably only have one Xsens anyway but why the heck not?
                    break;
                }
            }
        }

        private void OnClientDisconnected( object sender, EventArgs arguments )
        {
            foreach ( GPIO gpio in _hardwareModel.GPIOs )
            {
                foreach ( GPIOChannel gpioChannel in gpio.Channels )
                {
                    gpioChannel.Level = gpioChannel.DefaultLevel;
                }
            }
        }

        private void OnIOPinMessageReceived( object sender, MessageReceivedArgs<IOPinMessage> e )
        {
            var message = e.FormattedMessage;
            GPIOChannel ioPin = _hardwareModel.IOPin( message.Port, message.Channel );

            if ( ioPin != null )
            {
                if ( message.IsSet == true )
                {
                    ioPin.Level = GPIOPinLevel.Hi;
                }
                else
                {
                    ioPin.Level = GPIOPinLevel.Lo;
                }
            }
        }

        private void OnAACMessageReceived( object sender, MessageReceivedArgs<AACMessage> e )
        {
            var message = e.FormattedMessage;
            AAC port = _hardwareModel.AACPort( message.Port );
            AACChannel channel = _hardwareModel.AACChannel( message.Port, message.Channel );
            if ( channel != null )
            {
                channel.Mode = (AACMode)message.Mode;
                channel.Enabled = message.Enable;
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnConstantCurrentMessageReceived( object sender, MessageReceivedArgs<ConstantCurrentMessage> e )
        {
            var message = e.FormattedMessage;
            ConstantCurrent port = _hardwareModel.ConstantCurrentPort( message.Port );
            ConstantCurrentChannel channel = _hardwareModel.ConstantCurrentChannel( message.Port, message.Channel );
            if ( channel != null )
            {
                channel.Current = message.CurrentMilliamps;
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnDACMessageReceived( object sender, MessageReceivedArgs<DACMessage> e )
        {
            var message = e.FormattedMessage;
            DAC port = _hardwareModel.DACPort( message.Port );
            DACChannel channel = _hardwareModel.DACChannel( message.Port, message.Channel );
            if ( channel != null )
            {
                channel.Value = message.Value;
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnPotentiometerMessageReceived( object sender, MessageReceivedArgs<PotentiometerMessage> e )
        {
            var message = e.FormattedMessage;
            Potentiometer port = _hardwareModel.PotentiometerPort( message.Port );
            PotentiometerChannel channel = _hardwareModel.PotentiometerChannel( message.Port, message.Channel );
            if ( channel != null )
            {
                channel.Value = message.Value;
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnPWMMessageReceived( object sender, MessageReceivedArgs<PWMMessage> e )
        {
            var message = e.FormattedMessage;
            PWM port = _hardwareModel.PWMPort( message.Port );
            PWMChannel pwm = _hardwareModel.PWMChannel( message.Port, message.Channel );
            if ( port != null )
            {
                port.Frequency = message.Frequency;
            }
            if ( pwm != null )
            {
                pwm.Enabled = message.Enabled;
                pwm.DutyCycle = message.Duty;
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnSPIMessageReceived( object sender, MessageReceivedArgs<SPIMessage> e )
        {
            var message = e.FormattedMessage;
            SPI spi = _hardwareModel.SPIPort( message.Port );
            if ( spi != null )
            {
                byte[] data = new byte[message.DataLength];
                Array.Copy( message.Data, data, message.DataLength );
                spi.AddBytesToRXBuffer( data );
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnPulseOutMessageReceived( object sender, MessageReceivedArgs<PulseOutMessage> e )
        {
            var message = e.FormattedMessage;
            PulseOut pulseOut = _hardwareModel.PulseOutPort( message.Port );
            if ( pulseOut != null )
            {
                pulseOut.Frequency = message.Frequency;

                // The PulseOut driver's Sequence property was removed because it wasn't being used in simulation
                // and was resulting in a fair amount of extra network traffic, and firing PropertyChangeHandler(s),
                // for no benefit.
            }
            else
            {
                // Probably mismatch between HAL.xml in node app and emulator..
            }
        }

        private void OnGPIOChannelPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( ( sender is GPIOChannel GPIOChannel ) &&
                 ( _ioPipeServer.IsConnected ) )
            {
                foreach ( GPIO GPIO in _hardwareModel.GPIOs )
                {
                    if ( GPIO.Channels.Contains( GPIOChannel ) )
                    {
                        this.SendGPIOChannelPipeMessage( GPIO.PortNumber, GPIOChannel );
                        return;
                    }
                }
            }
        }

        private void OnADCChannelPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {

            if ( ( sender is ADCChannel ADCChannel ) &&
                 ( _ioPipeServer.IsConnected ) )
            {
                foreach ( ADC ADC in _hardwareModel.ADCs )
                {
                    if ( ADC.Channels.Contains( ADCChannel ) )
                    {
                        this.SendADCChannelPipeMessage( ADC.PortNumber, ADCChannel );
                        return;
                    }
                }

            }
        }

        void OnUSARTMessageReceived( object sender, MessageReceivedEventArgs e )
        {
            // Decode USART message to get port and message
            var message = new UARTMessage();
            message.UnpackFromBytes( e.Bytes );

            if ( _hardwareModel != null )
            {
                USART usart = _hardwareModel.USARTPort( message.Port );
                if ( usart != null )
                {
                    byte[] data = new byte[message.DataLength];
                    Array.Copy( message.Data, data, message.DataLength );
                    usart.AddBytesToRXBuffer( data );
                }
                else
                {
                    // Probably mismatch between HAL.xml in node app and emulator..
                }
            }

        }

        void OnUSARTPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            // Need to send the USART message when the TXBuffer is flushed
            if ( e.PropertyName == "TXBuffer" )
            {

                if ( ( sender is USART USART ) &&
                    ( _usartPipeServer.IsConnected ) )
                {
                    this.SendUSARTPipeMessages( USART );
                }
            }
            else
            {
                // we don't care
            }
        }

        void OnSPIPropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            // Need to send the SPI message when the TXBuffer is flushed
            if ( e.PropertyName == "TXBuffer" )
            {

                if ( ( sender is SPI SPI ) &&
                    ( _ioPipeServer.IsConnected ) )
                {
                    this.SendSPIPipeMessages( SPI );
                }
            }
            else
            {
                // we don't care
            }
        }

        private void OnPulseInChannelPropertyChanged( object sender, EventArgs arguments )
        {
            if ( ( sender is PulseInChannel pulseInChannel ) &&
                     ( _ioPipeServer.IsConnected ) )
            {
                foreach ( PulseIn pulseIn in _hardwareModel.PulseIns )
                {
                    if ( pulseIn.Channels.Contains( pulseInChannel ) )
                    {
                        this.SendPulseInChannelPipeMessage( pulseIn.PortNumber, pulseInChannel );
                        return;
                    }
                }
            }
        }

        private void OnPWMChannelPropertyChanged( object sender, EventArgs arguments )
        {
            if ( ( sender is PWMChannel PWMChannel ) &&
                     ( _ioPipeServer.IsConnected ) )
            {
                foreach ( PWM PWM in _hardwareModel.PWMs )
                {
                    if ( PWM.Channels.Contains( PWMChannel ) )
                    {
                        this.SendPWMChannelPipeMessage( PWM.PortNumber, PWMChannel );
                        return;
                    }
                }
            }
        }

        private void OnCaptureChannelPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {

            if ( ( sender is CaptureChannel CaptureChannel ) &&
                 ( _ioPipeServer.IsConnected ) )
            {
                foreach ( Capture Capture in _hardwareModel.Captures )
                {
                    if ( Capture.Channels.Contains( CaptureChannel ) )
                    {
                        this.SendCaptureChannelPipeMessage( Capture.PortNumber, CaptureChannel );
                        return;
                    }
                }

            }
        }

        public void OnVRUMessageTimerElapsed( object sender )
        {
            if ( ( sender is VRU vru ) &&  ( _vruPipeServer.IsConnected ) )
            {
                this.SendVRUPipeMessage( vru );
                return;
            }
        }
    }
}
