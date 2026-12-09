using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;


namespace AVX3.CCUEmulator.ViewModel
{
    public enum JetLocationSwitchValue
    {
        Single = 0,
        None = 1,
        StbdOuter = 2,
        StbdInner = 3,
        Centre = 4,
        PortInner = 5,
        PortOuter = 6
    }

    public class JetLocationSwitchViewModel : BaseViewModel
    {
        private JetLocationSwitchValue _position;
        private GPIOChannel[] _jetPos1s;
        private GPIOChannel[] _jetPos2s;
        private GPIOChannel[] _jetPos4s;
        private GPIOPinLevel _activeState;
        private GPIOPinLevel _inactiveState;


        public JetLocationSwitchViewModel( GPIOChannel jetPos1A, GPIOChannel jetPos2A, GPIOChannel jetPos4A,
                                           GPIOChannel jetPos1B, GPIOChannel jetPos2B, GPIOChannel jetPos4B,
                                           JetLocationSwitchValue initialValue = JetLocationSwitchValue.None )
        {
            _jetPos1s = new GPIOChannel[2];
            _jetPos1s[0] = jetPos1A;
            _jetPos1s[1] = jetPos1B;
            _jetPos2s = new GPIOChannel[2];
            _jetPos2s[0] = jetPos2A;
            _jetPos2s[1] = jetPos2B;
            _jetPos4s = new GPIOChannel[2];
            _jetPos4s[0] = jetPos4A;
            _jetPos4s[1] = jetPos4B;

            _activeState = ( jetPos1A.Sense == GPIOPinSense.Inverted ) ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
            _inactiveState = ( jetPos1A.Sense == GPIOPinSense.Inverted ) ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;

            Position = initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public JetLocationSwitchValue Position
        {
            get { return _position; }
            set
            {
                _position = value;
                uint numeric = (uint)_position;
                if ( ( numeric & 0x1 ) != 0 )
                {
                    _jetPos1s[0].Level = _jetPos1s[1].Level = _activeState;
                }
                else
                {
                    _jetPos1s[0].Level = _jetPos1s[1].Level = _inactiveState;
                }
                if ( ( numeric & 0x2 ) != 0 )
                {
                    _jetPos2s[0].Level = _jetPos2s[1].Level = _activeState;
                }
                else
                {
                    _jetPos2s[0].Level = _jetPos2s[1].Level = _inactiveState;
                }
                if ( ( numeric & 0x4 ) != 0 )
                {
                    _jetPos4s[0].Level = _jetPos4s[1].Level = _activeState;
                }
                else
                {
                    _jetPos4s[0].Level = _jetPos4s[1].Level = _inactiveState;
                }
            }
        }

        public int Value
        {
            get { return (int)Position; }
            set
            {
                if ( (int)JetLocationSwitchValue.Single <= value && value <= (int)JetLocationSwitchValue.PortOuter )
                {
                    Position = (JetLocationSwitchValue)value;
                }
            }
        }

    }
}
