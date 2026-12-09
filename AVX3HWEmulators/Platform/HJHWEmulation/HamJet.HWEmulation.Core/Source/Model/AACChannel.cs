using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class AACChannel : HALChannel
    {
        private ChangeDetector<string> _mode;
        private ChangeDetector<bool> _enabled;
        private ChangeDetector<AACState> _initialState;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public AACChannel()
        {
            _mode = new ChangeDetector<string>();
            _enabled = new ChangeDetector<bool>();
            _initialState = new ChangeDetector<AACState>(AACState.Inactive);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "initial" )]
        public AACState InitialState
        {
            get { return _initialState; }

            set
            {
                _initialState.Update(value);
            }
        }

        [XmlAttribute( "mode" )]
        public string ModeText
        {
            get { return _mode; }

            set
            {
                if ( _mode.Update( String.Format( "Output{0}", value ) ) )
                {
                    base.SignalPropertyChanged( "Mode" );
                }
            }
        }

        [XmlIgnore()]
        public AACMode Mode
        {
            get { return (AACMode)( Enum.Parse( typeof( AACMode ), _mode, true ) ); }
            set
            {
                if ( _mode.Update( value.ToString() ) )
                {
                    base.SignalPropertyChanged( "Mode" );
                }
            }
        }

        [XmlIgnore()]
        public bool Enabled
        {
            get { return _enabled; }

            set
            {
                if ( _enabled.Update( value ) )
                {
                    base.SignalPropertyChanged( "Enabled" );
                }
            }
        }

    }
}

