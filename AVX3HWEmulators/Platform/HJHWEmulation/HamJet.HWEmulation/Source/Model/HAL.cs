using System;
using System.IO;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using System.Linq;
using System.Xml;

namespace HamJet.HWEmulation.Model
{
    [XmlType( "HAL" )]
    public class HAL
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HAL()
        {
            // Reset the port counts for a new HAL object as there can be more than one per application
            // and the portCount attributes are static.
            AAC.ResetPortCount();
            ADC.ResetPortCount();
            Capture.ResetPortCount();
            ConstantCurrent.ResetPortCount();
            DAC.ResetPortCount();
            GPIO.ResetPortCount();
            PulseIn.ResetPortCount();
            PulseOut.ResetPortCount();
            PWM.ResetPortCount();
            SPI.ResetPortCount();
            USART.ResetPortCount();
            VRU.ResetPortCount();

            this.Description = String.Empty;
            this.Unit = "UFO";
            this.Micro = "main";

            this.AACs = new Collection<AAC>();
            this.ADCs = new Collection<ADC>();
            this.CANs = new Collection<CAN>();
            this.Captures = new Collection<Capture>();
            this.ConstantCurrents = new Collection<ConstantCurrent>();
            this.DACs = new Collection<DAC>();
            this.GPIOs = new Collection<GPIO>();
            this.I2Cs = new Collection<I2C>();
            this.PulseIns = new Collection<PulseIn>();
            this.PulseOuts = new Collection<PulseOut>();
            this.PWMs = new Collection<PWM>();
            this.SPIs = new Collection<SPI>();
            this.uPClockSource = new Collection<uPClockSource>();
            this.USARTs = new Collection<USART>();
            this.VRUs = new Collection<VRU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "description" )]
        public string Description { get; set; }

        [XmlAttribute( "unit" )]
        public string Unit { get; set; }

        [XmlAttribute( "micro" )]
        public string Micro { get; set; }

        [XmlElement( "AAC" )]
        public Collection<AAC> AACs { get; set; }

        [XmlElement( "ADC" )]
        public Collection<ADC> ADCs { get; set; }

        [XmlElement( "CAN" )]
        public Collection<CAN> CANs { get; set; }

        [XmlElement( "Capture" )]
        public Collection<Capture> Captures { get; set; }

        [XmlElement( "ConstantCurrent" )]
        public Collection<ConstantCurrent> ConstantCurrents { get; set; }

        [XmlElement( "DAC" )]
        public Collection<DAC> DACs { get; set; }

        [XmlElement( "GPIO" )]
        public Collection<GPIO> GPIOs { get; set; }

        [XmlElement( "I2C" )]
        public Collection<I2C> I2Cs { get; set; }

        [XmlElement( "PulseIn" )]
        public Collection<PulseIn> PulseIns { get; set; }

        [XmlElement( "PulseOut" )]
        public Collection<PulseOut> PulseOuts { get; set; }

        [XmlElement( "PWM" )]
        public Collection<PWM> PWMs { get; set; }

        [XmlElement( "SPI" )]
        public Collection<SPI> SPIs { get; set; }

        [XmlElement( "uPClock" )]
        public Collection<uPClockSource> uPClockSource { get; set; }

        [XmlElement( "USART" )]
        public Collection<USART> USARTs { get; set; }

        [XmlElement( "VRU" )]
        public Collection<VRU> VRUs { get; set; }

        [XmlElement( "Potentiometer" )]
        public Collection<Potentiometer> Potentiometers { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        // Loads the specified HAL file, and merges any HAL override file that exists too.
        // i.e. loads <path>/<filename>.xml and merges <path>/<filename>override.xml
        // An alternate override path can be specified, in which case the override file is expected at <overridePath>/<filename>override.xml
        public static HAL LoadFromFile( string pathAndFileName, bool excludeUSARTs, string overridePath = "" )
        {
            var halDoc = new XmlDocument();
            if ( File.Exists( pathAndFileName ) )
            {
                halDoc.Load( pathAndFileName );

                string overridePathAndFileName = string.IsNullOrEmpty( overridePath )
                    ? $"{Path.GetDirectoryName( pathAndFileName )}{Path.DirectorySeparatorChar}{Path.GetFileNameWithoutExtension( pathAndFileName )}override.xml"
                    : $"{overridePath}{Path.DirectorySeparatorChar}{Path.GetFileNameWithoutExtension( pathAndFileName )}override.xml";

                if ( File.Exists( overridePathAndFileName ) )
                {
                    var overrideDoc = new XmlDocument();
                    overrideDoc.Load( overridePathAndFileName );

                    var overrideElements = overrideDoc.SelectNodes( "/HAL/*" )
                                                      .OfType<XmlElement>();
                    foreach( var overrideElement in overrideElements )
                    {
                        string overridePort = overrideElement.GetAttribute( "port" );
                        bool overrideMask = !string.IsNullOrEmpty( overrideElement.GetAttribute( "mask" ) );

                        var halElement = halDoc.SelectSingleNode( $"/HAL/*[@port='{overridePort}']" );
                        if ( overrideMask )
                        {
                            // Remove element
                            halElement?.ParentNode.RemoveChild( halElement );
                        }
                        else
                        {
                            if ( halElement == null )
                            {
                                // Add element
                                halDoc.DocumentElement.AppendChild( halDoc.ImportNode( overrideElement, true ) );
                            }
                            else
                            {
                                // Override element
                                if ( overrideElement.HasChildNodes )
                                {
                                    // When child nodes exist, we merge the (child) channels and preserve the existing element
                                    foreach( var overrideChannel in overrideElement.ChildNodes.OfType<XmlElement>() )
                                    {
                                        string overrideId = overrideChannel.GetAttribute( "id" );
                                        bool channelMask = !string.IsNullOrEmpty( overrideChannel.GetAttribute( "mask" ) );
                                        var halChannel = halElement.SelectSingleNode( $"channel[@id='{overrideId}']" );
                                        if ( channelMask )
                                        {
                                            // Remove channel element
                                            halElement.RemoveChild( halChannel );
                                        }
                                        else
                                        {
                                            halElement.ReplaceChild( halDoc.ImportNode( overrideChannel, true ), halChannel );
                                        }
                                    }
                                }
                                else
                                {
                                    halElement?.ParentNode.ReplaceChild( halDoc.ImportNode( overrideElement, true ), halElement );
                                }
                            }
                        }
                    }
                }
            }

            // Convert the newly merged xmlDoc to our HAL class hierarchy
            var serializer = new XmlSerializer( typeof( HAL ) );
            var stream = new MemoryStream( 30000 );
            halDoc.Save( stream );
            stream.Position = 0;
            var data = serializer.Deserialize( stream ) as HAL;

            if ( excludeUSARTs )
            {
                data.USARTs.Clear();
            }

            return data;
        }

        public GPIOChannel IOPin( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.GPIOs.Where( gpio => gpio.Port == portLabel )
                                 .SelectMany( gpio => gpio.Channels )
                                 .FirstOrDefault( gpioChannel => gpioChannel.Name == channelName );
            }
            return this.GPIOs.SelectMany( gpio => gpio.Channels )
                             .FirstOrDefault( gpioChannel => gpioChannel.Name == channelName );
        }

        public GPIOChannel IOPin( string portLabel, uint identifier )
        {
            return this.GPIOs.Where( gpio => gpio.Port == portLabel )
                             .SelectMany( gpio => gpio.Channels )
                             .FirstOrDefault( gpioChannel => gpioChannel.Identifier == identifier );
        }

        public GPIOChannel IOPin( uint portNumber, uint identifier )
        {
            return this.GPIOs.Where( gpio => gpio.PortNumber == portNumber )
                             .SelectMany( gpio => gpio.Channels )
                             .FirstOrDefault( gpioChannel => gpioChannel.Identifier == identifier );
        }

        public ADCChannel ADCChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.ADCs.Where( adc => adc.Port == portLabel )
                                .SelectMany( adc => adc.Channels )
                                .FirstOrDefault( adcChannel => adcChannel.Name == channelName );
            }
            return this.ADCs.SelectMany( adc => adc.Channels )
                            .FirstOrDefault( adcChannel => adcChannel.Name == channelName );
        }

        public ADCChannel ADCChannel( string portLabel, uint identifier )
        {
            return this.ADCs.Where( adc => adc.Port == portLabel )
                            .SelectMany( adc => adc.Channels )
                            .FirstOrDefault( adcChannel => adcChannel.Identifier == identifier );
        }

        public USART USARTPort( string portLabel )
        {
            return this.USARTs.FirstOrDefault( usart => usart.Port == portLabel );
        }

        public USART USARTPort( uint portNumber )
        {
            return this.USARTs.FirstOrDefault( usart => usart.PortNumber == portNumber );
        }

        public SPI SPIPort( string portLabel )
        {
            return this.SPIs.FirstOrDefault( spi => spi.Port == portLabel );
        }

        public SPI SPIPort( uint portNumber )
        {
            return this.SPIs.FirstOrDefault( spi => spi.PortNumber == portNumber );
        }

        public PulseIn PulseInPort( uint portNumber )
        {
            return this.PulseIns.FirstOrDefault( pulseIn => pulseIn.PortNumber == portNumber );
        }

        public PulseInChannel PulseInChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.PulseIns.Where( pulseIn => pulseIn.Port == portLabel )
                                    .SelectMany( pulseIn => pulseIn.Channels )
                                    .FirstOrDefault( pulseInChannel => pulseInChannel.Name == channelName );
            }
            return this.PulseIns.SelectMany( pulseIn => pulseIn.Channels )
                                .FirstOrDefault( pulseInChannel => pulseInChannel.Name == channelName );
        }

        public PulseInChannel PulseInChannel( uint portNumber, uint identifier )
        {
            return this.PulseIns.Where( pulseIn => pulseIn.PortNumber == portNumber )
                                .SelectMany( pulseIn => pulseIn.Channels )
                                .FirstOrDefault( pulseInChannel => pulseInChannel.Identifier == identifier );
        }

        public PulseOut PulseOutPort( string portLabel )
        {
            return this.PulseOuts.FirstOrDefault( ( pulseOut ) => ( pulseOut.Name == portLabel ) );
        }

        public PulseOut PulseOutPort( uint portNumber )
        {
            return this.PulseOuts.FirstOrDefault( ( pulseOut ) => ( pulseOut.PortNumber == portNumber ) );
        }

        public PWM PWMPort( uint portNumber )
        {
            return this.PWMs.FirstOrDefault( pwm => pwm.PortNumber == portNumber );
        }

        public PWMChannel PWMChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.PWMs.Where( pwm => pwm.Port == portLabel )
                                .SelectMany( pwm => pwm.Channels )
                                .FirstOrDefault( pwmChannel => pwmChannel.Name == channelName );
            }
            return this.PWMs.SelectMany( pwm => pwm.Channels )
                            .FirstOrDefault( pwmChannel => pwmChannel.Name == channelName );
        }

        public PWMChannel PWMChannel( uint portNumber, uint identifier )
        {
            return this.PWMs.Where( pwm => pwm.PortNumber == portNumber )
                            .SelectMany( pwm => pwm.Channels )
                            .FirstOrDefault( pwmChannel => pwmChannel.Identifier == identifier );
        }

        public ConstantCurrent ConstantCurrentPort( uint portNumber )
        {
            return this.ConstantCurrents.FirstOrDefault( constantCurrent => constantCurrent.PortNumber == portNumber );
        }

        public ConstantCurrentChannel ConstantCurrentChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.ConstantCurrents.Where( constantCurrent => constantCurrent.Port == portLabel )
                                            .SelectMany( constantCurrent => constantCurrent.Channels )
                                            .FirstOrDefault( constantCurrentChannel => constantCurrentChannel.Name == channelName );
            }
            return this.ConstantCurrents.SelectMany( constantCurrent => constantCurrent.Channels )
                                        .FirstOrDefault( constantCurrentChannel => constantCurrentChannel.Name == channelName );
        }

        public ConstantCurrentChannel ConstantCurrentChannel( uint portNumber, uint identifier )
        {
            return this.ConstantCurrents.Where( constantCurrent => constantCurrent.PortNumber == portNumber )
                                        .SelectMany( constantCurrent => constantCurrent.Channels )
                                        .FirstOrDefault( constantCurrentChannel => constantCurrentChannel.Identifier == identifier );
        }

        public AAC AACPort( uint portNumber )
        {
            return this.AACs.FirstOrDefault( aac => aac.PortNumber == portNumber );
        }

        public AACChannel AACChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.AACs.Where( aac => aac.Port == portLabel )
                                .SelectMany( aac => aac.Channels )
                                .FirstOrDefault( aacChannel => aacChannel.Name == channelName );
            }
            return this.AACs.SelectMany( aac => aac.Channels )
                            .FirstOrDefault( aacChannel => aacChannel.Name == channelName );
        }

        public AACChannel AACChannel( uint portNumber, uint identifier )
        {
            return this.AACs.Where( aac => aac.PortNumber == portNumber )
                            .SelectMany( aac => aac.Channels )
                            .FirstOrDefault( aacChannel => aacChannel.Identifier == identifier );
        }

        public DAC DACPort( uint portNumber )
        {
            return this.DACs.FirstOrDefault( dac => dac.PortNumber == portNumber );
        }

        public DACChannel DACChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.DACs.Where( dac => dac.Port == portLabel )
                                .SelectMany( dac => dac.Channels )
                                .FirstOrDefault( dacChannel => dacChannel.Name == channelName );
            }
            return this.DACs.SelectMany( dac => dac.Channels )
                            .FirstOrDefault( dacChannel => dacChannel.Name == channelName );
        }

        public DACChannel DACChannel( uint portNumber, uint identifier )
        {
            return this.DACs.Where( dac => dac.PortNumber == portNumber )
                            .SelectMany( dac => dac.Channels )
                            .FirstOrDefault( dacChannel => dacChannel.Identifier == identifier );
        }

        public Capture CapturePort( uint portNumber )
        {
            return this.Captures.FirstOrDefault( capture => capture.PortNumber == portNumber );
        }

        public CaptureChannel CaptureChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.Captures.Where( capture => capture.Port == portLabel )
                                    .SelectMany( capture => capture.Channels )
                                    .FirstOrDefault( captureChannel => captureChannel.Name == channelName );
            }
            return this.Captures.SelectMany( capture => capture.Channels )
                                .FirstOrDefault( captureChannel => captureChannel.Name == channelName );
        }

        public CaptureChannel CaptureChannel( uint portNumber, uint identifier )
        {
            return this.Captures.Where( capture => capture.PortNumber == portNumber )
                                .SelectMany( capture => capture.Channels )
                                .FirstOrDefault( captureChannel => captureChannel.Identifier == identifier );
        }

        public VRU VRUPort( string name )
        {
            return this.VRUs.FirstOrDefault( vru => vru.Name == name );
        }

        public VRU VRUPort( uint portNumber )
        {
            return this.VRUs.FirstOrDefault( vru => vru.PortNumber == portNumber );
        }

        public Potentiometer PotentiometerPort( uint portNumber )
        {
            return this.Potentiometers.FirstOrDefault( pot => pot.PortNumber == portNumber );
        }

        public PotentiometerChannel PotentiometerChannel( string portLabel, string channelName )
        {
            if ( portLabel != null )
            {
                return this.Potentiometers.Where( pot => pot.Port == portLabel )
                                          .SelectMany( pot => pot.Channels )
                                          .FirstOrDefault( potChannel => potChannel.Name == channelName );
            }
            return this.Potentiometers.SelectMany( pot => pot.Channels )
                                      .FirstOrDefault( potChannel => potChannel.Name == channelName );
        }

        public PotentiometerChannel PotentiometerChannel( uint portNumber, uint identifier )
        {
            return this.Potentiometers.Where( pot => pot.PortNumber == portNumber )
                                      .SelectMany( pot => pot.Channels )
                                      .FirstOrDefault( potChannel => potChannel.Identifier == identifier );
        }
    }
}
