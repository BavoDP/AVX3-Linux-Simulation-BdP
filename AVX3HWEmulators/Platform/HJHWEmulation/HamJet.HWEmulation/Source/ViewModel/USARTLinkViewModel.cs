using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Threading;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class USARTLinkViewModel : BaseViewModel
    {
        private USART _usartA;
        private UInt64 _bytesBridgedFromA;
        private USART _usartB;
        private UInt64 _bytesBridgedFromB;
        private DispatcherTimer _updateTimer;
        private bool _bytesBridgedFromAChanged;
        private bool _bytesBridgedFromBChanged;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public USARTLinkViewModel(USART usartA, USART usartB)
        {
            // Please note: Neither of the USARTs given can be hooked up to a USARTInterfaceViewModel
            // If they are the link won't work.
            _usartA = usartA;
            _usartB = usartB;
            BytesBridgedFromA = 0;
            BytesBridgedFromB = 0;
            _bytesBridgedFromAChanged = false;
            _bytesBridgedFromBChanged = false;

            if (_usartA != null)
            {
                _usartA.DataReceivedEvent += OnDataReceived;
            }
            if (_usartB != null)
            {
                _usartB.DataReceivedEvent += OnDataReceived;
            }

            // Timer to update the public BytesBridged properties every 500ms
            _updateTimer = new DispatcherTimer();
            _updateTimer.Tick += new EventHandler(UpdateTimer_Tick);
            // Set timer interval to 500ms
            _updateTimer.Interval = new TimeSpan(0, 0, 0, 0, 500);
            _updateTimer.Start();
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public UInt64 BytesBridgedFromA
        {
            get { return _bytesBridgedFromA; }
            set
            {
                _bytesBridgedFromA = value;
            }
        }

        public UInt64 BytesBridgedFromB
        {
            get { return _bytesBridgedFromB; }
            set
            {
                _bytesBridgedFromB = value;
            }
        }

        public string Ports
        {
            get
            {
                return $"{_usartA?.Name}<->{_usartB?.Name}";
            }
            private set {}
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnDataReceived(object sender, EventArgs e)
        {
            USART from = sender as USART;
            USART to = null;
            UInt64 bytesBridged = 0;

            if (from.Equals(_usartA))
            {
                to = _usartB;
            }
            else if (from.Equals(_usartB))
            {
                to = _usartA;
            }
            else
            {
                throw new Exception("Bad USARTLinkViewModel.");
            }

            if (to != null)
            {
                to.AddBytesToTXBuffer(from.RXBuffer.ToArray());
                bytesBridged += (ulong)from.RXBuffer.Count;
                from.RXBuffer.Clear();
            }
            // update the counters now
            if (from.Equals(_usartA))
            {
                _bytesBridgedFromA += bytesBridged;
                _bytesBridgedFromAChanged = true;
            }
            else if (from.Equals(_usartB))
            {
                _bytesBridgedFromB += bytesBridged;
                _bytesBridgedFromBChanged = true;
            }
        }

        private void UpdateTimer_Tick(object sender, EventArgs e)
        {
            if (_bytesBridgedFromAChanged)
            {
                SignalPropertyChanged("BytesBridgedFromA");
                _bytesBridgedFromAChanged = false;
            }
            if (_bytesBridgedFromBChanged)
            {
                SignalPropertyChanged("BytesBridgedFromB");
                _bytesBridgedFromBChanged = false;
            }
        }

    }
}
