using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Threading;
using System.IO.Ports;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;
using HamJet.Protocols.IPCProtocol;
using System.Text.RegularExpressions;
using System.Collections.ObjectModel;
using HamJet.IPC.NamedPipes;
using HamJet.IPC;
using HamJet.Data.Utilities;

namespace HamJet.HWEmulation.ViewModel
{
    public class USARTCOMLinkViewModel : BaseViewModel
    {
        private const string _PipeSuffix = " (pipe)";
        private PipeServer _pipeServer;
        private USART _usart;
        private UInt64 _bytesBridgedFromUSART;
        private UInt64 _bytesBridgedFromCOM;
        private UInt64 _bytesBridgedFromPIPE;
        private bool _bytesBridgedFromUSARTChanged;
        private bool _bytesBridgedFromCOMChanged;
        private bool _bytesBridgedFromPIPEChanged;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public USARTCOMLinkViewModel( USART usart, IEnumerable<string> namedPipes = null)
        {
            // Please note: The USART given can be hooked up to a USARTInterfaceViewModel
            // If it is the link won't work.
            _usart = usart;

            _bytesBridgedFromUSART = 0;
            _bytesBridgedFromCOM = 0;
            _bytesBridgedFromPIPE = 0;
            _bytesBridgedFromUSARTChanged = false;
            _bytesBridgedFromCOMChanged = false;
            _bytesBridgedFromPIPEChanged = false;

            if ( _usart != null )
            {
                _usart.DataReceivedEvent += OnUSARTDataReceived;
            }
            // The COM port will be connected later
            this.COMPort = null;
            // Timer to update the public BytesBridged properties every 500ms
            this.UpdateTimer = new DispatcherTimer();
            this.UpdateTimer.Tick += new EventHandler( UpdateTimer_Tick );
            // Set timer interval to 500ms
            this.UpdateTimer.Interval = new TimeSpan( 0, 0, 0, 0, 500 );
            this.UpdateTimer.Start();

            this.PortNone = "No COM port";
            this.ConnectedPort = this.PortNone;

            // Add namedPipes to the list when passed with one and open pipeserver to the
            // first item in the list.
            bool? areAllItemsNull = namedPipes?.All( x => string.IsNullOrEmpty( x ) );

            if ( !areAllItemsNull ?? false )
            {
                this.NamedPipes = new List<string>();
                foreach ( string namedPipe in namedPipes )
                {
                    if ( !String.IsNullOrEmpty( namedPipe ) )
                    {
                        this.NamedPipes.Add( namedPipe + _PipeSuffix );
                    }
                }

                //set ConnectedPort to the first item in the name pipe list.
                this.ConnectedPort = this.NamedPipes[0];
            }

            UpdatePortNames();
        }

        public void OnCOMDataReceived( object sender, SerialDataReceivedEventArgs e )
        {
            if ( ( this.COMPort != null ) && ( sender.Equals( this.COMPort ) ) )
            {
                try
                {
                    // Do a whole message at a time
                    UARTMessage dummy = new UARTMessage();
                    byte[] rxBytes = new byte[dummy.Data.Length];
                    int byteCount = this.COMPort.Read( rxBytes, 0, rxBytes.Length );
                    _bytesBridgedFromCOM += (ulong)byteCount;
                    Array.Resize( ref rxBytes, byteCount );
                    _usart.AddBytesToTXBuffer( rxBytes );
                    string text = Encoding.ASCII.GetString( rxBytes );
                    _bytesBridgedFromCOMChanged = true;
                }
                catch (System.IO.IOException)
                {
                    // This exception is expected when the DataReceived event is raised after
                    //  a COM port is closed; this occasionally occurs when switching ports
                }

            }
        }

        public void OnPIPEDataReceived( object sender, MessageReceivedEventArgs e )
        {
            if ( ( _pipeServer != null ) && ( sender.Equals( _pipeServer ) ) )
            {
                try
                {
                    byte[] txBytes = e.Bytes;
                    // Do a whole message at a time
                    byte[] rxBytes = e.Bytes;
                    int byteCount = e.Bytes.Length;
                    _bytesBridgedFromPIPE += (ulong)byteCount;
                    _usart.AddBytesToTXBuffer( rxBytes );
                    string text = Encoding.ASCII.GetString( rxBytes );
                    _bytesBridgedFromPIPEChanged = true;
                }
                catch ( System.IO.IOException )
                {
                    // PENDING: Have not verified if below statement is applicable for Pipes
                    //
                    // This exception is expected when the DataReceived event is raised after
                    //  a port is closed; this occasionally occurs when switching ports
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public SerialPort COMPort { get; private set; }

        public string PortNone { get; set; }

        public List<string> NamedPipes { get; private set; }

        public DispatcherTimer UpdateTimer { get; set; }

        public UInt64 BytesBridgedFromUSART
        {
            get { return _bytesBridgedFromUSART; }
            set
            {
                _bytesBridgedFromUSART = value;
            }
        }

        public UInt64 BytesBridgedFromCOM
        {
            get { return _bytesBridgedFromCOM; }
            set
            {
                _bytesBridgedFromCOM = value;
            }
        }
        public UInt64 BytesBridgedFromPIPE
        {
            get { return _bytesBridgedFromPIPE; }
            set
            {
                _bytesBridgedFromPIPE = value;
            }
        }

        public UInt64 BytesBridgedFromCOMOrPIPE
        {
            get { return ( _pipeServer is null) ? ( ( this.COMPort is null ) ? 0 : _bytesBridgedFromCOM ) : _bytesBridgedFromPIPE; }
            set { }
        }
        public string Ports
        {
            get
            {
                if ( ( this.COMPort is null ) && ( _pipeServer is null ) )
                {
                    return _usart.Name + "<-> " + this.PortNone;
                }
                else if ( _pipeServer is null )
                {
                    return _usart.Name + "<->" + this.COMPort.PortName;
                }
                else
                {
                    return _usart.Name + "<->" + _pipeServer.PipeName;
                }
            }
            private set { }
        }

        public ObservableCollection<string> AvailablePorts { get; } = new ObservableCollection<string>();

        private string _selectedPortName;
        public string ConnectedPort
        {
            get => _selectedPortName;
            set
            {
                if ( _selectedPortName == value )
                {
                    // do nothing.
                    return;
                }
                else
                {
                    if ( ( value == this.PortNone ) || String.IsNullOrEmpty( value ) )
                    {
                        // Handle "None"
                        this.ClosePort();
                    }
                    else
                    {
                        // valid new port selected to bridge usart data
                        string portName = value.EndsWith( _PipeSuffix ) ? value.Substring( 0, value.Length - _PipeSuffix.Length )
                                                                        : value;
                        this.OpenPort( portName );
                    }

                    _selectedPortName = value;
                    base.SignalPropertyChanged( "Ports" );
                    base.SignalPropertyChanged( "ConnectedPort" );
                }
            }
        }

        void OpenPort( string portName )
        {
            this.ClosePort();

            //PENDING: Only supporting VDRIU pipe for now.
            if ( portName.StartsWith( "VDRIU", StringComparison.OrdinalIgnoreCase ) )
            {
                _bytesBridgedFromPIPE = 0;
                var pipeName = $"HJ.{portName}ac0.USART";
                _pipeServer = new PipeServer( pipeName );

                if ( _pipeServer != null )
                {
                    this.UpdateTimer.Start();
                    _pipeServer.MessageReceivedEvent += OnPIPEDataReceived;
                    _usart.DataReceivedEvent += OnUSARTDataReceived;
                    _pipeServer.Start();
                }
            }
            else if ( portName.StartsWith( "COM" ) )
            {
                // Configure the COM Port to match the USART configuration
                Parity parity = Parity.None;
                switch ( _usart.Parity )
                {
                    case USARTParity.Even:
                        parity = Parity.Even;
                        break;
                    case USARTParity.Odd:
                        parity = Parity.Odd;
                        break;
                    case USARTParity.Off:
                    default:
                        parity = Parity.None;
                        break;
                }

                StopBits stopBits = StopBits.None;
                switch ( _usart.StopBits )
                {
                    case 1:
                        stopBits = StopBits.One;
                        break;
                    case 2:
                        stopBits = StopBits.Two;
                        break;
                    case 0:
                    default:
                        stopBits = StopBits.None;
                        break;
                }

                _bytesBridgedFromCOM = 0;
                this.COMPort = new SerialPort( portName, (int)_usart.Baud, parity, (int)_usart.DataLength, stopBits );

                if ( this.COMPort != null )
                {
                    this.UpdateTimer.Start();
                    this.COMPort.DataReceived += OnCOMDataReceived;
                    _usart.DataReceivedEvent += OnUSARTDataReceived;
                    this.COMPort.Open();
                }
            }
            else
            {
                // do nothing.
            }
        }

        void ClosePort()
        {
            this.UpdateTimer.Stop();

            if ( this.COMPort != null )
            {
                this.COMPort.DataReceived -= OnCOMDataReceived;
                _usart.DataReceivedEvent -= OnUSARTDataReceived;
                this.COMPort?.Close();
                this.COMPort = null;
            }

            if ( _pipeServer != null)
            {
                _pipeServer.MessageReceivedEvent -= OnPIPEDataReceived;
                _usart.DataReceivedEvent -= OnUSARTDataReceived;
                _pipeServer?.Stop();
                _pipeServer = null;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public void OnUSARTDataReceived( object sender, EventArgs e )
        {
            if ( sender.Equals( _usart ) )
            {
                byte[] txBytes = _usart.RXBuffer.ToArray();

                // If there's no COM port / pipe yet count up the bytes bridged but just drop them
                lock ( this )
                {
                    if ( this.COMPort?.IsOpen ?? false )
                    {
                        this.COMPort.Write( txBytes, 0, _usart.RXBuffer.Count );
                    }

                    if ( _pipeServer?.IsConnected ?? false )
                    {
                        // Forward the raw data
                        _pipeServer.TryWrite( txBytes );
                    }
                }

                _bytesBridgedFromUSART += (ulong)_usart.RXBuffer.Count;
                _usart.RXBuffer.Clear();
                _bytesBridgedFromUSARTChanged = true;
            }
            else
            {
                // Unexpected sender
                throw new Exception( "Bad USARTCOMLinkViewModel." );
            }
        }



        private void UpdateTimer_Tick( object sender, EventArgs e )
        {
            if ( _bytesBridgedFromUSARTChanged )
            {
                SignalPropertyChanged( "BytesBridgedFromUSART" );
                _bytesBridgedFromUSARTChanged = false;
            }
            if ( _bytesBridgedFromCOMChanged )
            {
                SignalPropertyChanged( "BytesBridgedFromCOMOrPIPE" );
                _bytesBridgedFromCOMChanged = false;
            }
            if ( _bytesBridgedFromPIPEChanged )
            {
                SignalPropertyChanged( "BytesBridgedFromCOMOrPIPE" );
                _bytesBridgedFromPIPEChanged = false;
            }
        }

        public void UpdatePortNames()
        {
            // We Refresh the drop list on open, so that any ports/pipes that have been added work without a restart
            this.AvailablePorts.Clear();

            // Add 'None'
            this.AvailablePorts.Add( this.PortNone );

            // Add serial (COM) ports
            foreach ( string port in SerialPort.GetPortNames() )
            {
                this.AvailablePorts.Add( port );
            }

            // Add named pipes
            if ( this.NamedPipes != null )
            {
                foreach ( string pipeName in NamedPipes )
                {
                    if ( !this.AvailablePorts.Contains( pipeName ) )
                    {
                        this.AvailablePorts.Add( pipeName );
                    }
                }
            }
        }
    }
}
