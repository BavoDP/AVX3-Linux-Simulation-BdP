using System;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;
using AVX3.HWEmulators.ViewModel;
using HamJet.IPC.NamedPipes;
using HamJet.IPC;
using HamJet.Protocols.IPCProtocol;
using HamJet.Types.HJTypes;

namespace AVX3.ACUEmulator.ViewModel
{
    public class ACUEmulatorViewModel : HWEmulatorViewModel
    {
        private PipeServer _externalVRUPipeServer;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ACUEmulatorViewModel( UInt32 unitInstance, bool serveUSARTPorts, String defaultGPSPort = null )
        {

            string ACUmainHALFilePath = base.GetHALFilePath( "ACUmain" );
            string ACUacHALFilePath = base.GetHALFilePath( "ACUac" );

            try
            {
                // ACUmain micro A
                this.MainAMicro = new MicroViewModel( ACUmainHALFilePath, unitInstance, 0 );
                this.MainAGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainAMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainARedStatusLED = new LEDViewModel( LEDColour.Red, this.MainAMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainAMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainAMicro );
                this.MainAMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroAStatus", this.MainAGreenStatusLED, this.MainARedStatusLED ) );
                this.MainAMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainAMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );

                // ACUmain micro B
                this.MainBMicro = new MicroViewModel( ACUmainHALFilePath, unitInstance, 1 );
                this.MainBGreenStatusLED = new LEDViewModel( LEDColour.Green, this.MainBMicro.IOPin( "GPIOC", "LED_GRN" ) );
                this.MainBRedStatusLED = new LEDViewModel( LEDColour.Red, this.MainBMicro.IOPin( "GPIOC", "LED_RED" ) );
                this.MainBMicroAndInterfaces = new MicroAndInterfacesViewModel( this.MainBMicro );
                this.MainBMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroBStatus", this.MainBGreenStatusLED, this.MainBRedStatusLED ) );
                this.MainBMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V", this.MainBMicro.ADCChannel( "ADC2", "MON_5V" ), 6.6, 3.3, 1500, 1500 ) );

                // Link between ACUmain A and ACUmain B
                this.MainAMainBUSARTLink = new USARTLinkViewModel( this.MainAMicro.USART( "USART1" ), this.MainBMicro.USART( "USART1" ) );

                // ACUac micro
                // While there are internal USART ports, they don't actually go anywhere and aren't used...
                // The only things actually served by this are the GPS and the CHIMU.
                // HJVesselEmulator will perfectly replace the ENTIRE USART Pipe Server when running in this mode.
                this.ACMicro = new MicroViewModel( ACUacHALFilePath, unitInstance, 0, !serveUSARTPorts );
                this.USARTServerIsFitted = serveUSARTPorts;
                // RTCM LEDs
                this.ACGreenStatusLED = new LEDViewModel( LEDColour.Green, this.ACMicro.IOPin( "GPIOC", "LED_GRN_C" ) );
                this.ACRedStatusLED = new LEDViewModel( LEDColour.Red, this.ACMicro.IOPin( "GPIOC", "LED_RED_C" ) );
                // GPS LEDs
                this.ACGreenStatusDLED = new LEDViewModel( LEDColour.Green, this.ACMicro.IOPin( "GPIOD", "LED_GRN_D" ) );
                this.ACRedStatusDLED = new LEDViewModel( LEDColour.Red, this.ACMicro.IOPin( "GPIOD", "LED_RED_D" ) );

                this.ACMicroAndInterfaces = new MicroAndInterfacesViewModel( this.ACMicro );
                this.ACMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroACStatus", this.ACGreenStatusLED, this.ACRedStatusLED ) );
                this.ACMicroAndInterfaces.AddLEDGroup( new StatusLampViewModel( "MicroACDStatus", this.ACGreenStatusDLED, this.ACRedStatusDLED ) );

                this.ACMicroAndInterfaces.AddVoltageInput( new VoltageInputViewModel( "MON_5V_C", this.ACMicro.ADCChannel( "ADC2", "MON_5V_C" ), 6.6, 3.3, 1500, 1500 ) );

                if ( serveUSARTPorts )
                {
                    // Links between ACUac -> ACUMain A, and ACUac -> ACUMain B are taken care of via UDP sockets now...

                    // CHIMU lives on UART5 - although it is now OBSOLETE?!?!
                    this.CHIMUVRU = new CHIMUVRUViewModel( "CHIMU", this.ACMicro.VRU( "CHIMU" ), this.ACMicro.USART( "UART5" ) );

                    // GPS lives on SER_1 UART4
                    this.GPS = new VectorVx0xGPSViewModel( "V104/V200 GPS", this.ACMicro.USART( "UART4" ), defaultGPSPort );
                }

                this.XsensVRU = new VRUViewModel( "Xsens", this.ACMicro.VRU( "Xsens" ) );
            }
            catch ( Exception e )
            {
                base.Exception.PopulateWith( e );
            }

            _externalVRUPipeServer = new PipeServer( $"HJ.ACU{unitInstance}externalVRU" );
            _externalVRUPipeServer.MessageReceivedEvent += this.OnVRUMessageReceived;
            _externalVRUPipeServer.ClientConnectedEvent += this.OnVRUClientConnected;
            _externalVRUPipeServer.Start();
        }

        private void OnVRUClientConnected( object sender, EventArgs e )
        {
            // No action needed
        }

        private void OnVRUMessageReceived( object sender, MessageReceivedEventArgs e )
        {
            var message = new VRUMessage();
            message.UnpackFromBytes( e.Bytes );

            foreach ( var vru in new VRUViewModel[2] { this.XsensVRU, this.CHIMUVRU } )
            {
                if ( vru.BridgeExternalPipe )
                {
                    // PENDING - Need to refactor the VRUViewModel class to use NumericDataValues rather than just floats.
                    var accelerationX = new AccelerationBipolar();
                    var accelerationY = new AccelerationBipolar();
                    var accelerationZ = new AccelerationBipolar();
                    var orientationRoll = new AngleRadiansBipolar();
                    var orientationPitch = new AngleRadiansBipolar();
                    var orientationYaw = new AngleRadiansBipolar();
                    var velocityRoll = new AngularVelocityBipolar();
                    var velocityPitch = new AngularVelocityBipolar();
                    var velocityYaw = new AngularVelocityBipolar();

                    accelerationX.BaseValue = message.AccelerationX;
                    accelerationY.BaseValue = message.AccelerationY;
                    accelerationZ.BaseValue = message.AccelerationZ;
                    orientationRoll.BaseValue = message.OrientationRoll;
                    orientationPitch.BaseValue = message.OrientationPitch;
                    orientationYaw.BaseValue = message.OrientationYaw;
                    velocityRoll.BaseValue = message.VelocityRoll;
                    velocityPitch.BaseValue = message.VelocityPitch;
                    velocityYaw.BaseValue = message.VelocityYaw;

                    vru.AccelerationX = (float)accelerationX.Value;
                    vru.AccelerationY = (float)accelerationY.Value;
                    vru.AccelerationZ = (float)accelerationZ.Value;
                    vru.OrientationRoll = (float)orientationRoll.Value;
                    vru.OrientationPitch = (float)orientationPitch.Value;
                    vru.OrientationYaw = (float)orientationYaw.Value;
                    vru.VelocityRoll = (float)velocityRoll.Value;
                    vru.VelocityPitch = (float)velocityPitch.Value;
                    vru.VelocityYaw = (float)velocityYaw.Value;
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public MicroViewModel MainAMicro { get; private set; }

        public MicroViewModel MainBMicro { get; private set; }

        public MicroViewModel ACMicro { get; private set; }

        public bool USARTServerIsFitted { get; private set; }


        public LEDViewModel MainAGreenStatusLED { get; private set; }

        public LEDViewModel MainARedStatusLED { get; private set; }

        public LEDViewModel MainBGreenStatusLED { get; private set; }

        public LEDViewModel MainBRedStatusLED { get; private set; }

        public LEDViewModel ACGreenStatusLED { get; private set; }

        public LEDViewModel ACRedStatusLED { get; private set; }

        public LEDViewModel ACGreenStatusDLED { get; private set; }

        public LEDViewModel ACRedStatusDLED { get; private set; }


        public USARTLinkViewModel MainAMainBUSARTLink { get; private set; }

        public USARTLinkViewModel ACMainAUSARTLink { get; private set; }

        public USARTLinkViewModel ACMainBUSARTLink { get; private set; }


        public MicroAndInterfacesViewModel MainAMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel MainBMicroAndInterfaces { get; private set; }

        public MicroAndInterfacesViewModel ACMicroAndInterfaces { get; private set; }


        public CHIMUVRUViewModel CHIMUVRU { get; private set; }

        public VRUViewModel XsensVRU { get; private set; }

        public VectorVx0xGPSViewModel GPS { get; private set; }
    }
}
