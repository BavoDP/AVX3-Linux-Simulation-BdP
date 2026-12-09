using System;
using System.ComponentModel;
using System.Threading;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;


namespace AVX3.HWEmulators.ViewModel
{
    public class VectorVx0xGPSViewModel : BaseViewModel
    {
        private USART _usart;
        private VectorVxxxGPS _gps;

        private Timer _updateDataTimer;

        // Set the interval of how often the GPS sends fresh data
        // 10Hz - see 875-0346-000A2V104sGPSCompassUserGuide.pdf, pg 28, "Selecting Baud Rates and Message Types"
        private const double _UpdateRateInMs = 100;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VectorVx0xGPSViewModel( string name, USART usart, string defaultPort = null ) :
            base( name )
        {
            _usart = usart;
            // Hard-coded V104 Software Version:
            // PENDING:(WLF:) No reason this couldn't be passed in...
            _gps = new VectorVxxxGPS( "1.5Qq08t" );

            // Set the interval of how often the GPS sends fresh data
            _updateDataTimer = new Timer( this.UpdateDataTimer_Tick, null, TimeSpan.Zero, TimeSpan.FromMilliseconds( _UpdateRateInMs ) );

            this.COMLink = new USARTCOMLinkViewModel( _usart );

            this.LastMessageAsText = "No message sent";

            // Override name for "no port"
            this.COMLink.PortNone = "Emulated";
            // Make sure Transmission mode changes when ConnectedPort changes
            this.COMLink.PropertyChanged += this.UpdateTransmissionMode;
            // Doesn't need to be started yet
            this.COMLink.UpdateTimer.Stop();
            if ( _usart != null )
            {
                _usart.DataReceivedEvent -= this.COMLink.OnUSARTDataReceived;
                _usart.DataReceivedEvent += this.OnUSARTDataReceived;
            }
            if ( defaultPort != null )
            {
                this.COMLink.ConnectedPort = defaultPort;
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Properties
        ///////////////////////////////////////////////////////////////////////
        public USARTCOMLinkViewModel COMLink { get; private set; }

        public string LastMessageAsText { get; set; }

        public double TimeOffset
        {
            get => _gps.TimeOffset;
            set
            {
                _gps.TimeOffset = value;
                base.SignalPropertyChanged( nameof( TimeOffset ) );
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Private functions
        ///////////////////////////////////////////////////////////////////////

        // Change whether emulator is emulating GPS or passing through from COM port
        private void UpdateTransmissionMode( object sender, PropertyChangedEventArgs e )
        {
            // If connected port was changed, update behaviour
            if ( e.PropertyName == "ConnectedPort" )
            {
                if ( this.COMLink.COMPort == null )
                {
                    _updateDataTimer.Change( TimeSpan.Zero, TimeSpan.FromMilliseconds( _UpdateRateInMs ) );
                }
                else
                {
                    _updateDataTimer.Change( Timeout.Infinite, Timeout.Infinite );
                }
            }
        }

        private void Send( byte[] data )
        {
            // Only one sending thread at a time (we don't want any conflicts between our timer and received requests)
            lock ( this )
            {
                _usart.AddBytesToTXBuffer( data );

                // Overwrite the output text and set so event knows to change text
                this.LastMessageAsText = String.Empty;
                int charCount = 0;
                foreach ( byte value in data )
                {
                    if ( 0x20 <= value && value <= 127 )
                    {
                        this.LastMessageAsText += Convert.ToChar( value );
                        charCount++;
                    }
                    else
                    {
                        break;
                    }
                }
                this.LastMessageAsText += ": " + BitConverter.ToString( data, 0 ).Replace( '-', ' ' );
            }
            // Signal text property changes (OUTSIDE the lock)
            this.SignalPropertyChanged( nameof( LastMessageAsText ) );
        }


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void UpdateDataTimer_Tick( object sender )
        {
            this.Send( _gps.BuildSentences() );
        }

        private void OnUSARTDataReceived( object sender, EventArgs e )
        {
            if ( sender.Equals( _usart ) )
            {
                byte[] rxData = _usart.RXBuffer.ToArray();
                var response = _gps.HandleMessageRecieved( rxData );
                if ( response != null )
                {
                    this.Send( response );
                }
                _usart.RXBuffer.Clear();
            }
        }

    }
}
