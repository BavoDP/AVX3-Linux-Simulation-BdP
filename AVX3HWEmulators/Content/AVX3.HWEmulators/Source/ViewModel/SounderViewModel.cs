using System;
using System.ComponentModel;
using System.IO;
using System.Media;

using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class PWMAudioWaveform
    {
        private SoundPlayer _player = null;
        private BinaryWriter _writer = null;
        private MemoryStream _audioStream = null;

        /// <summary>
        /// Dynamically generate a square PWM waveform and save it to a memory stream
        /// </summary>
        /// <param name="freq">Frequency in Hertz</param>
        /// <param name="milliseconds">Duration in millisecond</param>
        public PWMAudioWaveform( double frequency, uint milliseconds )
        {
            /// WAVE format references:
            /// http://soundfile.sapp.org/doc/WaveFormat/
            /// http://www.piclist.com/techref/io/serial/midi/wave.html

            string headerGroupID = "RIFF";                          // RIFF
            UInt32 headerFileLength = 0;                            // Total file length minus 8, which is taken up by RIFF. To be set below.
            string headerRiffType = "WAVE";                         // Always WAVE

            string fmtChunkID = "fmt ";                             // Four bytes: "fmt "
            UInt32 fmtChunkSize = 16;                               // Length of header in bytes
            UInt16 fmtFormatTag = 1;                                // 1 for PCM
            UInt16 fmtChannelCount = 1;                             // Number of channels, 2=stereo
            UInt32 fmtSamplesPerSecond = 10 * (UInt32) frequency;   // Sample rate. PENDING: need a better sample rate if we do complex waveform.
            UInt16 fmtBitsPerSample = 8;                            // Bits per sample. 8-bit audio.
            UInt16 fmtBlockAlign =
                ( UInt16 )( fmtChannelCount * ( fmtBitsPerSample / 8 ) ); // Sample frame size, in bytes
            UInt32 fmtBytesPerSecond =
                fmtSamplesPerSecond * fmtBlockAlign; // For estimating RAM allocation

            string dataChunkID = "data";    // "data"
            UInt32 dataChunkSize;           // Length of header in bytes. To be set below.
            byte[] dataByteArray;

            // Fill the data array with sample data

            // Number of samples = sample rate * channels * duration in seconds
            UInt32 numSamples = fmtSamplesPerSecond * fmtChannelCount * milliseconds / 1000;
            dataByteArray = new byte[numSamples];

            Int32 amplitude = 1; // For 8-bit audio ( range from 0 to 255 ). Set to 1 to save the headphone user.
            for ( uint i = 0; i < ( numSamples - 1 ); i += fmtChannelCount )
            {
                // Fill with a waveform on each channel
                for ( UInt16 channel = 0; channel < fmtChannelCount; channel++ )
                {
                    if ( Math.Sin( 2.0 * Math.PI * frequency * i / ( double) fmtSamplesPerSecond ) > 0 )
                    {
                        dataByteArray[i + channel] = Convert.ToByte( amplitude );
                    }
                    else
                    {
                        dataByteArray[i + channel] = Convert.ToByte( 0 );
                    }
                }
            }

            // Calculate file and data chunk size in bytes
            dataChunkSize = ( UInt32 )( dataByteArray.Length * ( fmtBitsPerSample / 8 ) );
            headerFileLength = 4 + ( 8 + fmtChunkSize ) + ( 8 + dataChunkSize );

            // Write data to a MemoryStream with BinaryWriter
            _audioStream = new MemoryStream();
            _writer = new BinaryWriter( _audioStream );

            // Write the header
            _writer.Write( headerGroupID.ToCharArray() );
            _writer.Write( headerFileLength );
            _writer.Write( headerRiffType.ToCharArray() );

            // Write the format chunk
            _writer.Write( fmtChunkID.ToCharArray() );
            _writer.Write( fmtChunkSize );
            _writer.Write( fmtFormatTag );
            _writer.Write( fmtChannelCount );
            _writer.Write( fmtSamplesPerSecond );
            _writer.Write( fmtBytesPerSecond );
            _writer.Write( fmtBlockAlign );
            _writer.Write( fmtBitsPerSample );

            // Write the data chunk
            _writer.Write( dataChunkID.ToCharArray() );
            _writer.Write( dataChunkSize );
            foreach ( byte dataPoint in dataByteArray )
            {
                _writer.Write( dataPoint );
            }

            if ( !OperatingSystem.IsWindows() )
            {
                // SoundPlayer only works on Windows
                throw new PlatformNotSupportedException( "PWMAudioWaveform.Play is only supported on Windows OS." );
            }

            _player = new SoundPlayer( _audioStream );
        }

        /// <summary>
        /// Call this to clean up when program is done using this sound
        /// </summary>
        public void Dispose()
        {
            _writer?.Close();
            _player?.Dispose();
            _writer = null;
            _player = null;
        }

        public void Play()
        {
            if ( !OperatingSystem.IsWindows() )
            {
                // SoundPlayer only works on Windows
                throw new PlatformNotSupportedException( "PWMAudioWaveform.Play is only supported on Windows OS." );
            }

            _player?.Stream.Seek( 0, SeekOrigin.Begin ); // Rewind stream
            _player?.PlayLooping();
        }

        public void Stop()
        {
            if ( !OperatingSystem.IsWindows() )
            {
                // SoundPlayer only works on Windows
                throw new PlatformNotSupportedException( "PWMAudioWaveform.Play is only supported on Windows OS." );
            }

            _player?.Stop();
        }
    }

    public class SounderViewModel : PWMLEDViewModel
    {
        private PWMChannel _volume;
        private GPIOChannel _enable;
        private GPIOChannel _powerEnable;
        private PWMAudioWaveform _buzzerSound;


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SounderViewModel( LEDColour colour, GPIOChannel enable, GPIOChannel powerEnable = null, PWMChannel volume = null )
            : base(colour, volume)
        {
            _volume = volume;
            _enable = enable;
            _powerEnable = powerEnable;
            _buzzerSound = new PWMAudioWaveform( 2000, 200);

            if ( _enable != null )
            {
                _enable.PropertyChanged += OnEnablePropertyChanged;
            }
            if (_volume != null)
            {
                _powerEnable.PropertyChanged += OnEnablePropertyChanged;
            }

            this.SignalPropertyChanged( nameof(this.State) );
        }

        ~SounderViewModel( )
        {
            _buzzerSound.Dispose();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public override LEDState State
        {
            get
            {
                LEDState state;
                state = LEDState.Off;

                if ( ( _enable != null ) && ( _powerEnable == null ) && ( _volume == null ) )
                {
                    // Simple Sounder - state just follows the enable pin
                    if ( _enable.Level == GPIOPinLevel.Hi )
                    {
                        state = LEDState.On;
                    }
                }
                // Sounder with volume and power enable. This sounder is only on if the volume PWM is enabled,
                // and both enable pins are high.
                else if (( _volume != null ) && ( _enable != null ) && ( _powerEnable != null ) )
                {
                    if ( _volume.Enabled == true &&
                        _enable.Level == GPIOPinLevel.Hi &&
                        _powerEnable.Level == GPIOPinLevel.Hi )
                    {
                        state = LEDState.On;
                    }
                }

                // INNOVATION DAY:
                // There is some delay between the call of this method and actually hearing the audio.
                // This does not work for short and very short beeps.
                if ( state == LEDState.On )
                {
                    //_buzzerSound.Play();
                }
                else
                {
                    _buzzerSound.Stop();
                }

                return state;
            }
        }

        public override UInt16 Luminosity
        {
            get
            {
                // Sounder volume goes from loud to very loud
                // Luminosity goes 0 -> UINT16_MAX/2
                // do 80% to 100% lum (y = x/5 + 800)
                UInt16 lum = 0;
                if (_volume != null)
                {
                    lum = (UInt16)( _volume.DutyCycle / 5 + UInt16.MaxValue * 0.8 );
                }
                else
                {
                    lum = UInt16.MaxValue;
                }
                return lum;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

        private void OnEnablePropertyChanged(object sender, PropertyChangedEventArgs arguments)
        {
            if (arguments.PropertyName ==  nameof(GPIOChannel.Level) )
            {
                this.SignalPropertyChanged( nameof(this.State) );
            }
        }
    }
}
