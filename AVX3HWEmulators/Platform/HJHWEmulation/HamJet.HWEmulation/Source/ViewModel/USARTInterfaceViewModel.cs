using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using System.Windows.Threading;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class USARTInterfaceViewModel : BaseViewModel
    {
        public enum Mode
        {
            ASCII,
            Hex
        }

        private Mode _mode;
        private USART _usart;
        private DispatcherTimer _updateTimer;
        private bool _screenBufferTextChanged;
        private StringBuilder _asciiText;
        private StringBuilder _hexText;
        private const int BufferCharacters = 2048;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public USARTInterfaceViewModel(USART usart)
        {
            _asciiText = new StringBuilder(BufferCharacters, BufferCharacters);
            _hexText = new StringBuilder(BufferCharacters, BufferCharacters);

            // Please note: This USART cannot be used by a USARTLinkViewModel and this ViewModel at the same time.
            _usart = usart;
            _screenBufferTextChanged = false;

            if ( _usart != null )
            {
                _usart.DataReceivedEvent += OnDataReceived;
                Description = _usart.Port;
            }


            this.NewInputCommand = new CommandViewModel("TextBoxInput", new RelayCommand(param => this.NewInputCommandHandler((string)param)));
            this.SpecialInputCommand = new CommandViewModel("TextBoxSpecial", new RelayCommand(param => this.KeyDownCommandHandler((Key)param)));

            _mode = Mode.ASCII;

            // Timer to update the public BytesBridged properties every 500ms
            _updateTimer = new DispatcherTimer();
            _updateTimer.Tick += new EventHandler(UpdateTimer_Tick);
            // Set timer interval to 500ms
            _updateTimer.Interval = new TimeSpan(0, 0, 0, 0, 500);
            _updateTimer.Start();

            SignalPropertyChanged("NewInputCommand");
            SignalPropertyChanged("ScreenBufferText");
            SignalPropertyChanged("Description");
            SignalPropertyChanged("ScreenBufferMode");
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel NewInputCommand { get; private set; }
        public CommandViewModel SpecialInputCommand { get; private set; }

        private void NewInputCommandHandler(string s)
        {
            // handle normal text here to get caps correct
            // if it fails just ignore it (eg ctrl+s will fail)
            try
            {
                _usart.AddByteToTXBuffer(Encoding.ASCII.GetBytes(s)[0]);
                _usart.FlushTXBuffer();
            }
            catch 
            {
                // let it go
            }
        }

        private void KeyDownCommandHandler(Key k)
        {
            // Handle special keys here (including space)!
            if (k == Key.Space)
            {
                _usart.AddByteToTXBuffer(Encoding.ASCII.GetBytes(" ")[0]);
                _usart.FlushTXBuffer();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public string ScreenBufferText
        {
            get 
            { 
                if (_mode == Mode.ASCII)
                {
                    return _asciiText.ToString();
                }
                else
                {
                    return _hexText.ToString();
                }
            }
        }

        public string Description
        {
            get;
            private set;
        }

        public string ScreenBufferMode
        {
            get { return Enum.GetName(typeof(Mode), _mode); }
            set 
            { 
                _mode = (Mode)Enum.Parse(typeof(Mode), value);
                // force the display to update
                SignalPropertyChanged("ScreenBufferText");
            }
        }

        public string[] ModeNames
        {
            get { return Enum.GetNames(typeof(Mode));}
        }
        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnDataReceived( object sender, EventArgs arguments )
        {
            // the RXBuffer of the usart has been updated with new values from a message
            // so append this to our text buffers, then wipe clean the usart model's buffer.
            byte[] rxArray = _usart.RXBuffer.ToArray();
            string rxArrayASCII = System.Text.Encoding.ASCII.GetString(rxArray);
            string rxArrayHex = BitConverter.ToString(rxArray).Replace("-", " ") + " ";

            int newASCIILength = _asciiText.Length + rxArrayASCII.Length;
            int newHexLength = _hexText.Length + rxArrayHex.Length;

            // Throw away old characters that won't fit anymore
            // PENDING - would be better to do this line by line
            if ( newASCIILength > BufferCharacters )
            {
                _asciiText.Remove(0, newASCIILength - BufferCharacters);
            }
            if ( newHexLength > BufferCharacters )
            {
                _hexText.Remove(0, newHexLength - BufferCharacters);
            }

            try
            {
                // This should succeed but it's not worth crashing if it doesn't
                _asciiText.Append(rxArrayASCII);
                _hexText.Append(rxArrayHex);
            }
            catch( ArgumentOutOfRangeException e )
            {
                // Clear everything and start over, printing an error so the user knows there's a bug here
                _asciiText.Clear();
                _asciiText.Append("ERROR: ");
                _asciiText.Append(e.ToString());
                _hexText.Clear();
            }

            _screenBufferTextChanged = true;
            _usart.RXBuffer.Clear();
        }

        private void UpdateTimer_Tick(object sender, EventArgs e)
        {
            if (_screenBufferTextChanged)
            {
                SignalPropertyChanged("ScreenBufferText");
                _screenBufferTextChanged = false;
            }
        }
    }
}
