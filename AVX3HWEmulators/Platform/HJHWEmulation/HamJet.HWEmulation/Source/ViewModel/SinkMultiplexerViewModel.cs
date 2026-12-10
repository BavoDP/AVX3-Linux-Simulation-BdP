using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;



namespace HamJet.HWEmulation.ViewModel
{
    public class SinkMultiplexerViewModel : BaseViewModel
    {
        private GPIOChannel _requestingControlA;      // Input to the MUX
        private GPIOChannel _muxValueA;               // Output from the MUX
        private GPIOChannel _requestA;                // NOREQ / IS_REQD Output from the MUX
        private GPIOChannel _peerOperationalStatusA;  // Input (to node A)
        private GPIOChannel _localOperationalStatusA; // Output (from node A)
        private GPIOChannel _requestingControlB;      // Input
        private GPIOChannel _muxValueB;               // Output
        private GPIOChannel _requestB;                // Output
        private GPIOChannel _peerOperationalStatusB;  // Input (to node B)
        private GPIOChannel _localOperationalStatusB; // Output (from node B)
        private bool _requestIsNoRequest;

        private UInt32 _nodeInControl;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SinkMultiplexerViewModel( GPIOChannel requestingControlA,
                                         GPIOChannel muxValueA,
                                         GPIOChannel requestA,
                                         GPIOChannel requestingControlB,
                                         GPIOChannel muxValueB,
                                         GPIOChannel requestB,
                                         bool requestIsNoRequest = true ) :
            this( requestingControlA, muxValueA, requestA, null, null,
                  requestingControlB, muxValueB, requestB, null, null,
                  requestIsNoRequest )
        {
        }

        public SinkMultiplexerViewModel( GPIOChannel requestingControlA,
                                         GPIOChannel muxValueA,
                                         GPIOChannel requestA,
                                         GPIOChannel peerOperationalStatusA,
                                         GPIOChannel localOperationalStatusA,
                                         GPIOChannel requestingControlB,
                                         GPIOChannel muxValueB,
                                         GPIOChannel requestB,
                                         GPIOChannel peerOperationalStatusB,
                                         GPIOChannel localOperationalStatusB,
                                         bool requestIsNoRequest = true )
        {
            _requestingControlA = requestingControlA;
            _muxValueA = muxValueA;
            _requestA = requestA;
            _peerOperationalStatusA = peerOperationalStatusA;
            _localOperationalStatusA = localOperationalStatusA;
            _requestingControlB = requestingControlB;
            _muxValueB = muxValueB;
            _requestB = requestB;
            _peerOperationalStatusB = peerOperationalStatusB;
            _localOperationalStatusB = localOperationalStatusB;

            _requestIsNoRequest = requestIsNoRequest;

            if ( _requestingControlA != null )
            {
                _requestingControlA.PropertyChanged += this.OnRequestingControlPropertyChanged;
            }

            if ( _requestingControlB != null )
            {
                _requestingControlB.PropertyChanged += this.OnRequestingControlPropertyChanged;
            }

            if ( _localOperationalStatusA != null )
            {
                _localOperationalStatusA.PropertyChanged += this.OnOperationalStatusPropertyChanged;
            }

            if ( _localOperationalStatusB != null )
            {
                _localOperationalStatusB.PropertyChanged += this.OnOperationalStatusPropertyChanged;
            }

            // Initialise to selecting A (MUX value = 0)
            if ( _muxValueA != null )
            {
                _muxValueA.Level = GPIOPinLevel.Lo;
            }

            if ( _muxValueB != null )
            {
                _muxValueB.Level = GPIOPinLevel.Lo;
            }

            this.NodeInControl = 0;

            this.Update();

            base.SignalPropertyChanged( "RequestingControlALevel" );
            base.SignalPropertyChanged( "MUXValueALevel" );
            base.SignalPropertyChanged( "RequestALevel" );
            base.SignalPropertyChanged( "RequestingControlBLevel" );
            base.SignalPropertyChanged( "MUXValueBLevel" );
            base.SignalPropertyChanged( "RequestBLevel" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public UInt32 NodeInControl
        {
            get => _nodeInControl;
            set
            {
                _nodeInControl = value;

                base.SignalPropertyChanged( "NodeInControl" );
            }
        }

        public GPIOPinLevel RequestingControlALevel => _requestingControlA.Level;

        public GPIOPinLevel MUXValueALevel => _muxValueA.Level;

        public GPIOPinLevel RequestALevel => _requestA.Level;

        public GPIOPinLevel RequestingControlBLevel => _requestingControlB.Level;

        public GPIOPinLevel MUXValueBLevel => _muxValueB.Level;

        public GPIOPinLevel RequestBLevel => _requestB.Level;

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Update()
        {
            // +------+------++-------+------------+
            // | ReqA | ReqB || NoReq |   MUX Val  |
            // +------+------+--------+------------+
            // |   0  |   0  ||   1   |  No Change |
            // |   0  |   1  ||   0   |    0 (A)   |
            // |   1  |   0  ||   0   |    1 (B)   |
            // |   1  |   1  ||   0   |  No Change |
            // +------+------+--------+------------+
            //
            bool requestingControlA = ( _requestingControlA.Level == GPIOPinLevel.Hi );
            bool requestingControlB = ( _requestingControlB.Level == GPIOPinLevel.Hi );

            // Set NoRequest pin
            if ( !requestingControlA && !requestingControlB )
            {
                _requestA.Level = _requestIsNoRequest ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
                _requestB.Level = _requestIsNoRequest ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
            }
            else
            {
                _requestA.Level = _requestIsNoRequest ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
                _requestB.Level = _requestIsNoRequest ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
            }

            if ( requestingControlA != requestingControlB )
            {
                // Requests are different so set MUX value
                if ( requestingControlB )
                {
                    // B is in control
                    _muxValueA.Level = GPIOPinLevel.Hi;
                    _muxValueB.Level = GPIOPinLevel.Hi;

                    this.NodeInControl = 1;
                }
                else
                {
                    // A is in control
                    _muxValueA.Level = GPIOPinLevel.Lo;
                    _muxValueB.Level = GPIOPinLevel.Lo;

                    this.NodeInControl = 0;
                }
            }

            base.SignalPropertyChanged( "RequestingControlALevel" );
            base.SignalPropertyChanged( "MUXValueALevel" );
            base.SignalPropertyChanged( "RequestALevel" );
            base.SignalPropertyChanged( "RequestingControlBLevel" );
            base.SignalPropertyChanged( "MUXValueBLevel" );
            base.SignalPropertyChanged( "RequestBLevel" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnRequestingControlPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Level" )
            {
                this.Update();
            }
        }

        private void OnOperationalStatusPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Level" )
            {
                if ( _peerOperationalStatusA != null &&
                     _localOperationalStatusB != null )
                {
                    _peerOperationalStatusA.Level = _localOperationalStatusB.Level;
                }

                if ( _peerOperationalStatusB != null &&
                     _localOperationalStatusA != null )
                {
                    _peerOperationalStatusB.Level = _localOperationalStatusA.Level;
                }
            }
        }

    }
}
